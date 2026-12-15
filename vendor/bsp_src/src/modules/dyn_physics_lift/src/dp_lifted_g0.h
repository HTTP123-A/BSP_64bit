#pragma once
// SINH TU DONG boi tools\fxlift.py - khong sua tay
#include "dp_lift.h"
namespace dp {

// 0xc31c30 Dyn_LCPSolver_SizeConstraintRowBlock: 38 lenh exe, ret 0x0
template <int PC, class E> CallRet l_c31c30(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 A = e.r32(esi + 0xea78u), B = (u32)(edi); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_c31c67;
    eax = e.r32(esi + 0xea74u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = edi;
    ebx = ebx * 0x7cu;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0xea78u, edi);
    if (zf) goto L_c31c57;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc31c54u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xc31c54u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_c31c57:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc31c5du); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xc31c5du, 0); eax = r.eax; edx = r.edx; }   // operator_new
    esp = (u32)(esp + 0x4u);
    e.w32(esi + 0xea74u, eax);
    ebx = e.sr32(esp); esp += 4;
L_c31c67:;
    ecx = e.r32(esi + 0xea74u);
    eax = edi + edi * 2;
    { u32 A = eax; u32 R = A << 4; eax = R; }
    e.w32(esi + 0xea7cu, ecx);
    ecx = (u32)(ecx + eax);
    eax = (u32)(eax + ecx);
    e.w32(esi + 0xea84u, eax);
    eax = eax + edi * 4;
    e.w32(esi + 0xea88u, eax);
    eax = eax + edi * 4;
    e.w32(esi + 0xea90u, eax);
    eax = eax + edi * 4;
    e.w32(esi + 0xea8cu, eax);
    eax = eax + edi * 4;
    e.w32(esi + 0xea94u, eax);
    eax = eax + edi * 4;
    e.w32(esi + 0xea9cu, eax);
    eax = eax + edi * 4;
    e.w32(esi + 0xea80u, ecx);
    e.w32(esi + 0xea98u, eax);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xc321b0 Dyn_Profiler_ResetCounterTree: 24 lenh exe, ret 0x0
template <int PC, class E> CallRet l_c321b0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0x8u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(esi + 0x4u);
    ecx = edi;
    edx = ecx + eax * 4;
    { u32 A = edi, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c321da;
L_c321c3:;
    ecx = e.r32(edi);
    { e.retslot(esp - 4, 0xc321cau); CallRet r = e.call(0xc321b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xc321cau, 0); eax = r.eax; edx = r.edx; }   // Dyn_Profiler_ResetCounterTree
    eax = e.r32(esi + 0x8u);
    ecx = e.r32(esi + 0x4u);
    edi = (u32)(edi + 0x4u);
    edx = ecx + eax * 4;
    { u32 A = edi, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_c321c3; }
L_c321da:;
    eax = 0u;
    edi = e.sr32(esp); esp += 4;
    e.w32(esi + 0x38u, eax);
    e.w32(esi + 0x3cu, eax);
    e.w32(esi + 0x40u, eax);
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xc35360 Dyn_Body_AddForce: 14 lenh exe, ret 0x4
template <int PC, class E> CallRet l_c35360(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(ecx + 0x4u);
    s0 = ld(e.rf(eax + 0x38u));
    edx = e.sr32(esp + 0x4u);
    s0 = xadd<PC>(s0, ld(e.rf(edx)));
    eax = (u32)(eax + 0x38u);
    e.wf(eax, st32(s0));
    s0 = ld(e.rf(edx + 0x4u));
    s0 = xadd<PC>(s0, ld(e.rf(eax + 0x4u)));
    e.wf(eax + 0x4u, st32(s0));
    s0 = ld(e.rf(edx + 0x8u));
    s0 = xadd<PC>(s0, ld(e.rf(eax + 0x8u)));
    e.wf(eax + 0x8u, st32(s0));
    e.w32(ecx + 0x50u, (u32)(e.r32(ecx + 0x50u) & 0xffffffedu));
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xc36ac0 Dyn_World_ResetGroupMarks: 29 lenh exe, ret 0x0
template <int PC, class E> CallRet l_c36ac0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x204u);
    edx = (u32)(edx + 0x208u);
    { u32 A = eax, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c36af7;
    edx = 0xffffu;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    goto L_c36ae0;
L_c36ae0:;
    e.w16(eax + 0x64u, (u16)edx);
    esi = e.r32(ecx);
    eax = e.r32(eax + 0x84u);
    esi = (u32)(esi + 0x208u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_c36ae0; }
    esi = e.sr32(esp); esp += 4;
L_c36af7:;
    eax = e.r32(ecx);
    ecx = e.r32(eax + 0x444u);
    ecx = e.r32(ecx + 0xb0u);
    eax = e.r32(ecx + 0xecu);
    ecx = (u32)(ecx + 0xf0u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c36b31;
    edx = (u32)(edx | 0xffffffffu);
    goto L_c36b20;
L_c36b20:;
    e.w16(eax + 0xd4u, (u16)edx);
    eax = e.r32(eax + 0xdcu);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_c36b20; }
L_c36b31:;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xc31fc0 Dyn_Body_GetMass: 14 lenh exe, ret 0x0 -> st0
template <int PC, class E> CallRet l_c31fc0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u8 A = e.r8(ecx + 0x50u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c31fcb;
    s0 = 0.0;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, s0, edx};
L_c31fcb:;
    eax = e.r32(ecx + 0x4u);
    s0 = ld(e.rf(eax + 0x50u));
    s1 = 1.0;
    s0 = xdiv<PC>(s1, s0);
    e.swf(esp, st32(s0));
    s0 = ld(e.srf(esp));
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, s0, edx};
}

// 0x40aff0 DYN_Pool68_FreePages_0040AFF0: 24 lenh exe, ret 0x0
template <int PC, class E> CallRet l_40aff0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = eax;
    esi = 0u;
    { u32 A = e.r32(edi + 0x4u), B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_40b016;
    goto L_40b000;
L_40b000:;
    eax = e.r32(edi);
    ecx = e.r32(eax + esi * 4);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x40b00bu); CallRet r = e.call(0xbf9dc8u, ecx, A, 1, RET_EAX, edx); e.popchk(0x40b00bu, 0); eax = r.eax; edx = r.edx; }   // _free_00bf9dc8
    esi = (u32)(esi + 0x1u);
    esp = (u32)(esp + 0x4u);
    { u32 A = esi, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_40b000; }
L_40b016:;
    edi = e.r32(edi);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_40b025;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x40b022u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x40b022u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_40b025:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x403ce0 DYN_Shape_UpdateWorldAabb_00403CE0: 228 lenh exe, ret 0x0
template <int PC, class E> CallRet l_403ce0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    Extended s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0, s7 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x54u);
    s0 = ld(e.rf(esi + 0x38u));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0xcu, st32(s0));
    edi = e.r32(esi + 0x60u);
    s0 = ld(e.srf(esp + 0xcu));
    edi = (u32)(edi + 0x4u);
    s1 = s0;
    s1 = ext_add<PC>(s1, ld(e.rf(esi + 0x44u)));
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.rf(esi + 0x3cu));
    e.swf(esp + 0xcu, st32(s1));
    s1 = ld(e.rf(esi + 0x48u));
    s2 = ld(e.srf(esp + 0xcu));
    s3 = s2;
    s1 = ext_add<PC>(s1, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x14u, st32(s2));
    s2 = ld(e.rf(esi + 0x40u));
    e.swf(esp + 0xcu, st32(s2));
    s2 = ld(e.rf(esi + 0x4cu));
    s3 = ld(e.srf(esp + 0xcu));
    s4 = s3;
    s2 = ext_add<PC>(s2, s4);
    { Extended T = s3; s3 = s2; s2 = T; }
    e.swf(esp + 0x18u, st32(s3));
    s3 = ld(e.srf(esp + 0x10u));
    s4 = e.r64f(0xd7a280u);
    s3 = ext_mul<PC>(s3, s4);
    { Extended T = s4; s4 = s3; s3 = T; }
    e.swf(esp + 0x1cu, st32(s4));
    s4 = ld(e.srf(esp + 0x14u));
    s4 = ext_mul<PC>(s4, s3);
    e.swf(esp + 0x20u, st32(s4));
    s4 = ld(e.srf(esp + 0x18u));
    s4 = ext_mul<PC>(s4, s3);
    e.swf(esp + 0x24u, st32(s4));
    s4 = ld(e.rf(esi + 0x44u));
    s0 = ext_sub<PC>(s4, s0);
    { Extended T = s3; s3 = s0; s0 = T; }
    e.swf(esp + 0x10u, st32(s3));
    s3 = ld(e.rf(esi + 0x48u));
    s1 = ext_sub<PC>(s3, s1);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x14u, st32(s2));
    s1 = ext_sub<PC>(ld(e.rf(esi + 0x4cu)), s1);
    e.swf(esp + 0x18u, st32(s1));
    s1 = ld(e.srf(esp + 0x10u));
    s1 = ext_mul<PC>(s1, s0);
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.srf(esp + 0x14u));
    s1 = ext_mul<PC>(s1, s0);
    e.swf(esp + 0x2cu, st32(s1));
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.rf(esi + 0x8u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(esi + 0x14u));
    s1 = ld(e.srf(esp + 0x20u));
    s2 = s1;
    s0 = ext_mul<PC>(s0, s2);
    s2 = ld(e.srf(esp + 0xcu));
    s3 = s2;
    s4 = ld(e.srf(esp + 0x1cu));
    s5 = s4;
    s3 = ext_mul<PC>(s3, s5);
    { Extended T = s4; s4 = s0; s0 = T; }
    s3 = ext_add<PC>(s3, s4);
    s4 = ld(e.rf(esi + 0x20u));
    s5 = ld(e.srf(esp + 0x24u));
    s6 = s5;
    s4 = ext_mul<PC>(s4, s6);
    { Extended T = s5; s5 = s3; s3 = T; }
    s4 = ext_add<PC>(s4, s5);
    s4 = ext_add<PC>(s4, ld(e.rf(esi + 0x2cu)));
    e.swf(esp + 0x1cu, st32(s4));
    s4 = ld(e.rf(esi + 0xcu));
    e.swf(esp + 0x8u, st32(s4));
    s4 = ld(e.rf(esi + 0x18u));
    s4 = ext_mul<PC>(s4, s1);
    s5 = ld(e.srf(esp + 0x8u));
    s5 = ext_mul<PC>(s5, s0);
    s4 = ext_add<PC>(s4, s5);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s5 = ld(e.rf(esi + 0x24u));
    s5 = ext_mul<PC>(s5, s3);
    s4 = ext_add<PC>(s4, s5);
    s4 = ext_add<PC>(s4, ld(e.rf(esi + 0x30u)));
    e.swf(esp + 0x24u, st32(s4));
    s4 = ld(e.rf(esi + 0x10u));
    e.swf(esp + 0x10u, st32(s4));
    s4 = ld(e.rf(esi + 0x1cu));
    s1 = ext_mul<PC>(s1, s4);
    s4 = ld(e.srf(esp + 0x10u));
    s0 = ext_mul<PC>(s0, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    s0 = ext_add<PC>(s0, s3);
    s3 = ld(e.rf(esi + 0x28u));
    s1 = ext_mul<PC>(s1, s3);
    { Extended T = s2; s2 = s0; s0 = T; }
    s1 = ext_add<PC>(s1, s2);
    s1 = ext_add<PC>(s1, ld(e.rf(esi + 0x34u)));
    e.swf(esp + 0x28u, st32(s1));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x403e18u); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0x403e18u, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    e.swf(esp + 0x34u, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + 0xcu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x403e29u); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0x403e29u, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    e.swf(esp + 0x38u, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x403e3au); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0x403e3au, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    e.swf(esp + 0x3cu, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(esi + 0x14u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x403e4au); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0x403e4au, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    e.swf(esp + 0x40u, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(esi + 0x18u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x403e5au); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0x403e5au, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    e.swf(esp + 0x44u, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(esi + 0x1cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x403e6au); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0x403e6au, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    e.swf(esp + 0x48u, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(esi + 0x20u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x403e7au); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0x403e7au, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    e.swf(esp + 0x4cu, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(esi + 0x24u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x403e8au); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0x403e8au, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    e.swf(esp + 0x50u, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(esi + 0x28u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x403e9au); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0x403e9au, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    e.swf(esp + 0x54u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s1 = ld(e.srf(esp + 0x2cu));
    s2 = s1;
    s0 = ext_mul<PC>(s0, s2);
    s2 = ld(e.srf(esp + 0x28u));
    s3 = s2;
    s3 = ext_mul<PC>(s3, ld(e.srf(esp + 0x34u)));
    s0 = ext_add<PC>(s0, s3);
    s3 = ld(e.srf(esp + 0x4cu));
    s4 = ld(e.srf(esp + 0x30u));
    s5 = s4;
    s3 = ext_mul<PC>(s3, s5);
    { Extended T = s4; s4 = s0; s0 = T; }
    s3 = ext_add<PC>(s3, s4);
    e.swf(esp + 0x28u, st32(s3));
    s3 = ld(e.srf(esp + 0x44u));
    s3 = ext_mul<PC>(s3, s1);
    s4 = ld(e.srf(esp + 0x38u));
    s4 = ext_mul<PC>(s4, s2);
    s3 = ext_add<PC>(s3, s4);
    s4 = ld(e.srf(esp + 0x50u));
    s4 = ext_mul<PC>(s4, s0);
    s3 = ext_add<PC>(s3, s4);
    e.swf(esp + 0x2cu, st32(s3));
    s3 = ld(e.srf(esp + 0x48u));
    s1 = ext_mul<PC>(s1, s3);
    s2 = ext_mul<PC>(s2, ld(e.srf(esp + 0x3cu)));
    s1 = ext_add<PC>(s1, s2);
    s2 = ld(e.srf(esp + 0x54u));
    s0 = ext_mul<PC>(s0, s2);
    s0 = ext_add<PC>(s0, s1);
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    s1 = s0;
    s2 = ld(e.srf(esp + 0x28u));
    s3 = s2;
    s1 = ext_sub<PC>(s1, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x10u, st32(s2));
    eax = e.sr32(esp + 0x10u);
    s2 = ld(e.srf(esp + 0x20u));
    e.w32(edi, eax);
    s3 = s2;
    s4 = ld(e.srf(esp + 0x2cu));
    s5 = s4;
    s3 = ext_sub<PC>(s3, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    e.swf(esp + 0x14u, st32(s4));
    ecx = e.sr32(esp + 0x14u);
    s4 = ld(e.srf(esp + 0x24u));
    e.w32(edi + 0x4u, ecx);
    s5 = s4;
    s6 = ld(e.srf(esp + 0x30u));
    s7 = s6;
    s5 = ext_sub<PC>(s5, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    e.swf(esp + 0x18u, st32(s6));
    edx = e.sr32(esp + 0x18u);
    { Extended T = s5; s5 = s1; s1 = T; }
    e.w32(edi + 0x8u, edx);
    s0 = ext_add<PC>(s0, s5);
    { Extended T = s4; s4 = s0; s0 = T; }
    e.swf(esp + 0x28u, st32(s4));
    eax = e.sr32(esp + 0x28u);
    e.w32(edi + 0xcu, eax);
    eax = e.sr32(esp + 0x5cu);
    s2 = ext_add<PC>(s2, s3);
    e.swf(esp + 0x2cu, st32(s2));
    ecx = e.sr32(esp + 0x2cu);
    e.w32(edi + 0x10u, ecx);
    s0 = ext_add<PC>(s0, s1);
    e.swf(esp + 0x30u, st32(s0));
    edx = e.sr32(esp + 0x30u);
    e.w32(edi + 0x14u, edx);
    ecx = e.r32(eax + 0xacu);
    edx = e.r32(ecx);
    eax = e.r32(esi + 0x60u);
    edi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x54u);
    e.sw32(esp + 0x4u, eax);
    edx = e.r32(edx + 0x8u);
    { e.ret_esp(esp + 4u); return e.call(edx, ecx, nullptr, 0, RET_EAX, edx); }   // jmp 
}

// 0x401fe0 Mit_Mat33_MulVec_00401FE0: 41 lenh exe, ret 0x0
template <int PC, class E> CallRet l_401fe0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0xcu);
    s0 = ld(e.rf(edx + 0x4u));
    e.swf(esp, st32(s0));
    s0 = ld(e.rf(edx));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(edx + 0x8u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(ecx + 0x4u));
    s1 = ld(e.srf(esp));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    s2 = ld(e.srf(esp + 0x4u));
    s3 = s2;
    s3 = xmul<PC>(s3, ld(e.rf(ecx)));
    s0 = xadd<PC>(s0, s3);
    s3 = ld(e.rf(ecx + 0x8u));
    s4 = ld(e.srf(esp + 0x8u));
    s5 = s4;
    s3 = xmul<PC>(s3, s5);
    { double T = s4; s4 = s0; s0 = T; }
    s3 = xadd<PC>(s3, s4);
    e.wf(eax, st32(s3));
    s3 = ld(e.rf(ecx + 0x10u));
    s3 = xmul<PC>(s3, s1);
    s4 = ld(e.rf(ecx + 0xcu));
    s4 = xmul<PC>(s4, s2);
    s3 = xadd<PC>(s3, s4);
    s4 = ld(e.rf(ecx + 0x14u));
    s4 = xmul<PC>(s4, s0);
    s3 = xadd<PC>(s3, s4);
    e.wf(eax + 0x4u, st32(s3));
    s3 = ld(e.rf(ecx + 0x1cu));
    s1 = xmul<PC>(s1, s3);
    s2 = xmul<PC>(s2, ld(e.rf(ecx + 0x18u)));
    s1 = xadd<PC>(s1, s2);
    s2 = ld(e.rf(ecx + 0x20u));
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.wf(eax + 0x8u, st32(s0));
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x404dc0 DYN_GeneralConvex_SimplexTriangleRegion_00404DC0: 257 lenh exe, ret 0x4
template <int PC, class E> CallRet l_404dc0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    Extended s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0, s7 = 0.0;
    bool cf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x4cu);
    eax = eax + eax * 2;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x54u);
    s0 = e.r64f(esi + eax * 8 + 0x98u);
    eax = esi + eax * 8 + 0x98u;
    ecx = ecx + ecx * 2;
    s0 = ext_sub<PC>(s0, e.r64f(esi + ecx * 8 + 0x98u));
    ecx = esi + ecx * 8;
    s1 = e.r64f(eax + 0x8u);
    edx = edx + edx * 2;
    s1 = ext_sub<PC>(s1, e.r64f(ecx + 0xa0u));
    edx = esi + edx * 8;
    s2 = e.r64f(eax + 0x10u);
    eax = edi + edi * 2;
    s2 = ext_sub<PC>(s2, e.r64f(ecx + 0xa8u));
    eax = esi + eax * 8 + 0x98u;
    s3 = e.r64f(edx + 0x98u);
    s3 = ext_sub<PC>(s3, e.r64f(ecx + 0x98u));
    s4 = e.r64f(edx + 0xa0u);
    s4 = ext_sub<PC>(s4, e.r64f(ecx + 0xa0u));
    s5 = e.r64f(edx + 0xa8u);
    s5 = ext_sub<PC>(s5, e.r64f(ecx + 0xa8u));
    s6 = s4;
    s6 = ext_mul<PC>(s6, s2);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s1);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x8u, s6);
    s5 = ext_mul<PC>(s5, s0);
    { Extended T = s5; s5 = s2; s2 = T; }
    s5 = ext_mul<PC>(s5, s3);
    s2 = ext_sub<PC>(s2, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    e.sw64f(esp + 0x10u, s4);
    s1 = ext_mul<PC>(s1, s3);
    s0 = ext_mul<PC>(s0, s2);
    s0 = ext_sub<PC>(s1, s0);
    e.sw64f(esp + 0x18u, s0);
    s0 = e.r64f(edx + 0x98u);
    s0 = ext_sub<PC>(s0, e.r64f(ecx + 0x98u));
    s1 = e.r64f(edx + 0xa0u);
    s1 = ext_sub<PC>(s1, e.r64f(ecx + 0xa0u));
    s2 = e.r64f(edx + 0xa8u);
    s2 = ext_sub<PC>(s2, e.r64f(ecx + 0xa8u));
    s3 = e.r64f(eax);
    s3 = ext_sub<PC>(s3, e.r64f(ecx + 0x98u));
    s4 = e.r64f(eax + 0x8u);
    s4 = ext_sub<PC>(s4, e.r64f(ecx + 0xa0u));
    s5 = e.r64f(eax + 0x10u);
    s5 = ext_sub<PC>(s5, e.r64f(ecx + 0xa8u));
    s6 = s4;
    s6 = ext_mul<PC>(s6, s2);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s1);
    s6 = ext_sub<PC>(s6, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    s6 = ext_mul<PC>(s6, s0);
    { Extended T = s6; s6 = s2; s2 = T; }
    s6 = ext_mul<PC>(s6, s3);
    s2 = ext_sub<PC>(s2, s6);
    { Extended T = s5; s5 = s1; s1 = T; }
    s3 = ext_mul<PC>(s3, s5);
    s0 = ext_mul<PC>(s0, s4);
    s0 = ext_sub<PC>(s3, s0);
    s3 = e.r64f(edx + 0x98u);
    s3 = ext_sub<PC>(s3, e.r64f(ecx + 0x98u));
    s4 = e.r64f(edx + 0xa0u);
    s4 = ext_sub<PC>(s4, e.r64f(ecx + 0xa0u));
    s5 = e.r64f(edx + 0xa8u);
    s5 = ext_sub<PC>(s5, e.r64f(ecx + 0xa8u));
    s6 = e.r64f(ecx + 0xa0u);
    s4 = ext_mul<PC>(s4, s6);
    s6 = e.r64f(ecx + 0x98u);
    s3 = ext_mul<PC>(s3, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s3 = ext_add<PC>(s3, s5);
    s4 = ext_mul<PC>(s4, e.r64f(ecx + 0xa8u));
    s3 = ext_add<PC>(s3, s4);
    s4 = 0.0;
    { Extended A = s4, B = s3; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s3 = s4;
    if (cf) goto L_4051ad;
    s4 = e.r64f(ecx + 0x98u);
    s4 = ext_sub<PC>(s4, e.r64f(edx + 0x98u));
    s5 = e.r64f(ecx + 0xa0u);
    s5 = ext_sub<PC>(s5, e.r64f(edx + 0xa0u));
    s6 = e.r64f(ecx + 0xa8u);
    s6 = ext_sub<PC>(s6, e.r64f(edx + 0xa8u));
    s7 = e.r64f(edx + 0xa0u);
    s5 = ext_mul<PC>(s5, s7);
    s7 = e.r64f(edx + 0x98u);
    s4 = ext_mul<PC>(s4, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    s4 = ext_add<PC>(s4, s6);
    s5 = ext_mul<PC>(s5, e.r64f(edx + 0xa8u));
    s4 = ext_add<PC>(s4, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    { Extended A = s4, B = s3; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s3 = s4;
    if (cf) goto L_4051ad;
    s4 = e.r64f(edx + 0x98u);
    s4 = ext_sub<PC>(s4, e.r64f(ecx + 0x98u));
    s5 = e.r64f(edx + 0xa0u);
    s5 = ext_sub<PC>(s5, e.r64f(ecx + 0xa0u));
    e.sw64f(esp + 0x28u, s5);
    s6 = e.r64f(edx + 0xa8u);
    s6 = ext_sub<PC>(s6, e.r64f(ecx + 0xa8u));
    e.sw64f(esp + 0x30u, s6);
    { Extended T = s6; s6 = s5; s5 = T; }
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x18u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x10u));
    s5 = ext_sub<PC>(s5, s6);
    s6 = e.sr64f(esp + 0x30u);
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x8u));
    s7 = e.sr64f(esp + 0x18u);
    s7 = ext_mul<PC>(s7, s4);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x40u, s6);
    s6 = e.sr64f(esp + 0x10u);
    s4 = ext_mul<PC>(s4, s6);
    s6 = e.sr64f(esp + 0x28u);
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x8u));
    s4 = ext_sub<PC>(s4, s6);
    s6 = e.r64f(ecx + 0xa0u);
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x40u));
    s7 = e.r64f(ecx + 0x98u);
    s5 = ext_mul<PC>(s5, s7);
    s5 = ext_add<PC>(s5, s6);
    s6 = e.r64f(ecx + 0xa8u);
    s4 = ext_mul<PC>(s4, s6);
    s4 = ext_add<PC>(s4, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    { Extended A = s4, B = s3; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s3 = s4;
    if (cf) goto L_4051ad;
    s4 = e.r64f(edx + 0x98u);
    s4 = ext_sub<PC>(s4, e.r64f(ecx + 0x98u));
    s5 = e.r64f(edx + 0xa0u);
    s5 = ext_sub<PC>(s5, e.r64f(ecx + 0xa0u));
    s6 = e.r64f(edx + 0xa8u);
    s6 = ext_sub<PC>(s6, e.r64f(ecx + 0xa8u));
    e.sw64f(esp + 0x48u, s6);
    s6 = ext_mul<PC>(s6, s2);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s0);
    s6 = ext_sub<PC>(s6, s7);
    { Extended T = s6; s6 = s0; s0 = T; }
    s6 = ext_mul<PC>(s6, s4);
    s7 = e.sr64f(esp + 0x48u);
    s7 = ext_mul<PC>(s7, s1);
    s6 = ext_sub<PC>(s6, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    s1 = ext_mul<PC>(s1, s6);
    { Extended T = s5; s5 = s2; s2 = T; }
    s4 = ext_mul<PC>(s4, s5);
    s1 = ext_sub<PC>(s1, s4);
    s4 = e.r64f(ecx + 0xa0u);
    s2 = ext_mul<PC>(s2, s4);
    { Extended T = s3; s3 = s0; s0 = T; }
    s3 = ext_mul<PC>(s3, e.r64f(ecx + 0x98u));
    s2 = ext_add<PC>(s2, s3);
    s3 = e.r64f(ecx + 0xa8u);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_4051b5;
    s0 = e.r64f(ecx + 0x98u);
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    e.w64f(esi + 0x98u, s0);
    s0 = e.r64f(ecx + 0xa0u);
    e.w64f(esi + 0xa0u, s0);
    s0 = e.r64f(ecx + 0xa8u);
    e.w64f(esi + 0xa8u, s0);
    s0 = e.r64f(edx + 0x98u);
    e.w64f(esi + 0xb0u, s0);
    s0 = e.r64f(edx + 0xa0u);
    e.w64f(esi + 0xb8u, s0);
    s0 = e.r64f(edx + 0xa8u);
    e.w64f(esi + 0xc0u, s0);
    s0 = e.r64f(ecx + 0xf8u);
    e.w64f(esi + 0xf8u, s0);
    s0 = e.r64f(ecx + 0x100u);
    e.w64f(esi + 0x100u, s0);
    s0 = e.r64f(ecx + 0x108u);
    e.w64f(esi + 0x108u, s0);
    s0 = e.r64f(edx + 0xf8u);
    e.w64f(esi + 0x110u, s0);
    s0 = e.r64f(edx + 0x100u);
    e.w64f(esi + 0x118u, s0);
    s0 = e.r64f(edx + 0x108u);
    e.w64f(esi + 0x120u, s0);
    s0 = e.r64f(ecx + 0x158u);
    e.w64f(esi + 0x158u, s0);
    s0 = e.r64f(ecx + 0x160u);
    e.w64f(esi + 0x160u, s0);
    s0 = e.r64f(ecx + 0x168u);
    e.w64f(esi + 0x168u, s0);
    s0 = e.r64f(edx + 0x158u);
    e.w64f(esi + 0x170u, s0);
    s0 = e.r64f(edx + 0x160u);
    e.w64f(esi + 0x178u, s0);
    s0 = e.r64f(edx + 0x168u);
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
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x4cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_4051ad:;
    s0 = s2;
    s0 = s1;
L_4051b5:;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x4cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x40e000 DYN_Vector4_SetCapacity_0040E000: 31 lenh exe, ret 0x0
template <int PC, class E> CallRet l_40e000(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    e.w32(esi + 0x8u, eax);
    eax = (u32)(eax + eax);
    eax = (u32)(eax + eax);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x40e00eu); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0x40e00eu, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_40e036;
    ecx = edi;
L_40e020:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_40e02b;
    edx = e.r32(esi);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_40e02b:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_40e020; }
L_40e036:;
    eax = e.r32(esi);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_40e045;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x40e042u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x40e042u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_40e045:;
    e.w32(esi, edi);
    edi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x40ffc0 DYN_Vector4_PushBack_0040FFC0: 32 lenh exe, ret 0x0
template <int PC, class E> CallRet l_40ffc0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(esi + 0x8u);
    eax = eax + eax + 0x2u;
    e.w32(esi + 0x8u, eax);
    eax = (u32)(eax + eax);
    eax = (u32)(eax + eax);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x40ffd5u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0x40ffd5u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_40fff9;
    ecx = edi;
L_40ffe3:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_40ffee;
    edx = e.r32(esi);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_40ffee:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_40ffe3; }
L_40fff9:;
    eax = e.r32(esi);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_410008;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x410005u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x410005u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_410008:;
    e.w32(esi, edi);
    edi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x6f9ee0 BSP_ConvexObject_ComputeBounds: 312 lenh exe, ret 0x8
template <int PC, class E> CallRet l_6f9ee0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{};
    Extended s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0, s7 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x24u);
    x0 = X{{e.r32(0xd7a248u), 0u, 0u, 0u}};
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0x30u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0x30u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x18u, x0.u[0]);
    e.sw32(esp + 0x1cu, x0.u[0]);
    e.sw32(esp + 0x20u, x0.u[0]);
    x0 = X{{e.r32(0xd7a244u), 0u, 0u, 0u}};
    edi = 0u;
    { u32 A = ebx, B = (u32)(0x4u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0xcu, x0.u[0]);
    e.sw32(esp + 0x10u, x0.u[0]);
    e.sw32(esp + 0x14u, x0.u[0]);
    if ((sf!=of)) goto L_6fa199;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ebx - 0x4u;
    { u32 A = esi; u32 R = A >> 2; esi = R; }
    esi = (u32)(esi + 0x1u);
    edx = ebp + 0x8u;
    edi = esi * 4;
L_6f9f41:;
    s0 = ld(e.rf(edx - 0x8u));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    x2 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    s1 = ld(e.srf(esp + 0x1cu));
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6f9f60;
    e.sw32(esp + 0x1cu, x2.u[0]);
L_6f9f60:;
    s1 = ld(e.rf(edx - 0x4u));
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.srf(esp + 0x3cu));
    x1 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    s2 = ld(e.srf(esp + 0x20u));
    { Extended A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6f9f7f;
    e.sw32(esp + 0x20u, x1.u[0]);
L_6f9f7f:;
    s2 = ld(e.rf(edx));
    e.swf(esp + 0x3cu, st32(s2));
    s2 = ld(e.srf(esp + 0x3cu));
    x0 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    s3 = ld(e.srf(esp + 0x24u));
    { Extended A = s3, B = s2; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6f9f9d;
    e.sw32(esp + 0x24u, x0.u[0]);
L_6f9f9d:;
    s3 = ld(e.srf(esp + 0x10u));
    { Extended T = s3; s3 = s0; s0 = T; }
    { Extended A = s3, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s2;
    if ((cf||zf)) goto L_6f9faf;
    e.sw32(esp + 0x10u, x2.u[0]);
L_6f9faf:;
    s2 = ld(e.srf(esp + 0x14u));
    { Extended T = s2; s2 = s1; s1 = T; }
    { Extended A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6f9fc1;
    e.sw32(esp + 0x14u, x1.u[0]);
L_6f9fc1:;
    s1 = ld(e.srf(esp + 0x18u));
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6f9fd3;
    e.sw32(esp + 0x18u, x0.u[0]);
L_6f9fd3:;
    s0 = ld(e.rf(edx + 0x4u));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    x2 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    s1 = ld(e.srf(esp + 0x1cu));
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6f9ff2;
    e.sw32(esp + 0x1cu, x2.u[0]);
L_6f9ff2:;
    s1 = ld(e.rf(edx + 0x8u));
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.srf(esp + 0x3cu));
    x1 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    s2 = ld(e.srf(esp + 0x20u));
    { Extended A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6fa011;
    e.sw32(esp + 0x20u, x1.u[0]);
L_6fa011:;
    s2 = ld(e.rf(edx + 0xcu));
    e.swf(esp + 0x3cu, st32(s2));
    s2 = ld(e.srf(esp + 0x3cu));
    x0 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    s3 = ld(e.srf(esp + 0x24u));
    { Extended A = s3, B = s2; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6fa030;
    e.sw32(esp + 0x24u, x0.u[0]);
L_6fa030:;
    s3 = ld(e.srf(esp + 0x10u));
    { Extended T = s3; s3 = s0; s0 = T; }
    { Extended A = s3, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s2;
    if ((cf||zf)) goto L_6fa042;
    e.sw32(esp + 0x10u, x2.u[0]);
L_6fa042:;
    s2 = ld(e.srf(esp + 0x14u));
    { Extended T = s2; s2 = s1; s1 = T; }
    { Extended A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6fa054;
    e.sw32(esp + 0x14u, x1.u[0]);
L_6fa054:;
    s1 = ld(e.srf(esp + 0x18u));
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6fa066;
    e.sw32(esp + 0x18u, x0.u[0]);
L_6fa066:;
    s0 = ld(e.rf(edx + 0x10u));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    x2 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    s1 = ld(e.srf(esp + 0x1cu));
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6fa085;
    e.sw32(esp + 0x1cu, x2.u[0]);
L_6fa085:;
    s1 = ld(e.rf(edx + 0x14u));
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.srf(esp + 0x3cu));
    x1 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    s2 = ld(e.srf(esp + 0x20u));
    { Extended A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6fa0a4;
    e.sw32(esp + 0x20u, x1.u[0]);
L_6fa0a4:;
    s2 = ld(e.rf(edx + 0x18u));
    e.swf(esp + 0x3cu, st32(s2));
    s2 = ld(e.srf(esp + 0x3cu));
    x0 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    s3 = ld(e.srf(esp + 0x24u));
    { Extended A = s3, B = s2; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6fa0c3;
    e.sw32(esp + 0x24u, x0.u[0]);
L_6fa0c3:;
    s3 = ld(e.srf(esp + 0x10u));
    { Extended T = s3; s3 = s0; s0 = T; }
    { Extended A = s3, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s2;
    if ((cf||zf)) goto L_6fa0d5;
    e.sw32(esp + 0x10u, x2.u[0]);
L_6fa0d5:;
    s2 = ld(e.srf(esp + 0x14u));
    { Extended T = s2; s2 = s1; s1 = T; }
    { Extended A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6fa0e7;
    e.sw32(esp + 0x14u, x1.u[0]);
L_6fa0e7:;
    s1 = ld(e.srf(esp + 0x18u));
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6fa0f9;
    e.sw32(esp + 0x18u, x0.u[0]);
L_6fa0f9:;
    s0 = ld(e.rf(edx + 0x1cu));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    x2 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    s1 = ld(e.srf(esp + 0x1cu));
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6fa118;
    e.sw32(esp + 0x1cu, x2.u[0]);
L_6fa118:;
    s1 = ld(e.rf(edx + 0x20u));
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.srf(esp + 0x3cu));
    x1 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    s2 = ld(e.srf(esp + 0x20u));
    { Extended A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6fa137;
    e.sw32(esp + 0x20u, x1.u[0]);
L_6fa137:;
    s2 = ld(e.rf(edx + 0x24u));
    e.swf(esp + 0x3cu, st32(s2));
    s2 = ld(e.srf(esp + 0x3cu));
    x0 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    s3 = ld(e.srf(esp + 0x24u));
    { Extended A = s3, B = s2; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6fa156;
    e.sw32(esp + 0x24u, x0.u[0]);
L_6fa156:;
    s3 = ld(e.srf(esp + 0x10u));
    { Extended T = s3; s3 = s0; s0 = T; }
    { Extended A = s3, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s2;
    if ((cf||zf)) goto L_6fa168;
    e.sw32(esp + 0x10u, x2.u[0]);
L_6fa168:;
    s2 = ld(e.srf(esp + 0x14u));
    { Extended T = s2; s2 = s1; s1 = T; }
    { Extended A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6fa17a;
    e.sw32(esp + 0x14u, x1.u[0]);
L_6fa17a:;
    s1 = ld(e.srf(esp + 0x18u));
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6fa18c;
    e.sw32(esp + 0x18u, x0.u[0]);
L_6fa18c:;
    edx = (u32)(edx + 0x30u);
    { u32 A = esi, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; esi = R; (void)R; }
    if (!zf) { e.tick(); goto L_6f9f41; }
    esi = e.sr32(esp); esp += 4;
L_6fa199:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_6fa24e;
    eax = edi + edi * 2;
    edx = ebp + eax * 4 + 0x8u;
    ebx = (u32)(ebx - edi);
    ebx = ebx;
L_6fa1b0:;
    s0 = ld(e.rf(edx - 0x8u));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    x2 = X{{e.sr32(esp + 0x38u), 0u, 0u, 0u}};
    s1 = ld(e.srf(esp + 0x18u));
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6fa1cf;
    e.sw32(esp + 0x18u, x2.u[0]);
L_6fa1cf:;
    s1 = ld(e.rf(edx - 0x4u));
    e.swf(esp + 0x38u, st32(s1));
    s1 = ld(e.srf(esp + 0x38u));
    x1 = X{{e.sr32(esp + 0x38u), 0u, 0u, 0u}};
    s2 = ld(e.srf(esp + 0x1cu));
    { Extended A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6fa1ee;
    e.sw32(esp + 0x1cu, x1.u[0]);
L_6fa1ee:;
    s2 = ld(e.rf(edx));
    e.swf(esp + 0x38u, st32(s2));
    s2 = ld(e.srf(esp + 0x38u));
    x0 = X{{e.sr32(esp + 0x38u), 0u, 0u, 0u}};
    s3 = ld(e.srf(esp + 0x20u));
    { Extended A = s3, B = s2; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6fa20c;
    e.sw32(esp + 0x20u, x0.u[0]);
L_6fa20c:;
    s3 = ld(e.srf(esp + 0xcu));
    { Extended T = s3; s3 = s0; s0 = T; }
    { Extended A = s3, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s2;
    if ((cf||zf)) goto L_6fa21e;
    e.sw32(esp + 0xcu, x2.u[0]);
L_6fa21e:;
    s2 = ld(e.srf(esp + 0x10u));
    { Extended T = s2; s2 = s1; s1 = T; }
    { Extended A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6fa230;
    e.sw32(esp + 0x10u, x1.u[0]);
L_6fa230:;
    s1 = ld(e.srf(esp + 0x14u));
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6fa242;
    e.sw32(esp + 0x14u, x0.u[0]);
L_6fa242:;
    edx = (u32)(edx + 0xcu);
    { u32 A = ebx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ebx = R; (void)R; }
    if (!zf) { e.tick(); goto L_6fa1b0; }
L_6fa24e:;
    s0 = ld(e.srf(esp + 0xcu));
    edi = e.sr32(esp); esp += 4;
    s1 = s0;
    ebp = e.sr32(esp); esp += 4;
    s2 = ld(e.srf(esp + 0x10u));
    ebx = e.sr32(esp); esp += 4;
    s3 = s2;
    s1 = ext_add<PC>(s1, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x18u, st32(s2));
    s2 = ld(e.srf(esp + 0x4u));
    s3 = s2;
    s4 = ld(e.srf(esp + 0x10u));
    s5 = s4;
    s3 = ext_add<PC>(s3, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    e.swf(esp + 0x1cu, st32(s4));
    s4 = ld(e.srf(esp + 0x8u));
    s5 = s4;
    s6 = ld(e.srf(esp + 0x14u));
    s7 = s6;
    s5 = ext_add<PC>(s5, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    e.swf(esp + 0x20u, st32(s6));
    s6 = ld(e.srf(esp + 0x18u));
    s7 = e.r64f(0xd7a280u);
    s6 = ext_mul<PC>(s6, s7);
    { Extended T = s7; s7 = s6; s6 = T; }
    e.swf(esp + 0xcu, st32(s7));
    s7 = ld(e.srf(esp + 0x1cu));
    s7 = ext_mul<PC>(s7, s6);
    e.swf(esp + 0x10u, st32(s7));
    s7 = ld(e.srf(esp + 0x20u));
    s7 = ext_mul<PC>(s7, s6);
    e.swf(esp + 0x14u, st32(s7));
    s7 = ld(e.srf(esp + 0xcu));
    e.wf(ecx + 0x14u, st32(s7));
    s7 = ld(e.srf(esp + 0x10u));
    e.wf(ecx + 0x18u, st32(s7));
    s7 = ld(e.srf(esp + 0x14u));
    e.wf(ecx + 0x1cu, st32(s7));
    { Extended T = s6; s6 = s0; s0 = T; }
    s1 = ext_sub<PC>(s6, s1);
    { Extended T = s5; s5 = s1; s1 = T; }
    e.swf(esp + 0x18u, st32(s5));
    { Extended T = s4; s4 = s2; s2 = T; }
    s3 = ext_sub<PC>(s4, s3);
    e.swf(esp + 0x1cu, st32(s3));
    s1 = ext_sub<PC>(s2, s1);
    e.swf(esp + 0x20u, st32(s1));
    s1 = ld(e.srf(esp + 0x18u));
    s1 = ext_mul<PC>(s1, s0);
    e.swf(esp + 0xcu, st32(s1));
    s1 = ld(e.srf(esp + 0x1cu));
    s1 = ext_mul<PC>(s1, s0);
    e.swf(esp + 0x10u, st32(s1));
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    e.wf(ecx + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.wf(ecx + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.wf(ecx + 0x28u, st32(s0));
    esp = (u32)(esp + 0x24u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x410010 DYN_Vector4_PushBack_00410010: 32 lenh exe, ret 0x0
template <int PC, class E> CallRet l_410010(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(esi + 0x8u);
    eax = eax + eax + 0x2u;
    e.w32(esi + 0x8u, eax);
    eax = (u32)(eax + eax);
    eax = (u32)(eax + eax);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x410025u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0x410025u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_410049;
    ecx = edi;
L_410033:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_41003e;
    edx = e.r32(esi);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_41003e:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_410033; }
L_410049:;
    eax = e.r32(esi);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_410058;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x410055u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x410055u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_410058:;
    e.w32(esi, edi);
    edi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x408fd0 DYN_VectorOfVectors_Destroy_00408FD0: 27 lenh exe, ret 0x0
template <int PC, class E> CallRet l_408fd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_40900b;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    { u32 A = e.r32(esi + 0x4u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_408fff;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
L_408fe0:;
    eax = e.r32(esi);
    eax = (u32)(eax + edi);
    eax = e.r32(eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_408ff3;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x408ff0u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x408ff0u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_408ff3:;
    ebx = (u32)(ebx + 0x1u);
    edi = (u32)(edi + 0xcu);
    { u32 A = ebx, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_408fe0; }
    edi = e.sr32(esp); esp += 4;
L_408fff:;
    eax = e.r32(esi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x409007u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x409007u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    ebx = e.sr32(esp); esp += 4;
L_40900b:;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x409fb0 DYN_Vector2_Assign_00409FB0: 51 lenh exe, ret 0x0
template <int PC, class E> CallRet l_409fb0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 A = e.r32(esi + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_409fbd;
    e.w32(esi + 0x4u, 0x0u);
L_409fbd:;
    eax = e.r32(edi + 0x4u);
    { u32 A = e.r32(esi + 0x8u), B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    if (!cf) goto L_40a009;
    e.w32(esi + 0x8u, eax);
    eax = (u32)(eax + eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x409fd1u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0x409fd1u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    ebx = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_409ff8;
    ecx = ebx;
L_409fe0:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_409fed;
    edx = e.r32(esi);
    edx = (edx & 0xFFFF0000u) | (u16)(e.r16(edx + eax * 2));
    e.w16(ecx, (u16)edx);
L_409fed:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x2u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_409fe0; }
L_409ff8:;
    eax = e.r32(esi);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_40a007;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x40a004u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x40a004u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_40a007:;
    e.w32(esi, ebx);
L_40a009:;
    eax = e.r32(edi + 0x4u);
    edx = 0u;
    e.w32(esi + 0x4u, eax);
    { u32 A = e.r32(edi + 0x4u), B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_40a030;
L_40a016:;
    eax = e.r32(esi);
    ecx = edx + edx;
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A + B); zf = R == 0; eax = R; (void)R; }
    if (zf) goto L_40a028;
    ebx = e.r32(edi);
    ecx = (ecx & 0xFFFF0000u) | (u16)(e.r16(ecx + ebx));
    e.w16(eax, (u16)ecx);
L_40a028:;
    edx = (u32)(edx + 0x1u);
    { u32 A = edx, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_40a016; }
L_40a030:;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x405d80 Dyn_TriangleShape_vslot3: 158 lenh exe, ret 0xc
template <int PC, class E> CallRet l_405d80(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    Extended s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0, s7 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x14u);
    eax = e.sr32(esp + 0x1cu);
    edx = e.sr32(esp + 0x20u);
    s0 = e.r64f(eax);
    e.swf(esp + 0x8u, st32(s0));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    s0 = e.r64f(eax + 0x8u);
    e.swf(esp + 0x10u, st32(s0));
    s0 = e.r64f(eax + 0x10u);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(edx + 0x4u));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.rf(edx));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(edx + 0x8u));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s1 = s0;
    s2 = ld(e.srf(esp + 0x10u));
    s3 = s2;
    s1 = ext_mul<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x4u));
    s4 = s3;
    s5 = ld(e.srf(esp + 0xcu));
    s6 = s5;
    s4 = ext_mul<PC>(s4, s6);
    { Extended T = s5; s5 = s1; s1 = T; }
    s4 = ext_add<PC>(s4, s5);
    s5 = ld(e.srf(esp + 0x20u));
    s6 = ld(e.srf(esp + 0x14u));
    s7 = s6;
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s6; s6 = s4; s4 = T; }
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0xcu, st32(s5));
    s5 = ld(e.rf(edx + 0x10u));
    s5 = ext_mul<PC>(s5, s2);
    s6 = ld(e.rf(edx + 0xcu));
    s6 = ext_mul<PC>(s6, s1);
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.rf(edx + 0x14u));
    s6 = ext_mul<PC>(s6, s4);
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x10u, st32(s5));
    s5 = ld(e.rf(edx + 0x1cu));
    s2 = ext_mul<PC>(s2, s5);
    s5 = ld(e.rf(edx + 0x18u));
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s4);
    s4 = ld(e.rf(edx + 0x20u));
    s2 = ext_mul<PC>(s2, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    s2 = ext_add<PC>(s2, s3);
    e.swf(esp + 0x14u, st32(s2));
    s2 = ld(e.rf(ecx + 0x214u));
    s3 = ld(e.srf(esp + 0x10u));
    s4 = s3;
    s2 = ext_mul<PC>(s2, s4);
    s4 = ld(e.rf(ecx + 0x210u));
    s5 = ld(e.srf(esp + 0xcu));
    s6 = s5;
    s4 = ext_mul<PC>(s4, s6);
    { Extended T = s5; s5 = s2; s2 = T; }
    s4 = ext_add<PC>(s4, s5);
    s5 = ld(e.rf(ecx + 0x218u));
    s6 = ld(e.srf(esp + 0x14u));
    s7 = s6;
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s6; s6 = s4; s4 = T; }
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0xcu, st32(s5));
    s5 = ld(e.rf(ecx + 0x220u));
    s5 = ext_mul<PC>(s5, s3);
    s6 = ld(e.rf(ecx + 0x21cu));
    s6 = ext_mul<PC>(s6, s2);
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.rf(ecx + 0x224u));
    s6 = ext_mul<PC>(s6, s4);
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x10u, st32(s5));
    s5 = ld(e.rf(ecx + 0x22cu));
    s3 = ext_mul<PC>(s3, s5);
    esi = 0u;
    s5 = ld(e.rf(ecx + 0x228u));
    s2 = ext_mul<PC>(s2, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    s2 = ext_add<PC>(s2, s4);
    s3 = ext_mul<PC>(s3, ld(e.rf(ecx + 0x230u)));
    s2 = ext_add<PC>(s2, s3);
    e.swf(esp + 0x14u, st32(s2));
    s2 = ld(e.srf(esp + 0xcu));
    s3 = ld(e.srf(esp + 0x10u));
    { Extended A = s3, B = s2; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_405ea5;
    esi = 0x1u;
L_405ea5:;
    s2 = ld(e.srf(esp + esi * 4 + 0xcu));
    s3 = ld(e.srf(esp + 0x14u));
    { Extended A = s3, B = s2; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_405eb8;
    esi = 0x2u;
L_405eb8:;
    eax = esi + esi * 2 + 0x84u;
    s2 = ld(e.rf(ecx + eax * 4 + 0x4u));
    eax = ecx + eax * 4;
    e.swf(esp + 0x24u, st32(s2));
    esi = e.sr32(esp); esp += 4;
    s2 = ld(e.rf(eax));
    e.swf(esp, st32(s2));
    s2 = ld(e.rf(eax + 0x8u));
    eax = e.sr32(esp + 0x18u);
    e.swf(esp + 0x4u, st32(s2));
    s2 = ld(e.srf(esp + 0x20u));
    s3 = s2;
    s3 = ext_mul<PC>(s3, ld(e.rf(edx + 0xcu)));
    s4 = ld(e.srf(esp));
    s5 = s4;
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    s1 = ext_add<PC>(s1, s4);
    s4 = ld(e.rf(edx + 0x18u));
    s5 = ld(e.srf(esp + 0x4u));
    s6 = s5;
    s4 = ext_mul<PC>(s4, s6);
    { Extended T = s5; s5 = s1; s1 = T; }
    s4 = ext_add<PC>(s4, s5);
    s4 = ext_add<PC>(s4, ld(e.rf(edx + 0x24u)));
    e.swf(esp + 0x8u, st32(s4));
    s4 = ld(e.rf(edx + 0x10u));
    s4 = ext_mul<PC>(s4, s2);
    s5 = s3;
    s0 = ext_mul<PC>(s0, s5);
    s0 = ext_add<PC>(s0, s4);
    s4 = ld(e.rf(edx + 0x1cu));
    s4 = ext_mul<PC>(s4, s1);
    s0 = ext_add<PC>(s0, s4);
    s4 = ld(e.rf(edx + 0x28u));
    s0 = ext_add<PC>(s0, s4);
    { Extended T = s3; s3 = s0; s0 = T; }
    e.swf(esp + 0xcu, st32(s3));
    s2 = ext_mul<PC>(s2, ld(e.rf(edx + 0x14u)));
    s3 = ld(e.srf(esp + 0x1cu));
    s0 = ext_mul<PC>(s0, s3);
    s0 = ext_add<PC>(s0, s2);
    s1 = ext_mul<PC>(s1, ld(e.rf(edx + 0x20u)));
    s0 = ext_add<PC>(s0, s1);
    s0 = ext_add<PC>(s0, ld(e.rf(edx + 0x2cu)));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    s1 = ld(e.srf(esp + 0xcu));
    s2 = ld(e.srf(esp + 0x10u));
    { Extended T = s2; s2 = s0; s0 = T; }
    e.w64f(eax, s2);
    e.w64f(eax + 0x8u, s1);
    e.w64f(eax + 0x10u, s0);
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0xc36f10 DYN_SAPBroadPhaseManager2_Construct_00C36F10: 71 lenh exe, ret 0x4
template <int PC, class E> CallRet l_c36f10(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc7ff7u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x18u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x40b590u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x40b4a0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x34u; esp -= 4; e.sw32(esp, V); }
    eax = esi + 0x4u;
    edi = 0u;
    e.sw32(esp + 0x24u, edi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.w32(esi, 0xd7a160u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0xc36f4fu); CallRet r = e.call(0xbf7cd1u, ecx, A, 5, RET_EAX, edx); e.popchk(0xc36f4fu, 5); eax = r.eax; edx = r.edx; esp += 20; }   // 
    ecx = esi + 0xa0u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x18u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc36f60u); CallRet r = e.call(0x40ac90u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc36f60u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // DYN_SAPPairPool_Construct_0040AC90
    edx = esi + 0xd4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x18u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc36f71u); CallRet r = e.call(0x40b750u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc36f71u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // DYN_SAPProxyPool_Construct_0040B750
    eax = esi + 0x188u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x18u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc36f82u); CallRet r = e.call(0x40b750u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc36f82u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // DYN_SAPProxyPool_Construct_0040B750
    e.w32(esi + 0x23cu, edi);
    e.w32(esi + 0x240u, edi);
    e.w32(esi + 0x244u, edi);
    eax = 0x1f4u;
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.sw8(esp + 0x14u, 0x5u);
    if (!cf) goto L_c36ff9;
    { u32 V = 0x7d0u; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x244u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc36fb2u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xc36fb2u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    ebx = eax;
    esp = (u32)(esp + 0x4u);
    eax = 0u;
    { u32 A = e.r32(esi + 0x240u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_c36fe0;
    ecx = ebx;
L_c36fc3:;
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c36fd2;
    edx = e.r32(esi + 0x23cu);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_c36fd2:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x240u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_c36fc3; }
L_c36fe0:;
    eax = e.r32(esi + 0x23cu);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c36ff3;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc36ff0u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc36ff0u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_c36ff3:;
    e.w32(esi + 0x23cu, ebx);
L_c36ff9:;
    ecx = e.sr32(esp + 0xcu);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x4095d0 DYN_MotionPool_Allocate_004095D0: 69 lenh exe, ret 0x0
template <int PC, class E> CallRet l_4095d0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 A = e.r32(esi + 0xcu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_409670;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x30d40u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4095e5u); CallRet r = e.call(0xbf9f1au, ecx, A, 1, RET_EAX, edx); e.popchk(0x4095e5u, 0); eax = r.eax; edx = r.edx; }   // _malloc
    ebx = eax;
    esp = (u32)(esp + 0x4u);
    eax = ebx + 0xc4u;
    ecx = 0x3e7u;
L_4095f5:;
    edx = eax + 0x4u;
    e.w32(eax, edx);
    eax = (u32)(eax + 0xc8u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) { e.tick(); goto L_4095f5; }
    e.w32(ebx + 0x30d3cu, ecx);
    eax = e.r32(esi + 0x8u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(esi + 0xcu, ebx);
    if (!zf) goto L_40965d;
    eax = eax + eax + 0x2u;
    e.w32(esi + 0x8u, eax);
    eax = (u32)(eax + eax);
    eax = (u32)(eax + eax);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x409627u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0x409627u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_40964b;
    ecx = edi;
L_409635:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_409640;
    edx = e.r32(esi);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_409640:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_409635; }
L_40964b:;
    eax = e.r32(esi);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_40965a;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x409657u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x409657u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_40965a:;
    e.w32(esi, edi);
    edi = e.sr32(esp); esp += 4;
L_40965d:;
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(esi);
    eax = ecx + eax * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_40966b;
    e.w32(eax, ebx);
L_40966b:;
    e.w32(esi + 0x4u, (u32)(e.r32(esi + 0x4u) + 0x1u));
    ebx = e.sr32(esp); esp += 4;
L_409670:;
    eax = e.r32(esi + 0xcu);
    edx = e.r32(eax + 0xc4u);
    e.w32(esi + 0x1a0u, (u32)(e.r32(esi + 0x1a0u) + 0x1u));
    e.w32(esi + 0xcu, edx);
    ecx = esi + 0xd8u;
    e.w32(eax + 0xc4u, ecx);
    edx = e.r32(esi + 0x198u);
    e.w32(eax + 0xc0u, edx);
    ecx = e.r32(esi + 0x198u);
    e.w32(ecx + 0xc4u, eax);
    e.w32(esi + 0x198u, eax);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x87ff80 BSP_CollisionShape_TraceSegment_Subobject: 40 lenh exe, ret 0xc
template <int PC, class E> CallRet l_87ff80(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0xcu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    ecx = e.r32(edi + 0x8cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_87fff6;
    eax = e.r32(ecx);
    eax = e.r32(eax + 0x3cu);
    edx = esp + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(esp + 0x1cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(esp + 0x1cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x87ffa6u); CallRet r = e.call(eax, ecx, A, 3, RET_EAX, edx); e.popchk(0x87ffa6u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_87fff6;
    x0 = X{{e.sr32(esp + 0x4u), 0u, 0u, 0u}};
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x20u);
    e.w32(esi + 0x8u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    edi = (u32)(edi + 0xfffffcbcu);
    e.w32(esi + 0xcu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(esi + 0x10u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x87ffdeu); CallRet r = e.call(0x470370u, ecx, A, 1, RET_EAX, edx); e.popchk(0x87ffdeu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_HitRecord_SetEntity
    e.w32(esi + 0x30u, 0xau);
    e.w32(esi + 0x34u, 0xffffffffu);
    esi = e.sr32(esp); esp += 4;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    edi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
L_87fff6:;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    edi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0xc30d10 BSP_clip_y_at_least_00c30d10: 295 lenh exe, ret 0xc
template <int PC, class E> CallRet l_c30d10(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    edx = e.sr32(esp + 0x8u);
    esp = (u32)(esp - 0xcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0x14u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ebx + edx * 8 - 0x8u;
    e.w32(ecx, 0x0u);
    s0 = ld(e.rf(edi + 0x4u));
    s1 = ld(e.srf(esp + 0x24u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_c30d39;
    ebp = 0u;
    goto L_c30d3e;
L_c30d39:;
    ebp = 0x1u;
L_c30d3e:;
    x0 = X{{e.sr32(esp + 0x24u), 0u, 0u, 0u}};
    eax = 0u;
    { u32 A = edx, B = (u32)(0x4u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0xcu, ebp);
    if ((sf!=of)) goto L_c30faa;
    eax = e.sr32(esp + 0x20u);
    eax = (u32)(eax + 0xfffffffcu);
    { u32 A = eax; u32 R = A >> 2; eax = R; }
    eax = (u32)(eax + 0x1u);
    e.sw32(esp + 0x10u, eax);
    edx = ebx;
    eax = (u32)(eax + eax);
    edx = (u32)(edx + 0x14u);
    eax = (u32)(eax + eax);
    e.sw32(esp + 0x14u, eax);
L_c30d71:;
    s1 = ld(e.rf(edx - 0x10u));
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.srf(esp + 0x24u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c30d86;
    ebp = 0u;
    goto L_c30d8b;
L_c30d86:;
    ebp = 0x1u;
L_c30d8b:;
    eax = ebp;
    { u32 A = eax, B = (u32)(e.sr32(esp + 0xcu)); u32 R = (u32)(A ^ B); zf = R == 0; eax = R; (void)R; }
    if (zf) goto L_c30de0;
    s2 = ld(e.rf(edi + 0x4u));
    eax = e.r32(ecx);
    e.swf(esp + 0x24u, st32(s2));
    e.w32(esi + eax * 8 + 0x4u, x0.u[0]);
    eax = e.r32(ecx);
    s2 = s1;
    s3 = ld(e.srf(esp + 0x24u));
    s4 = s3;
    s2 = xsub<PC>(s2, s4);
    s0 = xsub<PC>(s0, s3);
    s0 = xdiv<PC>(s2, s0);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.rf(edi));
    e.swf(esp + 0x1cu, st32(s1));
    s1 = ld(e.rf(ebx));
    s2 = ld(e.srf(esp + 0x1cu));
    s3 = s2;
    s1 = xsub<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x24u));
    s1 = xmul<PC>(s1, s3);
    s1 = xadd<PC>(s1, s2);
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.srf(esp + 0x24u));
    e.wf(esi + eax * 8, st32(s1));
    e.w32(ecx, (u32)(e.r32(ecx) + 0x1u));
    goto L_c30de2;
L_c30de0:;
    s0 = s1;
L_c30de2:;
    { u32 A = ebp, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_c30df7;
    edi = e.r32(ebx);
    eax = e.r32(ecx);
    e.w32(esi + eax * 8, edi);
    edi = e.r32(ebx + 0x4u);
    e.w32(esi + eax * 8 + 0x4u, edi);
    e.w32(ecx, (u32)(e.r32(ecx) + ebp));
L_c30df7:;
    s1 = ld(e.rf(edx - 0x8u));
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.srf(esp + 0x24u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c30e0c;
    edi = 0u;
    goto L_c30e11;
L_c30e0c:;
    edi = 0x1u;
L_c30e11:;
    eax = edi;
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A ^ B); zf = R == 0; eax = R; (void)R; }
    if (zf) goto L_c30e65;
    s2 = ld(e.rf(edx - 0x10u));
    eax = e.r32(ecx);
    e.swf(esp + 0x24u, st32(s2));
    e.w32(esi + eax * 8 + 0x4u, x0.u[0]);
    eax = e.r32(ecx);
    s2 = s1;
    s3 = ld(e.srf(esp + 0x24u));
    s4 = s3;
    s2 = xsub<PC>(s2, s4);
    s0 = xsub<PC>(s0, s3);
    s0 = xdiv<PC>(s2, s0);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.rf(ebx));
    e.swf(esp + 0x1cu, st32(s1));
    s1 = ld(e.rf(edx - 0xcu));
    s2 = ld(e.srf(esp + 0x1cu));
    s3 = s2;
    s1 = xsub<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x24u));
    s1 = xmul<PC>(s1, s3);
    s1 = xadd<PC>(s1, s2);
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.srf(esp + 0x24u));
    e.wf(esi + eax * 8, st32(s1));
    e.w32(ecx, (u32)(e.r32(ecx) + 0x1u));
    goto L_c30e67;
L_c30e65:;
    s0 = s1;
L_c30e67:;
    { u32 A = edi, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_c30e7d;
    ebp = e.r32(edx - 0xcu);
    eax = e.r32(ecx);
    e.w32(esi + eax * 8, ebp);
    ebp = e.r32(edx - 0x8u);
    e.w32(esi + eax * 8 + 0x4u, ebp);
    e.w32(ecx, (u32)(e.r32(ecx) + edi));
L_c30e7d:;
    s1 = ld(e.rf(edx));
    ebp = edi;
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.srf(esp + 0x24u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c30e93;
    edi = 0u;
    goto L_c30e98;
L_c30e93:;
    edi = 0x1u;
L_c30e98:;
    eax = edi;
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A ^ B); zf = R == 0; eax = R; (void)R; }
    if (zf) goto L_c30eed;
    s2 = ld(e.rf(edx - 0x8u));
    eax = e.r32(ecx);
    e.swf(esp + 0x24u, st32(s2));
    e.w32(esi + eax * 8 + 0x4u, x0.u[0]);
    eax = e.r32(ecx);
    s2 = s1;
    s3 = ld(e.srf(esp + 0x24u));
    s4 = s3;
    s2 = xsub<PC>(s2, s4);
    s0 = xsub<PC>(s0, s3);
    s0 = xdiv<PC>(s2, s0);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.rf(edx - 0xcu));
    e.swf(esp + 0x1cu, st32(s1));
    s1 = ld(e.rf(edx - 0x4u));
    s2 = ld(e.srf(esp + 0x1cu));
    s3 = s2;
    s1 = xsub<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x24u));
    s1 = xmul<PC>(s1, s3);
    s1 = xadd<PC>(s1, s2);
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.srf(esp + 0x24u));
    e.wf(esi + eax * 8, st32(s1));
    e.w32(ecx, (u32)(e.r32(ecx) + 0x1u));
    goto L_c30eef;
L_c30eed:;
    s0 = s1;
L_c30eef:;
    { u32 A = edi, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_c30f04;
    ebp = e.r32(edx - 0x4u);
    eax = e.r32(ecx);
    e.w32(esi + eax * 8, ebp);
    ebp = e.r32(edx);
    e.w32(esi + eax * 8 + 0x4u, ebp);
    e.w32(ecx, (u32)(e.r32(ecx) + edi));
L_c30f04:;
    s1 = ld(e.rf(edx + 0x8u));
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.srf(esp + 0x24u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c30f19;
    ebp = 0u;
    goto L_c30f1e;
L_c30f19:;
    ebp = 0x1u;
L_c30f1e:;
    eax = ebp;
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A ^ B); zf = R == 0; eax = R; (void)R; }
    if (zf) goto L_c30f72;
    s2 = ld(e.rf(edx));
    eax = e.r32(ecx);
    e.swf(esp + 0x24u, st32(s2));
    e.w32(esi + eax * 8 + 0x4u, x0.u[0]);
    eax = e.r32(ecx);
    s2 = s1;
    s3 = ld(e.srf(esp + 0x24u));
    s4 = s3;
    s2 = xsub<PC>(s2, s4);
    s0 = xsub<PC>(s0, s3);
    s0 = xdiv<PC>(s2, s0);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.rf(edx - 0x4u));
    e.swf(esp + 0x1cu, st32(s1));
    s1 = ld(e.rf(edx + 0x4u));
    s2 = ld(e.srf(esp + 0x1cu));
    s3 = s2;
    s1 = xsub<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x24u));
    s1 = xmul<PC>(s1, s3);
    s1 = xadd<PC>(s1, s2);
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.srf(esp + 0x24u));
    e.wf(esi + eax * 8, st32(s1));
    e.w32(ecx, (u32)(e.r32(ecx) + 0x1u));
    goto L_c30f74;
L_c30f72:;
    s0 = s1;
L_c30f74:;
    { u32 A = ebp, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_c30f8a;
    edi = e.r32(edx + 0x4u);
    eax = e.r32(ecx);
    e.w32(esi + eax * 8, edi);
    edi = e.r32(edx + 0x8u);
    e.w32(esi + eax * 8 + 0x4u, edi);
    e.w32(ecx, (u32)(e.r32(ecx) + ebp));
L_c30f8a:;
    edi = edx + 0x4u;
    ebx = (u32)(ebx + 0x20u);
    edx = (u32)(edx + 0x20u);
    { u32 A = e.sr32(esp + 0x10u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; e.sw32(esp + 0x10u, R); (void)R; }
    e.sw32(esp + 0xcu, ebp);
    if (!zf) { e.tick(); goto L_c30d71; }
    eax = e.sr32(esp + 0x14u);
    edx = e.sr32(esp + 0x20u);
L_c30faa:;
    { u32 A = eax, B = (u32)(edx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_c3104e;
    edx = (u32)(edx - eax);
    e.sw32(esp + 0x20u, edx);
L_c30fb8:;
    s1 = ld(e.rf(ebx + 0x4u));
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.srf(esp + 0x24u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c30fcd;
    edx = 0u;
    goto L_c30fd2;
L_c30fcd:;
    edx = 0x1u;
L_c30fd2:;
    eax = edx;
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A ^ B); zf = R == 0; eax = R; (void)R; }
    if (zf) goto L_c31025;
    s2 = ld(e.rf(edi + 0x4u));
    eax = e.r32(ecx);
    e.swf(esp + 0x24u, st32(s2));
    e.w32(esi + eax * 8 + 0x4u, x0.u[0]);
    eax = e.r32(ecx);
    s2 = s1;
    s3 = ld(e.srf(esp + 0x24u));
    s4 = s3;
    s2 = xsub<PC>(s2, s4);
    s0 = xsub<PC>(s0, s3);
    s0 = xdiv<PC>(s2, s0);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.rf(edi));
    e.swf(esp + 0x1cu, st32(s1));
    s1 = ld(e.rf(ebx));
    s2 = ld(e.srf(esp + 0x1cu));
    s3 = s2;
    s1 = xsub<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x24u));
    s1 = xmul<PC>(s1, s3);
    s1 = xadd<PC>(s1, s2);
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.srf(esp + 0x24u));
    e.wf(esi + eax * 8, st32(s1));
    e.w32(ecx, (u32)(e.r32(ecx) + 0x1u));
    goto L_c31027;
L_c31025:;
    s0 = s1;
L_c31027:;
    { u32 A = edx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_c3103c;
    edi = e.r32(ebx);
    eax = e.r32(ecx);
    e.w32(esi + eax * 8, edi);
    edi = e.r32(ebx + 0x4u);
    e.w32(esi + eax * 8 + 0x4u, edi);
    e.w32(ecx, (u32)(e.r32(ecx) + edx));
L_c3103c:;
    edi = ebx;
    ebx = (u32)(ebx + 0x8u);
    { u32 A = e.sr32(esp + 0x20u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; e.sw32(esp + 0x20u, R); (void)R; }
    ebp = edx;
    if (!zf) { e.tick(); goto L_c30fb8; }
L_c3104e:;
    edi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0x407a50 DYN_EdgeHashMap_Find_00407A50: 59 lenh exe, ret 0x4
template <int PC, class E> CallRet l_407a50(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    edx = (u32)e.r16(ecx);
    ecx = (u32)e.r16(ecx + 0x2u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 A = edx; u32 R = A << 16; edx = R; }
    edx = (u32)(edx + ecx);
    ecx = edx + 0xe092c689u;
    ecx = (u32)(ecx ^ 0x4e67c6a7u);
    esi = ecx;
    { u32 A = esi; u32 R = A << 5; esi = R; }
    esi = (u32)(esi + edx);
    edi = ecx;
    { u32 A = edi; u32 R = A >> 2; edi = R; }
    edi = (u32)(edi + esi);
    ecx = (u32)(ecx ^ edi);
    esi = ecx;
    { u32 A = esi; u32 R = A << 5; esi = R; }
    esi = (u32)(esi + edx);
    edi = ecx;
    { u32 A = edi; u32 R = A >> 2; edi = R; }
    edi = (u32)(edi + esi);
    ecx = (u32)(ecx ^ edi);
    esi = ecx;
    { u32 A = esi; u32 R = A << 5; esi = R; }
    edi = ecx;
    { u32 A = edi; u32 R = A >> 2; edi = R; }
    esi = (u32)(esi + edx);
    edi = (u32)(edi + esi);
    ecx = (u32)(ecx ^ edi);
    esi = ecx;
    edi = ecx;
    { u32 A = esi; u32 R = A >> 2; esi = R; }
    { u32 A = edi; u32 R = A << 5; edi = R; }
    esi = (u32)(esi + edx);
    edi = (u32)(edi + esi);
    edi = (u32)(edi ^ ecx);
    ecx = e.sr32(esp + 0xcu);
    edi = (u32)(edi & 0x7fu);
    ecx = e.r32(ecx + edi * 4);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_407ad7;
    goto L_407ac0;
L_407ac0:;
    esi = (u32)e.r16(ecx);
    edi = (u32)e.r16(ecx + 0x2u);
    { u32 A = esi; u32 R = A << 16; esi = R; }
    esi = (u32)(esi + edi);
    { u32 A = esi, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_407ae2;
    ecx = e.r32(ecx + 0x10u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_407ac0; }
L_407ad7:;
    edi = e.sr32(esp); esp += 4;
    e.w32(eax, 0x0u);
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_407ae2:;
    edi = e.sr32(esp); esp += 4;
    e.w32(eax, ecx);
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xc34f70 DYN_QueueBodyRelease_Provisional_00C34F70: 45 lenh exe, ret 0x4
template <int PC, class E> CallRet l_c34f70(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0x440u);
    { u32 A = e.r32(esi + 0x43cu), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_c34fde;
    eax = eax + eax + 0x2u;
    e.w32(esi + 0x440u, eax);
    eax = (u32)(eax + eax);
    eax = (u32)(eax + eax);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc34f96u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xc34f96u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0x43cu), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_c34fc4;
    ecx = edi;
L_c34fa7:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c34fb6;
    edx = e.r32(esi + 0x438u);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_c34fb6:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x43cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_c34fa7; }
L_c34fc4:;
    eax = e.r32(esi + 0x438u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c34fd7;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc34fd4u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc34fd4u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_c34fd7:;
    e.w32(esi + 0x438u, edi);
    edi = e.sr32(esp); esp += 4;
L_c34fde:;
    eax = e.r32(esi + 0x43cu);
    ecx = e.r32(esi + 0x438u);
    eax = ecx + eax * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c34ff7;
    edx = e.sr32(esp + 0x8u);
    e.w32(eax, edx);
L_c34ff7:;
    e.w32(esi + 0x43cu, (u32)(e.r32(esi + 0x43cu) + 0x1u));
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xc35480 Dyn_Scene_DispatchContactEvents: 112 lenh exe, ret 0x4
template <int PC, class E> CallRet l_c35480(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0;
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x50u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0x5cu);
    ecx = 0u;
    { u32 A = e.r32(ebp + 0xdcu), B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x64u, ecx);
    if ((zf||sf!=of)) goto L_c355df;
    ebx = 0u;
    e.sw32(esp + 0x14u, ecx);
L_c354a3:;
    eax = e.r32(ebp + 0xd8u);
    esi = e.r32(ebx + eax);
    eax = e.r32(esi + 0xc8u);
    e.sw32(esp + 0x5cu, eax);
    edx = e.r32(ecx + esi + 0x8u);
    e.sw32(esp + 0x50u, edx);
    edx = e.r32(ecx + esi + 0xcu);
    e.sw32(esp + 0x54u, edx);
    ecx = e.r32(ecx + esi + 0x10u);
    edi = 0u;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x58u, ecx);
    if ((zf||sf!=of)) goto L_c3554b;
    edx = esp + 0x28u;
    ecx = esi + 0x1cu;
    goto L_c354e0;
L_c354e0:;
    eax = e.r32(esi + 0xccu);
    s0 = ld(e.rf(eax + 0x14u));
    eax = (u32)(eax + 0x8u);
    s0 = xmul<PC>(s0, ld(e.rf(ecx - 0x4u)));
    edi = (u32)(edi + 0x1u);
    s1 = ld(e.rf(ecx - 0x8u));
    ecx = (u32)(ecx + 0x30u);
    s1 = xmul<PC>(s1, ld(e.rf(eax)));
    edx = (u32)(edx + 0xcu);
    s0 = xadd<PC>(s0, s1);
    s1 = ld(e.rf(eax + 0x18u));
    s1 = xmul<PC>(s1, ld(e.rf(ecx - 0x30u)));
    s0 = xadd<PC>(s0, s1);
    s0 = xadd<PC>(s0, ld(e.rf(eax + 0x24u)));
    e.wf(edx - 0x14u, st32(s0));
    s0 = ld(e.rf(eax + 0x10u));
    s0 = xmul<PC>(s0, ld(e.rf(ecx - 0x34u)));
    s1 = ld(e.rf(eax + 0x4u));
    s1 = xmul<PC>(s1, ld(e.rf(ecx - 0x38u)));
    s0 = xadd<PC>(s0, s1);
    s1 = ld(e.rf(eax + 0x1cu));
    s1 = xmul<PC>(s1, ld(e.rf(ecx - 0x30u)));
    s0 = xadd<PC>(s0, s1);
    s0 = xadd<PC>(s0, ld(e.rf(eax + 0x28u)));
    e.wf(edx - 0x10u, st32(s0));
    s0 = ld(e.rf(eax + 0x14u));
    s0 = xmul<PC>(s0, ld(e.rf(ecx - 0x34u)));
    s1 = ld(e.rf(eax + 0x8u));
    s1 = xmul<PC>(s1, ld(e.rf(ecx - 0x38u)));
    s0 = xadd<PC>(s0, s1);
    s1 = ld(e.rf(eax + 0x20u));
    s1 = xmul<PC>(s1, ld(e.rf(ecx - 0x30u)));
    s0 = xadd<PC>(s0, s1);
    s0 = xadd<PC>(s0, ld(e.rf(eax + 0x2cu)));
    e.wf(edx - 0xcu, st32(s0));
    { u32 A = edi, B = (u32)(e.sr32(esp + 0x5cu)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_c354e0; }
L_c3554b:;
    edx = e.r32(esi + 0xccu);
    { u32 A = e.r32(edx + 0x68u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c35582;
    eax = e.r32(ebp + 0xd8u);
    ecx = e.r32(eax + ebx + 0x4u);
    eax = (u32)(eax + ebx);
    e.sw32(esp + 0x18u, ecx);
    edx = e.r32(eax + 0x8u);
    e.sw32(esp + 0x1cu, edx);
    eax = e.r32(esi + 0xccu);
    ecx = e.r32(eax + 0x68u);
    edx = e.r32(ecx);
    edx = e.r32(edx);
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc35582u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xc35582u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_c35582:;
    eax = e.r32(esi + 0xd0u);
    { u32 A = e.r32(eax + 0x68u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c355ba;
    ecx = e.r32(ebp + 0xd8u);
    edx = e.r32(ebx + ecx + 0x8u);
    eax = ebx + ecx;
    e.sw32(esp + 0x18u, edx);
    eax = e.r32(eax + 0x4u);
    e.sw32(esp + 0x1cu, eax);
    ecx = e.r32(esi + 0xd0u);
    ecx = e.r32(ecx + 0x68u);
    edx = e.r32(ecx);
    edx = e.r32(edx);
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc355bau); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xc355bau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_c355ba:;
    eax = e.sr32(esp + 0x64u);
    ecx = e.sr32(esp + 0x14u);
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x30u);
    ebx = (u32)(ebx + 0xcu);
    { u32 A = eax, B = (u32)(e.r32(ebp + 0xdcu)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x64u, eax);
    e.sw32(esp + 0x14u, ecx);
    if ((sf!=of)) { e.tick(); goto L_c354a3; }
L_c355df:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x50u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x404250 DYN_SAPBroadPhaseManager_DestroyAxes_00404250: 20 lenh exe, ret 0x0
template <int PC, class E> CallRet l_404250(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(esi + 0x1cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_404260;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x40425du); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x40425du, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_404260:;
    eax = e.r32(esi + 0x10u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_404270;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x40426du); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x40426du, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_404270:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_404280;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x40427du); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x40427du, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_404280:;
    e.w32(esi, 0xd7a0e4u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x407af0 DYN_EdgeHashMap_FindOrInsert_00407AF0: 72 lenh exe, ret 0x0
template <int PC, class E> CallRet l_407af0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = (u32)e.r16(ebx);
    ecx = (u32)e.r16(ebx + 0x2u);
    { u32 A = eax; u32 R = A << 16; eax = R; }
    ecx = (u32)(ecx + eax);
    eax = ecx + 0xe092c689u;
    eax = (u32)(eax ^ 0x4e67c6a7u);
    edx = eax;
    { u32 A = edx; u32 R = A << 5; edx = R; }
    edx = (u32)(edx + ecx);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = eax;
    { u32 A = esi; u32 R = A >> 2; esi = R; }
    esi = (u32)(esi + edx);
    eax = (u32)(eax ^ esi);
    edx = eax;
    { u32 A = edx; u32 R = A << 5; edx = R; }
    edx = (u32)(edx + ecx);
    esi = eax;
    { u32 A = esi; u32 R = A >> 2; esi = R; }
    esi = (u32)(esi + edx);
    eax = (u32)(eax ^ esi);
    edx = eax;
    { u32 A = edx; u32 R = A << 5; edx = R; }
    esi = eax;
    { u32 A = esi; u32 R = A >> 2; esi = R; }
    edx = (u32)(edx + ecx);
    esi = (u32)(esi + edx);
    eax = (u32)(eax ^ esi);
    edx = eax;
    { u32 A = edx; u32 R = A << 5; edx = R; }
    esi = eax;
    { u32 A = esi; u32 R = A >> 2; esi = R; }
    edx = (u32)(edx + ecx);
    esi = (u32)(esi + edx);
    esi = (u32)(esi ^ eax);
    esi = (u32)(esi & 0x7fu);
    eax = e.r32(edi + esi * 4);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_407b6a;
L_407b53:;
    edx = (u32)e.r16(eax);
    ebp = (u32)e.r16(eax + 0x2u);
    { u32 A = edx; u32 R = A << 16; edx = R; }
    edx = (u32)(edx + ebp);
    { u32 A = edx, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_407b83;
    eax = e.r32(eax + 0x10u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_407b53; }
L_407b6a:;
    e.w32(edi + 0x200u, (u32)(e.r32(edi + 0x200u) + 0x1u));
    { e.retslot(esp - 4, 0x407b76u); CallRet r = e.call(0x40d860u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x407b76u, 0); eax = r.eax; edx = r.edx; }   // Mit_PoolAllocator_20_128_Allocate_0040D860
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_407b8c;
    ecx = ebx;
    { e.retslot(esp - 4, 0x407b81u); CallRet r = e.callx(0x408470u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x407b81u, 0); eax = r.eax; edx = r.edx; }   // DYN_EdgeHashMap_CopyValue_00408470
    goto L_407b8e;
L_407b83:;
    esi = e.sr32(esp); esp += 4;
    ecx = ebx;
    ebp = e.sr32(esp); esp += 4;
    { e.ret_esp(esp + 4u); return e.callx(0x4080d0u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); }   // jmp DYN_EdgeHashMap_CopyKeyValue_004080D0
L_407b8c:;
    eax = 0u;
L_407b8e:;
    ecx = e.r32(edi + esi * 4);
    e.w32(eax + 0x10u, ecx);
    e.w32(eax + 0xcu, 0x0u);
    ecx = e.r32(edi + esi * 4);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_407ba5;
    e.w32(ecx + 0xcu, eax);
L_407ba5:;
    e.w32(edi + esi * 4, eax);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x409960 DYN_Vector24_Resize_00409960: 74 lenh exe, ret 0x0
template <int PC, class E> CallRet l_409960(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 A = ebx, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_409a24;
    { u32 A = ebx, B = (u32)(e.r32(esi + 0x8u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_4099fa;
    eax = ebx + ebx * 2;
    eax = (u32)(eax + eax);
    eax = (u32)(eax + eax);
    eax = (u32)(eax + eax);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x8u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x409986u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0x409986u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edx = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    ebp = eax;
    e.sw32(esp + 0x4u, ebp);
    if ((cf||zf)) goto L_4099e8;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = 0xfffffff8u;
    eax = ebp + 0x8u;
    edi = (u32)(edi - ebp);
L_4099a1:;
    ecx = eax - 0x8u;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_4099dc;
    ecx = edi + eax;
    ecx = (u32)(ecx + e.r32(esi));
    e.w32(eax - 0x8u, 0xd7a080u);
    ebp = e.r32(ecx + 0x4u);
    e.w32(eax - 0x4u, ebp);
    e.w32(eax - 0x8u, 0xd7a090u);
    ebp = e.r32(ecx + 0x8u);
    e.w32(eax, ebp);
    ebp = e.r32(ecx + 0xcu);
    e.w32(eax + 0x4u, ebp);
    ebp = e.r32(ecx + 0x10u);
    e.w32(eax + 0x8u, ebp);
    s0 = ld(e.rf(ecx + 0x14u));
    ebp = e.sr32(esp + 0x8u);
    e.wf(eax + 0xcu, st32(s0));
L_4099dc:;
    edx = (u32)(edx + 0x1u);
    eax = (u32)(eax + 0x18u);
    { u32 A = edx, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_4099a1; }
    edi = e.sr32(esp); esp += 4;
L_4099e8:;
    eax = e.r32(esi);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_4099f7;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4099f4u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4099f4u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_4099f7:;
    e.w32(esi, ebp);
    ebp = e.sr32(esp); esp += 4;
L_4099fa:;
    ecx = e.r32(esi + 0x4u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_409a24;
    eax = ecx + ecx * 2;
    eax = (u32)(eax + eax);
    eax = (u32)(eax + eax);
    edx = ebx;
    eax = (u32)(eax + eax);
    edx = (u32)(edx - ecx);
    edi = edi;
L_409a10:;
    ecx = e.r32(esi);
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A + B); zf = R == 0; ecx = R; (void)R; }
    if (zf) goto L_409a1c;
    e.w32(ecx, 0xd7a090u);
L_409a1c:;
    eax = (u32)(eax + 0x18u);
    { u32 A = edx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; edx = R; (void)R; }
    if (!zf) { e.tick(); goto L_409a10; }
L_409a24:;
    e.w32(esi + 0x4u, ebx);
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x40a560 DYN_Vector_FreeBuffer_0040A560: 7 lenh exe, ret 0x0
template <int PC, class E> CallRet l_40a560(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_40a56d;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x40a56cu); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x40a56cu, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    ecx = e.sr32(esp); esp += 4;
L_40a56d:;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x40b590 DYN_SAPEndpointPool_Destroy_0040B590: 24 lenh exe, ret 0x0
template <int PC, class E> CallRet l_40b590(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    esi = 0u;
    { u32 A = e.r32(edi + 0x4u), B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_40b5b6;
    goto L_40b5a0;
L_40b5a0:;
    eax = e.r32(edi);
    ecx = e.r32(eax + esi * 4);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x40b5abu); CallRet r = e.call(0xbf9dc8u, ecx, A, 1, RET_EAX, edx); e.popchk(0x40b5abu, 0); eax = r.eax; edx = r.edx; }   // _free_00bf9dc8
    esi = (u32)(esi + 0x1u);
    esp = (u32)(esp + 0x4u);
    { u32 A = esi, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_40b5a0; }
L_40b5b6:;
    edi = e.r32(edi);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_40b5c5;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x40b5c2u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x40b5c2u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_40b5c5:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x40d760 DYN_Vector_FreeBuffer_0040D760: 8 lenh exe, ret 0x0
template <int PC, class E> CallRet l_40d760(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(esi);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_40d76f;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x40d76cu); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x40d76cu, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_40d76f:;
    eax = esi;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x40e7d0 DYN_Vector4_PushBack_0040E7D0: 32 lenh exe, ret 0x0
template <int PC, class E> CallRet l_40e7d0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(esi + 0x8u);
    eax = eax + eax + 0x2u;
    e.w32(esi + 0x8u, eax);
    eax = (u32)(eax + eax);
    eax = (u32)(eax + eax);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x40e7e5u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0x40e7e5u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_40e809;
    ecx = edi;
L_40e7f3:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_40e7fe;
    edx = e.r32(esi);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_40e7fe:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_40e7f3; }
L_40e809:;
    eax = e.r32(esi);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_40e818;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x40e815u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x40e815u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_40e818:;
    e.w32(esi, edi);
    edi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x40fde0 DYN_Vector4_PushBack_0040FDE0: 43 lenh exe, ret 0x4
template <int PC, class E> CallRet l_40fde0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(esi + 0x8u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_40fe30;
    eax = eax + eax + 0x2u;
    e.w32(esi + 0x8u, eax);
    eax = (u32)(eax + eax);
    eax = (u32)(eax + eax);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x40fdfau); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0x40fdfau, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_40fe1e;
    ecx = edi;
L_40fe08:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_40fe13;
    edx = e.r32(esi);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_40fe13:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_40fe08; }
L_40fe1e:;
    eax = e.r32(esi);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_40fe2d;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x40fe2au); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x40fe2au, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_40fe2d:;
    e.w32(esi, edi);
    edi = e.sr32(esp); esp += 4;
L_40fe30:;
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(esi);
    eax = ecx + eax * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_40fe44;
    edx = e.sr32(esp + 0x4u);
    ecx = e.r32(edx);
    e.w32(eax, ecx);
L_40fe44:;
    e.w32(esi + 0x4u, (u32)(e.r32(esi + 0x4u) + 0x1u));
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x413560 Mit_Mat44_Multiply_00413560: 291 lenh exe, ret 0x4
template <int PC, class E> CallRet l_413560(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0, s7 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x44u);
    eax = e.sr32(esp + 0x48u);
    s0 = ld(e.rf(edx + 0x4u));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.rf(eax + 0x10u));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.rf(edx));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.rf(eax));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.rf(eax + 0x20u));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.rf(edx + 0x8u));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.rf(eax + 0x30u));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.rf(edx + 0xcu));
    e.swf(esp + 0x48u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s1 = s0;
    s2 = ld(e.srf(esp + 0x34u));
    s3 = s2;
    s1 = xmul<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x30u));
    s4 = s3;
    s5 = ld(e.srf(esp + 0x2cu));
    s6 = s5;
    s4 = xmul<PC>(s4, s6);
    { double T = s5; s5 = s1; s1 = T; }
    s4 = xadd<PC>(s4, s5);
    s5 = ld(e.srf(esp + 0x28u));
    s6 = s5;
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x38u)));
    s4 = xadd<PC>(s4, s6);
    s6 = ld(e.srf(esp + 0x48u));
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x3cu)));
    s4 = xadd<PC>(s4, s6);
    { double T = s5; s5 = s4; s4 = T; }
    e.wf(ecx, st32(s5));
    s5 = ld(e.rf(eax + 0x14u));
    e.swf(esp + 0xcu, st32(s5));
    s5 = ld(e.rf(eax + 0x4u));
    e.swf(esp + 0x40u, st32(s5));
    s5 = ld(e.rf(eax + 0x24u));
    e.swf(esp + 0x10u, st32(s5));
    s5 = ld(e.rf(eax + 0x34u));
    e.swf(esp + 0x14u, st32(s5));
    s5 = ld(e.srf(esp + 0x40u));
    s5 = xmul<PC>(s5, s1);
    s6 = ld(e.srf(esp + 0xcu));
    s6 = xmul<PC>(s6, s2);
    s5 = xadd<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x10u));
    s6 = xmul<PC>(s6, s4);
    s5 = xadd<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x14u));
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x48u)));
    s5 = xadd<PC>(s5, s6);
    e.wf(ecx + 0x4u, st32(s5));
    s5 = ld(e.rf(eax + 0x18u));
    e.swf(esp + 0x1cu, st32(s5));
    s5 = ld(e.rf(eax + 0x8u));
    e.swf(esp + 0x18u, st32(s5));
    s5 = ld(e.rf(eax + 0x28u));
    e.swf(esp + 0x20u, st32(s5));
    s5 = ld(e.rf(eax + 0x38u));
    e.swf(esp + 0x24u, st32(s5));
    s5 = ld(e.srf(esp + 0x18u));
    s5 = xmul<PC>(s5, s1);
    s6 = ld(e.srf(esp + 0x1cu));
    s6 = xmul<PC>(s6, s2);
    s5 = xadd<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x20u));
    s6 = xmul<PC>(s6, s4);
    s5 = xadd<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x24u));
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x48u)));
    s5 = xadd<PC>(s5, s6);
    e.wf(ecx + 0x8u, st32(s5));
    s5 = ld(e.rf(eax + 0x1cu));
    e.swf(esp + 0x2cu, st32(s5));
    s5 = ld(e.rf(eax + 0xcu));
    e.swf(esp + 0x28u, st32(s5));
    s5 = ld(e.rf(eax + 0x2cu));
    e.swf(esp + 0x30u, st32(s5));
    s5 = ld(e.rf(eax + 0x3cu));
    e.swf(esp + 0x34u, st32(s5));
    s5 = ld(e.srf(esp + 0x28u));
    s1 = xmul<PC>(s1, s5);
    s5 = ld(e.srf(esp + 0x2cu));
    s2 = xmul<PC>(s2, s5);
    { double T = s4; s4 = s1; s1 = T; }
    s2 = xadd<PC>(s2, s4);
    s4 = ld(e.srf(esp + 0x30u));
    s1 = xmul<PC>(s1, s4);
    { double T = s3; s3 = s2; s2 = T; }
    s1 = xadd<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x34u));
    s3 = xmul<PC>(s3, ld(e.srf(esp + 0x48u)));
    s1 = xadd<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    e.wf(ecx + 0xcu, st32(s2));
    s2 = ld(e.rf(edx + 0x14u));
    e.swf(esp + 0x48u, st32(s2));
    s2 = ld(e.rf(edx + 0x10u));
    e.swf(esp + 0x8u, st32(s2));
    s2 = ld(e.rf(edx + 0x18u));
    e.swf(esp, st32(s2));
    s2 = ld(e.rf(edx + 0x1cu));
    e.swf(esp + 0x4u, st32(s2));
    s2 = ld(e.srf(esp + 0x8u));
    s3 = s2;
    s3 = xmul<PC>(s3, s1);
    s4 = ld(e.srf(esp + 0x48u));
    s4 = xmul<PC>(s4, s0);
    s3 = xadd<PC>(s3, s4);
    s4 = ld(e.srf(esp));
    s5 = ld(e.srf(esp + 0x38u));
    s6 = s5;
    s4 = xmul<PC>(s4, s6);
    { double T = s5; s5 = s3; s3 = T; }
    s4 = xadd<PC>(s4, s5);
    s5 = ld(e.srf(esp + 0x4u));
    s6 = ld(e.srf(esp + 0x3cu));
    s7 = s6;
    s5 = xmul<PC>(s5, s7);
    { double T = s6; s6 = s4; s4 = T; }
    s5 = xadd<PC>(s5, s6);
    e.wf(ecx + 0x10u, st32(s5));
    s5 = ld(e.srf(esp + 0x40u));
    s6 = s5;
    s2 = xmul<PC>(s2, s6);
    s6 = ld(e.srf(esp + 0x48u));
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0xcu)));
    s2 = xadd<PC>(s2, s6);
    s6 = ld(e.srf(esp));
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x10u)));
    s2 = xadd<PC>(s2, s6);
    s6 = ld(e.srf(esp + 0x4u));
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x14u)));
    s2 = xadd<PC>(s2, s6);
    { double T = s5; s5 = s2; s2 = T; }
    e.wf(ecx + 0x14u, st32(s5));
    s5 = ld(e.srf(esp + 0x8u));
    s5 = xmul<PC>(s5, ld(e.srf(esp + 0x18u)));
    s6 = ld(e.srf(esp + 0x48u));
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x1cu)));
    s5 = xadd<PC>(s5, s6);
    s6 = ld(e.srf(esp));
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x20u)));
    s5 = xadd<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x4u));
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x24u)));
    s5 = xadd<PC>(s5, s6);
    e.wf(ecx + 0x18u, st32(s5));
    s5 = ld(e.srf(esp + 0x8u));
    s5 = xmul<PC>(s5, ld(e.srf(esp + 0x28u)));
    s6 = ld(e.srf(esp + 0x48u));
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x2cu)));
    s5 = xadd<PC>(s5, s6);
    s6 = ld(e.srf(esp));
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x30u)));
    s5 = xadd<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x4u));
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x34u)));
    s5 = xadd<PC>(s5, s6);
    e.wf(ecx + 0x1cu, st32(s5));
    s5 = ld(e.rf(edx + 0x24u));
    e.swf(esp + 0x4u, st32(s5));
    s5 = ld(e.rf(edx + 0x20u));
    e.swf(esp + 0x48u, st32(s5));
    s5 = ld(e.rf(edx + 0x28u));
    e.swf(esp, st32(s5));
    s5 = ld(e.rf(edx + 0x2cu));
    e.swf(esp + 0x8u, st32(s5));
    s5 = ld(e.srf(esp + 0x48u));
    s5 = xmul<PC>(s5, s1);
    s6 = ld(e.srf(esp + 0x4u));
    s6 = xmul<PC>(s6, s0);
    s5 = xadd<PC>(s5, s6);
    s6 = ld(e.srf(esp));
    s6 = xmul<PC>(s6, s3);
    s5 = xadd<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x8u));
    s6 = xmul<PC>(s6, s4);
    s5 = xadd<PC>(s5, s6);
    e.wf(ecx + 0x20u, st32(s5));
    s5 = ld(e.srf(esp + 0x48u));
    s5 = xmul<PC>(s5, s2);
    s6 = ld(e.srf(esp + 0x4u));
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0xcu)));
    s5 = xadd<PC>(s5, s6);
    s6 = ld(e.srf(esp));
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x10u)));
    s5 = xadd<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x8u));
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x14u)));
    s5 = xadd<PC>(s5, s6);
    e.wf(ecx + 0x24u, st32(s5));
    s5 = ld(e.srf(esp + 0x48u));
    s5 = xmul<PC>(s5, ld(e.srf(esp + 0x18u)));
    s6 = ld(e.srf(esp + 0x4u));
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x1cu)));
    s5 = xadd<PC>(s5, s6);
    s6 = ld(e.srf(esp));
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x20u)));
    s5 = xadd<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x8u));
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x24u)));
    s5 = xadd<PC>(s5, s6);
    e.wf(ecx + 0x28u, st32(s5));
    s5 = ld(e.srf(esp + 0x48u));
    s5 = xmul<PC>(s5, ld(e.srf(esp + 0x28u)));
    s6 = ld(e.srf(esp + 0x4u));
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x2cu)));
    s5 = xadd<PC>(s5, s6);
    s6 = ld(e.srf(esp));
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x30u)));
    s5 = xadd<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x8u));
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x34u)));
    s5 = xadd<PC>(s5, s6);
    e.wf(ecx + 0x2cu, st32(s5));
    s5 = ld(e.rf(edx + 0x34u));
    e.swf(esp + 0x40u, st32(s5));
    s5 = ld(e.rf(edx + 0x30u));
    e.swf(esp + 0x48u, st32(s5));
    s5 = ld(e.rf(edx + 0x38u));
    e.swf(esp + 0x3cu, st32(s5));
    s5 = ld(e.rf(edx + 0x3cu));
    e.swf(esp + 0x38u, st32(s5));
    s5 = ld(e.srf(esp + 0x48u));
    s6 = s5;
    s1 = xmul<PC>(s1, s6);
    s6 = ld(e.srf(esp + 0x40u));
    s7 = s6;
    s0 = xmul<PC>(s0, s7);
    { double T = s6; s6 = s1; s1 = T; }
    s0 = xadd<PC>(s0, s6);
    s6 = ld(e.srf(esp + 0x3cu));
    s7 = s6;
    s3 = xmul<PC>(s3, s7);
    { double T = s6; s6 = s0; s0 = T; }
    s3 = xadd<PC>(s3, s6);
    s6 = ld(e.srf(esp + 0x38u));
    s7 = s6;
    s4 = xmul<PC>(s4, s7);
    { double T = s6; s6 = s3; s3 = T; }
    s4 = xadd<PC>(s4, s6);
    { double T = s5; s5 = s4; s4 = T; }
    e.wf(ecx + 0x30u, st32(s5));
    s5 = s4;
    s2 = xmul<PC>(s2, s5);
    s5 = s1;
    s5 = xmul<PC>(s5, ld(e.srf(esp + 0xcu)));
    s2 = xadd<PC>(s2, s5);
    s5 = s0;
    s5 = xmul<PC>(s5, ld(e.srf(esp + 0x10u)));
    s2 = xadd<PC>(s2, s5);
    s5 = s3;
    s5 = xmul<PC>(s5, ld(e.srf(esp + 0x14u)));
    s2 = xadd<PC>(s2, s5);
    { double T = s4; s4 = s2; s2 = T; }
    e.wf(ecx + 0x34u, st32(s4));
    s4 = s2;
    s4 = xmul<PC>(s4, ld(e.srf(esp + 0x18u)));
    s5 = s1;
    s5 = xmul<PC>(s5, ld(e.srf(esp + 0x1cu)));
    s4 = xadd<PC>(s4, s5);
    s5 = s0;
    s5 = xmul<PC>(s5, ld(e.srf(esp + 0x20u)));
    s4 = xadd<PC>(s4, s5);
    s5 = s3;
    s5 = xmul<PC>(s5, ld(e.srf(esp + 0x24u)));
    s4 = xadd<PC>(s4, s5);
    e.wf(ecx + 0x38u, st32(s4));
    s4 = ld(e.srf(esp + 0x28u));
    s2 = xmul<PC>(s2, s4);
    s4 = ld(e.srf(esp + 0x2cu));
    s1 = xmul<PC>(s1, s4);
    { double T = s3; s3 = s2; s2 = T; }
    s1 = xadd<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x30u));
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s1; s1 = T; }
    s0 = xadd<PC>(s0, s2);
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x34u)));
    s0 = xadd<PC>(s0, s1);
    e.wf(ecx + 0x3cu, st32(s0));
    esp = (u32)(esp + 0x44u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x4029b0 Mit_Mat33_RotateAroundAxis_004029B0: 358 lenh exe, ret 0x4
template <int PC, class E> CallRet l_4029b0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0, s7 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x48u);
    s0 = ld(e.rf(ecx + 0x1cu));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(eax));
    e.swf(esp, st32(s0));
    s0 = ld(e.rf(ecx + 0x18u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(ecx + 0x20u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    s1 = s0;
    s2 = ld(e.srf(esp));
    s3 = s2;
    s1 = xmul<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0xcu));
    s4 = s3;
    s5 = ld(e.srf(esp + 0x10u));
    s6 = s5;
    s4 = xmul<PC>(s4, s6);
    { double T = s5; s5 = s1; s1 = T; }
    s4 = xadd<PC>(s4, s5);
    s5 = ld(e.srf(esp + 0x14u));
    s6 = s5;
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x4u)));
    s4 = xadd<PC>(s4, s6);
    { double T = s5; s5 = s4; s4 = T; }
    e.swf(esp + 0x14u, st32(s5));
    s5 = s2;
    s6 = ld(e.srf(esp + 0x14u));
    s7 = s6;
    s5 = xmul<PC>(s5, s7);
    { double T = s6; s6 = s5; s5 = T; }
    e.swf(esp + 0x24u, st32(s6));
    s6 = s3;
    s6 = xmul<PC>(s6, s5);
    e.swf(esp + 0x28u, st32(s6));
    s5 = xmul<PC>(s5, s4);
    e.swf(esp + 0x2cu, st32(s5));
    s5 = ld(e.srf(esp + 0x24u));
    s0 = xsub<PC>(s0, s5);
    { double T = s4; s4 = s0; s0 = T; }
    e.swf(esp + 0x18u, st32(s4));
    s4 = ld(e.srf(esp + 0x28u));
    s1 = xsub<PC>(s1, s4);
    { double T = s3; s3 = s1; s1 = T; }
    e.swf(esp + 0x1cu, st32(s3));
    s3 = ld(e.srf(esp + 0x4u));
    s3 = xsub<PC>(s3, ld(e.srf(esp + 0x2cu)));
    e.swf(esp + 0x20u, st32(s3));
    s3 = s1;
    s4 = ld(e.srf(esp + 0x20u));
    s5 = s4;
    s3 = xmul<PC>(s3, s5);
    s5 = s0;
    s6 = ld(e.srf(esp + 0x1cu));
    s7 = s6;
    s5 = xmul<PC>(s5, s7);
    { double T = s6; s6 = s3; s3 = T; }
    s5 = xsub<PC>(s6, s5);
    e.swf(esp + 0x30u, st32(s5));
    s5 = ld(e.srf(esp + 0x18u));
    s6 = s5;
    s0 = xmul<PC>(s0, s6);
    s6 = s2;
    s4 = xmul<PC>(s4, s6);
    { double T = s5; s5 = s0; s0 = T; }
    s4 = xsub<PC>(s5, s4);
    e.swf(esp + 0x34u, st32(s4));
    s2 = xmul<PC>(s2, s3);
    { double T = s2; s2 = s1; s1 = T; }
    s0 = xmul<PC>(s0, s2);
    s0 = xsub<PC>(s1, s0);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s1 = ld(e.srf(esp));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.srf(esp + 0x34u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x40u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x4u));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x30u, st32(s1));
    s1 = ld(e.srf(esp + 0x1cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x34u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x3cu)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x40u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x44u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x3cu, st32(s0));
    edx = e.sr32(esp + 0x3cu);
    s0 = ld(e.srf(esp + 0x1cu));
    e.w32(esi + 0x18u, edx);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x28u)));
    e.swf(esp + 0x40u, st32(s0));
    edx = e.sr32(esp + 0x40u);
    s0 = ld(e.srf(esp + 0x20u));
    e.w32(esi + 0x1cu, edx);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x2cu)));
    e.swf(esp + 0x44u, st32(s0));
    edx = e.sr32(esp + 0x44u);
    e.w32(esi + 0x20u, edx);
    s0 = ld(e.rf(ecx + 0x10u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(ecx + 0xcu));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(eax));
    e.swf(esp, st32(s0));
    s0 = ld(e.rf(ecx + 0x14u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp));
    s1 = s0;
    s2 = ld(e.srf(esp + 0x14u));
    s3 = s2;
    s1 = xmul<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x10u));
    s4 = s3;
    s5 = ld(e.srf(esp + 0xcu));
    s6 = s5;
    s4 = xmul<PC>(s4, s6);
    { double T = s5; s5 = s1; s1 = T; }
    s4 = xadd<PC>(s4, s5);
    s5 = ld(e.srf(esp + 0x8u));
    s6 = s5;
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x4u)));
    s4 = xadd<PC>(s4, s6);
    { double T = s5; s5 = s4; s4 = T; }
    e.swf(esp + 0x14u, st32(s5));
    s5 = s0;
    s6 = ld(e.srf(esp + 0x14u));
    s7 = s6;
    s5 = xmul<PC>(s5, s7);
    { double T = s6; s6 = s5; s5 = T; }
    e.swf(esp + 0x18u, st32(s6));
    s6 = s5;
    s6 = xmul<PC>(s6, s3);
    e.swf(esp + 0x1cu, st32(s6));
    s5 = xmul<PC>(s5, s4);
    e.swf(esp + 0x20u, st32(s5));
    s5 = ld(e.srf(esp + 0x18u));
    s2 = xsub<PC>(s2, s5);
    { double T = s4; s4 = s2; s2 = T; }
    e.swf(esp + 0x24u, st32(s4));
    s4 = ld(e.srf(esp + 0x1cu));
    s1 = xsub<PC>(s1, s4);
    { double T = s3; s3 = s1; s1 = T; }
    e.swf(esp + 0x28u, st32(s3));
    s3 = ld(e.srf(esp + 0x4u));
    s3 = xsub<PC>(s3, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x2cu, st32(s3));
    s3 = ld(e.srf(esp + 0x2cu));
    s4 = s3;
    s4 = xmul<PC>(s4, s1);
    s5 = ld(e.srf(esp + 0x28u));
    s6 = s5;
    s6 = xmul<PC>(s6, s2);
    s4 = xsub<PC>(s4, s6);
    { double T = s5; s5 = s4; s4 = T; }
    e.swf(esp + 0x3cu, st32(s5));
    s5 = ld(e.srf(esp + 0x24u));
    s6 = s5;
    s2 = xmul<PC>(s2, s6);
    s6 = s0;
    s3 = xmul<PC>(s3, s6);
    { double T = s5; s5 = s2; s2 = T; }
    s3 = xsub<PC>(s5, s3);
    { double T = s4; s4 = s3; s3 = T; }
    e.swf(esp + 0x40u, st32(s4));
    s0 = xmul<PC>(s0, s3);
    s1 = xmul<PC>(s1, s2);
    s0 = xsub<PC>(s0, s1);
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s1 = ld(e.srf(esp));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x30u, st32(s1));
    s1 = ld(e.srf(esp + 0x40u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x34u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x44u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x4u));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.srf(esp + 0x28u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x40u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x2cu)));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x34u)));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x3cu, st32(s0));
    eax = e.sr32(esp + 0x3cu);
    s0 = ld(e.srf(esp + 0x28u));
    e.w32(esi + 0xcu, eax);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x40u, st32(s0));
    ecx = e.sr32(esp + 0x40u);
    s0 = ld(e.srf(esp + 0x2cu));
    e.w32(esi + 0x10u, ecx);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x44u, st32(s0));
    edx = e.sr32(esp + 0x44u);
    e.w32(esi + 0x14u, edx);
    s0 = ld(e.rf(esi + 0x1cu));
    e.swf(esp + 0x4u, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + 0x8u));
    s1 = ld(e.rf(esi + 0x18u));
    e.swf(esp + 0x50u, st32(s1));
    s1 = ld(e.srf(esp + 0x50u));
    s2 = ld(e.rf(esi + 0x20u));
    e.swf(esp + 0x4u, st32(s2));
    s2 = ld(e.srf(esp + 0x4u));
    s3 = s1;
    s1 = xmul<PC>(s1, s3);
    s3 = s0;
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s1; s1 = T; }
    s0 = xadd<PC>(s0, s2);
    s1 = xmul<PC>(s1, s1);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x402d05u); CallRet r = e.call(0x4011d0u, ecx, A, 1, RET_ST0, edx); e.popchk(0x402d05u, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_SqrtFloat
    e.swf(esp + 0x14u, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + 0x50u));
    s1 = ld(e.srf(esp + 0x18u));
    s2 = s1;
    s0 = xdiv<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.wf(esi + 0x18u, st32(s1));
    s1 = ld(e.srf(esp + 0x8u));
    s1 = xdiv<PC>(s1, s0);
    e.wf(esi + 0x1cu, st32(s1));
    s0 = xdiv<PC>(ld(e.srf(esp + 0x4u)), s0);
    e.wf(esi + 0x20u, st32(s0));
    s0 = ld(e.rf(esi + 0x10u));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x20u)));
    s1 = ld(e.rf(esi + 0x14u));
    s1 = xmul<PC>(s1, ld(e.rf(esi + 0x1cu)));
    s0 = xsub<PC>(s0, s1);
    e.wf(esi, st32(s0));
    s0 = ld(e.rf(esi + 0x18u));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x14u)));
    s1 = ld(e.rf(esi + 0x20u));
    s1 = xmul<PC>(s1, ld(e.rf(esi + 0xcu)));
    s0 = xsub<PC>(s0, s1);
    e.wf(esi + 0x4u, st32(s0));
    s0 = ld(e.rf(esi + 0x1cu));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0xcu)));
    s1 = ld(e.rf(esi + 0x18u));
    s1 = xmul<PC>(s1, ld(e.rf(esi + 0x10u)));
    s0 = xsub<PC>(s0, s1);
    e.swf(esp + 0x50u, st32(s0));
    s0 = ld(e.srf(esp + 0x50u));
    e.wf(esi + 0x8u, st32(s0));
    s1 = ld(e.rf(esi + 0x4u));
    s2 = ld(e.rf(esi));
    e.swf(esp + 0x50u, st32(s2));
    s2 = ld(e.srf(esp + 0x50u));
    s2 = xmul<PC>(s2, s2);
    s3 = s1;
    s1 = xmul<PC>(s1, s3);
    s1 = xadd<PC>(s1, s2);
    s2 = s0;
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x402d90u); CallRet r = e.call(0x4011d0u, ecx, A, 1, RET_ST0, edx); e.popchk(0x402d90u, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_SqrtFloat
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    s1 = ld(e.srf(esp + 0x14u));
    s2 = s1;
    s0 = xdiv<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.wf(esi, st32(s1));
    s1 = ld(e.rf(esi + 0x4u));
    s1 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x4cu, st32(s1));
    s1 = ld(e.srf(esp + 0x4cu));
    e.wf(esi + 0x4u, st32(s1));
    s2 = ld(e.rf(esi + 0x8u));
    s0 = xdiv<PC>(s2, s0);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x4cu, st32(s1));
    s1 = ld(e.srf(esp + 0x4cu));
    e.wf(esi + 0x8u, st32(s1));
    s1 = xmul<PC>(s1, ld(e.rf(esi + 0x1cu)));
    s2 = ld(e.rf(esi + 0x20u));
    s0 = xmul<PC>(s0, s2);
    s0 = xsub<PC>(s1, s0);
    e.wf(esi + 0xcu, st32(s0));
    s0 = ld(e.rf(esi + 0x20u));
    s0 = xmul<PC>(s0, ld(e.rf(esi)));
    s1 = ld(e.rf(esi + 0x18u));
    s1 = xmul<PC>(s1, ld(e.rf(esi + 0x8u)));
    s0 = xsub<PC>(s0, s1);
    e.wf(esi + 0x10u, st32(s0));
    s0 = ld(e.rf(esi + 0x18u));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x4u)));
    s1 = ld(e.rf(esi + 0x1cu));
    s1 = xmul<PC>(s1, ld(e.rf(esi)));
    s0 = xsub<PC>(s0, s1);
    e.wf(esi + 0x14u, st32(s0));
    esp = (u32)(esp + 0x48u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x410060 DYN_Vector4_PushBack_00410060: 32 lenh exe, ret 0x0
template <int PC, class E> CallRet l_410060(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(esi + 0x8u);
    eax = eax + eax + 0x2u;
    e.w32(esi + 0x8u, eax);
    eax = (u32)(eax + eax);
    eax = (u32)(eax + eax);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x410075u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0x410075u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_410099;
    ecx = edi;
L_410083:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_41008e;
    edx = e.r32(esi);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_41008e:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_410083; }
L_410099:;
    eax = e.r32(esi);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_4100a8;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4100a5u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4100a5u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_4100a8:;
    e.w32(esi, edi);
    edi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x724510 BSP_UnitPartCollisionShape_TraceSegment: 16 lenh exe, ret 0xc
template <int PC, class E> CallRet l_724510(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    edx = e.sr32(esp + 0xcu);
    eax = e.r32(ecx + 0x1cu);
    ecx = e.r32(ecx + 0x24u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(esp + 0xcu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(esp + 0xcu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = eax + 0x90u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x50u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x724535u); CallRet r = e.call(0x723e90u, ecx, A, 5, RET_EAX, edx); e.popchk(0x724535u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_GeomMesh_TraceSegmentIntoHitRecord
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)((!zf) ? 1 : 0);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0xc32b30 DYN_SAPBroadPhaseManager2_CountPairs_00C32B30: 2 lenh exe, ret 0x0
template <int PC, class E> CallRet l_c32b30(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(ecx + 0xd0u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xc36b60 Dyn_ContactGroup_AppendManifold: 42 lenh exe, ret 0x4
template <int PC, class E> CallRet l_c36b60(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(esi + 0x8u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_c36bb0;
    eax = eax + eax + 0x2u;
    e.w32(esi + 0x8u, eax);
    eax = (u32)(eax + eax);
    eax = (u32)(eax + eax);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc36b7au); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xc36b7au, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_c36b9e;
    ecx = edi;
L_c36b88:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c36b93;
    edx = e.r32(esi);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_c36b93:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_c36b88; }
L_c36b9e:;
    eax = e.r32(esi);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c36bad;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc36baau); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc36baau, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_c36bad:;
    e.w32(esi, edi);
    edi = e.sr32(esp); esp += 4;
L_c36bb0:;
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(esi);
    eax = ecx + eax * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c36bc2;
    edx = e.sr32(esp + 0x4u);
    e.w32(eax, edx);
L_c36bc2:;
    e.w32(esi + 0x4u, (u32)(e.r32(esi + 0x4u) + 0x1u));
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x406510 DYN_GeneralConvex_SimplexEdgeRegion_00406510: 200 lenh exe, ret 0x0
template <int PC, class E> CallRet l_406510(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    Extended s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0, s7 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x38u);
    eax = eax + eax * 2;
    s0 = e.r64f(ecx + eax * 8 + 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx + eax * 8 + 0x8u;
    edx = edx + edx * 2;
    s0 = ext_sub<PC>(s0, e.r64f(ecx + edx * 8 + 0x8u));
    edx = ecx + edx * 8 + 0x8u;
    s1 = e.r64f(esi + 0x8u);
    s1 = ext_sub<PC>(s1, e.r64f(edx + 0x8u));
    s2 = e.r64f(esi + 0x10u);
    s2 = ext_sub<PC>(s2, e.r64f(edx + 0x10u));
    s3 = e.r64f(edx);
    s3 = ext_sub<PC>(s3, e.r64f(ecx + 0x70u));
    s4 = e.r64f(edx + 0x8u);
    s4 = ext_sub<PC>(s4, e.r64f(ecx + 0x78u));
    s5 = e.r64f(edx + 0x10u);
    s5 = ext_sub<PC>(s5, e.r64f(ecx + 0x80u));
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    s0 = ext_mul<PC>(s0, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    s0 = ext_add<PC>(s0, s3);
    s1 = ext_mul<PC>(s1, s2);
    s0 = ext_add<PC>(s0, s1);
    s1 = 0.0;
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_40671c;
    s1 = e.r64f(edx);
    s1 = ext_sub<PC>(s1, e.r64f(esi));
    s2 = e.r64f(edx + 0x8u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x8u));
    s3 = e.r64f(edx + 0x10u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x10u));
    s4 = e.r64f(esi);
    s4 = ext_sub<PC>(s4, e.r64f(ecx + 0x70u));
    s5 = e.r64f(esi + 0x8u);
    s5 = ext_sub<PC>(s5, e.r64f(ecx + 0x78u));
    s6 = e.r64f(esi + 0x10u);
    s6 = ext_sub<PC>(s6, e.r64f(ecx + 0x80u));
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
    if (cf) goto L_40671e;
    eax = edi + edi * 2;
    s0 = e.r64f(ecx + eax * 8 + 0x8u);
    eax = ecx + eax * 8 + 0x8u;
    s0 = ext_sub<PC>(s0, e.r64f(edx));
    s1 = e.r64f(eax + 0x8u);
    s1 = ext_sub<PC>(s1, e.r64f(edx + 0x8u));
    s2 = e.r64f(eax + 0x10u);
    s2 = ext_sub<PC>(s2, e.r64f(edx + 0x10u));
    s3 = e.r64f(esi);
    s3 = ext_sub<PC>(s3, e.r64f(edx));
    s4 = e.r64f(esi + 0x8u);
    s4 = ext_sub<PC>(s4, e.r64f(edx + 0x8u));
    s5 = e.r64f(esi + 0x10u);
    s5 = ext_sub<PC>(s5, e.r64f(edx + 0x10u));
    s6 = s4;
    s6 = ext_mul<PC>(s6, s2);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s1);
    s6 = ext_sub<PC>(s6, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    s6 = ext_mul<PC>(s6, s0);
    { Extended T = s6; s6 = s2; s2 = T; }
    s6 = ext_mul<PC>(s6, s3);
    s2 = ext_sub<PC>(s2, s6);
    { Extended T = s5; s5 = s1; s1 = T; }
    s3 = ext_mul<PC>(s3, s5);
    s0 = ext_mul<PC>(s0, s4);
    s0 = ext_sub<PC>(s3, s0);
    s3 = e.r64f(esi);
    s3 = ext_sub<PC>(s3, e.r64f(edx));
    s4 = e.r64f(esi + 0x8u);
    s4 = ext_sub<PC>(s4, e.r64f(edx + 0x8u));
    s5 = e.r64f(esi + 0x10u);
    s5 = ext_sub<PC>(s5, e.r64f(edx + 0x10u));
    s6 = s4;
    s6 = ext_mul<PC>(s6, s0);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    s6 = ext_mul<PC>(s6, s1);
    { Extended T = s6; s6 = s0; s0 = T; }
    s6 = ext_mul<PC>(s6, s3);
    s0 = ext_sub<PC>(s0, s6);
    { Extended T = s5; s5 = s2; s2 = T; }
    s3 = ext_mul<PC>(s3, s5);
    s1 = ext_mul<PC>(s1, s4);
    s1 = ext_sub<PC>(s3, s1);
    s3 = e.r64f(edx);
    s3 = ext_sub<PC>(s3, e.r64f(ecx + 0x70u));
    s4 = e.r64f(edx + 0x8u);
    s4 = ext_sub<PC>(s4, e.r64f(ecx + 0x78u));
    s5 = e.r64f(edx + 0x10u);
    s5 = ext_sub<PC>(s5, e.r64f(ecx + 0x80u));
    { Extended T = s5; s5 = s4; s4 = T; }
    s0 = ext_mul<PC>(s0, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    s2 = ext_mul<PC>(s2, s4);
    { Extended T = s3; s3 = s0; s0 = T; }
    s2 = ext_add<PC>(s2, s3);
    { Extended T = s2; s2 = s0; s0 = T; }
    s1 = ext_mul<PC>(s1, s2);
    s0 = ext_add<PC>(s0, s1);
    s1 = 0.0;
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_40671e;
    s0 = e.r64f(edx);
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    e.w64f(ecx + 0x8u, s0);
    s0 = e.r64f(edx + 0x8u);
    e.w64f(ecx + 0x10u, s0);
    s0 = e.r64f(edx + 0x10u);
    e.w64f(ecx + 0x18u, s0);
    s0 = e.r64f(esi);
    e.w64f(ecx + 0x20u, s0);
    s0 = e.r64f(esi + 0x8u);
    e.w64f(ecx + 0x28u, s0);
    s0 = e.r64f(esi + 0x10u);
    e.w64f(ecx + 0x30u, s0);
    e.w32(ecx + 0x68u, 0x2u);
    s0 = e.r64f(ecx + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(ecx + 0x20u));
    s1 = e.r64f(ecx + 0x10u);
    s1 = ext_sub<PC>(s1, e.r64f(ecx + 0x28u));
    s2 = e.r64f(ecx + 0x18u);
    s2 = ext_sub<PC>(s2, e.r64f(ecx + 0x30u));
    s3 = e.r64f(ecx + 0x8u);
    s3 = ext_sub<PC>(s3, e.r64f(ecx + 0x70u));
    s4 = e.r64f(ecx + 0x10u);
    s4 = ext_sub<PC>(s4, e.r64f(ecx + 0x78u));
    s5 = e.r64f(ecx + 0x18u);
    s5 = ext_sub<PC>(s5, e.r64f(ecx + 0x80u));
    s6 = e.r64f(ecx + 0x20u);
    s6 = ext_sub<PC>(s6, e.r64f(ecx + 0x8u));
    e.sw64f(esp + 0x8u, s6);
    s6 = e.r64f(ecx + 0x28u);
    s6 = ext_sub<PC>(s6, e.r64f(ecx + 0x10u));
    e.sw64f(esp + 0x10u, s6);
    s7 = e.r64f(ecx + 0x30u);
    s7 = ext_sub<PC>(s7, e.r64f(ecx + 0x18u));
    e.sw64f(esp + 0x18u, s7);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s5);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s4);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x20u, s6);
    s6 = e.sr64f(esp + 0x18u);
    s6 = ext_mul<PC>(s6, s3);
    s7 = e.sr64f(esp + 0x8u);
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s7; s7 = s6; s6 = T; }
    s5 = ext_sub<PC>(s7, s5);
    s4 = ext_mul<PC>(s4, s6);
    s6 = e.sr64f(esp + 0x10u);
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
    s6 = e.sr64f(esp + 0x20u);
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_sub<PC>(s6, s2);
    s1 = ext_mul<PC>(s1, s5);
    s0 = ext_mul<PC>(s0, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    s0 = ext_sub<PC>(s3, s0);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.w64f(ecx + 0x88u, s2);
    e.w64f(ecx + 0x90u, s1);
    e.w64f(ecx + 0x98u, s0);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x38u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_40671c:;
L_40671e:;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x38u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xc34cf0 BSP_expand_node_matrices_00c34cf0: 185 lenh exe, ret 0x8
template <int PC, class E> CallRet l_c34cf0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0;
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0xcu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    { u32 A = ebx, B = (u32)(0x4u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_c34edd;
    eax = e.sr32(esp + 0xcu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ebx - 0x4u;
    { u32 A = esi; u32 R = A >> 2; esi = R; }
    eax = (u32)(eax + 0x58u);
    esi = (u32)(esi + 0x1u);
    edx = ebp + 0x8u;
    edi = esi * 4;
L_c34d27:;
    ecx = e.r32(edx - 0x8u);
    s0 = ld(e.rf(ecx + 0x8u));
    ecx = (u32)(ecx + 0x8u);
    e.wf(eax - 0x58u, st32(s0));
    s0 = ld(e.rf(ecx + 0x4u));
    e.wf(eax - 0x54u, st32(s0));
    s0 = ld(e.rf(ecx + 0x8u));
    e.wf(eax - 0x50u, st32(s0));
    e.w32(eax - 0x4cu, x0.u[0]);
    s0 = ld(e.rf(ecx + 0xcu));
    e.wf(eax - 0x48u, st32(s0));
    s0 = ld(e.rf(ecx + 0x10u));
    e.wf(eax - 0x44u, st32(s0));
    s0 = ld(e.rf(ecx + 0x14u));
    e.wf(eax - 0x40u, st32(s0));
    e.w32(eax - 0x3cu, x0.u[0]);
    s0 = ld(e.rf(ecx + 0x18u));
    e.wf(eax - 0x38u, st32(s0));
    s0 = ld(e.rf(ecx + 0x1cu));
    e.wf(eax - 0x34u, st32(s0));
    s0 = ld(e.rf(ecx + 0x20u));
    e.wf(eax - 0x30u, st32(s0));
    e.w32(eax - 0x2cu, x0.u[0]);
    s0 = ld(e.rf(ecx + 0x24u));
    e.wf(eax - 0x28u, st32(s0));
    s0 = ld(e.rf(ecx + 0x28u));
    e.wf(eax - 0x24u, st32(s0));
    s0 = ld(e.rf(ecx + 0x2cu));
    ecx = e.r32(edx - 0x4u);
    e.wf(eax - 0x20u, st32(s0));
    e.w32(eax - 0x1cu, x1.u[0]);
    s0 = ld(e.rf(ecx + 0x8u));
    ecx = (u32)(ecx + 0x8u);
    e.wf(eax - 0x18u, st32(s0));
    s0 = ld(e.rf(ecx + 0x4u));
    e.wf(eax - 0x14u, st32(s0));
    s0 = ld(e.rf(ecx + 0x8u));
    e.wf(eax - 0x10u, st32(s0));
    e.w32(eax - 0xcu, x0.u[0]);
    s0 = ld(e.rf(ecx + 0xcu));
    e.wf(eax - 0x8u, st32(s0));
    s0 = ld(e.rf(ecx + 0x10u));
    e.wf(eax - 0x4u, st32(s0));
    s0 = ld(e.rf(ecx + 0x14u));
    e.wf(eax, st32(s0));
    e.w32(eax + 0x4u, x0.u[0]);
    s0 = ld(e.rf(ecx + 0x18u));
    e.wf(eax + 0x8u, st32(s0));
    s0 = ld(e.rf(ecx + 0x1cu));
    e.wf(eax + 0xcu, st32(s0));
    s0 = ld(e.rf(ecx + 0x20u));
    e.wf(eax + 0x10u, st32(s0));
    e.w32(eax + 0x14u, x0.u[0]);
    s0 = ld(e.rf(ecx + 0x24u));
    e.wf(eax + 0x18u, st32(s0));
    s0 = ld(e.rf(ecx + 0x28u));
    e.wf(eax + 0x1cu, st32(s0));
    s0 = ld(e.rf(ecx + 0x2cu));
    ecx = e.r32(edx);
    e.wf(eax + 0x20u, st32(s0));
    e.w32(eax + 0x24u, x1.u[0]);
    s0 = ld(e.rf(ecx + 0x8u));
    ecx = (u32)(ecx + 0x8u);
    e.wf(eax + 0x28u, st32(s0));
    s0 = ld(e.rf(ecx + 0x4u));
    e.wf(eax + 0x2cu, st32(s0));
    s0 = ld(e.rf(ecx + 0x8u));
    e.wf(eax + 0x30u, st32(s0));
    e.w32(eax + 0x34u, x0.u[0]);
    s0 = ld(e.rf(ecx + 0xcu));
    e.wf(eax + 0x38u, st32(s0));
    s0 = ld(e.rf(ecx + 0x10u));
    e.wf(eax + 0x3cu, st32(s0));
    s0 = ld(e.rf(ecx + 0x14u));
    e.wf(eax + 0x40u, st32(s0));
    e.w32(eax + 0x44u, x0.u[0]);
    s0 = ld(e.rf(ecx + 0x18u));
    e.wf(eax + 0x48u, st32(s0));
    s0 = ld(e.rf(ecx + 0x1cu));
    e.wf(eax + 0x4cu, st32(s0));
    s0 = ld(e.rf(ecx + 0x20u));
    e.wf(eax + 0x50u, st32(s0));
    e.w32(eax + 0x54u, x0.u[0]);
    s0 = ld(e.rf(ecx + 0x24u));
    eax = (u32)(eax + 0x100u);
    e.wf(eax - 0xa8u, st32(s0));
    edx = (u32)(edx + 0x10u);
    s0 = ld(e.rf(ecx + 0x28u));
    e.wf(eax - 0xa4u, st32(s0));
    s0 = ld(e.rf(ecx + 0x2cu));
    ecx = e.r32(edx - 0xcu);
    e.wf(eax - 0xa0u, st32(s0));
    e.w32(eax - 0x9cu, x1.u[0]);
    s0 = ld(e.rf(ecx + 0x8u));
    ecx = (u32)(ecx + 0x8u);
    { u32 A = esi, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; esi = R; (void)R; }
    e.wf(eax - 0x98u, st32(s0));
    s0 = ld(e.rf(ecx + 0x4u));
    e.wf(eax - 0x94u, st32(s0));
    s0 = ld(e.rf(ecx + 0x8u));
    e.wf(eax - 0x90u, st32(s0));
    e.w32(eax - 0x8cu, x0.u[0]);
    s0 = ld(e.rf(ecx + 0xcu));
    e.wf(eax - 0x88u, st32(s0));
    s0 = ld(e.rf(ecx + 0x10u));
    e.wf(eax - 0x84u, st32(s0));
    s0 = ld(e.rf(ecx + 0x14u));
    e.wf(eax - 0x80u, st32(s0));
    e.w32(eax - 0x7cu, x0.u[0]);
    s0 = ld(e.rf(ecx + 0x18u));
    e.wf(eax - 0x78u, st32(s0));
    s0 = ld(e.rf(ecx + 0x1cu));
    e.wf(eax - 0x74u, st32(s0));
    s0 = ld(e.rf(ecx + 0x20u));
    e.wf(eax - 0x70u, st32(s0));
    e.w32(eax - 0x6cu, x0.u[0]);
    s0 = ld(e.rf(ecx + 0x24u));
    e.wf(eax - 0x68u, st32(s0));
    s0 = ld(e.rf(ecx + 0x28u));
    e.wf(eax - 0x64u, st32(s0));
    s0 = ld(e.rf(ecx + 0x2cu));
    e.wf(eax - 0x60u, st32(s0));
    e.w32(eax - 0x5cu, x1.u[0]);
    if (!zf) { e.tick(); goto L_c34d27; }
    esi = e.sr32(esp); esp += 4;
L_c34edd:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_c34f5d;
    ecx = e.sr32(esp + 0xcu);
    eax = edi;
    { u32 A = eax; u32 R = A << 6; eax = R; }
    eax = eax + ecx + 0x18u;
    edi = edi;
L_c34ef0:;
    ecx = e.r32(ebp + edi * 4);
    s0 = ld(e.rf(ecx + 0x8u));
    ecx = (u32)(ecx + 0x8u);
    e.wf(eax - 0x18u, st32(s0));
    edi = (u32)(edi + 0x1u);
    s0 = ld(e.rf(ecx + 0x4u));
    eax = (u32)(eax + 0x40u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.wf(eax - 0x54u, st32(s0));
    s0 = ld(e.rf(ecx + 0x8u));
    e.w32(eax - 0x4cu, x0.u[0]);
    e.wf(eax - 0x50u, st32(s0));
    s0 = ld(e.rf(ecx + 0xcu));
    e.wf(eax - 0x48u, st32(s0));
    s0 = ld(e.rf(ecx + 0x10u));
    e.wf(eax - 0x44u, st32(s0));
    s0 = ld(e.rf(ecx + 0x14u));
    e.wf(eax - 0x40u, st32(s0));
    e.w32(eax - 0x3cu, x0.u[0]);
    s0 = ld(e.rf(ecx + 0x18u));
    e.wf(eax - 0x38u, st32(s0));
    s0 = ld(e.rf(ecx + 0x1cu));
    e.wf(eax - 0x34u, st32(s0));
    s0 = ld(e.rf(ecx + 0x20u));
    e.wf(eax - 0x30u, st32(s0));
    e.w32(eax - 0x2cu, x0.u[0]);
    s0 = ld(e.rf(ecx + 0x24u));
    e.wf(eax - 0x28u, st32(s0));
    s0 = ld(e.rf(ecx + 0x28u));
    e.wf(eax - 0x24u, st32(s0));
    s0 = ld(e.rf(ecx + 0x2cu));
    e.wf(eax - 0x20u, st32(s0));
    e.w32(eax - 0x1cu, x1.u[0]);
    if ((sf!=of)) { e.tick(); goto L_c34ef0; }
L_c34f5d:;
    edi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

}  // namespace dp
