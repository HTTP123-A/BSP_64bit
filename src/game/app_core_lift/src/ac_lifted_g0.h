#pragma once
// SINH TU DONG boi tools\fxlift.py - khong sua tay
#include "ac_lift.h"
namespace ac {

// 0x42e630 BSP_SpatialIndex_GetSingleton: 48 lenh exe, ret 0x0
template <int PC, class E> CallRet l_42e630(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc5eb28u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    eax = e.r32(0xf8a0d8u);
    esp = (u32)(esp - 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_42e6cf;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x42e657u); CallRet r = e.call(0x415350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x42e657u, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonLifetime_GetManager
    esi = e.r32(eax + 0x10u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x4u, 0xce37fcu);
    e.sw32(esp + 0x8u, esi);
    if (zf) goto L_42e675;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x42e671u); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0x42e671u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0x1u));
L_42e675:;
    e.sw32(esp + 0x14u, 0x0u);
    { u32 A = e.r32(0xf8a0d8u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_42e6ba;
    { u32 V = 0x16018u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x42e690u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x42e690u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_42e6a0;
    ecx = eax;
    { e.retslot(esp - 4, 0x42e69eu); CallRet r = e.call(0x42d450u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x42e69eu, 0); eax = r.eax; edx = r.edx; }   // BSP_SpatialIndex_Construct
    goto L_42e6a2;
L_42e6a0:;
    eax = 0u;
L_42e6a2:;
    e.w32(0xf8a0d8u, eax);
    { e.retslot(esp - 4, 0x42e6acu); CallRet r = e.call(0x415350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x42e6acu, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonLifetime_GetManager
    ecx = e.r32(0xf8a0d8u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x42e6bau); CallRet r = e.call(0xbd0c30u, ecx, A, 1, RET_EAX, edx); e.popchk(0x42e6bau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SingletonLifetime_Register
L_42e6ba:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_42e6c9;
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0xffffffffu));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x42e6c9u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0x42e6c9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_42e6c9:;
    eax = e.r32(0xf8a0d8u);
    esi = e.sr32(esp); esp += 4;
L_42e6cf:;
    ecx = e.sr32(esp + 0x8u);
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x745be0 BSP_LandFort_FrameUpdate: 239 lenh exe, ret 0x4
template <int PC, class E> CallRet l_745be0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    u16 cw = PC == PC24 ? 0x007F : 0x027F;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    s0 = ld(e.srf(esp + 0x8u));
    { u32 V = 0xc87178u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x80u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    esi = ecx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x745c0eu); CallRet r = e.call(0x956600u, ecx, A, 1, RET_EAX, edx); e.popchk(0x745c0eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_UnitInstance_UpdateTimers
    s0 = ld(e.srf(esp + 0xa0u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x72cu;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x745c24u); CallRet r = e.call(0x809c10u, ecx, A, 1, RET_EAX, edx); e.popchk(0x745c24u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_UnitRepairZoneSlot_Update
    edi = e.r32(esi + 0x740u);
    ebx = esi + 0x740u;
    eax = edi;
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = eax, B = (u32)(0xe186ecu); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_745f1e;
    s0 = ld(e.rf(esi + 0x748u));
    s1 = ld(e.srf(esp + 0xa0u));
    s2 = s1;
    s0 = xsub<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.srf(esp + 0x10u));
    e.wf(esi + 0x748u, st32(s1));
    s2 = ld(e.rf(esi + 0x750u));
    s0 = xadd<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.wf(esi + 0x750u, st32(s1));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_745c8e;
    ecx = edi;
    { e.retslot(esp - 4, 0x745c81u); CallRet r = e.call(0x867b10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x745c81u, 0); eax = r.eax; edx = r.edx; }   // BSP_PointEffect_StopChildren
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.w8(edi + 0x9u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x745c8eu); CallRet r = e.call(0x484620u, ecx, A, 1, RET_EAX, edx); e.popchk(0x745c8eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_EffectReference_AdoptWithoutRetain
L_745c8e:;
    { u8 A = e.r8(esi + 0x5du), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_745f1e;
    edi = e.r32(esi + 0x538u);
    x1 = X{{e.r32(edi + 0x170u), 0u, 0u, 0u}};
    x0 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_745f1e;
    x1 = X{{e.r32(esi + 0x750u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_745f1e;
    ecx = e.r32(0xe188a8u);
    eax = e.r32(ecx + 0x1fe4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_745cdc;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_745f1e;
L_745cdc:;
    x0 = X{{e.r32(esi + 0x36cu), 0u, 0u, 0u}};
    s0 = ld(e.rf(esi + 0x370u));
    e.swf(esp + 0x14u, st32(s0));
    e.sw32(esp + 0x10u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x10u));
    e.sw32(esp + 0x1cu, x0.u[0]);
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x14u)));
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    edx = esp + 0x1cu;
    ecx = esp + 0x14u;
    s0 = xdiv<PC>(s0, ld(e.srf(esp + 0x1cu)));
    e.sw32(esp + 0x14u, x0.u[0]);
    e.swf(esp + 0x1cu, st32(s0));
    { e.retslot(esp - 4, 0x745d25u); CallRet r = e.call(0x415510u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x745d25u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_MinFloatByRef
    s1 = ld(e.rf(edi + 0x170u));
    s1 = xmul<PC>(s1, e.r64f(0xd7a358u));
    esp = (u32)(esp - 0x8u);
    ecx = 0u;
    s0 = xmul<PC>(s0, s1);
    e.swf(esp + 0x1cu, st32(s0));
    s0 = 1.0;
    e.swf(esp + 0x4u, st32(s0));
    s0 = 0.0;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x745d4cu); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x745d4cu, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    s1 = ld(e.srf(esp + 0x14u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_745f1e;
    eax = e.r32(esi + 0x538u);
    ecx = eax + 0x150u;
    edi = 0u;
    { e.retslot(esp - 4, 0x745d75u); CallRet r = e.call(0x4b52f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x745d75u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = 0u;
    ebx = eax;
    { e.retslot(esp - 4, 0x745d7eu); CallRet r = e.call(0xbd2fc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x745d7eu, 0); eax = r.eax; edx = r.edx; }   // BSP_RandomThreads_NextU32
    edx = 0u;
    if (!div32(eax, edx, ebx)) return e.trap(0x745d80u);
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    eax = e.r32(esi + 0x538u);
    ebp = e.r32(esi + 0x4a4u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = eax + 0x150u;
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
    e.sw32(esp + 0x5cu, x0.u[0]);
    e.sw32(esp + 0x60u, x0.u[0]);
    e.sw32(esp + 0x64u, x0.u[0]);
    e.sw32(esp + 0x68u, x0.u[0]);
    e.sw32(esp + 0x6cu, x1.u[0]);
    ebx = edx;
    edx = esp + 0x30u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x745e10u); CallRet r = e.call(0x744020u, ecx, A, 1, RET_EAX, edx); e.popchk(0x745e10u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp;
    e.sw32(esp + 0x28u, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x745e1du); CallRet r = e.call(0x440490u, ecx, A, 1, RET_EAX, edx); e.popchk(0x745e1du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = ebp;
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x745e28u); CallRet r = e.call(0x8687c0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x745e28u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_PointEffect_CreateWithParentMatrix
    ebp = e.r32(eax);
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0x745e33u); CallRet r = e.call(0x440a30u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x745e33u, 0); eax = r.eax; edx = r.edx; }   // BSP_RefPtrSlot_Release
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_745e3b;
    e.w8(ebp + 0x9u, 0x1u);
L_745e3b:;
    eax = e.r32(esi + 0x538u);
    { u32 A = e.r32(eax + 0x2cu), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_745e99;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0x2cu)));
    s0 = 0.0;
    esp = (u32)(esp - 0x8u);
    e.sw32(esp + 0x4u, x0.u[0]);
    e.swf(esp, st32(s0));
    ecx = 0u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x745e60u); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x745e60u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.sw16(esp + 0x10u, cw);
    eax = (u32)e.sr16(esp + 0x10u);
    eax = (u32)(eax | 0xc00u);
    e.sw32(esp + 0x14u, eax);
    eax = e.r32(esi + 0x538u);
    cw = e.sr16(esp + 0x14u);
    edx = e.r32(eax + 0x28u);
    e.sw64(esp + 0x14u, (u64)fist64rc(s0, cw));
    edi = e.sr32(esp + 0x14u);
    ecx = edi + edi * 2;
    eax = edx + ecx * 4;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    cw = e.sr16(esp + 0x14u);
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x745e99u); CallRet r = e.call(0x745130u, ecx, A, 1, RET_EAX, edx); e.popchk(0x745e99u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LandFort_SetEffectAnchor
L_745e99:;
    s0 = ld(e.rf(esi + 0x750u));
    esp = (u32)(esp - 0x8u);
    e.sw64f(esp + 0x24u, s0);
    ecx = 0u;
    s0 = ld(e.rf(0xce5380u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xce3850u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x745ec0u); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x745ec0u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    s0 = xsub<PC>(e.sr64f(esp + 0x1cu), s0);
    x0 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    edx = esp + 0x1cu;
    ecx = esp + 0x14u;
    e.swf(esp + 0x1cu, st32(s0));
    e.sw32(esp + 0x14u, x0.u[0]);
    { e.retslot(esp - 4, 0x745ee3u); CallRet r = e.call(0x415510u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x745ee3u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_MinFloatByRef
    e.wf(esi + 0x750u, st32(s0));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x6cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x745ef4u); CallRet r = e.call(0x744870u, ecx, A, 2, RET_EAX, edx); e.popchk(0x745ef4u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SessionMessage_LANDFORT_EFFECT_Construct
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0xa4u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x745f0bu); CallRet r = e.call(0x77c2a0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x745f0bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Session_RouteMessage
    e.sw32(esp + 0x98u, 0xffffffffu);
    e.sw32(esp + 0x64u, 0xce4974u);
L_745f1e:;
    edi = e.r32(esi + 0x744u);
    ebx = esi + 0x744u;
    ecx = edi;
    { u32 A = ecx; u32 R = (u32)(0u - A); cf = A != 0; ecx = R; }
    ecx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = ecx, B = (u32)(0xe186ecu); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_745f85;
    s0 = ld(e.rf(esi + 0x748u));
    s1 = ld(e.srf(esp + 0xa0u));
    s2 = s1;
    s0 = xsub<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.srf(esp + 0x10u));
    e.wf(esi + 0x748u, st32(s1));
    s2 = ld(e.rf(esi + 0x750u));
    s0 = xadd<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.wf(esi + 0x750u, st32(s1));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_745f85;
    ecx = edi;
    { e.retslot(esp - 4, 0x745f78u); CallRet r = e.call(0x867b10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x745f78u, 0); eax = r.eax; edx = r.edx; }   // BSP_PointEffect_StopChildren
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.w8(edi + 0x9u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x745f85u); CallRet r = e.call(0x484620u, ecx, A, 1, RET_EAX, edx); e.popchk(0x745f85u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_EffectReference_AdoptWithoutRetain
L_745f85:;
    ecx = e.sr32(esp + 0x90u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x68f030 BSP_AwardTracker_LoadHintDefinitions: 1813 lenh exe, ret 0x18
template <int PC, class E> CallRet l_68f030(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc7e5b7u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x1fcu);
    eax = 0u;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.sw32(esp + 0x4u, eax);
    ecx = esp + 0x1d8u;
    e.sw32(esp + 0x208u, eax);
    { e.retslot(esp - 4, 0x68f067u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f067u, 0); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x208u, 0x1u);
    { e.retslot(esp - 4, 0x68f078u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f078u, 0); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1dcu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x218u;
    e.sw8(esp + 0x210u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68f099u); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68f099u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    edx = esp + 0x1d8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x214u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68f0adu); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); e.popchk(0x68f0adu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_690aa5;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    esi = (u32)(esi + 0x30u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x64u, esi);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
L_68f0c0:;
    { u32 V = 0xcf16bcu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68f0d3u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68f0d3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x214u, 0x3u);
    { e.retslot(esp - 4, 0x68f0e2u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f0e2u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    edi = 0u;
    esi = eax;
    e.sw32(esp + 0x74u, edi);
    e.sw32(esp + 0x78u, edi);
    edx = eax + 0x1u;
L_68f0f1:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_68f0f1; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x7cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68f108u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68f108u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebx = e.sr32(esp + 0x78u);
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x74u);
    if (zf) goto L_68f122;
    ecx = ebp + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68f11fu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68f11fu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_68f122:;
    edi = e.sr32(esp + 0x68u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_68f12f;
    { e.retslot(esp - 4, 0x68f12fu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f12fu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_68f12f:;
    edx = esp + 0x74u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68f13bu); CallRet r = e.call(0x5fd0c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x68f13bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    esi = eax;
    e.sw32(esp + 0x1d8u, esi);
    if (!zf) goto L_68f14d;
    { e.retslot(esp - 4, 0x68f14du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f14du, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_68f14d:;
    { u32 A = esi, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1d4u, edi);
    if (zf) goto L_68f186;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_68f166;
    eax = e.r32(esi + 0xcu);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    goto L_68f179;
L_68f166:;
    { u32 A = e.r32(esi + 0xcu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68f17d;
    eax = e.r32(esi + 0x10u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68f176u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0x68f176u, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
L_68f179:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf!=of)) goto L_68f186;
L_68f17d:;
    eax = esp + 0x1d4u;
    goto L_68f19e;
L_68f186:;
    ecx = e.r32(edi + 0x4u);
    e.sw32(esp + 0x1e0u, ecx);
    e.sw32(esp + 0x1dcu, edi);
    eax = esp + 0x1dcu;
L_68f19e:;
    ecx = e.r32(eax);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edx = e.r32(eax + 0x4u);
    e.sw32(esp + 0x94u, edx);
    if (zf) goto L_68f1b2;
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68f1b7;
L_68f1b2:;
    { e.retslot(esp - 4, 0x68f1b7u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f1b7u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_68f1b7:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_68f1ce;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68f1c7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68f1c7u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68f1ceu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68f1ceu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_68f1ce:;
    ecx = esp + 0x14u;
    e.sw8(esp + 0x214u, 0x2u);
    { e.retslot(esp - 4, 0x68f1dfu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f1dfu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x98u;
    { e.retslot(esp - 4, 0x68f1ebu); CallRet r = e.call(0x5fd650u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f1ebu, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0xcea510u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x58u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    e.sw8(esp + 0x21cu, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68f206u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68f206u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x214u, 0x5u);
    { e.retslot(esp - 4, 0x68f215u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f215u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_68f222;
    ebx = 0xce3a0cu;
    ebp = 0u;
    goto L_68f251;
L_68f222:;
    { u32 V = 0xcea510u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68f235u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68f235u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x1u));
    ecx = eax;
    e.sw8(esp + 0x214u, 0x6u);
    { e.retslot(esp - 4, 0x68f249u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f249u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebx = eax;
    ebp = 0u;
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68f265;
L_68f251:;
    eax = ebx;
    edx = eax + 0x1u;
L_68f256:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_68f256; }
    eax = (u32)(eax - edx);
    esi = eax;
    goto L_68f267;
L_68f265:;
    esi = 0u;
L_68f267:;
    eax = e.sr32(esp + 0x98u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68f2fa;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_68f2a8;
    ecx = e.sr32(esp + 0x9cu);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68f298;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68f291u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68f291u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68f298u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68f298u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_68f298:;
    e.sw32(esp + 0x9cu, ebp);
    e.sw32(esp + 0x98u, ebp);
    goto L_68f310;
L_68f2a8:;
    edi = esi + 0x1u;
    { e.retslot(esp - 4, 0x68f2b0u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f2b0u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68f2bau); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68f2bau, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    edi = eax;
    eax = e.sr32(esp + 0x9cu);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68f2e1;
    ecx = e.sr32(esp + 0x98u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68f2dau); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68f2dau, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68f2e1u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68f2e1u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_68f2e1:;
    e.sw32(esp + 0x98u, esi);
    e.sw32(esp + 0x9cu, edi);
    e.w8(esi + edi, 0x0u);
    eax = e.sr32(esp + 0x98u);
L_68f2fa:;
    ecx = e.sr32(esp + 0x9cu);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68f310;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68f30du); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68f30du, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_68f310:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x214u, 0x5u);
    if (zf) goto L_68f330;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffffeu));
    ecx = esp + 0x14u;
    { e.retslot(esp - 4, 0x68f330u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f330u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_68f330:;
    ecx = esp + 0x54u;
    e.sw8(esp + 0x214u, 0x4u);
    { e.retslot(esp - 4, 0x68f341u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f341u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xcebb4cu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x58u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68f354u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68f354u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x214u, 0x7u);
    { e.retslot(esp - 4, 0x68f363u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f363u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_68f36e;
    ebx = 0xce3a0cu;
    goto L_68f39b;
L_68f36e:;
    { u32 V = 0xcebb4cu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68f381u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68f381u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x2u));
    ecx = eax;
    e.sw8(esp + 0x214u, 0x8u);
    { e.retslot(esp - 4, 0x68f395u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f395u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebx = eax;
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68f3af;
L_68f39b:;
    eax = ebx;
    edx = eax + 0x1u;
L_68f3a0:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_68f3a0; }
    eax = (u32)(eax - edx);
    esi = eax;
    goto L_68f3b1;
L_68f3af:;
    esi = 0u;
L_68f3b1:;
    eax = e.sr32(esp + 0xa8u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68f444;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_68f3f2;
    ecx = e.sr32(esp + 0xacu);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68f3e2;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68f3dbu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68f3dbu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68f3e2u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68f3e2u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_68f3e2:;
    e.sw32(esp + 0xacu, ebp);
    e.sw32(esp + 0xa8u, ebp);
    goto L_68f45a;
L_68f3f2:;
    edi = esi + 0x1u;
    { e.retslot(esp - 4, 0x68f3fau); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f3fau, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68f404u); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68f404u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    edi = eax;
    eax = e.sr32(esp + 0xacu);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68f42b;
    ecx = e.sr32(esp + 0xa8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68f424u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68f424u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68f42bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68f42bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_68f42b:;
    e.sw32(esp + 0xa8u, esi);
    e.sw32(esp + 0xacu, edi);
    e.w8(edi + esi, 0x0u);
    eax = e.sr32(esp + 0xa8u);
L_68f444:;
    ecx = e.sr32(esp + 0xacu);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68f45a;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68f457u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68f457u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_68f45a:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x214u, 0x7u);
    if (zf) goto L_68f47a;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffffdu));
    ecx = esp + 0x14u;
    { e.retslot(esp - 4, 0x68f47au); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f47au, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_68f47a:;
    ecx = esp + 0x54u;
    e.sw8(esp + 0x214u, 0x4u);
    { e.retslot(esp - 4, 0x68f48bu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f48bu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xcebb58u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68f49eu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68f49eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x214u, 0x9u);
    { e.retslot(esp - 4, 0x68f4adu); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f4adu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_68f4b8;
    ebx = 0xce3a0cu;
    goto L_68f4e5;
L_68f4b8:;
    { u32 V = 0xcebb58u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68f4cbu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68f4cbu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x4u));
    ecx = eax;
    e.sw8(esp + 0x214u, 0xau);
    { e.retslot(esp - 4, 0x68f4dfu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f4dfu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebx = eax;
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68f4ff;
L_68f4e5:;
    eax = ebx;
    edx = eax + 0x1u;
    ebx = ebx;
L_68f4f0:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_68f4f0; }
    eax = (u32)(eax - edx);
    esi = eax;
    goto L_68f501;
L_68f4ff:;
    esi = 0u;
L_68f501:;
    eax = e.sr32(esp + 0xb0u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68f594;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_68f542;
    ecx = e.sr32(esp + 0xb4u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68f532;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68f52bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68f52bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68f532u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68f532u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_68f532:;
    e.sw32(esp + 0xb4u, ebp);
    e.sw32(esp + 0xb0u, ebp);
    goto L_68f5aa;
L_68f542:;
    edi = esi + 0x1u;
    { e.retslot(esp - 4, 0x68f54au); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f54au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68f554u); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68f554u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    edi = eax;
    eax = e.sr32(esp + 0xb4u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68f57b;
    ecx = e.sr32(esp + 0xb0u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68f574u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68f574u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68f57bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68f57bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_68f57b:;
    e.sw32(esp + 0xb0u, esi);
    e.sw32(esp + 0xb4u, edi);
    e.w8(esi + edi, 0x0u);
    eax = e.sr32(esp + 0xb0u);
L_68f594:;
    ecx = e.sr32(esp + 0xb4u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68f5aa;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68f5a7u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68f5a7u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_68f5aa:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x4u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x214u, 0x9u);
    if (zf) goto L_68f5ca;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffffbu));
    ecx = esp + 0x14u;
    { e.retslot(esp - 4, 0x68f5cau); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f5cau, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_68f5ca:;
    ecx = esp + 0x54u;
    e.sw8(esp + 0x214u, 0x4u);
    { e.retslot(esp - 4, 0x68f5dbu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f5dbu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xcf7bccu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x58u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68f5eeu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68f5eeu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x214u, 0xbu);
    { e.retslot(esp - 4, 0x68f5fdu); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f5fdu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_68f608;
    ebx = 0xce3a0cu;
    goto L_68f635;
L_68f608:;
    { u32 V = 0xcf7bccu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68f61bu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68f61bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x8u));
    ecx = eax;
    e.sw8(esp + 0x214u, 0xcu);
    { e.retslot(esp - 4, 0x68f62fu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f62fu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebx = eax;
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68f64f;
L_68f635:;
    eax = ebx;
    edx = eax + 0x1u;
    ebx = ebx;
L_68f640:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_68f640; }
    eax = (u32)(eax - edx);
    esi = eax;
    goto L_68f651;
L_68f64f:;
    esi = 0u;
L_68f651:;
    eax = e.sr32(esp + 0xb8u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68f6e4;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_68f692;
    ecx = e.sr32(esp + 0xbcu);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68f682;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68f67bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68f67bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68f682u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68f682u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_68f682:;
    e.sw32(esp + 0xbcu, ebp);
    e.sw32(esp + 0xb8u, ebp);
    goto L_68f6fa;
L_68f692:;
    edi = esi + 0x1u;
    { e.retslot(esp - 4, 0x68f69au); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f69au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68f6a4u); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68f6a4u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    edi = eax;
    eax = e.sr32(esp + 0xbcu);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68f6cb;
    ecx = e.sr32(esp + 0xb8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68f6c4u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68f6c4u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68f6cbu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68f6cbu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_68f6cb:;
    e.sw32(esp + 0xb8u, esi);
    e.sw32(esp + 0xbcu, edi);
    e.w8(esi + edi, 0x0u);
    eax = e.sr32(esp + 0xb8u);
L_68f6e4:;
    ecx = e.sr32(esp + 0xbcu);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68f6fa;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68f6f7u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68f6f7u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_68f6fa:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x8u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x214u, 0xbu);
    if (zf) goto L_68f71a;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffff7u));
    ecx = esp + 0x14u;
    { e.retslot(esp - 4, 0x68f71au); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f71au, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_68f71a:;
    ecx = esp + 0x54u;
    e.sw8(esp + 0x214u, 0x4u);
    { e.retslot(esp - 4, 0x68f72bu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f72bu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xcf7bb8u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x58u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68f73eu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68f73eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x214u, 0xdu);
    { e.retslot(esp - 4, 0x68f74du); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f74du, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_68f758;
    ebx = 0xce3a0cu;
    goto L_68f785;
L_68f758:;
    { u32 V = 0xcf7bb8u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68f76bu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68f76bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x10u));
    ecx = eax;
    e.sw8(esp + 0x214u, 0xeu);
    { e.retslot(esp - 4, 0x68f77fu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f77fu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebx = eax;
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68f79f;
L_68f785:;
    eax = ebx;
    edx = eax + 0x1u;
    ebx = ebx;
L_68f790:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_68f790; }
    eax = (u32)(eax - edx);
    esi = eax;
    goto L_68f7a1;
L_68f79f:;
    esi = 0u;
L_68f7a1:;
    eax = e.sr32(esp + 0xc0u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68f834;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_68f7e2;
    ecx = e.sr32(esp + 0xc4u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68f7d2;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68f7cbu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68f7cbu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68f7d2u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68f7d2u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_68f7d2:;
    e.sw32(esp + 0xc4u, ebp);
    e.sw32(esp + 0xc0u, ebp);
    goto L_68f84a;
L_68f7e2:;
    edi = esi + 0x1u;
    { e.retslot(esp - 4, 0x68f7eau); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f7eau, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68f7f4u); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68f7f4u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    edi = eax;
    eax = e.sr32(esp + 0xc4u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68f81b;
    ecx = e.sr32(esp + 0xc0u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68f814u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68f814u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68f81bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68f81bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_68f81b:;
    e.sw32(esp + 0xc0u, esi);
    e.sw32(esp + 0xc4u, edi);
    e.w8(edi + esi, 0x0u);
    eax = e.sr32(esp + 0xc0u);
L_68f834:;
    ecx = e.sr32(esp + 0xc4u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68f84a;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68f847u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68f847u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_68f84a:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x10u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x214u, 0xdu);
    if (zf) goto L_68f86a;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xffffffefu));
    ecx = esp + 0x14u;
    { e.retslot(esp - 4, 0x68f86au); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f86au, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_68f86a:;
    ecx = esp + 0x54u;
    e.sw8(esp + 0x214u, 0x4u);
    { e.retslot(esp - 4, 0x68f87bu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f87bu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xcf7ba4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68f88eu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68f88eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x214u, 0xfu);
    { e.retslot(esp - 4, 0x68f89du); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f89du, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_68f8a8;
    ebx = 0xce3a0cu;
    goto L_68f8d5;
L_68f8a8:;
    { u32 V = 0xcf7ba4u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68f8bbu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68f8bbu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x20u));
    ecx = eax;
    e.sw8(esp + 0x214u, 0x10u);
    { e.retslot(esp - 4, 0x68f8cfu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f8cfu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebx = eax;
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68f8ef;
L_68f8d5:;
    eax = ebx;
    edx = eax + 0x1u;
    ebx = ebx;
L_68f8e0:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_68f8e0; }
    eax = (u32)(eax - edx);
    esi = eax;
    goto L_68f8f1;
L_68f8ef:;
    esi = 0u;
L_68f8f1:;
    eax = e.sr32(esp + 0xc8u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68f984;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_68f932;
    ecx = e.sr32(esp + 0xccu);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68f922;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68f91bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68f91bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68f922u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68f922u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_68f922:;
    e.sw32(esp + 0xccu, ebp);
    e.sw32(esp + 0xc8u, ebp);
    goto L_68f99a;
L_68f932:;
    edi = esi + 0x1u;
    { e.retslot(esp - 4, 0x68f93au); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f93au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68f944u); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68f944u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    edi = eax;
    eax = e.sr32(esp + 0xccu);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68f96b;
    ecx = e.sr32(esp + 0xc8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68f964u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68f964u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68f96bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68f96bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_68f96b:;
    e.sw32(esp + 0xc8u, esi);
    e.sw32(esp + 0xccu, edi);
    e.w8(esi + edi, 0x0u);
    eax = e.sr32(esp + 0xc8u);
L_68f984:;
    ecx = e.sr32(esp + 0xccu);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68f99a;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68f997u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68f997u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_68f99a:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x20u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x214u, 0xfu);
    if (zf) goto L_68f9ba;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xffffffdfu));
    ecx = esp + 0x14u;
    { e.retslot(esp - 4, 0x68f9bau); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f9bau, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_68f9ba:;
    ecx = esp + 0x54u;
    e.sw8(esp + 0x214u, 0x4u);
    { e.retslot(esp - 4, 0x68f9cbu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f9cbu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xcf7b94u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x58u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68f9deu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68f9deu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x214u, 0x11u);
    { e.retslot(esp - 4, 0x68f9edu); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68f9edu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_68f9f8;
    ebx = 0xce3a0cu;
    goto L_68fa25;
L_68f9f8:;
    { u32 V = 0xcf7b94u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68fa0bu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68fa0bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x40u));
    ecx = eax;
    e.sw8(esp + 0x214u, 0x12u);
    { e.retslot(esp - 4, 0x68fa1fu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68fa1fu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebx = eax;
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68fa3f;
L_68fa25:;
    eax = ebx;
    edx = eax + 0x1u;
    ebx = ebx;
L_68fa30:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_68fa30; }
    eax = (u32)(eax - edx);
    esi = eax;
    goto L_68fa41;
L_68fa3f:;
    esi = 0u;
L_68fa41:;
    eax = e.sr32(esp + 0xd0u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68fad4;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_68fa82;
    ecx = e.sr32(esp + 0xd4u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68fa72;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68fa6bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68fa6bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68fa72u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68fa72u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_68fa72:;
    e.sw32(esp + 0xd4u, ebp);
    e.sw32(esp + 0xd0u, ebp);
    goto L_68faea;
L_68fa82:;
    edi = esi + 0x1u;
    { e.retslot(esp - 4, 0x68fa8au); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68fa8au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68fa94u); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68fa94u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    edi = eax;
    eax = e.sr32(esp + 0xd4u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68fabb;
    ecx = e.sr32(esp + 0xd0u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68fab4u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68fab4u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68fabbu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68fabbu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_68fabb:;
    e.sw32(esp + 0xd0u, esi);
    e.sw32(esp + 0xd4u, edi);
    e.w8(edi + esi, 0x0u);
    eax = e.sr32(esp + 0xd0u);
L_68fad4:;
    ecx = e.sr32(esp + 0xd4u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68faea;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68fae7u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68fae7u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_68faea:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x40u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ebp = 0x11u;
    e.sw32(esp + 0x214u, ebp);
    if (zf) goto L_68fb0b;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xffffffbfu));
    ecx = esp + 0x14u;
    { e.retslot(esp - 4, 0x68fb0bu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68fb0bu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_68fb0b:;
    ecx = esp + 0x54u;
    e.sw8(esp + 0x214u, 0x4u);
    { e.retslot(esp - 4, 0x68fb1cu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68fb1cu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xcf7b80u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x58u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68fb2fu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68fb2fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x214u, 0x13u);
    { e.retslot(esp - 4, 0x68fb3eu); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68fb3eu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_68fb4b;
    ebx = 0xce3a0cu;
    edi = 0u;
    goto L_68fb7d;
L_68fb4b:;
    { u32 V = 0xcf7b80u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68fb5eu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68fb5eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x80u));
    ecx = eax;
    e.sw8(esp + 0x214u, 0x14u);
    { e.retslot(esp - 4, 0x68fb75u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68fb75u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebx = eax;
    edi = 0u;
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68fb91;
L_68fb7d:;
    eax = ebx;
    edx = eax + 0x1u;
L_68fb82:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_68fb82; }
    eax = (u32)(eax - edx);
    esi = eax;
    goto L_68fb93;
L_68fb91:;
    esi = 0u;
L_68fb93:;
    eax = e.sr32(esp + 0xd8u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68fc28;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_68fbd4;
    ecx = e.sr32(esp + 0xdcu);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68fbc4;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68fbbdu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68fbbdu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68fbc4u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68fbc4u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_68fbc4:;
    e.sw32(esp + 0xdcu, edi);
    e.sw32(esp + 0xd8u, edi);
    goto L_68fc3e;
L_68fbd4:;
    edi = esi + 0x1u;
    { e.retslot(esp - 4, 0x68fbdcu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68fbdcu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68fbe6u); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68fbe6u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    edi = eax;
    eax = e.sr32(esp + 0xdcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_68fc0d;
    ecx = e.sr32(esp + 0xd8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68fc06u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68fc06u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68fc0du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68fc0du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_68fc0d:;
    e.sw32(esp + 0xdcu, edi);
    e.sw32(esp + 0xd8u, esi);
    e.w8(esi + edi, 0x0u);
    eax = e.sr32(esp + 0xd8u);
    edi = 0u;
L_68fc28:;
    ecx = e.sr32(esp + 0xdcu);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68fc3e;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68fc3bu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68fc3bu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_68fc3e:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x80u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x214u, 0x13u);
    if (zf) goto L_68fc61;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xffffff7fu));
    ecx = esp + 0x14u;
    { e.retslot(esp - 4, 0x68fc61u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68fc61u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_68fc61:;
    ecx = esp + 0x54u;
    e.sw8(esp + 0x214u, 0x4u);
    { e.retslot(esp - 4, 0x68fc72u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68fc72u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xcf7b6cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68fc85u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68fc85u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x214u, 0x15u);
    { e.retslot(esp - 4, 0x68fc94u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68fc94u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_68fc9f;
    ebx = 0xce3a0cu;
    goto L_68fccf;
L_68fc9f:;
    { u32 V = 0xcf7b6cu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68fcb2u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68fcb2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x100u));
    ecx = eax;
    e.sw8(esp + 0x214u, 0x16u);
    { e.retslot(esp - 4, 0x68fcc9u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68fcc9u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebx = eax;
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68fce3;
L_68fccf:;
    eax = ebx;
    edx = eax + 0x1u;
L_68fcd4:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_68fcd4; }
    eax = (u32)(eax - edx);
    esi = eax;
    goto L_68fce5;
L_68fce3:;
    esi = 0u;
L_68fce5:;
    eax = e.sr32(esp + 0xe0u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68fd7a;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_68fd26;
    ecx = e.sr32(esp + 0xe4u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68fd16;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68fd0fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68fd0fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68fd16u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68fd16u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_68fd16:;
    e.sw32(esp + 0xe4u, edi);
    e.sw32(esp + 0xe0u, edi);
    goto L_68fd90;
L_68fd26:;
    edi = esi + 0x1u;
    { e.retslot(esp - 4, 0x68fd2eu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68fd2eu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68fd38u); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68fd38u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    edi = eax;
    eax = e.sr32(esp + 0xe4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_68fd5f;
    ecx = e.sr32(esp + 0xe0u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68fd58u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68fd58u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68fd5fu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68fd5fu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_68fd5f:;
    e.sw32(esp + 0xe4u, edi);
    e.sw32(esp + 0xe0u, esi);
    e.w8(esi + edi, 0x0u);
    eax = e.sr32(esp + 0xe0u);
    edi = 0u;
L_68fd7a:;
    ecx = e.sr32(esp + 0xe4u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68fd90;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68fd8du); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68fd8du, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_68fd90:;
    esi = e.sr32(esp + 0x10u);
    { u32 A = esi, B = (u32)(0x100u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x214u, 0x15u);
    if (zf) goto L_68fdba;
    esi = (u32)(esi & 0xfffffeffu);
    ecx = esp + 0x14u;
    e.sw32(esp + 0x10u, esi);
    { e.retslot(esp - 4, 0x68fdbau); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68fdbau, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_68fdba:;
    ecx = esp + 0x54u;
    e.sw8(esp + 0x214u, 0x4u);
    { e.retslot(esp - 4, 0x68fdcbu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68fdcbu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xcf7b60u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x58u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68fddeu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68fddeu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x214u, 0x17u);
    { e.retslot(esp - 4, 0x68fdedu); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68fdedu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_68fdfb;
    e.sw8(esp + 0x1acu, 0x0u);
    goto L_68fe2e;
L_68fdfb:;
    { u32 V = 0xcf7b60u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68fe0eu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68fe0eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    esi = (u32)(esi | 0x200u);
    ecx = eax;
    e.sw8(esp + 0x214u, 0x18u);
    e.sw32(esp + 0x10u, esi);
    { e.retslot(esp - 4, 0x68fe27u); CallRet r = e.call(0xb66250u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68fe27u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetBoolean
    e.sw8(esp + 0x1acu, (u8)eax);
L_68fe2e:;
    { u32 A = esi, B = (u32)(0x200u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x214u, 0x17u);
    if (zf) goto L_68fe54;
    esi = (u32)(esi & 0xfffffdffu);
    ecx = esp + 0x14u;
    e.sw32(esp + 0x10u, esi);
    { e.retslot(esp - 4, 0x68fe54u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68fe54u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_68fe54:;
    ecx = esp + 0x54u;
    e.sw8(esp + 0x214u, 0x4u);
    { e.retslot(esp - 4, 0x68fe65u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68fe65u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    edx = (edx & 0xFFFFFF00u) | (u8)(e.sr8(esp + 0x230u));
    { u32 V = 0xcf7b54u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x58u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    e.sw8(esp + 0xf0u, (u8)edx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68fe86u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68fe86u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x214u, 0x19u);
    { e.retslot(esp - 4, 0x68fe95u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68fe95u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_68fea0;
    ebx = 0xcf7b48u;
    goto L_68fed2;
L_68fea0:;
    { u32 V = 0xcf7b54u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68feb3u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68feb3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    esi = (u32)(esi | 0x400u);
    ecx = eax;
    e.sw8(esp + 0x214u, 0x1au);
    e.sw32(esp + 0x10u, esi);
    { e.retslot(esp - 4, 0x68feccu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68feccu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebx = eax;
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68fee6;
L_68fed2:;
    eax = ebx;
    edx = eax + 0x1u;
L_68fed7:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_68fed7; }
    eax = (u32)(eax - edx);
    esi = eax;
    goto L_68fee8;
L_68fee6:;
    esi = 0u;
L_68fee8:;
    eax = e.sr32(esp + 0x1b0u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68ff7d;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_68ff29;
    ecx = e.sr32(esp + 0x1b4u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68ff19;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68ff12u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68ff12u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68ff19u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68ff19u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_68ff19:;
    e.sw32(esp + 0x1b4u, edi);
    e.sw32(esp + 0x1b0u, edi);
    goto L_68ff93;
L_68ff29:;
    edi = esi + 0x1u;
    { e.retslot(esp - 4, 0x68ff31u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68ff31u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68ff3bu); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68ff3bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    edi = eax;
    eax = e.sr32(esp + 0x1b4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_68ff62;
    ecx = e.sr32(esp + 0x1b0u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68ff5bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68ff5bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68ff62u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68ff62u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_68ff62:;
    e.sw32(esp + 0x1b4u, edi);
    e.sw32(esp + 0x1b0u, esi);
    e.w8(edi + esi, 0x0u);
    eax = e.sr32(esp + 0x1b0u);
    edi = 0u;
L_68ff7d:;
    ecx = e.sr32(esp + 0x1b4u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68ff93;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68ff90u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68ff90u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_68ff93:;
    esi = e.sr32(esp + 0x10u);
    { u32 A = esi, B = (u32)(0x400u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x214u, 0x19u);
    if (zf) goto L_68ffbd;
    esi = (u32)(esi & 0xfffffbffu);
    ecx = esp + 0x14u;
    e.sw32(esp + 0x10u, esi);
    { e.retslot(esp - 4, 0x68ffbdu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68ffbdu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_68ffbd:;
    ecx = esp + 0x54u;
    e.sw8(esp + 0x214u, 0x4u);
    { e.retslot(esp - 4, 0x68ffceu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68ffceu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xcf7b38u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x58u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68ffe1u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68ffe1u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x214u, 0x1bu);
    { e.retslot(esp - 4, 0x68fff0u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68fff0u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_68fffd;
    e.sw32(esp + 0x1b8u, edi);
    goto L_690030;
L_68fffd:;
    { u32 V = 0xcf7b38u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x690010u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x690010u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    esi = (u32)(esi | 0x800u);
    ecx = eax;
    e.sw8(esp + 0x214u, 0x1cu);
    e.sw32(esp + 0x10u, esi);
    { e.retslot(esp - 4, 0x690029u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x690029u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    e.sw32(esp + 0x1b8u, eax);
L_690030:;
    { u32 A = esi, B = (u32)(0x800u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x214u, 0x1bu);
    if (zf) goto L_690056;
    esi = (u32)(esi & 0xfffff7ffu);
    ecx = esp + 0x14u;
    e.sw32(esp + 0x10u, esi);
    { e.retslot(esp - 4, 0x690056u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x690056u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_690056:;
    ecx = esp + 0x54u;
    e.sw8(esp + 0x214u, 0x4u);
    { e.retslot(esp - 4, 0x690067u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x690067u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xcf7b2cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x69007au); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x69007au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x214u, 0x1du);
    { e.retslot(esp - 4, 0x690089u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x690089u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_69009a;
    e.sw32(esp + 0x1bcu, 0xcu);
    goto L_6900cd;
L_69009a:;
    { u32 V = 0xcf7b2cu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6900adu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6900adu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    esi = (u32)(esi | 0x1000u);
    ecx = eax;
    e.sw8(esp + 0x214u, 0x1eu);
    e.sw32(esp + 0x10u, esi);
    { e.retslot(esp - 4, 0x6900c6u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6900c6u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    e.sw32(esp + 0x1bcu, eax);
L_6900cd:;
    { u32 A = esi, B = (u32)(0x1000u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x214u, 0x1du);
    if (zf) goto L_6900f3;
    esi = (u32)(esi & 0xffffefffu);
    ecx = esp + 0x14u;
    e.sw32(esp + 0x10u, esi);
    { e.retslot(esp - 4, 0x6900f3u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6900f3u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_6900f3:;
    ecx = esp + 0x54u;
    e.sw8(esp + 0x214u, 0x4u);
    { e.retslot(esp - 4, 0x690104u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x690104u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xce4780u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x58u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x690117u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x690117u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x214u, 0x1fu);
    { e.retslot(esp - 4, 0x690126u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x690126u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_690131;
    ebx = 0xcf7b10u;
    goto L_690163;
L_690131:;
    { u32 V = 0xce4780u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x690144u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x690144u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    esi = (u32)(esi | 0x2000u);
    ecx = eax;
    e.sw8(esp + 0x214u, 0x20u);
    e.sw32(esp + 0x10u, esi);
    { e.retslot(esp - 4, 0x69015du); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x69015du, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebx = eax;
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_690177;
L_690163:;
    eax = ebx;
    edx = eax + 0x1u;
L_690168:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_690168; }
    eax = (u32)(eax - edx);
    esi = eax;
    goto L_690179;
L_690177:;
    esi = 0u;
L_690179:;
    eax = e.sr32(esp + 0xa0u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_69020e;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6901ba;
    ecx = e.sr32(esp + 0xa4u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6901aa;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6901a3u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x6901a3u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6901aau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x6901aau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6901aa:;
    e.sw32(esp + 0xa4u, edi);
    e.sw32(esp + 0xa0u, edi);
    goto L_690224;
L_6901ba:;
    edi = esi + 0x1u;
    { e.retslot(esp - 4, 0x6901c2u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6901c2u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6901ccu); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6901ccu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    edi = eax;
    eax = e.sr32(esp + 0xa4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6901f3;
    ecx = e.sr32(esp + 0xa0u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6901ecu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x6901ecu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6901f3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x6901f3u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6901f3:;
    e.sw32(esp + 0xa4u, edi);
    e.sw32(esp + 0xa0u, esi);
    e.w8(esi + edi, 0x0u);
    eax = e.sr32(esp + 0xa0u);
    edi = 0u;
L_69020e:;
    ecx = e.sr32(esp + 0xa4u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_690224;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x690221u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x690221u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_690224:;
    esi = e.sr32(esp + 0x10u);
    { u32 A = esi, B = (u32)(0x2000u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x214u, 0x1fu);
    if (zf) goto L_69024e;
    esi = (u32)(esi & 0xffffdfffu);
    ecx = esp + 0x14u;
    e.sw32(esp + 0x10u, esi);
    { e.retslot(esp - 4, 0x69024eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x69024eu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_69024e:;
    ecx = esp + 0x54u;
    e.sw8(esp + 0x214u, 0x4u);
    { e.retslot(esp - 4, 0x69025fu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x69025fu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xcf50f4u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x58u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x690272u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x690272u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x214u, 0x21u);
    { e.retslot(esp - 4, 0x690281u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x690281u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_69028f;
    e.sw8(esp + 0x1adu, 0x0u);
    goto L_6902c2;
L_69028f:;
    { u32 V = 0xcf50f4u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6902a2u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6902a2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    esi = (u32)(esi | 0x4000u);
    ecx = eax;
    e.sw8(esp + 0x214u, 0x22u);
    e.sw32(esp + 0x10u, esi);
    { e.retslot(esp - 4, 0x6902bbu); CallRet r = e.call(0xb66250u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6902bbu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetBoolean
    e.sw8(esp + 0x1adu, (u8)eax);
L_6902c2:;
    { u32 A = esi, B = (u32)(0x4000u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x214u, 0x21u);
    if (zf) goto L_6902e8;
    esi = (u32)(esi & 0xffffbfffu);
    ecx = esp + 0x14u;
    e.sw32(esp + 0x10u, esi);
    { e.retslot(esp - 4, 0x6902e8u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6902e8u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_6902e8:;
    ecx = esp + 0x54u;
    e.sw8(esp + 0x214u, 0x4u);
    { e.retslot(esp - 4, 0x6902f9u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6902f9u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xcf7b00u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x69030cu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x69030cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x214u, 0x23u);
    { e.retslot(esp - 4, 0x69031bu); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x69031bu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_690329;
    e.sw8(esp + 0x1aeu, 0x0u);
    goto L_69035c;
L_690329:;
    { u32 V = 0xcf7b00u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x69033cu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x69033cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    esi = (u32)(esi | 0x8000u);
    ecx = eax;
    e.sw8(esp + 0x214u, 0x24u);
    e.sw32(esp + 0x10u, esi);
    { e.retslot(esp - 4, 0x690355u); CallRet r = e.call(0xb66250u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x690355u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetBoolean
    e.sw8(esp + 0x1aeu, (u8)eax);
L_69035c:;
    { u32 A = esi, B = (u32)(0x8000u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x214u, 0x23u);
    if (zf) goto L_690382;
    esi = (u32)(esi & 0xffff7fffu);
    ecx = esp + 0x14u;
    e.sw32(esp + 0x10u, esi);
    { e.retslot(esp - 4, 0x690382u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x690382u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_690382:;
    ecx = esp + 0x54u;
    e.sw8(esp + 0x214u, 0x4u);
    { e.retslot(esp - 4, 0x690393u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x690393u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = e.sr8(esp + 0x1aeu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_690410;
    { u32 A = e.sr32(esp + 0xa0u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6903ef;
    { e.retslot(esp - 4, 0x6903abu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6903abu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x12u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6903b6u); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6903b6u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    esi = eax;
    eax = e.sr32(esp + 0xa4u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6903dd;
    ecx = e.sr32(esp + 0xa0u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6903d6u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x6903d6u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6903ddu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x6903ddu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6903dd:;
    e.sw32(esp + 0xa4u, esi);
    e.sw32(esp + 0xa0u, ebp);
    e.w8(esi + 0x11u, 0x0u);
L_6903ef:;
    eax = e.sr32(esp + 0xa4u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_690410;
    ecx = e.sr32(esp + 0xa0u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf7aecu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x69040du); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x69040du, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_690410:;
    { u32 V = 0xcf7adcu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x690423u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x690423u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x214u, 0x25u);
    { e.retslot(esp - 4, 0x690432u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x690432u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x14u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    e.sw8(esp + 0x214u, 0x4u);
    { e.retslot(esp - 4, 0x690448u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x690448u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_690944;
    { u32 V = 0xcf7adcu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x690463u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x690463u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x54u;
    e.sw8(esp + 0x214u, 0x26u);
    { e.retslot(esp - 4, 0x690474u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x690474u, 0); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x7cu;
    e.sw8(esp + 0x214u, 0x27u);
    { e.retslot(esp - 4, 0x690485u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x690485u, 0); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x7cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x58u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x21cu, 0x28u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6904a0u); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6904a0u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    eax = esp + 0x54u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6904aeu); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); e.popchk(0x6904aeu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_69090f;
    ecx = esp + 0xecu;
    e.sw32(esp + 0x90u, ecx);
L_6904c4:;
    eax = 0u;
    e.sw32(esp + 0x3cu, eax);
    e.sw32(esp + 0x40u, eax);
    e.sw32(esp + 0x44u, eax);
    e.sw32(esp + 0x48u, eax);
    e.sw32(esp + 0x4cu, eax);
    e.sw32(esp + 0x50u, eax);
    { u32 V = 0xcea510u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1c4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x84u;
    e.sw8(esp + 0x21cu, 0x29u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6904ffu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6904ffu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x214u, 0x2au);
    { e.retslot(esp - 4, 0x69050eu); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x69050eu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_690519;
    ebp = 0xce3a0cu;
    goto L_69054f;
L_690519:;
    { u32 V = 0xcea510u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1fcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x84u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x690532u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x690532u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x10000u));
    ecx = eax;
    e.sw8(esp + 0x214u, 0x2bu);
    { e.retslot(esp - 4, 0x690549u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x690549u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebp = eax;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_690563;
L_69054f:;
    eax = ebp;
    edx = eax + 0x1u;
L_690554:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_690554; }
    eax = (u32)(eax - edx);
    esi = eax;
    goto L_690565;
L_690563:;
    esi = 0u;
L_690565:;
    eax = e.sr32(esp + 0x3cu);
    ebx = 0u;
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6905db;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_690598;
    ecx = e.sr32(esp + 0x40u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_69058e;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x690587u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x690587u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x69058eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x69058eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_69058e:;
    e.sw32(esp + 0x40u, ebx);
    e.sw32(esp + 0x3cu, ebx);
    goto L_6905ee;
L_690598:;
    edi = esi + 0x1u;
    { e.retslot(esp - 4, 0x6905a0u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6905a0u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6905aau); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6905aau, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    edi = eax;
    eax = e.sr32(esp + 0x40u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6905cb;
    ecx = e.sr32(esp + 0x3cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6905c4u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x6905c4u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6905cbu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x6905cbu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6905cb:;
    e.sw32(esp + 0x3cu, esi);
    e.sw32(esp + 0x40u, edi);
    e.w8(esi + edi, 0x0u);
    eax = e.sr32(esp + 0x3cu);
L_6905db:;
    ecx = e.sr32(esp + 0x40u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6905ee;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6905ebu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x6905ebu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6905ee:;
    { u32 A = e.sr32(esp + 0x10u), B = (u32)(0x10000u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x214u, 0x2au);
    if (zf) goto L_690617;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffeffffu));
    ecx = esp + 0x1f8u;
    { e.retslot(esp - 4, 0x690617u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x690617u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_690617:;
    ecx = esp + 0x1c0u;
    e.sw8(esp + 0x214u, 0x29u);
    { e.retslot(esp - 4, 0x69062bu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x69062bu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xcebb4cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1fcu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x84u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x690644u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x690644u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x214u, 0x2cu);
    { e.retslot(esp - 4, 0x690653u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x690653u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_69065e;
    ebp = 0xce3a0cu;
    goto L_690694;
L_69065e:;
    { u32 V = 0xcebb4cu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1c4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x84u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x690677u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x690677u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x20000u));
    ecx = eax;
    e.sw8(esp + 0x214u, 0x2du);
    { e.retslot(esp - 4, 0x69068eu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x69068eu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebp = eax;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6906af;
L_690694:;
    eax = ebp;
    edx = eax + 0x1u;
L_6906a0:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6906a0; }
    eax = (u32)(eax - edx);
    esi = eax;
    goto L_6906b1;
L_6906af:;
    esi = 0u;
L_6906b1:;
    eax = e.sr32(esp + 0x44u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_690725;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6906e2;
    ecx = e.sr32(esp + 0x48u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6906d8;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6906d1u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x6906d1u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6906d8u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x6906d8u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6906d8:;
    e.sw32(esp + 0x48u, ebx);
    e.sw32(esp + 0x44u, ebx);
    goto L_690738;
L_6906e2:;
    edi = esi + 0x1u;
    { e.retslot(esp - 4, 0x6906eau); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6906eau, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6906f4u); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6906f4u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    edi = eax;
    eax = e.sr32(esp + 0x48u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_690715;
    ecx = e.sr32(esp + 0x44u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x69070eu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x69070eu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x690715u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x690715u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_690715:;
    e.sw32(esp + 0x44u, esi);
    e.sw32(esp + 0x48u, edi);
    e.w8(esi + edi, 0x0u);
    eax = e.sr32(esp + 0x44u);
L_690725:;
    ecx = e.sr32(esp + 0x48u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_690738;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x690735u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x690735u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_690738:;
    { u32 A = e.sr32(esp + 0x10u), B = (u32)(0x20000u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x214u, 0x2cu);
    if (zf) goto L_690761;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffdffffu));
    ecx = esp + 0x1c0u;
    { e.retslot(esp - 4, 0x690761u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x690761u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_690761:;
    ecx = esp + 0x1f8u;
    e.sw8(esp + 0x214u, 0x29u);
    { e.retslot(esp - 4, 0x690775u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x690775u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xcebb58u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1fcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x84u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x69078eu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x69078eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x214u, 0x2eu);
    { e.retslot(esp - 4, 0x69079du); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x69079du, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6907a8;
    ebp = 0xce3a0cu;
    goto L_6907de;
L_6907a8:;
    { u32 V = 0xcebb58u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1c4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x84u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6907c1u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6907c1u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x40000u));
    ecx = eax;
    e.sw8(esp + 0x214u, 0x2fu);
    { e.retslot(esp - 4, 0x6907d8u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6907d8u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebp = eax;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6907f2;
L_6907de:;
    eax = ebp;
    edx = eax + 0x1u;
L_6907e3:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6907e3; }
    eax = (u32)(eax - edx);
    esi = eax;
    goto L_6907f4;
L_6907f2:;
    esi = 0u;
L_6907f4:;
    eax = e.sr32(esp + 0x4cu);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_690868;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_690825;
    ecx = e.sr32(esp + 0x50u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_69081b;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x690814u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x690814u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x69081bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x69081bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_69081b:;
    e.sw32(esp + 0x50u, ebx);
    e.sw32(esp + 0x4cu, ebx);
    goto L_69087b;
L_690825:;
    edi = esi + 0x1u;
    { e.retslot(esp - 4, 0x69082du); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x69082du, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x690837u); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0x690837u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    edi = eax;
    eax = e.sr32(esp + 0x50u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_690858;
    ecx = e.sr32(esp + 0x4cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x690851u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x690851u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x690858u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x690858u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_690858:;
    e.sw32(esp + 0x4cu, esi);
    e.sw32(esp + 0x50u, edi);
    e.w8(edi + esi, 0x0u);
    eax = e.sr32(esp + 0x4cu);
L_690868:;
    ecx = e.sr32(esp + 0x50u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_69087b;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x690878u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x690878u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_69087b:;
    { u32 A = e.sr32(esp + 0x10u), B = (u32)(0x40000u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x214u, 0x2eu);
    if (zf) goto L_6908a4;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffbffffu));
    ecx = esp + 0x1c0u;
    { e.retslot(esp - 4, 0x6908a4u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6908a4u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_6908a4:;
    ecx = esp + 0x1f8u;
    e.sw8(esp + 0x214u, 0x29u);
    { e.retslot(esp - 4, 0x6908b8u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6908b8u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    esi = e.sr32(esp + 0x90u);
    edx = esp + 0x3cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6908cbu); CallRet r = e.call(0x5fd6f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x6908cbu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_HintDefinition_Assign
    esi = (u32)(esi + 0x18u);
    ecx = esp + 0x3cu;
    e.sw32(esp + 0x90u, esi);
    e.sw8(esp + 0x214u, 0x28u);
    { e.retslot(esp - 4, 0x6908e6u); CallRet r = e.call(0x4c5720u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6908e6u, 0); eax = r.eax; edx = r.edx; }   // BSP_HintDefinitionRecord_Destruct
    eax = esp + 0x7cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6908f9u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6908f9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    edx = esp + 0x54u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x690907u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); e.popchk(0x690907u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_6904c4; }
L_69090f:;
    ecx = esp + 0x7cu;
    e.sw8(esp + 0x214u, 0x27u);
    { e.retslot(esp - 4, 0x690920u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x690920u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x54u;
    e.sw8(esp + 0x214u, 0x26u);
    { e.retslot(esp - 4, 0x690931u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x690931u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x14u;
    e.sw8(esp + 0x214u, 0x4u);
    { e.retslot(esp - 4, 0x690942u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x690942u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    goto L_690995;
L_690944:;
    eax = 0u;
    e.sw32(esp + 0x3cu, eax);
    e.sw32(esp + 0x40u, eax);
    e.sw32(esp + 0x44u, eax);
    e.sw32(esp + 0x48u, eax);
    e.sw32(esp + 0x4cu, eax);
    e.sw32(esp + 0x50u, eax);
    e.sw8(esp + 0x214u, 0x30u);
    esi = esp + 0xecu;
    edi = eax + 0x8u;
L_690970:;
    eax = esp + 0x3cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x69097cu); CallRet r = e.call(0x5fd6f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x69097cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_HintDefinition_Assign
    esi = (u32)(esi + 0x18u);
    { u32 A = edi, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; edi = R; (void)R; }
    if (!zf) { e.tick(); goto L_690970; }
    ecx = esp + 0x3cu;
    e.sw8(esp + 0x214u, 0x4u);
    { e.retslot(esp - 4, 0x690995u); CallRet r = e.call(0x4c5720u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x690995u, 0); eax = r.eax; edx = r.edx; }   // BSP_HintDefinitionRecord_Destruct
L_690995:;
    { u32 V = 0xcf16bcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1c4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6909abu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6909abu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x214u, 0x31u);
    { e.retslot(esp - 4, 0x6909bau); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6909bau, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebp = 0u;
    edi = eax;
    e.sw32(esp + 0x6cu, ebp);
    e.sw32(esp + 0x70u, ebp);
    edx = eax + 0x1u;
L_6909d0:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6909d0; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6909e7u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6909e7u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x70u);
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x6cu);
    if (zf) goto L_690a01;
    edx = ebx + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6909feu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x6909feu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_690a01:;
    eax = esp + 0x98u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x70u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x70u);
    e.sw8(esp + 0x21cu, 0x32u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x690a1fu); CallRet r = e.call(0x5ffb20u, ecx, A, 1, RET_EAX, edx); e.popchk(0x690a1fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x690a26u); CallRet r = e.call(0x5fdd90u, ecx, A, 1, RET_EAX, edx); e.popchk(0x690a26u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_HintDefinition_AssignFull
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x214u, 0x31u);
    if (zf) goto L_690a45;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x690a3eu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x690a3eu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x690a45u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x690a45u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_690a45:;
    ecx = esp + 0x1c0u;
    e.sw8(esp + 0x214u, 0x4u);
    { e.retslot(esp - 4, 0x690a59u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x690a59u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x98u;
    e.sw8(esp + 0x214u, 0x2u);
    { e.retslot(esp - 4, 0x690a6du); CallRet r = e.call(0x4c8f00u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x690a6du, 0); eax = r.eax; edx = r.edx; }   // BSP_HintDefinition_Destruct_004c8f00
    edx = esp + 0x28u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1e8u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x224u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x690a86u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); e.popchk(0x690a86u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    ecx = esp + 0x1e4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x220u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x690a9au); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); e.popchk(0x690a9au, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_68f0c0; }
    edi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
L_690aa5:;
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x208u, 0x1u);
    { e.retslot(esp - 4, 0x690ab6u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x690ab6u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x1d8u;
    e.sw8(esp + 0x208u, 0x0u);
    { e.retslot(esp - 4, 0x690acau); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x690acau, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x210u;
    e.sw32(esp + 0x208u, 0xffffffffu);
    { e.retslot(esp - 4, 0x690ae1u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x690ae1u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x200u);
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x208u);
    e.ret_esp(esp + 28u); return CallRet{eax, 0.0, edx};
}

// 0x4c0ef0 BSP_Singleton_Destroy_00f8753c: 44 lenh exe, ret 0x0
template <int PC, class E> CallRet l_4c0ef0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc64ec8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x8u);
    { u32 A = e.r32(0xf8753cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4c0f85;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x4c0f17u); CallRet r = e.call(0x415350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4c0f17u, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonLifetime_GetManager
    esi = e.r32(eax + 0x10u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x4u, 0xce37fcu);
    e.sw32(esp + 0x8u, esi);
    if (zf) goto L_4c0f35;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4c0f31u); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0x4c0f31u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0x1u));
L_4c0f35:;
    e.sw32(esp + 0x14u, 0x0u);
    { u32 A = e.r32(0xf8753cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4c0f75;
    { e.retslot(esp - 4, 0x4c0f4bu); CallRet r = e.call(0x415350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4c0f4bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonLifetime_GetManager
    ecx = e.r32(0xf8753cu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4c0f59u); CallRet r = e.call(0xbcfca0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4c0f59u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SingletonLifetime_Unregister
    ecx = e.r32(0xf8753cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_4c0f6b;
    edx = e.r32(ecx);
    eax = e.r32(edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4c0f6bu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x4c0f6bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_4c0f6b:;
    e.w32(0xf8753cu, 0x0u);
L_4c0f75:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_4c0f84;
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0xffffffffu));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4c0f84u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0x4c0f84u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_4c0f84:;
    esi = e.sr32(esp); esp += 4;
L_4c0f85:;
    ecx = e.sr32(esp + 0x8u);
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x4a6b90 BSP_ClassEntity37_SEntityInitBase_004a6b90: 1 lenh exe, ret 0x0
template <int PC, class E> CallRet l_4a6b90(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { e.ret_esp(esp + 4u); return e.call(0x48dbd0u, ecx, nullptr, 0, RET_EAX, edx); }   // jmp BSP_ClassEntity37_SEntityInitBase
}

// 0x687c00 BSP_Singleton_Destroy_00f8894c: 44 lenh exe, ret 0x0
template <int PC, class E> CallRet l_687c00(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc7da68u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x8u);
    { u32 A = e.r32(0xf8894cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_687c95;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x687c27u); CallRet r = e.call(0x415350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x687c27u, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonLifetime_GetManager
    esi = e.r32(eax + 0x10u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x4u, 0xce37fcu);
    e.sw32(esp + 0x8u, esi);
    if (zf) goto L_687c45;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x687c41u); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0x687c41u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0x1u));
L_687c45:;
    e.sw32(esp + 0x14u, 0x0u);
    { u32 A = e.r32(0xf8894cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_687c85;
    { e.retslot(esp - 4, 0x687c5bu); CallRet r = e.call(0x415350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x687c5bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonLifetime_GetManager
    ecx = e.r32(0xf8894cu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x687c69u); CallRet r = e.call(0xbcfca0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x687c69u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SingletonLifetime_Unregister
    ecx = e.r32(0xf8894cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_687c7b;
    edx = e.r32(ecx);
    eax = e.r32(edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x687c7bu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x687c7bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_687c7b:;
    e.w32(0xf8894cu, 0x0u);
L_687c85:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_687c94;
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0xffffffffu));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x687c94u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0x687c94u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_687c94:;
    esi = e.sr32(esp); esp += 4;
L_687c95:;
    ecx = e.sr32(esp + 0x8u);
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x4affe0 BSP_Soldier_SEntityInit: 36 lenh exe, ret 0x0
template <int PC, class E> CallRet l_4affe0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0x188u);
    { u32 A = e.r32(eax + 0x30u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.w32(esi + 0x190u, 0xffffffffu);
    ecx = (ecx & 0xFFFFFF00u) | (u8)((!(cf||zf)) ? 1 : 0);
    e.w8(esi + 0x18cu, (u8)ecx);
    ecx = esi;
    { e.retslot(esp - 4, 0x4b0007u); CallRet r = e.call(0x48dbd0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4b0007u, 0); eax = r.eax; edx = r.edx; }   // BSP_ClassEntity37_SEntityInitBase
    edx = e.r32(esi + 0x178u);
    eax = e.r32(edx + 0x160u);
    ecx = e.r32(eax + 0xcu);
    { e.retslot(esp - 4, 0x4b001bu); CallRet r = e.call(0xb6d980u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4b001bu, 0); edx = r.edx; eax = r.eax; }   // BSP_NativeTaggedB6_ReadDword38_00b6d980
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_4b0044;
    { e.retslot(esp - 4, 0x4b0024u); CallRet r = e.call(0x485520u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4b0024u, 0); eax = r.eax; edx = r.edx; }   // BSP_SoldierGlobals_GetSingleton
    s0 = ld(e.rf(eax + 0x4u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x178u);
    e.swf(esp, st32(s0));
    edx = e.r32(ecx + 0x160u);
    eax = e.r32(edx + 0xcu);
    ecx = e.r32(eax + 0x34u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4b0042u); CallRet r = e.call(0xb6dca0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4b0042u, 1); edx = r.edx; esp += 4; }   // BSP_Node_SetWord50
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_4b0044:;
    { e.retslot(esp - 4, 0x4b0049u); CallRet r = e.call(0x485520u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4b0049u, 0); eax = r.eax; edx = r.edx; }   // BSP_SoldierGlobals_GetSingleton
    s0 = ld(e.rf(eax + 0x4u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x178u);
    e.swf(esp, st32(s0));
    edx = e.r32(ecx + 0x160u);
    ecx = e.r32(edx + 0xcu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4b0064u); CallRet r = e.call(0xb6dca0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4b0064u, 1); edx = r.edx; esp += 4; }   // BSP_Node_SetWord50
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x568eb0 BSP_Singleton00F8894C_ClearBase: 3 lenh exe, ret 0x0
template <int PC, class E> CallRet l_568eb0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    e.w32(0xf8894cu, 0x0u);
    e.w32(ecx, 0xce3818u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x517ed0 BSP_FrontEndFrame_Register: 276 lenh exe, ret 0x0
template <int PC, class E> CallRet l_517ed0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc6a8bbu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x24u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ebx = 0u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x10u, esi);
    e.sw32(esp + 0x14u, ebx);
    { e.retslot(esp - 4, 0x517f03u); CallRet r = e.call(0x4f71d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x517f03u, 0); eax = r.eax; edx = r.edx; }   // BSP_FrontEndScreen_Register
    eax = 0u;
    edi = esi + 0xcu;
    e.w32(esi + 0x160u, 0x4u);
    e.sw32(esp + 0x18u, eax);
    e.sw32(esp + 0x1cu, edi);
    goto L_517f24;
L_517f20:;
    esi = e.sr32(esp + 0x10u);
L_517f24:;
    ecx = e.r32(esi + 0x160u);
    ecx = ecx * 0xdu;
    ecx = (u32)(ecx + eax);
    ebp = e.r32(ecx * 4 + 0xe08500u);
    esi = 0u;
    goto L_517f40;
L_517f40:;
    edx = e.sr32(esp + 0x10u);
    { u32 A = esi, B = (u32)(e.r32(edx + 0x160u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_517fb7;
    eax = 0u;
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_517fb7;
    e.sw32(esp + 0x20u, eax);
    e.sw32(esp + 0x24u, eax);
    eax = ebp;
    edx = eax + 0x1u;
L_517f60:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_517f60; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x517f77u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x517f77u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_517f91;
    ecx = e.sr32(esp + 0x20u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x517f8eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x517f8eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_517f91:;
    ebx = (u32)(ebx | 0x1u);
    e.sw32(esp + 0x3cu, 0x0u);
    e.sw32(esp + 0x14u, ebx);
    { e.retslot(esp - 4, 0x517fa5u); CallRet r = e.call(0x4c12b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x517fa5u, 0); eax = r.eax; edx = r.edx; }   // BSP_GuiManager_GetOrCreate
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x28u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x517fb5u); CallRet r = e.call(0xaa5840u, ecx, A, 3, RET_EAX, edx); e.popchk(0x517fb5u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_GuiManager_LoadPage
    goto L_517fb9;
L_517fb7:;
    eax = 0u;
L_517fb9:;
    { u8 A = (u8)ebx, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(edi, eax);
    e.sw32(esp + 0x3cu, 0xffffffffu);
    if (zf) goto L_517fea;
    ecx = e.sr32(esp + 0x24u);
    ebx = (u32)(ebx & 0xfffffffeu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_517fea;
    eax = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x517fe3u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x517fe3u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x517feau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x517feau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_517fea:;
    esi = (u32)(esi + 0x1u);
    edi = (u32)(edi + 0x34u);
    { u32 A = esi, B = (u32)(0x5u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_517f40; }
    eax = e.sr32(esp + 0x18u);
    edi = e.sr32(esp + 0x1cu);
    eax = (u32)(eax + 0x1u);
    edi = (u32)(edi + 0x4u);
    { u32 A = eax, B = (u32)(0xdu); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x18u, eax);
    e.sw32(esp + 0x1cu, edi);
    if ((sf!=of)) { e.tick(); goto L_517f20; }
    edi = e.sr32(esp + 0x10u);
    eax = 0u;
    ecx = 0u;
    edi = (u32)(edi + 0x110u);
    e.sw32(esp + 0x1cu, eax);
    e.sw32(esp + 0x18u, edi);
    edi = edi;
L_518030:;
    edx = e.sr32(esp + 0x10u);
    edx = e.r32(edx + 0x160u);
    eax = eax + edx * 2;
    ebp = e.r32(eax * 4 + 0xe08604u);
    esi = 0u;
    goto L_518050;
L_518050:;
    edx = e.sr32(esp + 0x10u);
    { u32 A = esi, B = (u32)(e.r32(edx + 0x160u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_5180c7;
    { u32 A = ebp, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5180c7;
    eax = ebp;
    e.sw32(esp + 0x20u, ecx);
    e.sw32(esp + 0x24u, ecx);
    edx = eax + 0x1u;
    ecx = ecx;
L_518070:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_518070; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x518087u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x518087u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_5180a1;
    ecx = e.sr32(esp + 0x20u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x51809eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x51809eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5180a1:;
    ebx = (u32)(ebx | 0x2u);
    e.sw32(esp + 0x3cu, 0x1u);
    e.sw32(esp + 0x14u, ebx);
    { e.retslot(esp - 4, 0x5180b5u); CallRet r = e.call(0x4c12b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x5180b5u, 0); eax = r.eax; edx = r.edx; }   // BSP_GuiManager_GetOrCreate
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x28u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5180c5u); CallRet r = e.call(0xaa5840u, ecx, A, 3, RET_EAX, edx); e.popchk(0x5180c5u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_GuiManager_LoadPage
    goto L_5180c9;
L_5180c7:;
    eax = 0u;
L_5180c9:;
    { u8 A = (u8)ebx, B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(edi, eax);
    e.sw32(esp + 0x3cu, 0xffffffffu);
    if (zf) goto L_5180fa;
    ecx = e.sr32(esp + 0x24u);
    ebx = (u32)(ebx & 0xfffffffdu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_5180fa;
    eax = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5180f3u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x5180f3u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5180fau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x5180fau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_5180fa:;
    esi = (u32)(esi + 0x1u);
    edi = (u32)(edi + 0x8u);
    ecx = 0u;
    { u32 A = esi, B = (u32)(0x5u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_518050; }
    eax = e.sr32(esp + 0x1cu);
    edi = e.sr32(esp + 0x18u);
    eax = (u32)(eax + 0x1u);
    edi = (u32)(edi + 0x4u);
    { u32 A = eax, B = (u32)(0x2u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x1cu, eax);
    e.sw32(esp + 0x18u, edi);
    if ((sf!=of)) { e.tick(); goto L_518030; }
    edi = e.sr32(esp + 0x10u);
    eax = 0u;
    edi = (u32)(edi + 0x138u);
    e.sw32(esp + 0x1cu, eax);
    e.sw32(esp + 0x18u, edi);
    goto L_518142;
L_518140:;
    ecx = 0u;
L_518142:;
    edx = e.sr32(esp + 0x10u);
    edx = e.r32(edx + 0x160u);
    eax = eax + edx * 2;
    ebp = e.r32(eax * 4 + 0xe0862cu);
    esi = 0u;
    goto L_518162;
L_518160:;
    ecx = 0u;
L_518162:;
    edx = e.sr32(esp + 0x10u);
    { u32 A = esi, B = (u32)(e.r32(edx + 0x160u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_5181d7;
    { u32 A = ebp, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5181d7;
    eax = ebp;
    e.sw32(esp + 0x28u, ecx);
    e.sw32(esp + 0x2cu, ecx);
    edx = eax + 0x1u;
L_518180:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_518180; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x518197u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x518197u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x2cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_5181b1;
    ecx = e.sr32(esp + 0x28u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5181aeu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x5181aeu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5181b1:;
    ebx = (u32)(ebx | 0x4u);
    e.sw32(esp + 0x3cu, 0x2u);
    e.sw32(esp + 0x14u, ebx);
    { e.retslot(esp - 4, 0x5181c5u); CallRet r = e.call(0x4c12b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x5181c5u, 0); eax = r.eax; edx = r.edx; }   // BSP_GuiManager_GetOrCreate
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x30u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5181d5u); CallRet r = e.call(0xaa5840u, ecx, A, 3, RET_EAX, edx); e.popchk(0x5181d5u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_GuiManager_LoadPage
    goto L_5181d9;
L_5181d7:;
    eax = 0u;
L_5181d9:;
    { u8 A = (u8)ebx, B = (u8)(0x4u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(edi, eax);
    e.sw32(esp + 0x3cu, 0xffffffffu);
    if (zf) goto L_51820a;
    ecx = e.sr32(esp + 0x2cu);
    ebx = (u32)(ebx & 0xfffffffbu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_51820a;
    eax = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x518203u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x518203u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x51820au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x51820au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_51820a:;
    esi = (u32)(esi + 0x1u);
    edi = (u32)(edi + 0x8u);
    { u32 A = esi, B = (u32)(0x5u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_518160; }
    eax = e.sr32(esp + 0x1cu);
    edi = e.sr32(esp + 0x18u);
    eax = (u32)(eax + 0x1u);
    edi = (u32)(edi + 0x4u);
    { u32 A = eax, B = (u32)(0x2u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x1cu, eax);
    e.sw32(esp + 0x18u, edi);
    if ((sf!=of)) { e.tick(); goto L_518140; }
    ecx = e.sr32(esp + 0x34u);
    edi = e.sr32(esp); esp += 4;
    ;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x68cc70 BSP_InGameInterface_Init: 840 lenh exe, ret 0x0
template <int PC, class E> CallRet l_68cc70(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc7e093u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0xcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ebx = 0u;
    { u32 V = 0x1bu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68cca4u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68cca4u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68ccc2;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf7a74u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68ccbfu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68ccbfu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_68ccc2:;
    ecx = e.r32(0xf8c26cu);
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x24u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68ccd6u); CallRet r = e.call(0xaf0060u, ecx, A, 1, RET_EAX, edx); e.popchk(0x68ccd6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TextureAtlas_Load
    ecx = e.sr32(esp + 0x14u);
    ebp = (u32)(ebp | 0xffffffffu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, ebp);
    if (zf) goto L_68ccfc;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68ccf5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68ccf5u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68ccfcu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68ccfcu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_68ccfc:;
    ecx = esi;
    e.w32(0xe198c4u, esi);
    { e.retslot(esp - 4, 0x68cd09u); CallRet r = e.call(0x683a90u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68cd09u, 0); edx = r.edx; }   // BSP_FrontEndManager_InitDefault
    { u32 V = 0x174u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68cd13u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68cd13u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0x1u);
    if (zf) goto L_68cd2f;
    ecx = eax;
    { e.retslot(esp - 4, 0x68cd2du); CallRet r = e.call(0x68bf60u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68cd2du, 0); edx = r.edx; eax = r.eax; }   // BSP_InGameHudRootScreen_Construct
    goto L_68cd31;
L_68cd2f:;
    eax = 0u;
L_68cd31:;
    e.w32(esi + 0x40u, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x20u, ebp);
    { e.retslot(esp - 4, 0x68cd41u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68cd41u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x34u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68cd48u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68cd48u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0x2u);
    if (zf) goto L_68cd64;
    ecx = eax;
    { e.retslot(esp - 4, 0x68cd62u); CallRet r = e.call(0x68a8a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68cd62u, 0); edx = r.edx; eax = r.eax; }   // BSP_HudCommonOverlayScreen_Construct
    goto L_68cd66;
L_68cd64:;
    eax = 0u;
L_68cd66:;
    e.w32(esi + 0x44u, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x20u, ebp);
    { e.retslot(esp - 4, 0x68cd76u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68cd76u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0xb0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68cd80u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68cd80u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0x3u);
    if (zf) goto L_68cd9c;
    ecx = eax;
    { e.retslot(esp - 4, 0x68cd9au); CallRet r = e.call(0x640c80u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68cd9au, 0); eax = r.eax; edx = r.edx; }   // BSP_HudMarkersScreen_Construct
    goto L_68cd9e;
L_68cd9c:;
    eax = 0u;
L_68cd9e:;
    e.w32(esi + 0x48u, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x20u, ebp);
    { e.retslot(esp - 4, 0x68cdaeu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68cdaeu, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x50u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68cdb5u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68cdb5u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0x4u);
    if (zf) goto L_68cdd1;
    ecx = eax;
    { e.retslot(esp - 4, 0x68cdcfu); CallRet r = e.call(0x51e950u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68cdcfu, 0); edx = r.edx; eax = r.eax; }   // BSP_HudBinocularsScreen_Construct
    goto L_68cdd3;
L_68cdd1:;
    eax = 0u;
L_68cdd3:;
    e.w32(esi + 0x4cu, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x20u, ebp);
    { e.retslot(esp - 4, 0x68cde3u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68cde3u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x114u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68cdedu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68cdedu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0x5u);
    if (zf) goto L_68ce09;
    ecx = eax;
    { e.retslot(esp - 4, 0x68ce07u); CallRet r = e.call(0x5472f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68ce07u, 0); edx = r.edx; eax = r.eax; }   // BSP_HudScreen2E_Construct
    goto L_68ce0b;
L_68ce09:;
    eax = 0u;
L_68ce0b:;
    e.w32(esi + 0x50u, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x20u, ebp);
    { e.retslot(esp - 4, 0x68ce1bu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68ce1bu, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x614u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68ce25u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68ce25u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0x6u);
    if (zf) goto L_68ce41;
    ecx = eax;
    { e.retslot(esp - 4, 0x68ce3fu); CallRet r = e.call(0x5aaef0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68ce3fu, 0); eax = r.eax; edx = r.edx; }   // BSP_InGameInterfaceScreen_Construct_005aaef0
    goto L_68ce43;
L_68ce41:;
    eax = 0u;
L_68ce43:;
    e.w32(esi + 0x54u, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x20u, ebp);
    { e.retslot(esp - 4, 0x68ce53u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68ce53u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x1b0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68ce5du); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68ce5du, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0x7u);
    if (zf) goto L_68ce79;
    ecx = eax;
    { e.retslot(esp - 4, 0x68ce77u); CallRet r = e.call(0x5c0810u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68ce77u, 0); eax = r.eax; edx = r.edx; }   // BSP_HudMinimapScreen_Construct
    goto L_68ce7b;
L_68ce79:;
    eax = 0u;
L_68ce7b:;
    e.w32(esi + 0x58u, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x20u, ebp);
    { e.retslot(esp - 4, 0x68ce8bu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68ce8bu, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x1acu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68ce95u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68ce95u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0x8u);
    if (zf) goto L_68ceb1;
    ecx = eax;
    { e.retslot(esp - 4, 0x68ceafu); CallRet r = e.call(0x538e30u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68ceafu, 0); eax = r.eax; edx = r.edx; }   // BSP_HudFormationScreen_Construct
    goto L_68ceb3;
L_68ceb1:;
    eax = 0u;
L_68ceb3:;
    e.w32(esi + 0x5cu, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x20u, ebp);
    { e.retslot(esp - 4, 0x68cec3u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68cec3u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x74u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68cecau); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68cecau, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0x9u);
    if (zf) goto L_68cee6;
    ecx = eax;
    { e.retslot(esp - 4, 0x68cee4u); CallRet r = e.call(0x5ee440u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68cee4u, 0); edx = r.edx; eax = r.eax; }   // BSP_HudObjectivesScreen_Construct
    goto L_68cee8;
L_68cee6:;
    eax = 0u;
L_68cee8:;
    e.w32(esi + 0x60u, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x20u, ebp);
    { e.retslot(esp - 4, 0x68cef8u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68cef8u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x90u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68cf02u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68cf02u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0xau);
    if (zf) goto L_68cf1e;
    ecx = eax;
    { e.retslot(esp - 4, 0x68cf1cu); CallRet r = e.call(0x5f9440u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68cf1cu, 0); edx = r.edx; eax = r.eax; }   // BSP_HudOrderScreen_Construct
    goto L_68cf20;
L_68cf1e:;
    eax = 0u;
L_68cf20:;
    e.w32(esi + 0x64u, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x20u, ebp);
    { e.retslot(esp - 4, 0x68cf30u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68cf30u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x194u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68cf3au); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68cf3au, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0xbu);
    if (zf) goto L_68cf56;
    ecx = eax;
    { e.retslot(esp - 4, 0x68cf54u); CallRet r = e.call(0x608e60u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68cf54u, 0); edx = r.edx; eax = r.eax; }   // BSP_HudPlaneScreen_Construct
    goto L_68cf58;
L_68cf56:;
    eax = 0u;
L_68cf58:;
    e.w32(esi + 0x68u, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x20u, ebp);
    { e.retslot(esp - 4, 0x68cf68u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68cf68u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x110u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68cf72u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68cf72u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0xcu);
    if (zf) goto L_68cf8e;
    ecx = eax;
    { e.retslot(esp - 4, 0x68cf8cu); CallRet r = e.call(0x606470u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68cf8cu, 0); eax = r.eax; edx = r.edx; }   // BSP_HudPlaneEffectsScreen_Construct
    goto L_68cf90;
L_68cf8e:;
    eax = 0u;
L_68cf90:;
    e.w32(esi + 0x6cu, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x24u, ebp);
    { e.retslot(esp - 4, 0x68cfa1u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68cfa1u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x30u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68cfa8u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68cfa8u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, edi);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, 0xdu);
    if (zf) goto L_68cfe8;
    ecx = edi;
    { e.retslot(esp - 4, 0x68cfc4u); CallRet r = e.call(0x4f7180u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68cfc4u, 0); edx = r.edx; eax = r.eax; }   // BSP_FrontEndScreen_Construct
    e.w32(edi + 0x8u, 0xce3cd4u);
    e.w32(edi + 0xcu, ebx);
    e.w32(edi + 0x10u, ebx);
    e.w32(edi + 0x14u, ebx);
    e.w8(edi + 0x18u, (u8)ebx);
    e.w32(edi, 0xcec590u);
    e.w32(edi + 0x8u, 0xcec578u);
    ecx = edi;
    goto L_68cfea;
L_68cfe8:;
    ecx = 0u;
L_68cfea:;
    e.w32(esi + 0x70u, ecx);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x24u, ebp);
    { e.retslot(esp - 4, 0x68cff8u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68cff8u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x2cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68cfffu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68cfffu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, 0xeu);
    if (zf) goto L_68d01b;
    ecx = eax;
    { e.retslot(esp - 4, 0x68d019u); CallRet r = e.call(0x60cae0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d019u, 0); edx = r.edx; eax = r.eax; }   // BSP_HudPlaneSpawnScreen_Construct
    goto L_68d01d;
L_68d01b:;
    eax = 0u;
L_68d01d:;
    e.w32(esi + 0x74u, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x24u, ebp);
    { e.retslot(esp - 4, 0x68d02du); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d02du, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x1b0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68d037u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68d037u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, 0xfu);
    if (zf) goto L_68d053;
    ecx = eax;
    { e.retslot(esp - 4, 0x68d051u); CallRet r = e.call(0x64b780u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d051u, 0); eax = r.eax; edx = r.edx; }   // Unknown_VtCF5E30_Construct_0064b780
    goto L_68d055;
L_68d053:;
    eax = 0u;
L_68d055:;
    e.w32(esi + 0x78u, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x24u, ebp);
    { e.retslot(esp - 4, 0x68d065u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d065u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x38u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68d06cu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68d06cu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, edi);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, 0x10u);
    if (zf) goto L_68d0c7;
    ecx = edi;
    { e.retslot(esp - 4, 0x68d088u); CallRet r = e.call(0x4f7180u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d088u, 0); edx = r.edx; eax = r.eax; }   // BSP_FrontEndScreen_Construct
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(edi + 0x8u, 0xce3cd4u);
    e.w32(edi + 0xcu, ebx);
    e.w32(edi + 0x10u, ebx);
    e.w32(edi + 0x14u, ebx);
    e.w8(edi + 0x18u, (u8)ebx);
    e.w32(edi, 0xcf7978u);
    e.w32(edi + 0x8u, 0xcf7960u);
    e.w32(edi + 0x1cu, ebx);
    e.w32(edi + 0x20u, ebx);
    e.w32(edi + 0x24u, x0.u[0]);
    e.w32(edi + 0x28u, x0.u[0]);
    e.w8(edi + 0x30u, (u8)ebx);
    e.w32(edi + 0x34u, x0.u[0]);
    ecx = edi;
    goto L_68d0c9;
L_68d0c7:;
    ecx = 0u;
L_68d0c9:;
    e.w32(esi + 0x7cu, ecx);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x24u, ebp);
    { e.retslot(esp - 4, 0x68d0d7u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d0d7u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x30u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68d0deu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68d0deu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, edi);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, 0x11u);
    if (zf) goto L_68d11e;
    ecx = edi;
    { e.retslot(esp - 4, 0x68d0fau); CallRet r = e.call(0x4f7180u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d0fau, 0); edx = r.edx; eax = r.eax; }   // BSP_FrontEndScreen_Construct
    e.w32(edi + 0x8u, 0xce3cd4u);
    e.w32(edi + 0xcu, ebx);
    e.w32(edi + 0x10u, ebx);
    e.w32(edi + 0x14u, ebx);
    e.w8(edi + 0x18u, (u8)ebx);
    e.w32(edi, 0xcf79f8u);
    e.w32(edi + 0x8u, 0xcf79e0u);
    ecx = edi;
    goto L_68d120;
L_68d11e:;
    ecx = 0u;
L_68d120:;
    e.w32(esi + 0x80u, ecx);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x24u, ebp);
    { e.retslot(esp - 4, 0x68d131u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d131u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x7cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68d138u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68d138u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, 0x12u);
    if (zf) goto L_68d154;
    ecx = eax;
    { e.retslot(esp - 4, 0x68d152u); CallRet r = e.call(0x650b00u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d152u, 0); edx = r.edx; eax = r.eax; }   // BSP_HudPeriscopeScreen_Construct
    goto L_68d156;
L_68d154:;
    eax = 0u;
L_68d156:;
    e.w32(esi + 0x84u, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x24u, ebp);
    { e.retslot(esp - 4, 0x68d169u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d169u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x24u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68d170u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68d170u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, 0x13u);
    if (zf) goto L_68d18c;
    ecx = eax;
    { e.retslot(esp - 4, 0x68d18au); CallRet r = e.call(0x650140u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d18au, 0); edx = r.edx; eax = r.eax; }   // BSP_HudSubmarineScreen_Construct
    goto L_68d18e;
L_68d18c:;
    eax = 0u;
L_68d18e:;
    e.w32(esi + 0x88u, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x24u, ebp);
    { e.retslot(esp - 4, 0x68d1a1u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d1a1u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x58u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68d1a8u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68d1a8u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, edi);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, 0x14u);
    if (zf) goto L_68d206;
    ecx = edi;
    { e.retslot(esp - 4, 0x68d1c4u); CallRet r = e.call(0x4f7180u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d1c4u, 0); edx = r.edx; eax = r.eax; }   // BSP_FrontEndScreen_Construct
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(edi + 0x8u, 0xce3cd4u);
    e.w32(edi + 0xcu, ebx);
    e.w32(edi + 0x10u, ebx);
    e.w32(edi + 0x14u, ebx);
    e.w8(edi + 0x18u, (u8)ebx);
    e.w32(edi, 0xcf7938u);
    e.w32(edi + 0x8u, 0xcf7920u);
    e.w32(edi + 0x34u, ebx);
    e.w32(edi + 0x4cu, ebx);
    e.w32(edi + 0x50u, ebx);
    e.w32(edi + 0x40u, x0.u[0]);
    e.w32(edi + 0x44u, x0.u[0]);
    e.w8(edi + 0x48u, (u8)ebx);
    e.w32(edi + 0x54u, x0.u[0]);
    ecx = edi;
    goto L_68d208;
L_68d206:;
    ecx = 0u;
L_68d208:;
    e.w32(esi + 0x8cu, ecx);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x24u, ebp);
    { e.retslot(esp - 4, 0x68d219u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d219u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x90u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68d223u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68d223u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, 0x15u);
    if (zf) goto L_68d23f;
    ecx = eax;
    { e.retslot(esp - 4, 0x68d23du); CallRet r = e.call(0x540ba0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d23du, 0); eax = r.eax; edx = r.edx; }   // BSP_HudFreeCameraScreen_Construct
    goto L_68d241;
L_68d23f:;
    eax = 0u;
L_68d241:;
    e.w32(esi + 0x90u, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x24u, ebp);
    { e.retslot(esp - 4, 0x68d254u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d254u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x28u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68d25bu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68d25bu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, 0x16u);
    if (zf) goto L_68d277;
    ecx = eax;
    { e.retslot(esp - 4, 0x68d275u); CallRet r = e.call(0x54f8c0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d275u, 0); edx = r.edx; eax = r.eax; }   // BSP_HudIdleCameraScreen_Construct
    goto L_68d279;
L_68d277:;
    eax = 0u;
L_68d279:;
    e.w32(esi + 0x94u, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x24u, ebp);
    { e.retslot(esp - 4, 0x68d28cu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d28cu, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x84u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68d296u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68d296u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, 0x17u);
    if (zf) goto L_68d2b2;
    ecx = eax;
    { e.retslot(esp - 4, 0x68d2b0u); CallRet r = e.call(0x5ce610u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d2b0u, 0); eax = r.eax; edx = r.edx; }   // BSP_HudMovieCameraDebugScreen_Construct
    goto L_68d2b4;
L_68d2b2:;
    eax = 0u;
L_68d2b4:;
    e.w32(esi + 0x98u, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x24u, ebp);
    { e.retslot(esp - 4, 0x68d2c7u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d2c7u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x38u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68d2ceu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68d2ceu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, 0x18u);
    if (zf) goto L_68d2ea;
    ecx = eax;
    { e.retslot(esp - 4, 0x68d2e8u); CallRet r = e.call(0x5cc120u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d2e8u, 0); edx = r.edx; eax = r.eax; }   // BSP_HudMovieCameraScreen_Construct_005cc120
    goto L_68d2ec;
L_68d2ea:;
    eax = 0u;
L_68d2ec:;
    e.w32(esi + 0x9cu, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x24u, ebp);
    { e.retslot(esp - 4, 0x68d2ffu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d2ffu, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68d306u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68d306u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, 0x19u);
    if (zf) goto L_68d322;
    ecx = eax;
    { e.retslot(esp - 4, 0x68d320u); CallRet r = e.call(0x5cb0a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d320u, 0); edx = r.edx; eax = r.eax; }   // BSP_HudEngineMovieScreen_Construct
    goto L_68d324;
L_68d322:;
    eax = 0u;
L_68d324:;
    e.w32(esi + 0xa0u, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x24u, ebp);
    { e.retslot(esp - 4, 0x68d337u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d337u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0xe8u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68d341u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68d341u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, 0x1au);
    if (zf) goto L_68d35d;
    ecx = eax;
    { e.retslot(esp - 4, 0x68d35bu); CallRet r = e.call(0x5ba7b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d35bu, 0); eax = r.eax; edx = r.edx; }   // Unknown_VtCF0ED8_Construct_005ba7b0
    goto L_68d35f;
L_68d35d:;
    eax = 0u;
L_68d35f:;
    e.w32(esi + 0xa4u, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x24u, ebp);
    { e.retslot(esp - 4, 0x68d372u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d372u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x7cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68d379u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68d379u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, 0x1bu);
    if (zf) goto L_68d395;
    ecx = eax;
    { e.retslot(esp - 4, 0x68d393u); CallRet r = e.call(0x54d680u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d393u, 0); eax = r.eax; edx = r.edx; }   // BSP_HudHintsScreen_Construct
    goto L_68d397;
L_68d395:;
    eax = 0u;
L_68d397:;
    e.w32(esi + 0xa8u, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x24u, ebp);
    { e.retslot(esp - 4, 0x68d3aau); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d3aau, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x2cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68d3b1u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68d3b1u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, 0x1cu);
    if (zf) goto L_68d3cd;
    ecx = eax;
    { e.retslot(esp - 4, 0x68d3cbu); CallRet r = e.call(0x5178b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d3cbu, 0); edx = r.edx; eax = r.eax; }   // BSP_InGameScreen23_Construct
    goto L_68d3cf;
L_68d3cd:;
    eax = 0u;
L_68d3cf:;
    e.w32(esi + 0xacu, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x24u, ebp);
    { e.retslot(esp - 4, 0x68d3e2u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d3e2u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x24u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68d3e9u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68d3e9u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, edi);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, 0x1du);
    if (zf) goto L_68d42f;
    ecx = edi;
    { e.retslot(esp - 4, 0x68d405u); CallRet r = e.call(0x4f7180u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d405u, 0); edx = r.edx; eax = r.eax; }   // BSP_FrontEndScreen_Construct
    e.w32(edi + 0x8u, 0xce3cd4u);
    e.w32(edi + 0xcu, ebx);
    e.w32(edi + 0x10u, ebx);
    e.w32(edi + 0x14u, ebx);
    e.w8(edi + 0x18u, (u8)ebx);
    e.w32(edi, 0xcf79b8u);
    e.w32(edi + 0x8u, 0xcf79a0u);
    e.w32(edi + 0x1cu, ebx);
    e.w32(edi + 0x20u, ebx);
    ecx = edi;
    goto L_68d431;
L_68d42f:;
    ecx = 0u;
L_68d431:;
    e.w32(esi + 0xb0u, ecx);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x24u, ebp);
    { e.retslot(esp - 4, 0x68d442u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d442u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0xcu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68d449u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68d449u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, 0x1eu);
    if (zf) goto L_68d465;
    ecx = eax;
    { e.retslot(esp - 4, 0x68d463u); CallRet r = e.call(0x67be30u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d463u, 0); edx = r.edx; eax = r.eax; }   // BSP_HudFollowScreen49_Construct
    goto L_68d467;
L_68d465:;
    eax = 0u;
L_68d467:;
    e.w32(esi + 0xb4u, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x24u, ebp);
    { e.retslot(esp - 4, 0x68d47au); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d47au, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0xf0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68d484u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68d484u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    { u32 V = 0xf0u; esp -= 4; e.sw32(esp, V); }
    edi = eax;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68d492u); CallRet r = e.call(0xbf79f0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x68d492u, 0); eax = r.eax; edx = r.edx; }   // _memset
    esp = (u32)(esp + 0x10u);
    e.sw32(esp + 0x10u, edi);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, 0x1fu);
    if (zf) goto L_68d4ae;
    ecx = edi;
    { e.retslot(esp - 4, 0x68d4acu); CallRet r = e.call(0x525a90u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d4acu, 0); eax = r.eax; edx = r.edx; }   // BSP_HudUnitPickScreen_Construct
    goto L_68d4b0;
L_68d4ae:;
    eax = 0u;
L_68d4b0:;
    e.w32(esi + 0xccu, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x24u, ebp);
    { e.retslot(esp - 4, 0x68d4c3u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d4c3u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x34u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68d4cau); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68d4cau, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, 0x20u);
    edi = e.sr32(esp); esp += 4;
    if (zf) goto L_68d4e7;
    ecx = eax;
    { e.retslot(esp - 4, 0x68d4e5u); CallRet r = e.call(0x636d90u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d4e5u, 0); edx = r.edx; eax = r.eax; }   // BSP_HudSceneInitScreen_Construct
    goto L_68d4e9;
L_68d4e7:;
    eax = 0u;
L_68d4e9:;
    e.w32(esi + 0xd4u, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x20u, ebp);
    { e.retslot(esp - 4, 0x68d4fcu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d4fcu, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x164u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68d506u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68d506u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0x21u);
    if (zf) goto L_68d522;
    ecx = eax;
    { e.retslot(esp - 4, 0x68d520u); CallRet r = e.call(0x5ffcb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d520u, 0); eax = r.eax; edx = r.edx; }   // BSP_HudPauseScreen_Construct
    goto L_68d524;
L_68d522:;
    eax = 0u;
L_68d524:;
    e.w32(esi + 0xd8u, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x20u, ebp);
    { e.retslot(esp - 4, 0x68d537u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d537u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0xcu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68d53eu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68d53eu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0x22u);
    if (zf) goto L_68d55a;
    ecx = eax;
    { e.retslot(esp - 4, 0x68d558u); CallRet r = e.call(0x604780u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d558u, 0); edx = r.edx; eax = r.eax; }   // BSP_HudPauseCheatScreen_Construct
    goto L_68d55c;
L_68d55a:;
    eax = 0u;
L_68d55c:;
    e.w32(esi + 0xdcu, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x20u, ebp);
    { e.retslot(esp - 4, 0x68d56fu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d56fu, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x48u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68d576u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68d576u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0x23u);
    if (zf) goto L_68d592;
    ecx = eax;
    { e.retslot(esp - 4, 0x68d590u); CallRet r = e.call(0x60fd90u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d590u, 0); edx = r.edx; eax = r.eax; }   // BSP_HudScoringScreen_Construct
    goto L_68d594;
L_68d592:;
    eax = 0u;
L_68d594:;
    e.w32(esi + 0xe0u, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x20u, ebp);
    { e.retslot(esp - 4, 0x68d5a7u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d5a7u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x28u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68d5aeu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68d5aeu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0x24u);
    if (zf) goto L_68d5ca;
    ecx = eax;
    { e.retslot(esp - 4, 0x68d5c8u); CallRet r = e.call(0x5d3540u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d5c8u, 0); edx = r.edx; eax = r.eax; }   // BSP_HudPauseMultiScreen_Construct
    goto L_68d5cc;
L_68d5ca:;
    eax = 0u;
L_68d5cc:;
    e.w32(esi + 0xe4u, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x20u, ebp);
    { e.retslot(esp - 4, 0x68d5dfu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d5dfu, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x1cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68d5e6u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68d5e6u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0x25u);
    if (zf) goto L_68d602;
    ecx = eax;
    { e.retslot(esp - 4, 0x68d600u); CallRet r = e.call(0x565d40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d600u, 0); edx = r.edx; eax = r.eax; }   // BSP_HudLimboScreen_Construct
    goto L_68d604;
L_68d602:;
    eax = 0u;
L_68d604:;
    e.w32(esi + 0xe8u, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x20u, ebp);
    { e.retslot(esp - 4, 0x68d617u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d617u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x18u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68d61eu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68d61eu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0x26u);
    if (zf) goto L_68d63a;
    ecx = eax;
    { e.retslot(esp - 4, 0x68d638u); CallRet r = e.call(0x643da0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d638u, 0); edx = r.edx; eax = r.eax; }   // BSP_HudSpectatorScreen_Construct
    goto L_68d63c;
L_68d63a:;
    eax = 0u;
L_68d63c:;
    e.w32(esi + 0xb8u, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x20u, ebp);
    { e.retslot(esp - 4, 0x68d64fu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d64fu, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x480u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68d659u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68d659u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0x27u);
    if (zf) goto L_68d675;
    ecx = eax;
    { e.retslot(esp - 4, 0x68d673u); CallRet r = e.call(0x6735d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d673u, 0); eax = r.eax; edx = r.edx; }   // BSP_HudSupportManagerScreen_Construct
    goto L_68d677;
L_68d675:;
    eax = 0u;
L_68d677:;
    e.w32(esi + 0xbcu, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x20u, ebp);
    { e.retslot(esp - 4, 0x68d68au); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d68au, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x270u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68d694u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68d694u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0x28u);
    if (zf) goto L_68d6b0;
    ecx = eax;
    { e.retslot(esp - 4, 0x68d6aeu); CallRet r = e.call(0x61a480u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d6aeu, 0); eax = r.eax; edx = r.edx; }   // BSP_HudPowerupManagerScreen_Construct
    goto L_68d6b2;
L_68d6b0:;
    eax = 0u;
L_68d6b2:;
    e.w32(esi + 0xc0u, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x20u, ebp);
    { e.retslot(esp - 4, 0x68d6c5u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d6c5u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x7cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68d6ccu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68d6ccu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0x29u);
    if (zf) goto L_68d6e8;
    ecx = eax;
    { e.retslot(esp - 4, 0x68d6e6u); CallRet r = e.call(0x6821c0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d6e6u, 0); eax = r.eax; edx = r.edx; }   // Unknown_VtCF7184_Construct_006821c0
    goto L_68d6ea;
L_68d6e8:;
    eax = 0u;
L_68d6ea:;
    e.w32(esi + 0xc4u, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x20u, ebp);
    { e.retslot(esp - 4, 0x68d6fdu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d6fdu, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x2cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68d704u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x68d704u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0x2au);
    if (zf) goto L_68d720;
    ecx = eax;
    { e.retslot(esp - 4, 0x68d71eu); CallRet r = e.call(0x52b030u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d71eu, 0); edx = r.edx; eax = r.eax; }   // BSP_HudCountersScreen_Construct
    goto L_68d722;
L_68d720:;
    eax = 0u;
L_68d722:;
    e.w32(esi + 0xc8u, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    e.sw32(esp + 0x20u, ebp);
    { e.retslot(esp - 4, 0x68d735u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x68d735u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68d73fu); CallRet r = e.call(0x4cc460u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68d73fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_FrontEndManager_PushInterfaceRequest
    ecx = e.r32(esi + 0x40u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68d748u); CallRet r = e.call(0x644220u, ecx, A, 1, RET_EAX, edx); e.popchk(0x68d748u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_InGameInterface_StoreField1C
    ecx = e.sr32(esp + 0x18u);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x736f70 BSP_SingletonHolder_Destruct_00f88c20: 40 lenh exe, ret 0x0
template <int PC, class E> CallRet l_736f70(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc86110u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0xcu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    e.sw32(esp + 0x8u, edi);
    e.w32(edi, 0xcfea68u);
    e.sw32(esp + 0x1cu, 0x0u);
    { e.retslot(esp - 4, 0x736fa3u); CallRet r = e.call(0x415350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x736fa3u, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonLifetime_GetManager
    esi = e.r32(eax + 0x10u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xcu, 0xce37fcu);
    e.sw32(esp + 0x10u, esi);
    if (zf) goto L_736fc1;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x736fbdu); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0x736fbdu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0x1u));
L_736fc1:;
    e.sw8(esp + 0x1cu, 0x1u);
    { e.retslot(esp - 4, 0x736fcbu); CallRet r = e.call(0x415350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x736fcbu, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonLifetime_GetManager
    ecx = e.r32(0xf88c20u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x736fd9u); CallRet r = e.call(0xbcfca0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x736fd9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SingletonLifetime_Unregister
    e.w32(0xf88c20u, 0x0u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_736ff2;
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0xffffffffu));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x736ff2u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0x736ff2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_736ff2:;
    ecx = e.sr32(esp + 0x14u);
    e.w32(edi, 0xce3818u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x73ce20 BSP_Application_ParseCommandLine: 436 lenh exe, ret 0x0
template <int PC, class E> CallRet l_73ce20(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc86a1au; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x94u);
    edx = e.r32(0xe1ae78u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    edi = 0xfu;
    eax = edx;
    e.sw32(esp + 0x18u, ecx);
    e.sw32(esp + 0x68u, edi);
    e.sw32(esp + 0x64u, ebx);
    e.sw8(esp + 0x54u, (u8)ebx);
    esi = eax + 0x1u;
L_73ce67:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_73ce67; }
    eax = (u32)(eax - esi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x73ce7du); CallRet r = e.call(0x408720u, ecx, A, 2, RET_EAX, edx); e.popchk(0x73ce7du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_CharacterString_AssignCounted
    { u32 V = 0xcff164u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x54u;
    ecx = esp + 0x20u;
    e.sw32(esp + 0xb0u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x73ce96u); CallRet r = e.call(0x94ec70u, ecx, A, 1, RET_EAX, edx); e.popchk(0x73ce96u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // split_command_line_0094ec70
    { u32 A = e.sr32(esp + 0x68u), B = (u32)(0x10u); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.sw8(esp + 0xacu, 0x2u);
    if (cf) goto L_73ceb2;
    eax = e.sr32(esp + 0x54u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x73ceafu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0x73ceafu, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_73ceb2:;
    esi = e.sr32(esp + 0x20u);
    { u32 A = esi, B = (u32)(e.sr32(esp + 0x24u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x68u, edi);
    e.sw32(esp + 0x64u, ebx);
    e.sw8(esp + 0x54u, 0x0u);
    if ((cf||zf)) goto L_73cece;
    { e.retslot(esp - 4, 0x73ceceu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73ceceu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_73cece:;
    ebx = esp + 0x1cu;
    e.sw32(esp + 0x10u, ebx);
L_73ced6:;
    edi = e.sr32(esp + 0x24u);
    { u32 A = e.sr32(esp + 0x20u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x14u, esi);
    if ((cf||zf)) goto L_73cee9;
    { e.retslot(esp - 4, 0x73cee9u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73cee9u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_73cee9:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_73cef5;
    ecx = esp + 0x1cu;
    { u32 A = ebx, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_73cefa;
L_73cef5:;
    { e.retslot(esp - 4, 0x73cefau); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73cefau, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_73cefa:;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_73d3c3;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_73cf0b;
    { e.retslot(esp - 4, 0x73cf0bu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73cf0bu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_73cf0b:;
    { u32 A = esi, B = (u32)(e.r32(ebx + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_73cf15;
    { e.retslot(esp - 4, 0x73cf15u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73cf15u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_73cf15:;
    edi = e.r32(esi + 0x14u);
    ebp = edi;
    { u32 A = ebp, B = (u32)(edi); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    { u32 V = ebp; if (cf) edi = V; }
    { u32 A = edi, B = (u32)(0xau); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    ecx = edi;
    if (cf) goto L_73cf2b;
    ecx = 0xau;
L_73cf2b:;
    ebx = e.r32(esi + 0x18u);
    { u32 A = ebx, B = (u32)(0x10u); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_73cf38;
    eax = e.r32(esi + 0x4u);
    goto L_73cf3b;
L_73cf38:;
    eax = esi + 0x4u;
L_73cf3b:;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce8168u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x73cf47u); CallRet r = e.call(0x4b3fc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x73cf47u, 0); eax = r.eax; edx = r.edx; }   // STL_UnsignedByteSequence_Compare_004b3fc0
    esp = (u32)(esp + 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_73cf69;
    { u32 A = edi, B = (u32)(0xau); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_73cf69;
    { u32 A = edi, B = (u32)(0xau); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)((!zf) ? 1 : 0);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_73cf69;
    e.w8(0xe1ae76u, 0x1u);
    goto L_73d368;
L_73cf69:;
    edi = ebp;
    { u32 A = ebp, B = (u32)(edi); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    { u32 V = ebp; if (cf) edi = V; }
    { u32 A = edi, B = (u32)(0x5u); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    ecx = edi;
    if (cf) goto L_73cf7c;
    ecx = 0x5u;
L_73cf7c:;
    { u32 A = ebx, B = (u32)(0x10u); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_73cf86;
    eax = e.r32(esi + 0x4u);
    goto L_73cf89;
L_73cf86:;
    eax = esi + 0x4u;
L_73cf89:;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce80f0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x73cf95u); CallRet r = e.call(0x4b3fc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x73cf95u, 0); eax = r.eax; edx = r.edx; }   // STL_UnsignedByteSequence_Compare_004b3fc0
    esp = (u32)(esp + 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_73cfb5;
    { u32 A = edi, B = (u32)(0x5u); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_73cfb5;
    { u32 A = edi, B = (u32)(0x5u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)((!zf) ? 1 : 0);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_73cfb5;
    e.w8(0xe0a538u, (u8)eax);
    goto L_73d368;
L_73cfb5:;
    { u32 V = 0x6u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce80e0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x73cfc6u); CallRet r = e.call(0x4beb60u, ecx, A, 4, RET_EAX, edx); e.popchk(0x73cfc6u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // STL_LegacySboString_CompareSubstring_004beb60
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_73cfd6;
    e.w8(0xe1ae81u, 0x1u);
    goto L_73d368;
L_73cfd6:;
    edx = e.r32(esi + 0x14u);
    { u32 V = 0x6u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce8158u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x73cfeau); CallRet r = e.call(0x4beb60u, ecx, A, 4, RET_EAX, edx); e.popchk(0x73cfeau, 4); eax = r.eax; edx = r.edx; esp += 16; }   // STL_LegacySboString_CompareSubstring_004beb60
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_73cffa;
    e.w8(0xe1ae75u, 0x1u);
    goto L_73d368;
L_73cffa:;
    eax = e.r32(esi + 0x14u);
    { u32 V = 0x7u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce8160u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x73d00eu); CallRet r = e.call(0x4beb60u, ecx, A, 4, RET_EAX, edx); e.popchk(0x73d00eu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // STL_LegacySboString_CompareSubstring_004beb60
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_73d01e;
    e.w8(0xe1ae77u, 0x1u);
    goto L_73d368;
L_73d01e:;
    { u32 V = 0xce80e8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x73d029u); CallRet r = e.callx(0x4c2df0u, ecx, A, 2, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x73d029u, 0); eax = r.eax; edx = r.edx; }   // BSP_CommandLine_MatchesToken
    esp = (u32)(esp + 0x8u);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_73d03c;
    e.w8(0xe1ae80u, 0x1u);
    goto L_73d368;
L_73d03c:;
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x73d04cu); CallRet r = e.call(0x4cdbe0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x73d04cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // STL_LegacySboString_ConstructSubstring_004cdbe0
    { u32 V = 0xce811cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0xb4u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x73d05fu); CallRet r = e.callx(0x4c2df0u, ecx, A, 2, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x73d05fu, 0); eax = r.eax; edx = r.edx; }   // BSP_CommandLine_MatchesToken
    esp = (u32)(esp + 0x8u);
    ecx = esp + 0x2cu;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0xacu, 0x2u);
    { e.retslot(esp - 4, 0x73d075u); CallRet r = e.call(0x4072d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73d075u, 0); eax = r.eax; edx = r.edx; }   // BSP_LegacySboString_Destroy
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_73d0a2;
    { u32 A = e.r32(esi + 0x18u), B = (u32)(0x10u); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_73d084;
    eax = e.r32(esi + 0x4u);
    goto L_73d087;
L_73d084:;
    eax = esi + 0x4u;
L_73d087:;
    eax = (u32)(eax + 0x3u);
    edx = 0xf1af38u;
    edx = (u32)(edx - eax);
L_73d091:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    e.w8(edx + eax, (u8)ecx);
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_73d091; }
    goto L_73d368;
L_73d0a2:;
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x34u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x73d0b2u); CallRet r = e.call(0x4cdbe0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x73d0b2u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // STL_LegacySboString_ConstructSubstring_004cdbe0
    { u32 V = 0xce8110u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0xb4u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x73d0c5u); CallRet r = e.callx(0x4c2df0u, ecx, A, 2, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x73d0c5u, 0); eax = r.eax; edx = r.edx; }   // BSP_CommandLine_MatchesToken
    esp = (u32)(esp + 0x8u);
    ecx = esp + 0x2cu;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0xacu, 0x2u);
    { e.retslot(esp - 4, 0x73d0dbu); CallRet r = e.call(0x4072d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73d0dbu, 0); eax = r.eax; edx = r.edx; }   // BSP_LegacySboString_Destroy
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_73d103;
    { u32 A = e.r32(esi + 0x18u), B = (u32)(0x10u); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_73d0ea;
    eax = e.r32(esi + 0x4u);
    goto L_73d0ed;
L_73d0ea:;
    eax = esi + 0x4u;
L_73d0ed:;
    eax = (u32)(eax + 0xau);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x73d0f6u); CallRet r = e.call(0xbf8417u, ecx, A, 1, RET_EAX, edx); e.popchk(0x73d0f6u, 0); eax = r.eax; edx = r.edx; }   // 
    esp = (u32)(esp + 0x4u);
    e.w32(0xf1af30u, eax);
    goto L_73d368;
L_73d103:;
    { u32 V = 0xcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x34u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x73d113u); CallRet r = e.call(0x4cdbe0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x73d113u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // STL_LegacySboString_ConstructSubstring_004cdbe0
    { u32 V = 0xce8100u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0xb4u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x73d126u); CallRet r = e.callx(0x4c2df0u, ecx, A, 2, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x73d126u, 0); eax = r.eax; edx = r.edx; }   // BSP_CommandLine_MatchesToken
    esp = (u32)(esp + 0x8u);
    ecx = esp + 0x2cu;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0xacu, 0x2u);
    { e.retslot(esp - 4, 0x73d13cu); CallRet r = e.call(0x4072d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73d13cu, 0); eax = r.eax; edx = r.edx; }   // BSP_LegacySboString_Destroy
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_73d164;
    { u32 A = e.r32(esi + 0x18u), B = (u32)(0x10u); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_73d14b;
    eax = e.r32(esi + 0x4u);
    goto L_73d14e;
L_73d14b:;
    eax = esi + 0x4u;
L_73d14e:;
    eax = (u32)(eax + 0xcu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x73d157u); CallRet r = e.call(0xbf8417u, ecx, A, 1, RET_EAX, edx); e.popchk(0x73d157u, 0); eax = r.eax; edx = r.edx; }   // 
    esp = (u32)(esp + 0x4u);
    e.w32(0xf1af34u, eax);
    goto L_73d368;
L_73d164:;
    { u32 V = 0x6u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x73d174u); CallRet r = e.call(0x4cdbe0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x73d174u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // STL_LegacySboString_ConstructSubstring_004cdbe0
    { u32 V = 0xce80f8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0xb4u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x73d187u); CallRet r = e.callx(0x4c2df0u, ecx, A, 2, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x73d187u, 0); eax = r.eax; edx = r.edx; }   // BSP_CommandLine_MatchesToken
    esp = (u32)(esp + 0x8u);
    ecx = esp + 0x2cu;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0xacu, 0x2u);
    { e.retslot(esp - 4, 0x73d19du); CallRet r = e.call(0x4072d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73d19du, 0); eax = r.eax; edx = r.edx; }   // BSP_LegacySboString_Destroy
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_73d368;
    { u32 V = 0xce80b4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x73d1b0u); CallRet r = e.callx(0x4c2df0u, ecx, A, 2, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x73d1b0u, 0); eax = r.eax; edx = r.edx; }   // BSP_CommandLine_MatchesToken
    esp = (u32)(esp + 0x8u);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_73d38b;
    ecx = esp + 0x10u;
    { e.retslot(esp - 4, 0x73d1c4u); CallRet r = e.call(0x4bce50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73d1c4u, 0); eax = r.eax; edx = r.edx; }   // 
    edx = esp + 0x90u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x73d1d5u); CallRet r = e.call(0x4c44d0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x73d1d5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x73d1dfu); CallRet r = e.call(0x4b5970u, ecx, A, 1, RET_EAX, edx); e.popchk(0x73d1dfu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_73d364;
    ecx = esp + 0x10u;
    { e.retslot(esp - 4, 0x73d1f0u); CallRet r = e.call(0x4bcdf0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73d1f0u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x73d1fau); CallRet r = e.call(0x4116a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x73d1fau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LegacySboString_CopyConstruct
    eax = esp + 0x2cu;
    { u32 V = 0xcfec0cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0xb4u, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x73d211u); CallRet r = e.callx(0x4c2df0u, ecx, A, 2, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x73d211u, 0); eax = r.eax; edx = r.edx; }   // BSP_CommandLine_MatchesToken
    esp = (u32)(esp + 0x8u);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_73d2ca;
    ecx = esp + 0x10u;
    { e.retslot(esp - 4, 0x73d225u); CallRet r = e.call(0x4bce50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73d225u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = esp + 0x88u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.w8(0xe1ae77u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x73d23du); CallRet r = e.call(0x4c44d0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x73d23du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x73d247u); CallRet r = e.call(0x4b5970u, ecx, A, 1, RET_EAX, edx); e.popchk(0x73d247u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_73d353;
    ecx = esp + 0x10u;
    { e.retslot(esp - 4, 0x73d258u); CallRet r = e.call(0x4bcdf0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73d258u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x70u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x73d262u); CallRet r = e.call(0x4116a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x73d262u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LegacySboString_CopyConstruct
    edx = esp + 0x6cu;
    { u32 V = 0xcff15cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0xb4u, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x73d279u); CallRet r = e.callx(0x4c2df0u, ecx, A, 2, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x73d279u, 0); eax = r.eax; edx = r.edx; }   // BSP_CommandLine_MatchesToken
    esp = (u32)(esp + 0x8u);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_73d29a;
    { e.retslot(esp - 4, 0x73d285u); CallRet r = e.call(0x4c1e90u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73d285u, 0); eax = r.eax; edx = r.edx; }   // BSP_ProfileHintsOwner_GetSingleton
    ecx = eax;
    { e.retslot(esp - 4, 0x73d28cu); CallRet r = e.call(0x425560u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73d28cu, 0); edx = r.edx; }   // BSP_AutoTest_SelectMpakClasses
    ecx = esp + 0x6cu;
    { e.retslot(esp - 4, 0x73d295u); CallRet r = e.call(0x4072d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73d295u, 0); eax = r.eax; edx = r.edx; }   // BSP_LegacySboString_Destroy
    goto L_73d353;
L_73d29a:;
    eax = esp + 0x6cu;
    { u32 V = 0xce7f3cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x73d2a9u); CallRet r = e.callx(0x4c2df0u, ecx, A, 2, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x73d2a9u, 0); eax = r.eax; edx = r.edx; }   // BSP_CommandLine_MatchesToken
    esp = (u32)(esp + 0x8u);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_73d2bc;
    { e.retslot(esp - 4, 0x73d2b5u); CallRet r = e.call(0x4c1e90u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73d2b5u, 0); eax = r.eax; edx = r.edx; }   // BSP_ProfileHintsOwner_GetSingleton
    ecx = eax;
    { e.retslot(esp - 4, 0x73d2bcu); CallRet r = e.call(0x425570u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73d2bcu, 0); edx = r.edx; eax = r.eax; }   // BSP_AutoTest_SelectMpakScenes
L_73d2bc:;
    ecx = esp + 0x6cu;
    { e.retslot(esp - 4, 0x73d2c5u); CallRet r = e.call(0x4072d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73d2c5u, 0); eax = r.eax; edx = r.edx; }   // BSP_LegacySboString_Destroy
    goto L_73d353;
L_73d2ca:;
    ecx = esp + 0x2cu;
    { u32 V = 0xcff154u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x73d2d9u); CallRet r = e.callx(0x4c2df0u, ecx, A, 2, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x73d2d9u, 0); eax = r.eax; edx = r.edx; }   // BSP_CommandLine_MatchesToken
    esp = (u32)(esp + 0x8u);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_73d353;
    ecx = esp + 0x10u;
    { e.retslot(esp - 4, 0x73d2e9u); CallRet r = e.call(0x4bce50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73d2e9u, 0); eax = r.eax; edx = r.edx; }   // 
    edx = esp + 0x98u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x73d2fau); CallRet r = e.call(0x4c44d0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x73d2fau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x73d304u); CallRet r = e.call(0x4b5970u, ecx, A, 1, RET_EAX, edx); e.popchk(0x73d304u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_73d353;
    ecx = esp + 0x10u;
    { e.retslot(esp - 4, 0x73d311u); CallRet r = e.call(0x4bce20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73d311u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 A = e.r32(eax + 0x18u), B = (u32)(0x10u); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_73d31c;
    eax = e.r32(eax + 0x4u);
    goto L_73d31f;
L_73d31c:;
    eax = (u32)(eax + 0x4u);
L_73d31f:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x73d329u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x73d329u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = esp + 0x48u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0xb0u, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x73d33bu); CallRet r = e.call(0x4c1e90u, ecx, A, 1, RET_EAX, edx); e.popchk(0x73d33bu, 0); eax = r.eax; edx = r.edx; }   // BSP_ProfileHintsOwner_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x73d342u); CallRet r = e.call(0x4278a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x73d342u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AutoTest_ParseTestName
    ecx = esp + 0x48u;
    e.sw8(esp + 0xacu, 0x7u);
    { e.retslot(esp - 4, 0x73d353u); CallRet r = e.call(0x41dd20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73d353u, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeString_DestroyStorage
L_73d353:;
    ecx = esp + 0x2cu;
    e.sw8(esp + 0xacu, 0x2u);
    { e.retslot(esp - 4, 0x73d364u); CallRet r = e.call(0x4072d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73d364u, 0); eax = r.eax; edx = r.edx; }   // BSP_LegacySboString_Destroy
L_73d364:;
    esi = e.sr32(esp + 0x14u);
L_73d368:;
    edi = e.sr32(esp + 0x10u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_73d375;
    { e.retslot(esp - 4, 0x73d375u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73d375u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_73d375:;
    { u32 A = esi, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_73d37f;
    { e.retslot(esp - 4, 0x73d37fu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73d37fu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_73d37f:;
    ebx = e.sr32(esp + 0x10u);
    esi = (u32)(esi + 0x1cu);
    e.tick(); goto L_73ced6;
L_73d38b:;
    { u32 V = 0xce80bcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x73d396u); CallRet r = e.callx(0x4c2df0u, ecx, A, 2, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x73d396u, 0); eax = r.eax; edx = r.edx; }   // BSP_CommandLine_MatchesToken
    esp = (u32)(esp + 0x8u);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_73d3a7;
    ecx = e.sr32(esp + 0x18u);
    e.w8(ecx + 0x1au, 0x1u);
    e.tick(); goto L_73d368;
L_73d3a7:;
    { u32 V = 0xce80c8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x73d3b2u); CallRet r = e.callx(0x4c2df0u, ecx, A, 2, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x73d3b2u, 0); eax = r.eax; edx = r.edx; }   // BSP_CommandLine_MatchesToken
    esp = (u32)(esp + 0x8u);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_73d368; }
    edx = e.sr32(esp + 0x18u);
    e.w8(edx + 0x1au, 0x0u);
    e.tick(); goto L_73d368;
L_73d3c3:;
    ecx = e.sr32(esp + 0x20u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_73d3eb;
    eax = e.sr32(esp + 0x18u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(esp + 0x2cu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x73d3deu); CallRet r = e.call(0x4ce520u, ecx, A, 2, RET_EAX, edx); e.popchk(0x73d3deu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // STL_StringRange_Destroy_1C
    eax = e.sr32(esp + 0x20u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x73d3e8u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0x73d3e8u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_73d3eb:;
    ecx = e.sr32(esp + 0xa4u);
    edi = e.sr32(esp); esp += 4;
    ;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x53c740 BSP_FrameStatsScreen_Register: 872 lenh exe, ret 0x0
template <int PC, class E> CallRet l_53c740(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc6c790u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x18u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { e.retslot(esp - 4, 0x53c768u); CallRet r = e.call(0x4f71d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x53c768u, 0); eax = r.eax; edx = r.edx; }   // BSP_FrontEndScreen_Register
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0x1cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53c77fu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53c77fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_53c79d;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce7a98u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53c79au); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53c79au, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_53c79d:;
    e.sw32(esp + 0x2cu, edi);
    { e.retslot(esp - 4, 0x53c7a6u); CallRet r = e.call(0x4c12b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x53c7a6u, 0); eax = r.eax; edx = r.edx; }   // BSP_GuiManager_GetOrCreate
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53c7b5u); CallRet r = e.call(0xaa5840u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53c7b5u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_GuiManager_LoadPage
    e.w32(esi + 0xcu, eax);
    eax = e.sr32(esp + 0x14u);
    ebx = (u32)(ebx | 0xffffffffu);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, ebx);
    if (zf) goto L_53c7de;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53c7d7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53c7d7u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53c7deu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53c7deu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_53c7de:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0x1cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53c7f3u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53c7f3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_53c811;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcedc54u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53c80eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53c80eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_53c811:;
    ecx = e.r32(esi + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53c828u); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53c828u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x20u, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, ebx);
    if (zf) goto L_53c84e;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53c847u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53c847u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53c84eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53c84eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_53c84e:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0x1cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53c863u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53c863u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_53c881;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcedc48u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53c87eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53c87eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_53c881:;
    ecx = e.r32(esi + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53c898u); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53c898u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x24u, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, ebx);
    if (zf) goto L_53c8be;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53c8b7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53c8b7u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53c8beu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53c8beu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_53c8be:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0x1cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53c8d3u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53c8d3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_53c8f1;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcedc3cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53c8eeu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53c8eeu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_53c8f1:;
    ecx = e.r32(esi + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53c908u); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53c908u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x28u, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, ebx);
    if (zf) goto L_53c92e;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53c927u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53c927u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53c92eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53c92eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_53c92e:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0x1cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53c943u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53c943u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_53c961;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcedc30u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53c95eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53c95eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_53c961:;
    ecx = e.r32(esi + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53c978u); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53c978u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x2cu, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, ebx);
    if (zf) goto L_53c99e;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53c997u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53c997u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53c99eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53c99eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_53c99e:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0x1cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53c9b3u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53c9b3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_53c9d1;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcedc24u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53c9ceu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53c9ceu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_53c9d1:;
    ecx = e.r32(esi + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53c9e8u); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53c9e8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x30u, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, ebx);
    if (zf) goto L_53ca0e;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53ca07u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53ca07u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53ca0eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53ca0eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_53ca0e:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0x1cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53ca23u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53ca23u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_53ca41;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcedc18u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53ca3eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53ca3eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_53ca41:;
    ecx = e.r32(esi + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53ca58u); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53ca58u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x34u, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, ebx);
    if (zf) goto L_53ca7e;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53ca77u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53ca77u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53ca7eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53ca7eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_53ca7e:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0x1cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53ca93u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53ca93u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_53cab1;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcedc0cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53caaeu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53caaeu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_53cab1:;
    ecx = e.r32(esi + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53cac8u); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53cac8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x38u, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, ebx);
    if (zf) goto L_53caee;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53cae7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53cae7u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53caeeu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53caeeu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_53caee:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0x1cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53cb03u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53cb03u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_53cb21;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcedc00u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53cb1eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53cb1eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_53cb21:;
    ecx = e.r32(esi + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53cb38u); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53cb38u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x3cu, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, ebx);
    if (zf) goto L_53cb5e;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53cb57u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53cb57u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53cb5eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53cb5eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_53cb5e:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0x1cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53cb73u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53cb73u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_53cb91;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcedbf4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53cb8eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53cb8eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_53cb91:;
    ecx = e.r32(esi + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53cba8u); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53cba8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x40u, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, ebx);
    if (zf) goto L_53cbce;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53cbc7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53cbc7u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53cbceu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53cbceu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_53cbce:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0x1cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53cbe3u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53cbe3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_53cc01;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcedbe8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53cbfeu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53cbfeu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_53cc01:;
    ecx = e.r32(esi + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, 0xau);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53cc18u); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53cc18u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x44u, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, ebx);
    if (zf) goto L_53cc3e;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53cc37u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53cc37u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53cc3eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53cc3eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_53cc3e:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0x1cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53cc53u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53cc53u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_53cc71;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcedbdcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53cc6eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53cc6eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_53cc71:;
    ecx = e.r32(esi + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, 0xbu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53cc88u); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53cc88u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x48u, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, ebx);
    if (zf) goto L_53ccae;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53cca7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53cca7u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53ccaeu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53ccaeu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_53ccae:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0x1cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53ccc3u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53ccc3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_53cce1;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcedbd0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53ccdeu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53ccdeu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_53cce1:;
    ecx = e.r32(esi + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, 0xcu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53ccf8u); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53ccf8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x4cu, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, ebx);
    if (zf) goto L_53cd1e;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53cd17u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53cd17u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53cd1eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53cd1eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_53cd1e:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0x1cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53cd33u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53cd33u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_53cd51;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcedbc4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53cd4eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53cd4eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_53cd51:;
    ecx = e.r32(esi + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, 0xdu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53cd68u); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53cd68u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x50u, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, ebx);
    if (zf) goto L_53cd8e;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53cd87u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53cd87u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53cd8eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53cd8eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_53cd8e:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0x1cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53cda3u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53cda3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_53cdc1;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcedbb8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53cdbeu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53cdbeu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_53cdc1:;
    ecx = e.r32(esi + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, 0xeu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53cdd8u); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53cdd8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x54u, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, ebx);
    if (zf) goto L_53cdfe;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53cdf7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53cdf7u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53cdfeu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53cdfeu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_53cdfe:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0x1cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53ce13u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53ce13u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_53ce31;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcedbacu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53ce2eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53ce2eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_53ce31:;
    ecx = e.r32(esi + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, 0xfu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53ce48u); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53ce48u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x58u, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, ebx);
    if (zf) goto L_53ce6e;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53ce67u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53ce67u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53ce6eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53ce6eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_53ce6e:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0x1cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53ce83u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53ce83u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_53cea1;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcedba0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53ce9eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53ce9eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_53cea1:;
    ecx = e.r32(esi + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, 0x10u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53ceb8u); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53ceb8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x5cu, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, ebx);
    if (zf) goto L_53cede;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53ced7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53ced7u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53cedeu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53cedeu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_53cede:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0x1cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53cef3u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53cef3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_53cf11;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcedb94u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53cf0eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53cf0eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_53cf11:;
    ecx = e.r32(esi + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, 0x11u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53cf28u); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53cf28u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x60u, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, ebx);
    if (zf) goto L_53cf4e;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53cf47u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53cf47u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53cf4eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53cf4eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_53cf4e:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0x1cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53cf63u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53cf63u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_53cf81;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcedb88u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53cf7eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53cf7eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_53cf81:;
    ecx = e.r32(esi + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, 0x12u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53cf98u); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53cf98u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x64u, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, ebx);
    if (zf) goto L_53cfbe;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53cfb7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53cfb7u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53cfbeu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53cfbeu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_53cfbe:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0x1cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53cfd3u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53cfd3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_53cff1;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcedb7cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53cfeeu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53cfeeu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_53cff1:;
    ecx = e.r32(esi + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, 0x13u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53d008u); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53d008u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x10u, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, ebx);
    if (zf) goto L_53d02e;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53d027u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53d027u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53d02eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53d02eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_53d02e:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xbu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0x1cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53d043u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53d043u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_53d061;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcedb70u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53d05eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53d05eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_53d061:;
    ecx = e.r32(esi + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, 0x14u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53d078u); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53d078u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x18u, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, ebx);
    if (zf) goto L_53d09e;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53d097u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53d097u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53d09eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53d09eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_53d09e:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xbu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0x1cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53d0b3u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53d0b3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_53d0d1;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcedb64u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53d0ceu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53d0ceu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_53d0d1:;
    ecx = e.r32(esi + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, 0x15u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53d0e8u); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53d0e8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x1cu, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, ebx);
    if (zf) goto L_53d10e;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53d107u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53d107u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53d10eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53d10eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_53d10e:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0x1cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53d123u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53d123u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_53d141;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcedb54u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53d13eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53d13eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_53d141:;
    ecx = e.r32(esi + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, 0x16u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53d158u); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53d158u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x14u, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, ebx);
    if (zf) goto L_53d17e;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53d177u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53d177u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53d17eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53d17eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_53d17e:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, edi);
    e.sw32(esp + 0x24u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53d193u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53d193u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_53d1b1;
    ecx = e.sr32(esp + 0x18u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcedb40u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53d1aeu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53d1aeu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_53d1b1:;
    e.sw32(esp + 0x2cu, 0x17u);
    { e.retslot(esp - 4, 0x53d1beu); CallRet r = e.call(0x53bc00u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x53d1beu, 0); eax = r.eax; edx = r.edx; }   // BSP_FingerprintPayload_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x53d1c7u); CallRet r = e.call(0xbe9620u, ecx, A, 1, RET_EAX, edx); e.popchk(0x53d1c7u, 0); edx = r.edx; eax = r.eax; }   // BSP_FingerprintPayload_GetData
    ecx = e.r32(esi + 0xcu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x24u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53d1d7u); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53d1d7u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53d1deu); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53d1deu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, ebx);
    if (zf) goto L_53d201;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53d1fau); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53d1fau, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53d201u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53d201u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_53d201:;
    ecx = e.sr32(esp + 0x24u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x6e7fd0 BSP_Singleton_E199A8_ResetOnUnwind: 3 lenh exe, ret 0x0
template <int PC, class E> CallRet l_6e7fd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    e.w32(0xe199a8u, 0x0u);
    e.w32(ecx, 0xce3818u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x737f30 BSP_Application_Shutdown: 354 lenh exe, ret 0x0
template <int PC, class E> CallRet l_737f30(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc862e0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x10u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { e.retslot(esp - 4, 0x737f51u); CallRet r = e.call(0x4c12b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x737f51u, 0); eax = r.eax; edx = r.edx; }   // BSP_GuiManager_GetOrCreate
    ecx = eax;
    { e.retslot(esp - 4, 0x737f58u); CallRet r = e.call(0xaa0f70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x737f58u, 0); eax = r.eax; edx = r.edx; }   // BSP_GuiManager_ResetScreens
    ecx = e.r32(0xf8d394u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0xcu);
    { e.retslot(esp - 4, 0x737f65u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x737f65u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(0xf8d394u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x14u);
    { e.retslot(esp - 4, 0x737f72u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x737f72u, 0); eax = r.eax; edx = r.edx; }   // 
    eax = e.r32(esi + 0xcu);
    ebx = 0u;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_737fb6;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ecx;
L_737f80:;
    eax = e.r32(esi + 0x8u);
    edi = e.r32(eax + ebx * 4);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebp = eax + ebx * 4;
    if (zf) goto L_737faa;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x737f97u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0x737f97u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_737fa3;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x737fa3u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x737fa3u, 0); eax = r.eax; edx = r.edx; }   // 
L_737fa3:;
    e.w32(ebp, 0x0u);
L_737faa:;
    ebx = (u32)(ebx + 0x1u);
    { u32 A = ebx, B = (u32)(e.r32(esi + 0xcu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_737f80; }
    edi = e.sr32(esp); esp += 4;
    ebx = 0u;
    ebp = e.sr32(esp); esp += 4;
L_737fb6:;
    ecx = e.r32(esi + 0x14u);
    { e.retslot(esp - 4, 0x737fbeu); CallRet r = e.call(0x4dc5c0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x737fbeu, 0); eax = r.eax; edx = r.edx; }   // BSP_Game_OnDestroy
    ecx = e.r32(esi + 0x14u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_737fd0;
    edx = e.r32(ecx);
    eax = e.r32(edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x737fcdu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x737fcdu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0x14u, ebx);
L_737fd0:;
    ecx = e.r32(0xf8abdcu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_737fdf;
    { e.retslot(esp - 4, 0x737fdfu); CallRet r = e.call(0xa3b6e0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x737fdfu, 0); eax = r.eax; edx = r.edx; }   // BSP_NetworkClient_StopThreads
L_737fdf:;
    ecx = e.r32(0xf8abe8u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_737ff1;
    edx = e.r32(ecx);
    eax = e.r32(edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x737ff1u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x737ff1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_737ff1:;
    { e.retslot(esp - 4, 0x737ff6u); CallRet r = e.call(0xa4d476u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x737ff6u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(0xf871b4u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_738008;
    edx = e.r32(ecx);
    eax = e.r32(edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x738008u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x738008u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_738008:;
    { e.retslot(esp - 4, 0x73800du); CallRet r = e.call(0x51f460u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73800du, 0); eax = r.eax; edx = r.edx; }   // BSP_DebugFeatureOwner_GetSingleton
    ecx = eax;
    { e.retslot(esp - 4, 0x738014u); CallRet r = e.call(0xbe8350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x738014u, 0); edx = r.edx; }   // BSP_DebugFeatureOwner_ShutdownHookRet
    { e.retslot(esp - 4, 0x738019u); CallRet r = e.call(0x4c0ef0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x738019u, 0); eax = r.eax; edx = r.edx; }   // BSP_Singleton_Destroy_00f8753c
    ecx = e.r32(0x109ceccu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_73802b;
    edx = e.r32(ecx);
    eax = e.r32(edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x73802bu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x73802bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_73802b:;
    ecx = e.r32(0xf8bc4cu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_73803d;
    edx = e.r32(ecx);
    eax = e.r32(edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x73803du); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x73803du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_73803d:;
    ecx = e.r32(0x10909b0u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_73804f;
    edx = e.r32(ecx);
    eax = e.r32(edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x73804fu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x73804fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_73804f:;
    ecx = e.r32(0xf8aefcu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_738061;
    edx = e.r32(ecx);
    eax = e.r32(edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x738061u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x738061u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_738061:;
    ecx = e.r32(0xf8c218u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_738073;
    edx = e.r32(ecx);
    eax = e.r32(edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x738073u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x738073u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_738073:;
    ecx = e.r32(0xe1aea0u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_738085;
    edx = e.r32(ecx);
    eax = e.r32(edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x738085u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x738085u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_738085:;
    ecx = e.r32(0xf8c210u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_738097;
    edx = e.r32(ecx);
    eax = e.r32(edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x738097u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x738097u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_738097:;
    ecx = e.r32(0xf8c280u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7380a9;
    edx = e.r32(ecx);
    eax = e.r32(edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7380a9u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x7380a9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_7380a9:;
    ecx = e.r32(0xf8d39cu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7380bb;
    edx = e.r32(ecx);
    eax = e.r32(edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7380bbu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x7380bbu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_7380bb:;
    ecx = e.r32(0xf8bbf0u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7380cd;
    edx = e.r32(ecx);
    eax = e.r32(edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7380cdu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x7380cdu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_7380cd:;
    ecx = e.r32(0xf8c274u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7380df;
    edx = e.r32(ecx);
    eax = e.r32(edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7380dfu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x7380dfu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_7380df:;
    ecx = e.r32(0xf8bbf4u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7380f1;
    edx = e.r32(ecx);
    eax = e.r32(edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7380f1u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x7380f1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_7380f1:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1du; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    e.sw32(esp + 0x10u, ebx);
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x738106u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x738106u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0xcu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_738124;
    ecx = e.sr32(esp + 0x8u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcfeb80u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x738121u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x738121u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_738124:;
    e.sw32(esp + 0x20u, ebx);
    { e.retslot(esp - 4, 0x73812du); CallRet r = e.call(0x4fc150u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73812du, 0); eax = r.eax; edx = r.edx; }   // BSP_FileStoreFactory_GetSingleton
    edx = esp + 0x8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x738139u); CallRet r = e.call(0xbe80b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x738139u, 0); eax = r.eax; edx = r.edx; }   // BSP_FileStoreFactory_GetOrCreate
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x738140u); CallRet r = e.call(0xbe7130u, ecx, A, 1, RET_EAX, edx); e.popchk(0x738140u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_FileStore_RemoveFile
    ecx = e.sr32(esp + 0xcu);
    esi = (u32)(esi | 0xffffffffu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, esi);
    if (zf) goto L_738166;
    eax = e.sr32(esp + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x73815fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x73815fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x738166u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x738166u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_738166:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x24u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    e.sw32(esp + 0x10u, ebx);
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x73817bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x73817bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0xcu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_738199;
    ecx = e.sr32(esp + 0x8u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcfeb58u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x738196u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x738196u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_738199:;
    e.sw32(esp + 0x20u, 0x1u);
    { e.retslot(esp - 4, 0x7381a6u); CallRet r = e.call(0x4fc150u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7381a6u, 0); eax = r.eax; edx = r.edx; }   // BSP_FileStoreFactory_GetSingleton
    edx = esp + 0x8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7381b2u); CallRet r = e.call(0xbe80b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7381b2u, 0); eax = r.eax; edx = r.edx; }   // BSP_FileStoreFactory_GetOrCreate
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7381b9u); CallRet r = e.call(0xbe7130u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7381b9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_FileStore_RemoveFile
    eax = e.sr32(esp + 0xcu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, esi);
    if (zf) goto L_7381dc;
    ecx = e.sr32(esp + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x7381d5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x7381d5u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x7381dcu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x7381dcu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_7381dc:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x2bu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    e.sw32(esp + 0x10u, ebx);
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7381f1u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x7381f1u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0xcu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_73820f;
    ecx = e.sr32(esp + 0x8u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcfeb2cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x73820cu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x73820cu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_73820f:;
    e.sw32(esp + 0x20u, 0x2u);
    { e.retslot(esp - 4, 0x73821cu); CallRet r = e.call(0x4fc150u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73821cu, 0); eax = r.eax; edx = r.edx; }   // BSP_FileStoreFactory_GetSingleton
    edx = esp + 0x8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x738228u); CallRet r = e.call(0xbe80b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x738228u, 0); eax = r.eax; edx = r.edx; }   // BSP_FileStoreFactory_GetOrCreate
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x73822fu); CallRet r = e.call(0xbe7130u, ecx, A, 1, RET_EAX, edx); e.popchk(0x73822fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_FileStore_RemoveFile
    ecx = e.sr32(esp + 0xcu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, esi);
    if (zf) goto L_738252;
    eax = e.sr32(esp + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x73824bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x73824bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x738252u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x738252u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_738252:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x25u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x738267u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x738267u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_738285;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcfeb04u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x738282u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x738282u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_738285:;
    e.sw32(esp + 0x20u, 0x3u);
    { e.retslot(esp - 4, 0x738292u); CallRet r = e.call(0x4fc150u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x738292u, 0); eax = r.eax; edx = r.edx; }   // BSP_FileStoreFactory_GetSingleton
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x73829eu); CallRet r = e.call(0xbe80b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x73829eu, 0); eax = r.eax; edx = r.edx; }   // BSP_FileStoreFactory_GetOrCreate
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7382a5u); CallRet r = e.call(0xbe7130u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7382a5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_FileStore_RemoveFile
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, esi);
    if (zf) goto L_7382c8;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x7382c1u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x7382c1u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x7382c8u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x7382c8u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_7382c8:;
    ecx = e.r32(0xf8c26cu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7382da;
    eax = e.r32(ecx);
    edx = e.r32(eax);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7382dau); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x7382dau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_7382da:;
    { e.retslot(esp - 4, 0x7382dfu); CallRet r = e.call(0x736250u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7382dfu, 0); eax = r.eax; edx = r.edx; }   // BSP_Singleton_Destroy_00f8bc5c
    { e.retslot(esp - 4, 0x7382e4u); CallRet r = e.call(0x415350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7382e4u, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonLifetime_GetManager
    ecx = e.r32(0xf8bc4cu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7382f2u); CallRet r = e.call(0xbcfca0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7382f2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SingletonLifetime_Unregister
    ecx = e.r32(0xf8bc4cu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_73830a;
    edx = e.r32(ecx);
    eax = e.r32(edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x738304u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x738304u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(0xf8bc4cu, ebx);
L_73830a:;
    { e.retslot(esp - 4, 0x73830fu); CallRet r = e.call(0x736300u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73830fu, 0); eax = r.eax; edx = r.edx; }   // BSP_Singleton_Destroy_00f8bf44
    { e.retslot(esp - 4, 0x738314u); CallRet r = e.call(0x7363b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x738314u, 0); eax = r.eax; edx = r.edx; }   // BSP_Singleton_Destroy_0109cf14
    { e.retslot(esp - 4, 0x738319u); CallRet r = e.call(0xbbc5d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x738319u, 0); eax = r.eax; edx = r.edx; }   // BSP_GlobalObject_Destroy_01090900
    { e.retslot(esp - 4, 0x73831eu); CallRet r = e.call(0x736930u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73831eu, 0); eax = r.eax; edx = r.edx; }   // BSP_Singleton_Destroy_00f8d420
    { e.retslot(esp - 4, 0x738323u); CallRet r = e.call(0x7369e0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x738323u, 0); eax = r.eax; edx = r.edx; }   // BSP_Singleton_Destroy_01090490
    { e.retslot(esp - 4, 0x738328u); CallRet r = e.call(0x7361a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x738328u, 0); eax = r.eax; edx = r.edx; }   // BSP_Singleton_Destroy_00f8bbf8
    { e.retslot(esp - 4, 0x73832du); CallRet r = e.call(0xbb4db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73832du, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = 0xcfeaecu;
    { e.retslot(esp - 4, 0x738337u); CallRet r = e.call(0x4c9c90u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x738337u, 0); edx = r.edx; }   // BSP_Trace_MessageStub
    { e.retslot(esp - 4, 0x73833cu); CallRet r = e.call(0x888750u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73833cu, 0); edx = r.edx; }   // 
    ecx = e.r32(0xe1aed4u);
    esi = e.sr32(esp); esp += 4;
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp); esp += 4;
    if (zf) goto L_738350;
    edx = e.r32(ecx);
    eax = e.r32(edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x738350u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x738350u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_738350:;
    ecx = e.sr32(esp + 0x10u);
    ;
    esp = (u32)(esp + 0x1cu);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x518250 BSP_FrontEndFrame_SelectLayoutSet: 345 lenh exe, ret 0x8
template <int PC, class E> CallRet l_518250(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc6a91bu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x24u);
    eax = e.sr32(esp + 0x34u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    e.sw32(esp + 0x8u, ebx);
    { u32 A = eax, B = (u32)(e.r32(ecx + 0x160u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x4u, ecx);
    if (zf) goto L_51868f;
    { u8 A = e.sr8(esp + 0x3cu), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    if (zf) goto L_5183e0;
    ebx = ecx;
    ebx = (u32)(ebx + 0xcu);
    e.sw32(esp + 0x18u, 0xdu);
    ecx = ecx;
L_5182a0:;
    ebp = 0u;
    esi = ebx;
L_5182a4:;
    { u32 A = ebp, B = (u32)(e.sr32(esp + 0x44u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5182e7;
    eax = e.r32(esi);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_5182e7;
    ecx = e.r32(eax + 0x4u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_5182c9;
    { e.retslot(esp - 4, 0x5182bdu); CallRet r = e.call(0x4c12b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x5182bdu, 0); eax = r.eax; edx = r.edx; }   // BSP_GuiManager_GetOrCreate
    edx = e.r32(esi);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5182c7u); CallRet r = e.call(0xaa31f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x5182c7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiManager_RemoveAndDestroyPage
    goto L_5182e1;
L_5182c9:;
    edi = e.r32(esi);
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5182d5u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0x5182d5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_5182e1;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x5182e1u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x5182e1u, 0); eax = r.eax; edx = r.edx; }   // 
L_5182e1:;
    e.w32(esi, 0x0u);
L_5182e7:;
    ebp = (u32)(ebp + 0x1u);
    esi = (u32)(esi + 0x34u);
    { u32 A = ebp, B = (u32)(0x5u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_5182a4; }
    ebx = (u32)(ebx + 0x4u);
    { u32 A = e.sr32(esp + 0x18u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; e.sw32(esp + 0x18u, R); (void)R; }
    if (!zf) { e.tick(); goto L_5182a0; }
    ebx = e.sr32(esp + 0x10u);
    ebx = (u32)(ebx + 0x110u);
    e.sw32(esp + 0x18u, 0x2u);
    edi = edi;
L_518310:;
    ebp = 0u;
    esi = ebx;
L_518314:;
    { u32 A = ebp, B = (u32)(e.sr32(esp + 0x44u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_518357;
    eax = e.r32(esi);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_518357;
    ecx = e.r32(eax + 0x4u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_518339;
    { e.retslot(esp - 4, 0x51832du); CallRet r = e.call(0x4c12b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x51832du, 0); eax = r.eax; edx = r.edx; }   // BSP_GuiManager_GetOrCreate
    edx = e.r32(esi);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x518337u); CallRet r = e.call(0xaa31f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x518337u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiManager_RemoveAndDestroyPage
    goto L_518351;
L_518339:;
    edi = e.r32(esi);
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x518345u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0x518345u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_518351;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x518351u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x518351u, 0); eax = r.eax; edx = r.edx; }   // 
L_518351:;
    e.w32(esi, 0x0u);
L_518357:;
    ebp = (u32)(ebp + 0x1u);
    esi = (u32)(esi + 0x8u);
    { u32 A = ebp, B = (u32)(0x5u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_518314; }
    ebx = (u32)(ebx + 0x4u);
    { u32 A = e.sr32(esp + 0x18u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; e.sw32(esp + 0x18u, R); (void)R; }
    if (!zf) { e.tick(); goto L_518310; }
    ebx = e.sr32(esp + 0x10u);
    ebx = (u32)(ebx + 0x138u);
    e.sw32(esp + 0x18u, 0x2u);
    edi = edi;
L_518380:;
    ebp = 0u;
    esi = ebx;
L_518384:;
    { u32 A = ebp, B = (u32)(e.sr32(esp + 0x44u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5183c7;
    eax = e.r32(esi);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_5183c7;
    ecx = e.r32(eax + 0x4u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_5183a9;
    { e.retslot(esp - 4, 0x51839du); CallRet r = e.call(0x4c12b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x51839du, 0); eax = r.eax; edx = r.edx; }   // BSP_GuiManager_GetOrCreate
    edx = e.r32(esi);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5183a7u); CallRet r = e.call(0xaa31f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x5183a7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiManager_RemoveAndDestroyPage
    goto L_5183c1;
L_5183a9:;
    edi = e.r32(esi);
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5183b5u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0x5183b5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_5183c1;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x5183c1u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x5183c1u, 0); eax = r.eax; edx = r.edx; }   // 
L_5183c1:;
    e.w32(esi, 0x0u);
L_5183c7:;
    ebp = (u32)(ebp + 0x1u);
    esi = (u32)(esi + 0x8u);
    { u32 A = ebp, B = (u32)(0x5u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_518384; }
    ebx = (u32)(ebx + 0x4u);
    { u32 A = e.sr32(esp + 0x18u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; e.sw32(esp + 0x18u, R); (void)R; }
    if (!zf) { e.tick(); goto L_518380; }
    ebx = e.sr32(esp + 0x14u);
L_5183e0:;
    eax = e.sr32(esp + 0x44u);
    ecx = e.sr32(esp + 0x10u);
    eax = eax * 0x34u;
    edi = eax + ecx + 0xcu;
    ebp = eax + 0xe08500u;
    e.sw32(esp + 0x18u, 0xdu);
    ecx = ecx;
L_518400:;
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = e.r32(ebp);
    if (!zf) goto L_5184a6;
    eax = 0u;
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_518475;
    e.sw32(esp + 0x1cu, eax);
    e.sw32(esp + 0x20u, eax);
    eax = esi;
    edx = eax + 0x1u;
L_518420:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_518420; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x518437u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x518437u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_518451;
    edx = e.sr32(esp + 0x1cu);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x51844eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x51844eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_518451:;
    ebx = (u32)(ebx | 0x1u);
    e.sw32(esp + 0x3cu, 0x0u);
    e.sw32(esp + 0x14u, ebx);
    { e.retslot(esp - 4, 0x518465u); CallRet r = e.call(0x4c12b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x518465u, 0); eax = r.eax; edx = r.edx; }   // BSP_GuiManager_GetOrCreate
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x518475u); CallRet r = e.call(0xaa5840u, ecx, A, 3, RET_EAX, edx); e.popchk(0x518475u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_GuiManager_LoadPage
L_518475:;
    { u8 A = (u8)ebx, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(edi, eax);
    e.sw32(esp + 0x3cu, 0xffffffffu);
    if (zf) goto L_5184a6;
    ecx = e.sr32(esp + 0x20u);
    ebx = (u32)(ebx & 0xfffffffeu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_5184a6;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x51849fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x51849fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5184a6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x5184a6u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_5184a6:;
    ebp = (u32)(ebp + 0x4u);
    edi = (u32)(edi + 0x4u);
    { u32 A = e.sr32(esp + 0x18u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; e.sw32(esp + 0x18u, R); (void)R; }
    if (!zf) { e.tick(); goto L_518400; }
    eax = e.sr32(esp + 0x44u);
    edx = e.sr32(esp + 0x10u);
    edi = edx + eax * 8 + 0x110u;
    ebp = eax * 8 + 0xe08604u;
    e.sw32(esp + 0x18u, 0x2u);
    goto L_5184e0;
L_5184e0:;
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = e.r32(ebp);
    if (!zf) goto L_518586;
    eax = 0u;
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_518555;
    e.sw32(esp + 0x24u, eax);
    e.sw32(esp + 0x28u, eax);
    eax = esi;
    edx = eax + 0x1u;
L_518500:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_518500; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x518517u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x518517u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_518531;
    ecx = e.sr32(esp + 0x24u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x51852eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x51852eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_518531:;
    ebx = (u32)(ebx | 0x2u);
    e.sw32(esp + 0x3cu, 0x1u);
    e.sw32(esp + 0x14u, ebx);
    { e.retslot(esp - 4, 0x518545u); CallRet r = e.call(0x4c12b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x518545u, 0); eax = r.eax; edx = r.edx; }   // BSP_GuiManager_GetOrCreate
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x2cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x518555u); CallRet r = e.call(0xaa5840u, ecx, A, 3, RET_EAX, edx); e.popchk(0x518555u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_GuiManager_LoadPage
L_518555:;
    { u8 A = (u8)ebx, B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(edi, eax);
    e.sw32(esp + 0x3cu, 0xffffffffu);
    if (zf) goto L_518586;
    ecx = e.sr32(esp + 0x28u);
    ebx = (u32)(ebx & 0xfffffffdu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_518586;
    eax = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x51857fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x51857fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x518586u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x518586u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_518586:;
    ebp = (u32)(ebp + 0x4u);
    edi = (u32)(edi + 0x4u);
    { u32 A = e.sr32(esp + 0x18u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; e.sw32(esp + 0x18u, R); (void)R; }
    if (!zf) { e.tick(); goto L_5184e0; }
    eax = e.sr32(esp + 0x44u);
    ecx = e.sr32(esp + 0x10u);
    edi = ecx + eax * 8 + 0x138u;
    ebp = eax * 8 + 0xe0862cu;
    e.sw32(esp + 0x18u, 0x2u);
    goto L_5185c0;
L_5185c0:;
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = e.r32(ebp);
    if (!zf) goto L_518666;
    eax = 0u;
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_518635;
    e.sw32(esp + 0x2cu, eax);
    e.sw32(esp + 0x30u, eax);
    eax = esi;
    edx = eax + 0x1u;
L_5185e0:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_5185e0; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5185f7u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x5185f7u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x30u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_518611;
    edx = e.sr32(esp + 0x2cu);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x51860eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x51860eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_518611:;
    ebx = (u32)(ebx | 0x4u);
    e.sw32(esp + 0x3cu, 0x2u);
    e.sw32(esp + 0x14u, ebx);
    { e.retslot(esp - 4, 0x518625u); CallRet r = e.call(0x4c12b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x518625u, 0); eax = r.eax; edx = r.edx; }   // BSP_GuiManager_GetOrCreate
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x518635u); CallRet r = e.call(0xaa5840u, ecx, A, 3, RET_EAX, edx); e.popchk(0x518635u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_GuiManager_LoadPage
L_518635:;
    { u8 A = (u8)ebx, B = (u8)(0x4u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(edi, eax);
    e.sw32(esp + 0x3cu, 0xffffffffu);
    if (zf) goto L_518666;
    ecx = e.sr32(esp + 0x30u);
    ebx = (u32)(ebx & 0xfffffffbu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_518666;
    eax = e.sr32(esp + 0x2cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x51865fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x51865fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x518666u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x518666u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_518666:;
    ebp = (u32)(ebp + 0x4u);
    edi = (u32)(edi + 0x4u);
    { u32 A = e.sr32(esp + 0x18u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; e.sw32(esp + 0x18u, R); (void)R; }
    if (!zf) { e.tick(); goto L_5185c0; }
    { u8 A = e.sr8(esp + 0x48u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    if (zf) goto L_51868f;
    edx = e.sr32(esp + 0x38u);
    eax = e.sr32(esp + 0x4u);
    e.w32(eax + 0x160u, edx);
L_51868f:;
    ecx = e.sr32(esp + 0x28u);
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x30u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x69ba20 BSP_SingletonBase_Destruct_00e198e8: 3 lenh exe, ret 0x0
template <int PC, class E> CallRet l_69ba20(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    e.w32(0xe198e8u, 0x0u);
    e.w32(ecx, 0xce3818u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x4c8f00 BSP_HintDefinition_Destruct_004c8f00: 153 lenh exe, ret 0x0
template <int PC, class E> CallRet l_4c8f00(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc653a1u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.sw32(esp + 0x4u, esi);
    eax = e.r32(esi + 0x11cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, 0xau);
    if (zf) goto L_4c8f48;
    ecx = e.r32(esi + 0x118u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c8f41u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c8f41u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c8f48u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c8f48u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4c8f48:;
    { u32 V = 0x4c5720u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x18u; esp -= 4; e.sw32(esp, V); }
    eax = esi + 0x54u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x4c8f5fu); CallRet r = e.call(0xbf7c6eu, ecx, A, 4, RET_EAX, edx); e.popchk(0x4c8f5fu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    eax = e.r32(esi + 0x4cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x10u, 0x8u);
    if (zf) goto L_4c8f81;
    ecx = e.r32(esi + 0x48u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c8f7au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c8f7au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c8f81u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c8f81u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4c8f81:;
    eax = e.r32(esi + 0x44u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x10u, 0x7u);
    if (zf) goto L_4c8fa3;
    ecx = e.r32(esi + 0x40u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c8f9cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c8f9cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c8fa3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c8fa3u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4c8fa3:;
    eax = e.r32(esi + 0x3cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x10u, 0x6u);
    if (zf) goto L_4c8fc5;
    ecx = e.r32(esi + 0x38u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c8fbeu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c8fbeu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c8fc5u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c8fc5u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4c8fc5:;
    eax = e.r32(esi + 0x34u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x10u, 0x5u);
    if (zf) goto L_4c8fe7;
    ecx = e.r32(esi + 0x30u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c8fe0u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c8fe0u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c8fe7u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c8fe7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4c8fe7:;
    eax = e.r32(esi + 0x2cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x10u, 0x4u);
    if (zf) goto L_4c9009;
    ecx = e.r32(esi + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c9002u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c9002u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c9009u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c9009u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4c9009:;
    eax = e.r32(esi + 0x24u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x10u, 0x3u);
    if (zf) goto L_4c902b;
    ecx = e.r32(esi + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c9024u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c9024u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c902bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c902bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4c902b:;
    eax = e.r32(esi + 0x1cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x10u, 0x2u);
    if (zf) goto L_4c904d;
    ecx = e.r32(esi + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c9046u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c9046u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c904du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c904du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4c904d:;
    eax = e.r32(esi + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x10u, 0x1u);
    if (zf) goto L_4c906f;
    ecx = e.r32(esi + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c9068u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c9068u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c906fu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c906fu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4c906f:;
    eax = e.r32(esi + 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x10u, 0x0u);
    if (zf) goto L_4c9091;
    ecx = e.r32(esi + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c908au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c908au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c9091u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c9091u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4c9091:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, 0xffffffffu);
    if (zf) goto L_4c90b5;
    esi = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c90aeu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c90aeu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c90b5u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c90b5u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4c90b5:;
    ecx = e.sr32(esp + 0x8u);
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x53bcc0 BSP_FrameStats_FormatLines: 501 lenh exe, ret 0x4
template <int PC, class E> CallRet l_53bcc0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xffffffc0u);
    esp = (u32)(esp - 0x2bcu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 A = e.r32(esi + 0x8u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0xb4u, 0x0u);
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    if (!zf) goto L_53bfac;
    ecx = e.r32(esi + 0x10u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53bcf0u); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53bcf0u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    ecx = e.r32(esi + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53bcffu); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53bcffu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    ecx = e.r32(esi + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53bd0eu); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53bd0eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    ecx = e.r32(esi + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53bd1du); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53bd1du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    x1 = X{{e.r32(0xd7a238u), 0u, 0u, 0u}};
    x0 = X{{e.sr32(ebp + 0x8u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_53bd37;
    e.sw32(esp + 0x20u, x1.u[0]);
    goto L_53bd52;
L_53bd37:;
    x1 = X{{e.r32(0xce4c04u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_53bd4c;
    e.sw32(esp + 0x20u, x1.u[0]);
    goto L_53bd52;
L_53bd4c:;
    e.sw32(esp + 0x20u, x0.u[0]);
L_53bd52:;
    ecx = e.r32(0x109cefcu);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x4u);
    { e.retslot(esp - 4, 0x53bd5fu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x53bd5fu, 0); eax = r.eax; edx = r.edx; }   // 
    e.sw32(esp + 0x28u, eax);
    s0 = (double)(i32)e.sr32(esp + 0x28u);
    esp = (u32)(esp - 0x8u);
    eax = esp + 0xb8u;
    s0 = xmul<PC>(s0, e.r64f(0xcedb38u));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    e.sw64f(esp, s0);
    { u32 V = 0xcedb2cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x53bd8du); CallRet r = e.call(0x53bab0u, ecx, A, 4, RET_EAX, edx); e.popchk(0x53bd8du, 0); eax = r.eax; edx = r.edx; }   // BSP_FrameStats_Printf   // f_merge_ready: %%f double = 2 words
    esp = (u32)(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x20u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53bda2u); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53bda2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    ecx = e.r32(esi + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xb4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53bdb4u); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53bdb4u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    ecx = e.r32(esi + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xb4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53bdc6u); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53bdc6u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    ecx = e.r32(0xf8d394u);
    { e.retslot(esp - 4, 0x53bdd1u); CallRet r = e.call(0xb1fef0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x53bdd1u, 0); edx = r.edx; eax = r.eax; }   // BSP_D3D9Renderer_GetDevice
    ecx = e.r32(eax);
    edx = e.r32(ecx + 0x10u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x53bdd9u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x53bdd9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x24u, eax);
    s0 = (double)(i32)e.sr32(esp + 0x24u);
    if ((sf==of)) goto L_53bdeb;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_53bdeb:;
    s0 = xmul<PC>(s0, e.r64f(0xcedb38u));
    esp = (u32)(esp - 0x8u);
    eax = esp + 0xb8u;
    e.sw64f(esp, s0);
    { u32 V = 0xcedb20u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x53be09u); CallRet r = e.call(0x53bab0u, ecx, A, 4, RET_EAX, edx); e.popchk(0x53be09u, 0); eax = r.eax; edx = r.edx; }   // BSP_FrameStats_Printf   // f_merge_ready: %%f double = 2 words
    esp = (u32)(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x2cu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53be1eu); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53be1eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    ecx = e.r32(esi + 0x30u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xb4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53be30u); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53be30u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    ecx = e.r32(esi + 0x34u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xb4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53be42u); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53be42u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    s0 = ld(e.srf(esp + 0x28u));
    esp = (u32)(esp - 0x8u);
    e.sw64f(esp, s0);
    ecx = esp + 0xb8u;
    { u32 V = 0xcedb14u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x53be5eu); CallRet r = e.call(0x53bab0u, ecx, A, 4, RET_EAX, edx); e.popchk(0x53be5eu, 0); eax = r.eax; edx = r.edx; }   // BSP_FrameStats_Printf   // f_merge_ready: %%f double = 2 words
    ecx = e.r32(esi + 0x38u);
    esp = (u32)(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xb4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53be73u); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53be73u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    ecx = e.r32(esi + 0x3cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xb4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53be85u); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53be85u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x40u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53be97u); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53be97u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    s0 = ld(e.rf(esi + 0x68u));
    s0 = xmul<PC>(s0, e.r64f(0xce47a0u));
    eax = (u32)ftol_sse(s0);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xb4u;
    { u32 V = 0xcedb08u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53beb8u); CallRet r = e.call(0x53bab0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53beb8u, 0); eax = r.eax; edx = r.edx; }   // BSP_FrameStats_Printf
    ecx = e.r32(esi + 0x44u);
    esp = (u32)(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xb4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53becdu); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53becdu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x48u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53bedfu); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53bedfu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    ecx = e.r32(esi + 0x4cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xb4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53bef1u); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53bef1u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    s0 = ld(e.rf(esi + 0x6cu));
    s0 = xmul<PC>(s0, e.r64f(0xce47a0u));
    eax = (u32)ftol_sse(s0);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xb4u;
    { u32 V = 0xcedafcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53bf12u); CallRet r = e.call(0x53bab0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53bf12u, 0); eax = r.eax; edx = r.edx; }   // BSP_FrameStats_Printf
    esp = (u32)(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x50u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53bf27u); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53bf27u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    ecx = e.r32(esi + 0x54u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xb4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53bf39u); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53bf39u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    ecx = e.r32(esi + 0x58u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xb4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53bf4bu); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53bf4bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    s0 = ld(e.rf(esi + 0x70u));
    s0 = xmul<PC>(s0, e.r64f(0xce47a0u));
    eax = (u32)ftol_sse(s0);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb4u;
    { u32 V = 0xcedaf0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53bf6cu); CallRet r = e.call(0x53bab0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x53bf6cu, 0); eax = r.eax; edx = r.edx; }   // BSP_FrameStats_Printf
    ecx = e.r32(esi + 0x5cu);
    esp = (u32)(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xb4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53bf81u); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53bf81u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    ecx = e.r32(esi + 0x60u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xb4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53bf93u); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53bf93u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x64u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53bfa5u); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53bfa5u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    esi = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_53bfac:;
    ecx = e.r32(esi + 0x20u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53bfb4u); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53bfb4u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    ecx = e.r32(esi + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53bfc3u); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53bfc3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    ecx = e.r32(esi + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53bfd2u); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53bfd2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    ecx = e.r32(esi + 0x2cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53bfe1u); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53bfe1u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    ecx = e.r32(esi + 0x30u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53bff0u); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53bff0u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    ecx = e.r32(esi + 0x34u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53bfffu); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53bfffu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    ecx = e.r32(esi + 0x38u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53c00eu); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53c00eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    ecx = e.r32(esi + 0x3cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53c01du); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53c01du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    ecx = e.r32(esi + 0x40u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53c02cu); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53c02cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    ecx = e.r32(esi + 0x44u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53c03bu); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53c03bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    ecx = e.r32(esi + 0x48u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53c04au); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53c04au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    ecx = e.r32(esi + 0x4cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53c059u); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53c059u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    ecx = e.r32(esi + 0x50u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53c068u); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53c068u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    ecx = e.r32(esi + 0x54u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53c077u); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53c077u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    ecx = e.r32(esi + 0x58u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53c086u); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53c086u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    edx = e.r32(0xe188a8u);
    { u32 A = e.r32(edx + 0x1fe4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_53c276;
    ecx = e.r32(edx + 0x2078u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_53c0a9;
    ecx = e.r32(edx + 0x207cu);
L_53c0a9:;
    eax = e.r32(ecx + 0x88u);
    eax = (u32)(eax + e.r32(ecx + 0x80u));
    eax = (u32)(eax + e.r32(ecx + 0x78u));
    eax = (u32)(eax + e.r32(ecx + 0x70u));
    eax = (u32)(eax + e.r32(ecx + 0x68u));
    eax = (u32)(eax + e.r32(ecx + 0x60u));
    eax = (u32)(eax + e.r32(ecx + 0x58u));
    eax = (u32)(eax + e.r32(ecx + 0x50u));
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x24u, eax);
    s0 = (double)(i32)e.sr32(esp + 0x24u);
    if ((sf==of)) goto L_53c0d9;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_53c0d9:;
    s1 = e.r64f(0xcedae8u);
    ecx = e.r32(edx + 0x2078u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    s0 = xmul<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x20u, st32(s1));
    if (!zf) goto L_53c0f7;
    ecx = e.r32(edx + 0x207cu);
L_53c0f7:;
    eax = e.r32(ecx + 0x84u);
    eax = (u32)(eax + e.r32(ecx + 0x7cu));
    eax = (u32)(eax + e.r32(ecx + 0x74u));
    eax = (u32)(eax + e.r32(ecx + 0x6cu));
    eax = (u32)(eax + e.r32(ecx + 0x64u));
    eax = (u32)(eax + e.r32(ecx + 0x5cu));
    eax = (u32)(eax + e.r32(ecx + 0x54u));
    eax = (u32)(eax + e.r32(ecx + 0x4cu));
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x24u, eax);
    s1 = (double)(i32)e.sr32(esp + 0x24u);
    if ((sf==of)) goto L_53c124;
    s1 = xadd<PC>(s1, ld(e.rf(0xce3978u)));
L_53c124:;
    eax = e.r32(edx + 0x2078u);
    s1 = xmul<PC>(s1, s0);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.swf(esp + 0x28u, st32(s1));
    if (!zf) goto L_53c13a;
    eax = e.r32(edx + 0x207cu);
L_53c13a:;
    eax = e.r32(eax + 0x90u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x24u, eax);
    s1 = (double)(i32)e.sr32(esp + 0x24u);
    if ((sf==of)) goto L_53c152;
    s1 = xadd<PC>(s1, ld(e.rf(0xce3978u)));
L_53c152:;
    eax = e.r32(edx + 0x2078u);
    s1 = xmul<PC>(s1, s0);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.swf(esp + 0x24u, st32(s1));
    if (!zf) goto L_53c168;
    eax = e.r32(edx + 0x207cu);
L_53c168:;
    ecx = e.r32(eax + 0x8cu);
    s1 = (double)(i32)e.r32(eax + 0x8cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf==of)) goto L_53c17e;
    s1 = xadd<PC>(s1, ld(e.rf(0xce3978u)));
L_53c17e:;
    s0 = xmul<PC>(s0, s1);
    esp = (u32)(esp - 0x18u);
    edx = esp + 0x48u;
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    e.sw64f(esp + 0x10u, s0);
    s1 = ld(e.srf(esp + 0x38u));
    e.sw64f(esp + 0x8u, s1);
    s0 = xadd<PC>(s0, s1);
    e.sw64f(esp, s0);
    { u32 V = 0xcedaccu; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x53c1abu); CallRet r = e.call(0x4f9a80u, ecx, A, 8, RET_EAX, edx); e.popchk(0x53c1abu, 0); eax = r.eax; edx = r.edx; }   // BSP_FormatString128   // f_merge_ready: %%f double = 2 words
    eax = esp + 0x50u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xd4u;
    { u32 V = 0x210u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28), e.sr32(esp + 32), e.sr32(esp + 36), e.sr32(esp + 40)}; e.retslot(esp - 4, 0x53c1c2u); CallRet r = e.call(0xbf97cbu, ecx, A, 11, RET_EAX, edx); e.popchk(0x53c1c2u, 0); eax = r.eax; edx = r.edx; }   // 
    s0 = ld(e.srf(esp + 0x58u));
    esp = (u32)(esp + 0x14u);
    e.sw64f(esp + 0x10u, s0);
    edx = esp + 0x48u;
    s1 = ld(e.srf(esp + 0x3cu));
    e.sw64f(esp + 0x8u, s1);
    s0 = xadd<PC>(s0, s1);
    e.sw64f(esp, s0);
    { u32 V = 0xcedab0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x53c1e9u); CallRet r = e.call(0x4f9a80u, ecx, A, 8, RET_EAX, edx); e.popchk(0x53c1e9u, 0); eax = r.eax; edx = r.edx; }   // BSP_FormatString128   // f_merge_ready: %%f double = 2 words
    eax = esp + 0x50u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xd4u;
    { u32 V = 0x210u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28), e.sr32(esp + 32), e.sr32(esp + 36), e.sr32(esp + 40)}; e.retslot(esp - 4, 0x53c200u); CallRet r = e.call(0xbf97cbu, ecx, A, 11, RET_EAX, edx); e.popchk(0x53c200u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(0xe188a8u);
    eax = e.r32(ecx + 0x2078u);
    esp = (u32)(esp + 0x2cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_53c217;
    ecx = eax;
    goto L_53c21d;
L_53c217:;
    ecx = e.r32(ecx + 0x207cu);
L_53c21d:;
    { e.retslot(esp - 4, 0x53c222u); CallRet r = e.call(0x53bb40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x53c222u, 0); edx = r.edx; eax = r.eax; }   // BSP_FrameStats_ResetAccumulators
    eax = e.r32(0xe188a8u);
    { u32 A = e.r32(eax + 0x1fe4u), B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_53c238;
    ecx = e.r32(eax + 0x2174u);
    goto L_53c23e;
L_53c238:;
    ecx = e.r32(eax + 0x2170u);
L_53c23e:;
    edx = e.r32(eax + 0x2178u);
    eax = e.r32(eax + 0x217cu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { u32 V = 0xceda98u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x53c25cu); CallRet r = e.call(0x4f9a80u, ecx, A, 5, RET_EAX, edx); e.popchk(0x53c25cu, 0); eax = r.eax; edx = r.edx; }   // BSP_FormatString128
    edx = esp + 0x44u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xc8u;
    { u32 V = 0x210u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x53c273u); CallRet r = e.call(0xbf97cbu, ecx, A, 8, RET_EAX, edx); e.popchk(0x53c273u, 0); eax = r.eax; edx = r.edx; }   // 
    esp = (u32)(esp + 0x20u);
L_53c276:;
    x1 = X{{e.r32(0xd7a238u), 0u, 0u, 0u}};
    x0 = X{{e.sr32(ebp + 0x8u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_53c293;
    e.sw32(esp + 0x20u, x1.u[0]);
    goto L_53c405;
L_53c293:;
    x1 = X{{e.r32(0xce4c04u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_53c3ee;
    x0 = x1;
    e.sw32(esp + 0x20u, x0.u[0]);
L_53c2ad:;
    s0 = ld(e.srf(esp + 0x20u));
    esp = (u32)(esp - 0x8u);
    s0 = xdiv<PC>(e.r64f(0xce47a0u), s0);
    edx = (u32)ftol_sse(ld(fbits(x0.u[0])));
    eax = esp + 0x38u;
    e.sw64f(esp, s0);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xceda84u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
L_53c2cc:;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x53c2d1u); CallRet r = e.call(0x4f9a80u, ecx, A, 5, RET_EAX, edx); e.popchk(0x53c2d1u, 0); eax = r.eax; edx = r.edx; }   // BSP_FormatString128   // f_merge_ready: %%f double = 2 words
    esp = (u32)(esp + 0x14u);
    ecx = esp + 0x30u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xb4u;
    { u32 V = 0x210u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x53c2ebu); CallRet r = e.call(0xbf97cbu, ecx, A, 3, RET_EAX, edx); e.popchk(0x53c2ebu, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(0x109cefcu);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x4u);
    esp = (u32)(esp + 0xcu);
    { e.retslot(esp - 4, 0x53c2fbu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x53c2fbu, 0); eax = r.eax; edx = r.edx; }   // 
    e.sw32(esp + 0x24u, eax);
    s0 = (double)(i32)e.sr32(esp + 0x24u);
    esp = (u32)(esp - 0x8u);
    eax = esp + 0x38u;
    s0 = xmul<PC>(s0, e.r64f(0xcedb38u));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    e.sw64f(esp, s0);
    { u32 V = 0xceda74u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x53c326u); CallRet r = e.call(0x4f9a80u, ecx, A, 4, RET_EAX, edx); e.popchk(0x53c326u, 0); eax = r.eax; edx = r.edx; }   // BSP_FormatString128   // f_merge_ready: %%f double = 2 words
    ecx = esp + 0x40u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xc4u;
    { u32 V = 0x210u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0x53c33du); CallRet r = e.call(0xbf97cbu, ecx, A, 7, RET_EAX, edx); e.popchk(0x53c33du, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(esi + 0x10u);
    esp = (u32)(esp + 0x1cu);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xb4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53c352u); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53c352u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    x0 = X{{e.r32(esi + 0x7cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x20u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x20u));
    s0 = xdiv<PC>(e.r64f(0xce47a0u), s0);
    eax = (u32)ftol_sse(s0);
    ecx = (u32)ftol_sse(ld(fbits(e.sr32(esp + 0x20u))));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xb8u;
    { u32 V = 0xceda60u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x53c386u); CallRet r = e.call(0x53bab0u, ecx, A, 4, RET_EAX, edx); e.popchk(0x53c386u, 0); eax = r.eax; edx = r.edx; }   // BSP_FrameStats_Printf
    ecx = e.r32(esi + 0x18u);
    esp = (u32)(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xb4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53c39bu); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53c39bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    x0 = X{{e.r32(esi + 0x80u), 0u, 0u, 0u}};
    e.sw32(esp + 0x20u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x20u));
    s0 = xdiv<PC>(e.r64f(0xce47a0u), s0);
    eax = (u32)ftol_sse(s0);
    ecx = (u32)ftol_sse(ld(fbits(e.sr32(esp + 0x20u))));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xb8u;
    { u32 V = 0xceda4cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x53c3d2u); CallRet r = e.call(0x53bab0u, ecx, A, 4, RET_EAX, edx); e.popchk(0x53c3d2u, 0); eax = r.eax; edx = r.edx; }   // BSP_FrameStats_Printf
    ecx = e.r32(esi + 0x1cu);
    esp = (u32)(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xb4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x53c3e7u); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x53c3e7u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    esi = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_53c3ee:;
    x1 = X{{e.r32(0xce38b8u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x20u, x0.u[0]);
    if ((cf||zf)) { e.tick(); goto L_53c2ad; }
L_53c405:;
    s0 = ld(e.srf(esp + 0x20u));
    s1 = s0;
    s1 = xdiv<PC>(e.r64f(0xce47a0u), s1);
    eax = (u32)ftol_sse(s1);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    e.sw64f(esp, s0);
    { u32 V = 0xceda38u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.tick(); goto L_53c2cc;
}

// 0x5fdd90 BSP_HintDefinition_AssignFull: 242 lenh exe, ret 0x4
template <int PC, class E> CallRet l_5fdd90(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x14u);
    esi = ecx;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5fddc0;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5fdda8u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x5fdda8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5fddc0;
    ecx = e.r32(esi);
    edx = e.r32(edi + 0x4u);
    eax = e.r32(esi + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5fddbdu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x5fddbdu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5fddc0:;
    ebx = edi + 0x8u;
    ebp = esi + 0x8u;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5fddef;
    ecx = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5fddd6u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x5fddd6u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5fddef;
    edx = e.r32(ebp);
    eax = e.r32(ebx + 0x4u);
    ecx = e.r32(ebp + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5fddecu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x5fddecu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5fddef:;
    ebx = edi + 0x10u;
    ebp = esi + 0x10u;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5fde1e;
    edx = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5fde05u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x5fde05u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5fde1e;
    eax = e.r32(ebp);
    ecx = e.r32(ebx + 0x4u);
    edx = e.r32(ebp + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5fde1bu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x5fde1bu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5fde1e:;
    ebx = edi + 0x18u;
    ebp = esi + 0x18u;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5fde4d;
    eax = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5fde34u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x5fde34u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5fde4d;
    ecx = e.r32(ebp);
    edx = e.r32(ebx + 0x4u);
    eax = e.r32(ebp + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5fde4au); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x5fde4au, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5fde4d:;
    ebx = edi + 0x20u;
    ebp = esi + 0x20u;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5fde7c;
    ecx = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5fde63u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x5fde63u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5fde7c;
    edx = e.r32(ebp);
    eax = e.r32(ebx + 0x4u);
    ecx = e.r32(ebp + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5fde79u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x5fde79u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5fde7c:;
    ebx = edi + 0x28u;
    ebp = esi + 0x28u;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5fdeab;
    edx = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5fde92u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x5fde92u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5fdeab;
    eax = e.r32(ebp);
    ecx = e.r32(ebx + 0x4u);
    edx = e.r32(ebp + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5fdea8u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x5fdea8u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5fdeab:;
    ebx = edi + 0x30u;
    ebp = esi + 0x30u;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5fdeda;
    eax = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5fdec1u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x5fdec1u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5fdeda;
    ecx = e.r32(ebp);
    edx = e.r32(ebx + 0x4u);
    eax = e.r32(ebp + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5fded7u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x5fded7u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5fdeda:;
    ebx = edi + 0x38u;
    ebp = esi + 0x38u;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5fdf09;
    ecx = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5fdef0u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x5fdef0u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5fdf09;
    edx = e.r32(ebp);
    eax = e.r32(ebx + 0x4u);
    ecx = e.r32(ebp + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5fdf06u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x5fdf06u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5fdf09:;
    ebx = edi + 0x40u;
    ebp = esi + 0x40u;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5fdf38;
    edx = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5fdf1fu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x5fdf1fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5fdf38;
    eax = e.r32(ebp);
    ecx = e.r32(ebx + 0x4u);
    edx = e.r32(ebp + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5fdf35u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x5fdf35u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5fdf38:;
    ebx = edi + 0x48u;
    ebp = esi + 0x48u;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5fdf67;
    eax = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5fdf4eu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x5fdf4eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5fdf67;
    ecx = e.r32(ebp);
    edx = e.r32(ebx + 0x4u);
    eax = e.r32(ebp + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5fdf64u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x5fdf64u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5fdf67:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(edi + 0x50u));
    ebp = edi;
    e.w8(esi + 0x50u, (u8)ecx);
    ebx = esi + 0x54u;
    ebp = (u32)(ebp - esi);
    e.sw32(esp + 0x14u, 0x8u);
L_5fdf80:;
    edx = ebx + ebp;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5fdf8bu); CallRet r = e.call(0x5fd6f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x5fdf8bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_HintDefinition_Assign
    ebx = (u32)(ebx + 0x18u);
    { u32 A = e.sr32(esp + 0x14u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; e.sw32(esp + 0x14u, R); (void)R; }
    if (!zf) { e.tick(); goto L_5fdf80; }
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(edi + 0x114u));
    e.w8(esi + 0x114u, (u8)eax);
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(edi + 0x115u));
    e.w8(esi + 0x115u, (u8)ecx);
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(edi + 0x116u));
    ebx = edi + 0x118u;
    ebp = esi + 0x118u;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w8(esi + 0x116u, (u8)edx);
    if (zf) goto L_5fdfee;
    eax = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5fdfd5u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x5fdfd5u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5fdfee;
    ecx = e.r32(ebp);
    edx = e.r32(ebx + 0x4u);
    eax = e.r32(ebp + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5fdfebu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x5fdfebu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5fdfee:;
    ecx = e.r32(edi + 0x120u);
    e.w32(esi + 0x120u, ecx);
    edx = e.r32(edi + 0x124u);
    edi = e.sr32(esp); esp += 4;
    e.w32(esi + 0x124u, edx);
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x4b3480 BSP_Wreck_SEntityInit: 345 lenh exe, ret 0x0
template <int PC, class E> CallRet l_4b3480(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = 0xc64c21u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x9cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { e.retslot(esp - 4, 0x4b34a6u); CallRet r = e.call(0x48dbd0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4b34a6u, 0); eax = r.eax; edx = r.edx; }   // BSP_ClassEntity37_SEntityInitBase
    eax = e.r32(esi + 0xc0u);
    ebx = 0u;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4b361f;
    ecx = e.r32(eax + 0x4u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (zf) goto L_4b358f;
    { u32 A = ecx, B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) goto L_4b36b4;
    esp = (u32)(esp - 0x14u);
    eax = esp;
    e.sw32(esp + 0x24u, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4b34dcu); CallRet r = e.call(0x9238a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4b34dcu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // SEntity_GetSavedEntityLuaData
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x4b34e5u); CallRet r = e.call(0x4425c0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x4b34e5u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_LuaReader_Construct
    esp = (u32)(esp - 0x8u);
    eax = esp;
    ecx = esp + 0x20u;
    e.sw32(esp + 0xbcu, ebx);
    e.sw32(esp + 0x18u, esp);
    e.w32(eax, ebx);
    e.w32(eax + 0x4u, 0xce732cu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4b3507u); CallRet r = e.call(0xbd8e20u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4b3507u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaReader_EnterKey
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.sw32(esp + 0x18u, esp);
    e.w32(eax, 0x1u);
    ecx = esi + 0x194u;
    e.w32(eax + 0x4u, ecx);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    ecx = esp + 0x28u;
    e.sw32(esp + 0x20u, esp);
    e.w32(eax, ebx);
    e.w32(eax + 0x4u, 0xce7324u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x4b353au); CallRet r = e.call(0xbd6830u, ecx, A, 4, RET_EAX, edx); e.popchk(0x4b353au, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_LuaReader_ReadField
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.sw32(esp + 0x18u, esp);
    e.w32(eax, 0x2u);
    edx = esi + 0x198u;
    e.w32(eax + 0x4u, edx);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    ecx = esp + 0x28u;
    e.sw32(esp + 0x20u, esp);
    e.w32(eax, ebx);
    e.w32(eax + 0x4u, 0xce7318u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x4b356du); CallRet r = e.call(0xbd6830u, ecx, A, 4, RET_EAX, edx); e.popchk(0x4b356du, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_LuaReader_ReadField
    ecx = esp + 0x18u;
    { e.retslot(esp - 4, 0x4b3576u); CallRet r = e.call(0xbd7a20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4b3576u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaReader_LeaveKeyThunk
    ecx = esp + 0x18u;
    e.sw32(esp + 0xb4u, 0xffffffffu);
    { e.retslot(esp - 4, 0x4b358au); CallRet r = e.call(0x441a20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4b358au, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaReader_DestroyStackInstance
    goto L_4b36b4;
L_4b358f:;
    eax = e.r32(eax + 0x8u);
    { u32 V = 0xce7310u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4b359eu); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4b359eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u8 A = e.r8(eax + 0xcu), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4b35af;
    e.w32(esi + 0x194u, 0x2u);
    goto L_4b35d2;
L_4b35af:;
    eax = e.r32(esi + 0xc0u);
    ecx = e.r32(eax + 0x8u);
    { u32 V = 0xce72e4u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4b35c2u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4b35c2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(eax + 0xcu));
    ecx = 0u;
    { u8 A = (u8)eax, B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    ecx = (ecx & 0xFFFFFF00u) | (u8)((!zf) ? 1 : 0);
    e.w32(esi + 0x194u, ecx);
L_4b35d2:;
    edx = e.r32(esi + 0xc0u);
    ecx = e.r32(edx + 0x8u);
    { u32 V = 0xce7340u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4b35e5u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4b35e5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4b35f1;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_4b35f6;
L_4b35f1:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_4b35f6:;
    x1 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    e.w32(esi + 0x198u, x0.u[0]);
    if (cf) goto L_4b36b4;
    x0 = X{{e.r32(0xce4970u), 0u, 0u, 0u}};
    e.w32(esi + 0x198u, x0.u[0]);
    goto L_4b36b4;
L_4b361f:;
    s0 = 1.0;
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = 0u;
    s0 = 0.0;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4b3634u); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x4b3634u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.swf(esp + 0x14u, st32(s0));
    ecx = e.r32(esi + 0x188u);
    s0 = ld(e.rf(ecx + 0x2cu));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = ld(e.srf(esp + 0x10u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_4b366c;
    s0 = s1;
    e.w32(esi + 0x194u, 0x2u);
    s0 = ld(e.rf(ecx + 0x40u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    goto L_4b369d;
L_4b366c:;
    s1 = xadd<PC>(s1, ld(e.rf(ecx + 0x30u)));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_4b368c;
    e.w32(esi + 0x194u, 0x1u);
    s0 = ld(e.rf(ecx + 0x48u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    goto L_4b369d;
L_4b368c:;
    e.w32(esi + 0x194u, ebx);
    s0 = ld(e.rf(ecx + 0x50u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
L_4b369d:;
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = 0u;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4b36aeu); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x4b36aeu, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.wf(esi + 0x198u, st32(s0));
L_4b36b4:;
    ecx = esi;
    { e.retslot(esp - 4, 0x4b36bbu); CallRet r = e.call(0x4b2760u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4b36bbu, 0); eax = r.eax; edx = r.edx; }   // BSP_Wreck_PlaceOnSurface
    eax = e.r32(esi);
    edx = e.r32(eax + 0xd8u);
    ecx = esi;
    { e.retslot(esp - 4, 0x4b36c7u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4b36c7u, 0); eax = r.eax; edx = r.edx; }   // 
    edi = e.r32(esi + 0x190u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4b36ed;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4b36dbu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0x4b36dbu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_4b36e7;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x4b36e7u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4b36e7u, 0); eax = r.eax; edx = r.edx; }   // 
L_4b36e7:;
    e.w32(esi + 0x190u, ebx);
L_4b36ed:;
    e.w32(esi + 0x190u, ebx);
    edi = e.r32(esi + 0x18cu);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4b3719;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x18cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4b370du); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0x4b370du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_4b3719;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x4b3719u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4b3719u, 0); eax = r.eax; edx = r.edx; }   // 
L_4b3719:;
    { u32 A = e.r32(esi + 0x194u), B = (u32)(0x2u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    ebp = e.r32(0xce221cu);
    if ((sf!=of)) goto L_4b384e;
    x0 = X{{0u, 0u, 0u, 0u}};
    edx = e.r32(esi + 0x178u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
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
    eax = e.r32(edx + 0x160u);
    edi = e.r32(eax + 0xcu);
    eax = e.r32(esi + 0x188u);
    ecx = esp + 0x34u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x34u);
    e.sw32(esp + 0x24u, esp);
    ecx = esp;
    e.w32(ecx, ebx);
    eax = e.r32(eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4b37cf;
    e.w32(ecx, eax);
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4b37cfu); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0x4b37cfu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_4b37cf:;
    edx = edi;
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x4b37dau); CallRet r = e.call(0x8687c0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x4b37dau, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_PointEffect_CreateWithParentMatrix
    eax = e.r32(eax);
    edi = e.r32(esi + 0x18cu);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xb4u, 0x1u);
    if (zf) goto L_4b381b;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(esi + 0x18cu, eax);
    if (zf) goto L_4b3801;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4b3801u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0x4b3801u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_4b3801:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4b381b;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4b380fu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0x4b380fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_4b381b;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x4b381bu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4b381bu, 0); eax = r.eax; edx = r.edx; }   // 
L_4b381b:;
    eax = e.sr32(esp + 0x10u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xb4u, 0xffffffffu);
    if (zf) goto L_4b3846;
    edi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4b383au); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0x4b383au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_4b3846;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x4b3846u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4b3846u, 0); eax = r.eax; edx = r.edx; }   // 
L_4b3846:;
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
L_4b384e:;
    { u32 A = e.r32(esi + 0x194u), B = (u32)(0x1u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_4b3994;
    x0 = X{{0u, 0u, 0u, 0u}};
    edx = e.r32(esi + 0x178u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x74u, x1.u[0]);
    e.sw32(esp + 0x78u, x0.u[0]);
    e.sw32(esp + 0x7cu, x0.u[0]);
    e.sw32(esp + 0x80u, x0.u[0]);
    e.sw32(esp + 0x84u, x0.u[0]);
    e.sw32(esp + 0x88u, x1.u[0]);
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
    eax = e.r32(edx + 0x160u);
    edi = e.r32(eax + 0xcu);
    eax = e.r32(esi + 0x188u);
    ecx = esp + 0x74u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x38u);
    ecx = esp;
    e.w32(ecx, ebx);
    eax = e.r32(eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, esp);
    if (zf) goto L_4b391d;
    e.w32(ecx, eax);
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4b391du); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0x4b391du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_4b391d:;
    edx = edi;
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x4b3928u); CallRet r = e.call(0x8687c0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x4b3928u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_PointEffect_CreateWithParentMatrix
    eax = e.r32(eax);
    edi = e.r32(esi + 0x190u);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xb4u, 0x2u);
    if (zf) goto L_4b3969;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(esi + 0x190u, eax);
    if (zf) goto L_4b394f;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4b394fu); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0x4b394fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_4b394f:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4b3969;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4b395du); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0x4b395du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_4b3969;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x4b3969u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4b3969u, 0); eax = r.eax; edx = r.edx; }   // 
L_4b3969:;
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xb4u, 0xffffffffu);
    if (zf) goto L_4b3994;
    esi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4b3988u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0x4b3988u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_4b3994;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0x4b3994u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4b3994u, 0); eax = r.eax; edx = r.edx; }   // 
L_4b3994:;
    ecx = e.sr32(esp + 0xacu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xa8u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x4ab030 BSP_ClassEntity37_SEntityInitBase_004ab030: 1 lenh exe, ret 0x0
template <int PC, class E> CallRet l_4ab030(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { e.ret_esp(esp + 4u); return e.call(0x48dbd0u, ecx, nullptr, 0, RET_EAX, edx); }   // jmp BSP_ClassEntity37_SEntityInitBase
}

// 0x4f93a0 BSP_TacticalLibrarySingleton_Destruct: 3 lenh exe, ret 0x0
template <int PC, class E> CallRet l_4f93a0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    e.w32(0xe18d4cu, 0x0u);
    e.w32(ecx, 0xce3818u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x42ac00 BSP_GlobalConfigOwner_DestructSingletonBase: 3 lenh exe, ret 0x0
template <int PC, class E> CallRet l_42ac00(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    e.w32(0xf878e4u, 0x0u);
    e.w32(ecx, 0xce3818u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x435750 BSP_ProfileManagerOwner_DestructSingletonBase: 3 lenh exe, ret 0x0
template <int PC, class E> CallRet l_435750(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    e.w32(0xe17680u, 0x0u);
    e.w32(ecx, 0xce3818u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x4c9680 BSP_FrontEndFrame_SelectDefault: 45 lenh exe, ret 0x0
template <int PC, class E> CallRet l_4c9680(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc653d8u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x8u;
    e.sw32(esp + 0x8u, 0x0u);
    e.sw32(esp + 0xcu, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4c96b5u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4c96b5u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_4c96d2;
    ecx = e.sr32(esp);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c96cfu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c96cfu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_4c96d2:;
    edx = esp;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx | 0xffffffffu);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx | edx);
    e.sw32(esp + 0x18u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4c96eau); CallRet r = e.call(0x518d60u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4c96eau, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_FrontEndFrame_Select
    ecx = e.sr32(esp + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, 0xffffffffu);
    if (zf) goto L_4c9710;
    eax = e.sr32(esp);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c9709u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c9709u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c9710u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c9710u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4c9710:;
    ecx = e.sr32(esp + 0x8u);
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x4c9a70 BSP_Game_OnInitTitle: 162 lenh exe, ret 0x0
template <int PC, class E> CallRet l_4c9a70(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc6546eu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x30u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ebx = 0u;
    { u32 V = 0x12u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4c9aa4u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4c9aa4u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4c9ac2;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce7680u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c9abfu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c9abfu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_4c9ac2:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    e.sw32(esp + 0x4cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4c9ad6u); CallRet r = e.call(0xbe0a30u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4c9ad6u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_FileBlock_Construct
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x44u, 0x2u);
    if (zf) goto L_4c9afa;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c9af3u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c9af3u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c9afau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c9afau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4c9afa:;
    ecx = esi + 0x650u;
    { e.retslot(esp - 4, 0x4c9b05u); CallRet r = e.call(0x7fdb20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4c9b05u, 0); eax = r.eax; edx = r.edx; }   // BSP_PlayerProfile_ResetToDefaults
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x23u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.w32(esi + 0x5d4u, 0x2u);
    e.sw32(esp + 0x20u, ebx);
    e.sw32(esp + 0x24u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4c9b24u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4c9b24u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4c9b42;
    ecx = e.sr32(esp + 0x18u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce765cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c9b3fu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c9b3fu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_4c9b42:;
    ecx = e.r32(0xf8c26cu);
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x48u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4c9b57u); CallRet r = e.call(0xaf0060u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4c9b57u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TextureAtlas_Load
    ecx = e.sr32(esp + 0x1cu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x44u, 0x2u);
    if (zf) goto L_4c9b7b;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c9b74u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c9b74u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c9b7bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c9b7bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4c9b7b:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4c9b83u); CallRet r = e.call(0x4c1ac0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4c9b83u, 0); eax = r.eax; edx = r.edx; }   // BSP_FrontEndFrame_GetOrCreate
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4c9b8au); CallRet r = e.call(0x518250u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4c9b8au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_FrontEndFrame_SelectLayoutSet
    { u32 A = e.r32(0xe198bcu), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4c9bc7;
    { u32 V = 0x4cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4c9b99u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x4c9b99u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x44u, 0x4u);
    if (zf) goto L_4c9bb2;
    ecx = eax;
    { e.retslot(esp - 4, 0x4c9bb0u); CallRet r = e.call(0x689d90u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4c9bb0u, 0); eax = r.eax; edx = r.edx; }   // BSP_AttractScreen_Construct
    goto L_4c9bb4;
L_4c9bb2:;
    eax = 0u;
L_4c9bb4:;
    e.w32(0xe198bcu, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x4u);
    e.sw8(esp + 0x44u, 0x2u);
    { e.retslot(esp - 4, 0x4c9bc7u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4c9bc7u, 0); eax = r.eax; edx = r.edx; }   // 
L_4c9bc7:;
    { u8 A = e.r8(0xe198ccu), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4c9bd6;
    { e.retslot(esp - 4, 0x4c9bd4u); CallRet r = e.call(0x68d8a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4c9bd4u, 0); eax = r.eax; edx = r.edx; }   // BSP_TitleScreen_Skip
    goto L_4c9c13;
L_4c9bd6:;
    { u32 A = e.r32(0xe198c8u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4c9c13;
    { u32 V = 0x44u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4c9be5u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x4c9be5u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x44u, 0x5u);
    if (zf) goto L_4c9bfe;
    ecx = eax;
    { e.retslot(esp - 4, 0x4c9bfcu); CallRet r = e.call(0x68d760u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4c9bfcu, 0); eax = r.eax; edx = r.edx; }   // BSP_TitleScreen_Construct
    goto L_4c9c00;
L_4c9bfe:;
    eax = 0u;
L_4c9c00:;
    e.w32(0xe198c8u, eax);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x4u);
    e.sw8(esp + 0x44u, 0x2u);
    { e.retslot(esp - 4, 0x4c9c13u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4c9c13u, 0); eax = r.eax; edx = r.edx; }   // 
L_4c9c13:;
    eax = e.r32(0xe188a8u);
    { u32 A = e.r32(eax + 0x21a0u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4c9c2b;
    ecx = e.r32(eax + 0x21a0u);
    { e.retslot(esp - 4, 0x4c9c2bu); CallRet r = e.call(0x916980u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4c9c2bu, 0); eax = r.eax; edx = r.edx; }   // BSP_MissionPlayerRecords_Reset
L_4c9c2b:;
    e.w32(0xe198b0u, ebx);
    { e.retslot(esp - 4, 0x4c9c36u); CallRet r = e.call(0x67c8f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4c9c36u, 0); eax = r.eax; edx = r.edx; }   // BSP_Game_IsSignInStateValid
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_4c9c4a;
    ecx = e.r32(0xf8abe8u);
    { e.retslot(esp - 4, 0x4c9c45u); CallRet r = e.call(0xa40020u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4c9c45u, 0); eax = r.eax; edx = r.edx; }   // BSP_XenonSystemManager_ResetSignInState
    { e.retslot(esp - 4, 0x4c9c4au); CallRet r = e.call(0x67c970u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4c9c4au, 0); eax = r.eax; edx = r.edx; }   // BSP_Game_RebindPrimaryInput
L_4c9c4a:;
    ecx = e.r32(0xe18d48u);
    { u8 A = e.r8(ecx + 0x5u), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    esi = ecx + 0x5u;
    edi = ecx;
    if (zf) goto L_4c9c61;
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x1cu);
    { e.retslot(esp - 4, 0x4c9c61u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4c9c61u, 0); eax = r.eax; edx = r.edx; }   // 
L_4c9c61:;
    ecx = edi;
    e.w8(edi + 0x4u, (u8)ebx);
    e.w8(esi, (u8)ebx);
    { e.retslot(esp - 4, 0x4c9c6du); CallRet r = e.call(0x4f83b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4c9c6du, 0); eax = r.eax; edx = r.edx; }   // BSP_FrontEndScreen_CommitVisibility
    ecx = esp + 0x20u;
    e.sw32(esp + 0x44u, 0xffffffffu);
    { e.retslot(esp - 4, 0x4c9c7eu); CallRet r = e.call(0xbdcb30u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4c9c7eu, 0); eax = r.eax; edx = r.edx; }   // BSP_FileBlock_Destroy
    ecx = e.sr32(esp + 0x3cu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x3cu);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x4f8cf0 BSP_MoviePlayer_Initialize: 172 lenh exe, ret 0x0
template <int PC, class E> CallRet l_4f8cf0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc685f0u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x10u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { e.retslot(esp - 4, 0x4f8d11u); CallRet r = e.call(0x4f71d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4f8d11u, 0); eax = r.eax; edx = r.edx; }   // BSP_FrontEndScreen_Register
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    { u32 V = 0x11u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    e.sw32(esp + 0x10u, edi);
    e.sw32(esp + 0x14u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4f8d28u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4f8d28u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0xcu);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4f8d46;
    ecx = e.sr32(esp + 0x8u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xceaef4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4f8d43u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4f8d43u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_4f8d46:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x24u, edi);
    { e.retslot(esp - 4, 0x4f8d50u); CallRet r = e.call(0x4c12b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4f8d50u, 0); eax = r.eax; edx = r.edx; }   // BSP_GuiManager_GetOrCreate
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4f8d5fu); CallRet r = e.call(0xaa5840u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4f8d5fu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_GuiManager_LoadPage
    e.w32(esi + 0x1cu, eax);
    eax = e.sr32(esp + 0x10u);
    ebx = (u32)(ebx | 0xffffffffu);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, ebx);
    if (zf) goto L_4f8d88;
    ecx = e.sr32(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4f8d81u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4f8d81u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4f8d88u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4f8d88u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4f8d88:;
    ecx = e.r32(esi + 0x1cu);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x34u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4f8d93u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x4f8d93u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x16u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    e.sw32(esp + 0x14u, edi);
    e.sw32(esp + 0x18u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4f8da8u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4f8da8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x10u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4f8dc6;
    ecx = e.sr32(esp + 0xcu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xceaedcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4f8dc3u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4f8dc3u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_4f8dc6:;
    ecx = e.r32(esi + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x2cu, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4f8dddu); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4f8dddu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x24u, eax);
    eax = e.sr32(esp + 0x10u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, ebx);
    if (zf) goto L_4f8e03;
    ecx = e.sr32(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4f8dfcu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4f8dfcu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4f8e03u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4f8e03u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4f8e03:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xfu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    e.sw32(esp + 0x14u, edi);
    e.sw32(esp + 0x18u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4f8e18u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4f8e18u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x10u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4f8e36;
    ecx = e.sr32(esp + 0xcu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xceaeccu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4f8e33u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4f8e33u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_4f8e36:;
    ecx = e.r32(esi + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x2cu, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4f8e4du); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4f8e4du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x28u, eax);
    eax = e.sr32(esp + 0x10u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, ebx);
    if (zf) goto L_4f8e73;
    ecx = e.sr32(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4f8e6cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4f8e6cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4f8e73u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4f8e73u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4f8e73:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xfu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x1cu, edi);
    e.sw32(esp + 0x20u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4f8e88u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4f8e88u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4f8ea6;
    ecx = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xceaebcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4f8ea3u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4f8ea3u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_4f8ea6:;
    ecx = e.r32(esi + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x2cu, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4f8ebdu); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4f8ebdu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x2cu, eax);
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, ebx);
    ebx = e.sr32(esp); esp += 4;
    if (zf) goto L_4f8ee4;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4f8eddu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4f8eddu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4f8ee4u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4f8ee4u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4f8ee4:;
    ecx = e.r32(esi + 0x2cu);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x34u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4f8eefu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x4f8eefu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.sr32(esp + 0x18u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x1cu);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x517d90 BSP_FrontEndFrame_Destruct: 83 lenh exe, ret 0x0
template <int PC, class E> CallRet l_517d90(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc6a85fu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0xcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = ecx;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x18u, ebp);
    e.w32(ebp, 0xcec39cu);
    e.w32(ebp + 0x8u, 0xcec398u);
    e.sw32(esp + 0x24u, 0x1u);
    ebx = ebp + 0xcu;
    e.sw32(esp + 0x14u, 0xdu);
L_517dd3:;
    esi = ebx;
    edi = 0x5u;
    ebx = ebx;
L_517de0:;
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_517df4;
    { e.retslot(esp - 4, 0x517deau); CallRet r = e.call(0x4c12b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x517deau, 0); eax = r.eax; edx = r.edx; }   // BSP_GuiManager_GetOrCreate
    ecx = e.r32(esi);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x517df4u); CallRet r = e.call(0xaa31f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x517df4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiManager_RemoveAndDestroyPage
L_517df4:;
    esi = (u32)(esi + 0x34u);
    { u32 A = edi, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; edi = R; (void)R; }
    if (!zf) { e.tick(); goto L_517de0; }
    ebx = (u32)(ebx + 0x4u);
    { u32 A = e.sr32(esp + 0x14u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; e.sw32(esp + 0x14u, R); (void)R; }
    if (!zf) { e.tick(); goto L_517dd3; }
    ebx = ebp + 0x110u;
    ebp = edi + 0x2u;
L_517e10:;
    esi = ebx;
    edi = 0x5u;
L_517e17:;
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_517e2b;
    { e.retslot(esp - 4, 0x517e21u); CallRet r = e.call(0x4c12b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x517e21u, 0); eax = r.eax; edx = r.edx; }   // BSP_GuiManager_GetOrCreate
    edx = e.r32(esi);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x517e2bu); CallRet r = e.call(0xaa31f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x517e2bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiManager_RemoveAndDestroyPage
L_517e2b:;
    esi = (u32)(esi + 0x8u);
    { u32 A = edi, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; edi = R; (void)R; }
    if (!zf) { e.tick(); goto L_517e17; }
    ebx = (u32)(ebx + 0x4u);
    { u32 A = ebp, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ebp = R; (void)R; }
    if (!zf) { e.tick(); goto L_517e10; }
    ebx = e.sr32(esp + 0x18u);
    ebx = (u32)(ebx + 0x138u);
    ebp = edi + 0x2u;
    goto L_517e50;
L_517e50:;
    esi = ebx;
    edi = 0x5u;
L_517e57:;
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_517e6b;
    { e.retslot(esp - 4, 0x517e61u); CallRet r = e.call(0x4c12b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x517e61u, 0); eax = r.eax; edx = r.edx; }   // BSP_GuiManager_GetOrCreate
    ecx = e.r32(esi);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x517e6bu); CallRet r = e.call(0xaa31f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x517e6bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiManager_RemoveAndDestroyPage
L_517e6b:;
    esi = (u32)(esi + 0x8u);
    { u32 A = edi, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; edi = R; (void)R; }
    if (!zf) { e.tick(); goto L_517e57; }
    ebx = (u32)(ebx + 0x4u);
    { u32 A = ebp, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ebp = R; (void)R; }
    if (!zf) { e.tick(); goto L_517e50; }
    ecx = e.sr32(esp + 0x18u);
    e.w32(0xe18d80u, ebp);
    e.w32(ecx + 0x8u, 0xce3818u);
    e.sw32(esp + 0x24u, 0xffffffffu);
    { e.retslot(esp - 4, 0x517e99u); CallRet r = e.call(0x4f71a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x517e99u, 0); edx = r.edx; eax = r.eax; }   // BSP_FrontEndScreen_Destruct
    ecx = e.sr32(esp + 0x1cu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x51f5e0 BSP_Singleton00E19AAC_GetOrCreate: 56 lenh exe, ret 0x0
template <int PC, class E> CallRet l_51f5e0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc6af93u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    eax = e.r32(0xe19aacu);
    esp = (u32)(esp - 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_51f698;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x51f60bu); CallRet r = e.call(0x415350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x51f60bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonLifetime_GetManager
    esi = e.r32(eax + 0x10u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x8u, 0xce37fcu);
    e.sw32(esp + 0xcu, esi);
    if (zf) goto L_51f629;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x51f625u); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0x51f625u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0x1u));
L_51f629:;
    e.sw32(esp + 0x18u, 0x0u);
    { u32 A = e.r32(0xe19aacu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_51f683;
    { u32 V = 0x24u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x51f641u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x51f641u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x4u, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x18u, 0x1u);
    if (zf) goto L_51f65a;
    ecx = eax;
    { e.retslot(esp - 4, 0x51f658u); CallRet r = e.call(0x6fb920u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x51f658u, 0); eax = r.eax; edx = r.edx; }   // BSP_UnitDebugInspector_Construct
    goto L_51f65c;
L_51f65a:;
    eax = 0u;
L_51f65c:;
    e.sw8(esp + 0x18u, 0x0u);
    e.w32(0xe19aacu, eax);
    eax = e.r32(0xe19aacu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_51f674;
    eax = (u32)(eax + 0x14u);
    goto L_51f676;
L_51f674:;
    eax = 0u;
L_51f676:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x51f67cu); CallRet r = e.call(0x415350u, ecx, A, 1, RET_EAX, edx); e.popchk(0x51f67cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonLifetime_GetManager
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x51f683u); CallRet r = e.call(0xbd0c30u, ecx, A, 1, RET_EAX, edx); e.popchk(0x51f683u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SingletonLifetime_Register
L_51f683:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_51f692;
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0xffffffffu));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x51f692u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0x51f692u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_51f692:;
    eax = e.r32(0xe19aacu);
    esi = e.sr32(esp); esp += 4;
L_51f698:;
    ecx = e.sr32(esp + 0xcu);
    ;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x57c090 BSP_SingletonCEF260_Destruct: 45 lenh exe, ret 0x0
template <int PC, class E> CallRet l_57c090(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc6f720u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0xcu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    e.sw32(esp + 0x8u, edi);
    e.w32(edi, 0xcef260u);
    e.sw32(esp + 0x1cu, 0x0u);
    { e.retslot(esp - 4, 0x57c0c3u); CallRet r = e.call(0x415350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x57c0c3u, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonLifetime_GetManager
    esi = e.r32(eax + 0x10u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xcu, 0xce37fcu);
    e.sw32(esp + 0x10u, esi);
    if (zf) goto L_57c0e1;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x57c0ddu); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0x57c0ddu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0x1u));
L_57c0e1:;
    eax = e.r32(0xe194b4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1cu, 0x1u);
    if (zf) goto L_57c0f4;
    eax = (u32)(eax + 0x8u);
    goto L_57c0f6;
L_57c0f4:;
    eax = 0u;
L_57c0f6:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x57c0fcu); CallRet r = e.call(0x415350u, ecx, A, 1, RET_EAX, edx); e.popchk(0x57c0fcu, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonLifetime_GetManager
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x57c103u); CallRet r = e.call(0xbcfca0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x57c103u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SingletonLifetime_Unregister
    e.w32(0xe194b4u, 0x0u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_57c11c;
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0xffffffffu));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x57c11cu); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0x57c11cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_57c11c:;
    ecx = e.sr32(esp + 0x14u);
    e.w32(edi, 0xce3818u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x703680 STL_UninitCopy_MessageTimedKeys_00703680: 42 lenh exe, ret 0x10
template <int PC, class E> CallRet l_703680(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc83fb1u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x14u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(ebp + 0x8u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    e.sw32(ebp - 0x10u, esp);
    e.sw32(ebp - 0x14u, edx);
    edi = ecx;
    e.sw32(ebp - 0x18u, esi);
    e.sw32(ebp - 0x4u, ebx);
L_7036b1:;
    { u32 A = edi, B = (u32)(e.sr32(ebp - 0x14u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7036fb;
    e.sw32(ebp - 0x1cu, esi);
    e.sw32(ebp - 0x20u, esi);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(ebp - 0x4u, 0x1u);
    if (zf) goto L_7036cc;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7036ccu); CallRet r = e.call(0x703170u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7036ccu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_MessageTimedKey_CopyConstruct
L_7036cc:;
    esi = (u32)(esi + 0x1cu);
    e.sw8(ebp - 0x4u, (u8)ebx);
    e.sw32(ebp + 0x8u, esi);
    edi = (u32)(edi + 0x1cu);
    e.tick(); goto L_7036b1;
L_7036fb:;
    ecx = e.sr32(ebp - 0xcu);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0x7363b0 BSP_Singleton_Destroy_0109cf14: 44 lenh exe, ret 0x0
template <int PC, class E> CallRet l_7363b0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc85f08u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x8u);
    { u32 A = e.r32(0x109cf14u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_736445;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x7363d7u); CallRet r = e.call(0x415350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7363d7u, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonLifetime_GetManager
    esi = e.r32(eax + 0x10u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x4u, 0xce37fcu);
    e.sw32(esp + 0x8u, esi);
    if (zf) goto L_7363f5;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7363f1u); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0x7363f1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0x1u));
L_7363f5:;
    e.sw32(esp + 0x14u, 0x0u);
    { u32 A = e.r32(0x109cf14u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_736435;
    { e.retslot(esp - 4, 0x73640bu); CallRet r = e.call(0x415350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73640bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonLifetime_GetManager
    ecx = e.r32(0x109cf14u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x736419u); CallRet r = e.call(0xbcfca0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x736419u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SingletonLifetime_Unregister
    ecx = e.r32(0x109cf14u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_73642b;
    edx = e.r32(ecx);
    eax = e.r32(edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x73642bu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x73642bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_73642b:;
    e.w32(0x109cf14u, 0x0u);
L_736435:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_736444;
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0xffffffffu));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x736444u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0x736444u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_736444:;
    esi = e.sr32(esp); esp += 4;
L_736445:;
    ecx = e.sr32(esp + 0x8u);
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x737c40 BSP_Application_CreateFileAccessLog: 28 lenh exe, ret 0x8
template <int PC, class E> CallRet l_737c40(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc86248u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.sw32(esp + 0xcu, 0x0u);
    { e.retslot(esp - 4, 0x737c65u); CallRet r = e.call(0x7374a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x737c65u, 0); eax = r.eax; edx = r.edx; }   // BSP_FileAccessLogBase_Construct
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(esi, 0xcfeae0u);
    e.sw32(esp + 0xcu, 0xffffffffu);
    if (zf) goto L_737c92;
    ecx = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x737c8bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x737c8bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x737c92u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x737c92u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_737c92:;
    ecx = e.sr32(esp + 0x4u);
    eax = esi;
    ;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x5189b0 BSP_FrontEndFrame_SetTitle: 126 lenh exe, ret 0x0
template <int PC, class E> CallRet l_5189b0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc6a980u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x20u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebp = ecx;
    { e.retslot(esp - 4, 0x5189d1u); CallRet r = e.call(0x4c1ac0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x5189d1u, 0); eax = r.eax; edx = r.edx; }   // BSP_FrontEndFrame_GetOrCreate
    esi = eax;
    { e.retslot(esp - 4, 0x5189d8u); CallRet r = e.call(0x4c1ac0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x5189d8u, 0); eax = r.eax; edx = r.edx; }   // BSP_FrontEndFrame_GetOrCreate
    eax = e.r32(eax + 0x160u);
    ecx = e.r32(0xe18d8cu);
    edx = ecx + eax * 2 + 0x4eu;
    { u32 A = e.r32(esi + edx * 4), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_518b7c;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcec3d8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x518a01u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x518a01u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw32(esp + 0x34u, 0x0u);
    { e.retslot(esp - 4, 0x518a0eu); CallRet r = e.call(0x4c1ac0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x518a0eu, 0); eax = r.eax; edx = r.edx; }   // BSP_FrontEndFrame_GetOrCreate
    esi = eax;
    { e.retslot(esp - 4, 0x518a15u); CallRet r = e.call(0x4c1ac0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x518a15u, 0); eax = r.eax; edx = r.edx; }   // BSP_FrontEndFrame_GetOrCreate
    edx = e.r32(eax + 0x160u);
    eax = e.r32(0xe18d8cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax + edx * 2 + 0x4eu;
    ecx = e.r32(esi + ecx * 4);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x518a33u); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x518a33u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    ebx = eax;
    eax = e.sr32(esp + 0x10u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, 0xffffffffu);
    if (zf) goto L_518a5c;
    ecx = e.sr32(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x518a55u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x518a55u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x518a5cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x518a5cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_518a5c:;
    { u32 V = 0xcec3c4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x518a6au); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x518a6au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw32(esp + 0x34u, 0x1u);
    { e.retslot(esp - 4, 0x518a77u); CallRet r = e.call(0x4c1ac0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x518a77u, 0); eax = r.eax; edx = r.edx; }   // BSP_FrontEndFrame_GetOrCreate
    esi = eax;
    { e.retslot(esp - 4, 0x518a7eu); CallRet r = e.call(0x4c1ac0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x518a7eu, 0); eax = r.eax; edx = r.edx; }   // BSP_FrontEndFrame_GetOrCreate
    ecx = e.r32(0xe18d8cu);
    eax = e.r32(eax + 0x160u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = ecx + eax * 2 + 0x4eu;
    ecx = e.r32(esi + edx * 4);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x518a9du); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x518a9du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    esi = eax;
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, 0xffffffffu);
    if (zf) goto L_518ac6;
    ecx = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x518abfu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x518abfu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x518ac6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x518ac6u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_518ac6:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x518ad0u); CallRet r = e.call(0xabaed0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x518ad0u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedSource
    eax = e.r32(0xe188a8u);
    { u8 A = e.r8(eax + 0x61fu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_518b4d;
    { u8 A = e.r8(eax + 0x634u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_518b4d;
    s0 = ld(e.rf(ebx + 0x114u));
    ecx = esi;
    s0 = xdiv<PC>(s0, e.r64f(0xcec380u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = e.r64f(0xcec3e8u);
    s1 = ld(e.srf(esp + 0xcu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_518b27;
    e.swf(esp + 0xcu, st32(s0));
    { e.retslot(esp - 4, 0x518b12u); CallRet r = e.call(0xaa6740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x518b12u, 0); edx = r.edx; eax = r.eax; }   // BSP_GuiWidget_GetSize
    s0 = ld(e.srf(esp + 0xcu));
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    s0 = xadd<PC>(s0, e.r64f(0xcec3e8u));
    e.swf(esp + 0x1cu, st32(s0));
    goto L_518b67;
L_518b27:;
    { e.retslot(esp - 4, 0x518b2eu); CallRet r = e.call(0xaa6740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x518b2eu, 0); edx = r.edx; eax = r.eax; }   // BSP_GuiWidget_GetSize
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    x1 = X{{e.r32(0xcec3e4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x24u, x1.u[0]);
    e.sw32(esp + 0x28u, x0.u[0]);
    ecx = esp + 0x24u;
    goto L_518b71;
L_518b4d:;
    ecx = esi;
    { e.retslot(esp - 4, 0x518b54u); CallRet r = e.call(0xaa6740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x518b54u, 0); edx = r.edx; eax = r.eax; }   // BSP_GuiWidget_GetSize
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    x1 = X{{e.r32(0xce3e18u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1cu, x1.u[0]);
L_518b67:;
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x20u, x0.u[0]);
L_518b71:;
    eax = e.r32(esi);
    edx = e.r32(eax + 0x58u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x518b7bu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x518b7bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ebx = e.sr32(esp); esp += 4;
L_518b7c:;
    ecx = e.sr32(esp + 0x28u);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x2cu);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x6ecbe0 BSP_MCatapult_InitDevice: 285 lenh exe, ret 0x0
template <int PC, class E> CallRet l_6ecbe0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false, sf = false, of = false, pf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc82f49u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x54u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.sw32(esp + 0x10u, ebx);
    { e.retslot(esp - 4, 0x6ecc09u); CallRet r = e.call(0x43f7b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6ecc09u, 0); eax = r.eax; edx = r.edx; }   // BSP_DeviceEntity_InitHealthAndParts
    ecx = 0u;
    eax = 0x1u;
    e.w32(esi + 0x448u, eax);
    edx = 0x4u;
    { u64 P = (u64)eax * (u32)(edx); eax = (u32)P; edx = (u32)(P >> 32); cf = of = edx != 0; }
    ecx = (ecx & 0xFFFFFF00u) | (u8)((of) ? 1 : 0);
    e.w32(esi + 0x44cu, ebx);
    { u32 A = ecx; u32 R = (u32)(0u - A); ecx = R; }
    ecx = (u32)(ecx | eax);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6ecc30u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0x6ecc30u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    x0 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    e.w32(esi + 0x414u, eax);
    e.w32(eax, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    eax = e.r32(esi + 0x3f4u);
    e.w32(esi + 0x450u, x0.u[0]);
    x0 = X{{e.r32(eax + 0xe4u), 0u, 0u, 0u}};
    e.w32(esi + 0x4ccu, x0.u[0]);
    e.w32(esi + 0x4d0u, x0.u[0]);
    eax = e.r32(0xe188a8u);
    eax = e.r32(eax + 0x1fe4u);
    ebp = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6ecc84;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6ecc8b;
L_6ecc84:;
    ecx = esi;
    { e.retslot(esp - 4, 0x6ecc8bu); CallRet r = e.call(0x72c6a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6ecc8bu, 0); eax = r.eax; edx = r.edx; }   // BSP_Gun_CreateAiBots
L_6ecc8b:;
    eax = e.r32(esi + 0x3f0u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6ecd4e;
    eax = e.r32(eax + 0x538u);
    edi = e.r32(esi + 0x38cu);
    { u32 A = edi, B = (u32)(e.r32(eax + 0x98u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    ebp = eax + 0x94u;
    if ((sf!=of)) goto L_6eccbe;
    ecx = edi + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6eccbeu); CallRet r = e.call(0x5471b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x6eccbeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RefCountedPointerArray_Resize
L_6eccbe:;
    edx = e.r32(ebp);
    ecx = edx + edi * 4;
    edx = e.r32(ecx);
    s0 = ld(e.rf(edx + 0x94u));
    s1 = e.r64f(0xd7a278u);
    s2 = s1;
    { double T = s2; s2 = s0; s0 = T; }
    { double A = s2, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    s0 = s1;
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (!pf) goto L_6eccea;
    x0 = X{{e.r32(edx + 0x94u), 0u, 0u, 0u}};
    goto L_6ecced;
L_6eccea:;
    x0 = X{{0u, 0u, 0u, 0u}};
L_6ecced:;
    e.w32(esi + 0x4acu, x0.u[0]);
    e.w32(esi + 0x4bcu, x0.u[0]);
    e.w32(esi + 0x4b4u, x0.u[0]);
    e.w32(esi + 0x4c4u, x0.u[0]);
    ecx = e.r32(ecx);
    s1 = ld(e.rf(ecx + 0x90u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (!pf) goto L_6ecd29;
    x0 = X{{e.r32(ecx + 0x90u), 0u, 0u, 0u}};
    goto L_6ecd2c;
L_6ecd29:;
    x0 = X{{0u, 0u, 0u, 0u}};
L_6ecd2c:;
    e.w32(esi + 0x4b0u, x0.u[0]);
    e.w32(esi + 0x4c0u, x0.u[0]);
    e.w32(esi + 0x4b8u, x0.u[0]);
    e.w32(esi + 0x4c8u, x0.u[0]);
    ebp = 0u;
L_6ecd4e:;
    eax = e.r32(esi + 0x30u);
    { u8 A = e.r8(eax + 0x4a4u), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6ecf94;
    ecx = e.r32(esi + 0x3f4u);
    e.w32(esi + 0x3bcu, ebp);
    e.w32(esi + 0x3c8u, ebp);
    e.w32(esi + 0x3c4u, ebp);
    eax = e.r32(ecx + 0x38u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6ece2c;
    eax = e.r32(esi + 0x360u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6ecd92;
    eax = e.r32(eax + 0x160u);
    goto L_6ecd94;
L_6ecd92:;
    eax = 0u;
L_6ecd94:;
    eax = e.r32(eax + 0xcu);
    e.w32(esi + 0x3bcu, eax);
    edi = e.r32(eax);
    edx = esp + 0x24u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    edi = (u32)(edi + 0x38u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6ecdaeu); CallRet r = e.call(0x72dd20u, ecx, A, 1, RET_EAX, edx); e.popchk(0x6ecdaeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Gun_PlatformMountFrame
    ecx = e.r32(esi + 0x3bcu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6ecdb9u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x6ecdb9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.r32(esi + 0x3cu);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x18u);
    { e.retslot(esp - 4, 0x6ecdc3u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6ecdc3u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(esi + 0x3bcu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6ecdcfu); CallRet r = e.call(0xb6e680u, ecx, A, 1, RET_EAX, edx); e.popchk(0x6ecdcfu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Node_SetParent
    eax = e.r32(esi + 0x360u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(esi + 0x3c4u, ebp);
    e.w32(esi + 0x3c8u, ebp);
    if (zf) goto L_6ecded;
    eax = e.r32(eax + 0x160u);
    goto L_6ecdef;
L_6ecded:;
    eax = 0u;
L_6ecdef:;
    { u32 V = 0xcfacd8u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6ecdfbu); CallRet r = e.call(0x71ad50u, ecx, A, 1, RET_EAX, edx); e.popchk(0x6ecdfbu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Model_FindNoteNode
    e.w32(esi + 0x3c4u, eax);
    eax = e.r32(esi + 0x360u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6ece13;
    eax = e.r32(eax + 0x160u);
    goto L_6ece15;
L_6ece13:;
    eax = 0u;
L_6ece15:;
    { u32 V = 0xcf70c4u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6ece21u); CallRet r = e.call(0x71ad50u, ecx, A, 1, RET_EAX, edx); e.popchk(0x6ece21u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Model_FindNoteNode
    e.w32(esi + 0x3c8u, eax);
    goto L_6ecedf;
L_6ece2c:;
    ecx = 0x174u;
    { e.retslot(esp - 4, 0x6ece36u); CallRet r = e.call(0xb6ed70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6ece36u, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeNode_AllocateRawSlot
    edi = eax;
    e.sw32(esp + 0x14u, edi);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x6cu, ebp);
    if (zf) goto L_6ece73;
    ecx = e.r32(esi + 0x3f4u);
    eax = e.r32(ecx + 0x54u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6ece57u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x6ece57u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    edx = esp + 0x1cu;
    ebx = 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x70u, 0x1u);
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6ece71u); CallRet r = e.call(0xb6f5a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x6ece71u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Node_Construct
    goto L_6ece75;
L_6ece73:;
    eax = 0u;
L_6ece75:;
    { u8 A = (u8)ebx, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x3bcu, eax);
    e.sw32(esp + 0x6cu, 0xffffffffu);
    if (zf) goto L_6ecea7;
    ecx = e.sr32(esp + 0x20u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6ecea7;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6ecea0u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x6ecea0u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6ecea7u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x6ecea7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6ecea7:;
    eax = e.r32(esi + 0x3bcu);
    edi = e.r32(eax);
    ecx = esp + 0x24u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    edi = (u32)(edi + 0x38u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6ecebeu); CallRet r = e.call(0x72dd20u, ecx, A, 1, RET_EAX, edx); e.popchk(0x6ecebeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Gun_PlatformMountFrame
    ecx = e.r32(esi + 0x3bcu);
    edx = e.r32(edi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6ecec9u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x6ecec9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.r32(esi + 0x3cu);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x18u);
    { e.retslot(esp - 4, 0x6eced3u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6eced3u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(esi + 0x3bcu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6ecedfu); CallRet r = e.call(0xb6e680u, ecx, A, 1, RET_EAX, edx); e.popchk(0x6ecedfu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Node_SetParent
L_6ecedf:;
    eax = esp + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6eceebu); CallRet r = e.call(0x72dd20u, ecx, A, 1, RET_EAX, edx); e.popchk(0x6eceebu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Gun_PlatformMountFrame
    ecx = esi + 0x74u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6ecef4u); CallRet r = e.call(0x4134f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x6ecef4u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Matrix_Copy4x4X87
    edi = e.r32(esi + 0x48u);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w8(esi + 0xc8u, 0x0u);
    e.w8(esi + 0x10cu, 0x0u);
    if (zf) goto L_6ecf1e;
L_6ecf10:;
    ecx = edi;
    { e.retslot(esp - 4, 0x6ecf17u); CallRet r = e.call(0x42ed50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6ecf17u, 0); eax = r.eax; edx = r.edx; }   // BSP_SceneNode_InvalidateSubtreePose
    edi = e.r32(edi + 0x44u);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6ecf10; }
L_6ecf1e:;
    ecx = e.r32(esi + 0x3f0u);
    eax = e.r32(ecx + 0x538u);
    edx = e.r32(esi);
    eax = e.r32(eax + 0xc8u);
    edx = e.r32(edx + 0x1bcu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6ecf3du); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x6ecf3du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = e.r32(esi + 0x358u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6ecf94;
    { u32 V = 0xce44d0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6ecf53u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x6ecf53u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = e.r32(esi);
    edx = e.r32(eax + 0x194u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x74u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6ecf6du); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); e.popchk(0x6ecf6du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x6cu, 0xffffffffu);
    if (zf) goto L_6ecf94;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6ecf8du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x6ecf8du, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6ecf94u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x6ecf94u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6ecf94:;
    eax = e.r32(esi + 0x3c8u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6ecfae;
    eax = e.r32(esi + 0x3c4u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6ecfae;
    eax = e.r32(esi + 0x3bcu);
L_6ecfae:;
    edi = 0u;
    { u32 A = e.r32(esi + 0x448u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.w32(esi + 0x3ccu, eax);
    if ((zf||sf!=of)) goto L_6ecfda;
    edi = edi;
L_6ecfc0:;
    s0 = 0.0;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6ecfcfu); CallRet r = e.call(0x72cf00u, ecx, A, 3, RET_EAX, edx); e.popchk(0x6ecfcfu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Gun_SetBarrelReloadTimer
    edi = (u32)(edi + 0x1u);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x448u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_6ecfc0; }
L_6ecfda:;
    ecx = esi;
    { e.retslot(esp - 4, 0x6ecfe1u); CallRet r = e.call(0x729700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6ecfe1u, 0); eax = r.eax; edx = r.edx; }   // BSP_Gun_ApplyDescriptorNodeFlag
    ecx = e.sr32(esp + 0x64u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x60u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x70b330 BSP_GameGrid_InitializeBuffers: 552 lenh exe, ret 0x4
template <int PC, class E> CallRet l_70b330(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc84748u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x20u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0x34u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = esi + 0x3cu;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x70b35du); CallRet r = e.call(0x709c90u, ecx, A, 1, RET_EAX, edx); e.popchk(0x70b35du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GameGrid_CopyDescriptor
    eax = e.r32(ebx + 0x4u);
    eax = eax * e.r32(ebx);
    ecx = 0u;
    e.w32(esi + 0x4u, eax);
    edx = 0xcu;
    { u64 P = (u64)eax * (u32)(edx); eax = (u32)P; edx = (u32)(P >> 32); cf = of = edx != 0; }
    ecx = (ecx & 0xFFFFFF00u) | (u8)((of) ? 1 : 0);
    { u32 A = ecx; u32 R = (u32)(0u - A); ecx = R; }
    ecx = (u32)(ecx | eax);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x70b37cu); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0x70b37cu, 0); eax = r.eax; edx = r.edx; }   // operator_new
    e.w32(esi + 0x8u, eax);
    eax = e.r32(esi + 0x4u);
    ecx = 0u;
    edx = 0xcu;
    { u64 P = (u64)eax * (u32)(edx); eax = (u32)P; edx = (u32)(P >> 32); cf = of = edx != 0; }
    ecx = (ecx & 0xFFFFFF00u) | (u8)((of) ? 1 : 0);
    { u32 A = ecx; u32 R = (u32)(0u - A); ecx = R; }
    ecx = (u32)(ecx | eax);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x70b398u); CallRet r = e.call(0xbf55beu, ecx, A, 2, RET_EAX, edx); e.popchk(0x70b398u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    e.w32(esi + 0xcu, eax);
    eax = e.r32(esi + 0x4u);
    ecx = 0u;
    edx = 0xcu;
    { u64 P = (u64)eax * (u32)(edx); eax = (u32)P; edx = (u32)(P >> 32); cf = of = edx != 0; }
    ecx = (ecx & 0xFFFFFF00u) | (u8)((of) ? 1 : 0);
    { u32 A = ecx; u32 R = (u32)(0u - A); ecx = R; }
    ecx = (u32)(ecx | eax);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x70b3b4u); CallRet r = e.call(0xbf55beu, ecx, A, 3, RET_EAX, edx); e.popchk(0x70b3b4u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    e.w32(esi + 0x10u, eax);
    eax = e.r32(esi + 0x4u);
    ecx = 0u;
    edx = 0xcu;
    { u64 P = (u64)eax * (u32)(edx); eax = (u32)P; edx = (u32)(P >> 32); cf = of = edx != 0; }
    ecx = (ecx & 0xFFFFFF00u) | (u8)((of) ? 1 : 0);
    { u32 A = ecx; u32 R = (u32)(0u - A); ecx = R; }
    ecx = (u32)(ecx | eax);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x70b3d0u); CallRet r = e.call(0xbf55beu, ecx, A, 4, RET_EAX, edx); e.popchk(0x70b3d0u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    e.w32(esi + 0x14u, eax);
    eax = e.r32(esi + 0x4u);
    ecx = 0u;
    edx = 0xcu;
    { u64 P = (u64)eax * (u32)(edx); eax = (u32)P; edx = (u32)(P >> 32); cf = of = edx != 0; }
    ecx = (ecx & 0xFFFFFF00u) | (u8)((of) ? 1 : 0);
    { u32 A = ecx; u32 R = (u32)(0u - A); ecx = R; }
    ecx = (u32)(ecx | eax);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x70b3ecu); CallRet r = e.call(0xbf55beu, ecx, A, 5, RET_EAX, edx); e.popchk(0x70b3ecu, 0); eax = r.eax; edx = r.edx; }   // operator_new
    e.w32(esi + 0x18u, eax);
    eax = e.r32(esi + 0x4u);
    ecx = 0u;
    edx = 0xcu;
    { u64 P = (u64)eax * (u32)(edx); eax = (u32)P; edx = (u32)(P >> 32); cf = of = edx != 0; }
    ecx = (ecx & 0xFFFFFF00u) | (u8)((of) ? 1 : 0);
    { u32 A = ecx; u32 R = (u32)(0u - A); ecx = R; }
    ecx = (u32)(ecx | eax);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x70b408u); CallRet r = e.call(0xbf55beu, ecx, A, 6, RET_EAX, edx); e.popchk(0x70b408u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    s0 = ld(e.rf(esi + 0x48u));
    e.w32(esi + 0x1cu, eax);
    eax = e.r32(esi + 0x40u);
    ecx = eax - 0x1u;
    e.sw32(esp + 0x58u, ecx);
    s0 = xdiv<PC>(s0, (double)(i32)e.sr32(esp + 0x58u));
    edx = e.r32(edi);
    esp = (u32)(esp + 0x18u);
    e.wf(esi + 0x60u, st32(s0));
    s0 = ld(e.rf(esi + 0x44u));
    edx = (u32)(edx - 0x1u);
    e.sw32(esp + 0x40u, edx);
    s0 = xdiv<PC>(s0, (double)(i32)e.sr32(esp + 0x40u));
    x0 = X{{0u, 0u, 0u, 0u}};
    ebp = 0u;
    edx = 0u;
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x10u, edx);
    e.wf(esi + 0x5cu, st32(s0));
    if ((zf||sf!=of)) goto L_70b522;
    ebx = 0u;
    ebx = ebx;
L_70b450:;
    ecx = 0u;
    { u32 A = e.r32(edi), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_70b4ce;
    x1.u[0] = bitsf((float)(i32)(ebx));
    e.sw32(esp + 0x20u, x1.u[0]);
    s0 = ld(e.srf(esp + 0x20u));
    e.sw32(esp + 0x40u, ebp);
L_70b468:;
    eax = e.r32(edi);
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.rf(esi + 0x60u)));
    ebp = e.r32(esi + 0x8u);
    eax = eax * edx;
    e.swf(esp + 0x1cu, st32(s1));
    s1 = (double)(i32)e.sr32(esp + 0x40u);
    s1 = xmul<PC>(s1, ld(e.rf(esi + 0x5cu)));
    eax = (u32)(eax + ecx);
    eax = eax + eax * 2;
    e.swf(esp + 0x18u, st32(s1));
    s1 = ld(e.srf(esp + 0x1cu));
    eax = ebp + eax * 4;
    e.sw32(esp + 0x40u, (u32)(e.sr32(esp + 0x40u) - 0x1u));
    e.w32(eax, x0.u[0]);
    e.wf(eax + 0x4u, st32(s1));
    s1 = ld(e.srf(esp + 0x18u));
    e.wf(eax + 0x8u, st32(s1));
    eax = e.r32(edi);
    ebp = e.r32(esi + 0x10u);
    eax = eax * edx;
    eax = (u32)(eax + ecx);
    eax = eax + eax * 2;
    eax = ebp + eax * 4;
    ecx = (u32)(ecx + 0x1u);
    e.w32(eax, x0.u[0]);
    e.w32(eax + 0x4u, x0.u[0]);
    e.w32(eax + 0x8u, x0.u[0]);
    { u32 A = ecx, B = (u32)(e.r32(edi)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_70b468; }
    ebp = 0u;
L_70b4ce:;
    s0 = (double)(i32)e.sr32(esp + 0x10u);
    s0 = xmul<PC>(s0, e.r64f(0xce3d28u));
    s0 = xdiv<PC>(s0, (double)(i32)e.r32(esi + 0x40u));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(esi + 0x44u));
    eax = e.r32(edi);
    s0 = -s0;
    s0 = xmul<PC>(s0, e.r64f(0xd7a3a0u));
    eax = eax * edx;
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    ecx = eax + eax * 2;
    eax = e.r32(esi + 0x8u);
    edx = (u32)(edx + 0x1u);
    ebx = (u32)(ebx - 0x1u);
    e.wf(eax + ecx * 4 + 0x8u, st32(s0));
    { u32 A = edx, B = (u32)(e.r32(esi + 0x40u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x10u, edx);
    if ((sf!=of)) { e.tick(); goto L_70b450; }
L_70b522:;
    ecx = esi;
    { e.retslot(esp - 4, 0x70b529u); CallRet r = e.call(0x709cf0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x70b529u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameGrid_CalculateNormals
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    e.sw32(esp + 0x30u, ebp);
    e.sw32(esp + 0x34u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x70b53eu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x70b53eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x2cu);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_70b55c;
    ecx = e.sr32(esp + 0x28u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcfd4e4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x70b559u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x70b559u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_70b55c:;
    ecx = e.r32(0xf8d394u);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x38u);
    eax = esp + 0x28u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x3cu, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x70b572u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x70b572u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.sr32(esp + 0x2cu);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, eax);
    e.sw32(esp + 0x38u, 0xffffffffu);
    if (zf) goto L_70b59d;
    eax = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x70b596u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x70b596u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x70b59du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x70b59du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_70b59d:;
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(esi + 0x40u);
    e.sw32(esp + 0x40u, eax);
    eax = e.r32(edi);
    eax = (u32)(eax - 0x1u);
    edx = ecx * 4 - 0x4u;
    edx = edx * eax;
    e.w32(esi + 0x80u, edx);
    ebp = e.r32(esi + 0x78u);
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = e.r32(0xf8d394u);
    if (zf) goto L_70b5e7;
    ecx = ebp + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x70b5d3u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0x70b5d3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_70b5e0;
    edx = e.r32(ebp);
    eax = e.r32(edx);
    ecx = ebp;
    { e.retslot(esp - 4, 0x70b5e0u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x70b5e0u, 0); eax = r.eax; edx = r.edx; }   // 
L_70b5e0:;
    e.w32(esi + 0x78u, 0x0u);
L_70b5e7:;
    eax = e.sr32(esp + 0x20u);
    ecx = e.sr32(esp + 0x40u);
    edx = e.r32(ebx);
    edx = e.r32(edx + 0x5cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = ecx + ecx;
    { u32 V = 0x1000u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x70b602u); CallRet r = e.call(edx, ecx, A, 3, RET_EAX, edx); e.popchk(0x70b602u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    e.w32(esi + 0x78u, eax);
    ebp = e.r32(esi + 0x7cu);
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_70b62a;
    eax = ebp + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x70b616u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0x70b616u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_70b623;
    edx = e.r32(ebp);
    eax = e.r32(edx);
    ecx = ebp;
    { e.retslot(esp - 4, 0x70b623u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x70b623u, 0); eax = r.eax; edx = r.edx; }   // 
L_70b623:;
    e.w32(esi + 0x7cu, 0x0u);
L_70b62a:;
    eax = e.r32(esi + 0x80u);
    edx = e.r32(ebx);
    edx = e.r32(edx + 0x60u);
    { u32 V = 0x65u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = eax + eax * 2;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x70b641u); CallRet r = e.call(edx, ecx, A, 3, RET_EAX, edx); e.popchk(0x70b641u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x7cu, eax);
    edx = e.r32(eax);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    eax = e.r32(edx + 0xcu);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x70b653u); CallRet r = e.call(eax, ecx, A, 3, RET_EAX, edx); e.popchk(0x70b653u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    ecx = e.r32(esi + 0x40u);
    edx = 0u;
    ecx = (u32)(ecx - 0x1u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x14u, edx);
    if ((zf||sf!=of)) goto L_70b6dd;
L_70b663:;
    ecx = e.r32(edi);
    ecx = (u32)(ecx - 0x1u);
    ebx = 0u;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((zf||sf!=of)) goto L_70b6c5;
    edi = edi;
L_70b670:;
    ecx = (u32)(u16)edx;
    e.w16(eax, (u16)ecx);
    eax = (u32)(eax + 0x2u);
    ebp = ecx + 0x1u;
    e.w16(eax, (u16)ebp);
    ebp = (ebp & 0xFFFF0000u) | (u16)(e.r16(edi));
    ebp = (ebp & 0xFFFF0000u) | (u16)((u16)((u16)ebp + (u16)ecx));
    ebp = (ebp & 0xFFFF0000u) | (u16)((u16)((u16)ebp + 0x1u));
    e.w16(eax + 0x2u, (u16)ebp);
    eax = (u32)(eax + 0x2u);
    e.w16(eax + 0x2u, (u16)ecx);
    ebp = (ebp & 0xFFFF0000u) | (u16)(e.r16(edi));
    eax = (u32)(eax + 0x2u);
    ebp = (ebp & 0xFFFF0000u) | (u16)((u16)((u16)ebp + (u16)ecx));
    eax = (u32)(eax + 0x2u);
    ebp = (ebp & 0xFFFF0000u) | (u16)((u16)((u16)ebp + 0x1u));
    e.w16(eax, (u16)ebp);
    ebp = (ebp & 0xFFFF0000u) | (u16)(e.r16(edi));
    ebp = (ebp & 0xFFFF0000u) | (u16)((u16)((u16)ebp + (u16)ecx));
    eax = (u32)(eax + 0x2u);
    e.w16(eax, (u16)ebp);
    ecx = e.r32(edi);
    ebx = (u32)(ebx + 0x1u);
    ecx = (u32)(ecx - 0x1u);
    eax = (u32)(eax + 0x2u);
    edx = (u32)(edx + 0x1u);
    { u32 A = ebx, B = (u32)(ecx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_70b670; }
L_70b6c5:;
    ecx = e.sr32(esp + 0x14u);
    ebx = e.r32(esi + 0x40u);
    ecx = (u32)(ecx + 0x1u);
    ebx = (u32)(ebx - 0x1u);
    edx = (u32)(edx + 0x1u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x14u, ecx);
    if ((sf!=of)) { e.tick(); goto L_70b663; }
L_70b6dd:;
    ecx = e.r32(esi + 0x40u);
    edx = e.sr32(esp + 0x40u);
    ecx = (u32)(ecx - 0x1u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x14u, 0x0u);
    if ((zf||sf!=of)) goto L_70b76f;
L_70b6f3:;
    ecx = e.r32(edi);
    ecx = (u32)(ecx - 0x1u);
    ebx = 0u;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((zf||sf!=of)) goto L_70b757;
    edi = edi;
L_70b700:;
    ecx = (u32)(u16)edx;
    e.w16(eax, (u16)ecx);
    ebp = (ebp & 0xFFFF0000u) | (u16)(e.r16(esi + 0x40u));
    ebp = (ebp & 0xFFFF0000u) | (u16)((u16)((u16)ebp + (u16)ecx));
    ebp = (ebp & 0xFFFF0000u) | (u16)((u16)((u16)ebp + 0x1u));
    e.w16(eax + 0x2u, (u16)ebp);
    eax = (u32)(eax + 0x2u);
    eax = (u32)(eax + 0x2u);
    ebp = ecx + 0x1u;
    e.w16(eax, (u16)ebp);
    e.w16(eax + 0x2u, (u16)ecx);
    ebp = (ebp & 0xFFFF0000u) | (u16)(e.r16(edi));
    eax = (u32)(eax + 0x2u);
    ebp = (ebp & 0xFFFF0000u) | (u16)((u16)((u16)ebp + (u16)ecx));
    e.w16(eax + 0x2u, (u16)ebp);
    ebp = (ebp & 0xFFFF0000u) | (u16)(e.r16(edi));
    eax = (u32)(eax + 0x2u);
    ebp = (ebp & 0xFFFF0000u) | (u16)((u16)((u16)ebp + (u16)ecx));
    eax = (u32)(eax + 0x2u);
    ebp = (ebp & 0xFFFF0000u) | (u16)((u16)((u16)ebp + 0x1u));
    e.w16(eax, (u16)ebp);
    ecx = e.r32(edi);
    ebx = (u32)(ebx + 0x1u);
    ecx = (u32)(ecx - 0x1u);
    eax = (u32)(eax + 0x2u);
    edx = (u32)(edx + 0x1u);
    { u32 A = ebx, B = (u32)(ecx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_70b700; }
L_70b757:;
    ecx = e.sr32(esp + 0x14u);
    ebx = e.r32(esi + 0x40u);
    ecx = (u32)(ecx + 0x1u);
    ebx = (u32)(ebx - 0x1u);
    edx = (u32)(edx + 0x1u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x14u, ecx);
    if ((sf!=of)) { e.tick(); goto L_70b6f3; }
L_70b76f:;
    ecx = e.r32(esi + 0x7cu);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x10u);
    { e.retslot(esp - 4, 0x70b779u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x70b779u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(esi + 0x78u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x10u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x70b789u); CallRet r = e.call(eax, ecx, A, 3, RET_EAX, edx); e.popchk(0x70b789u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    ecx = 0u;
    { u32 A = e.sr32(esp + 0x40u), B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_70b990;
    s0 = 1.0;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    s1 = 0.0;
    x1 = X{{0u, 0u, 0u, 0u}};
    eax = (eax & 0xFFFFFF00u) | (u8)(0xffu);
    s0 = xsub<PC>(s0, s1);
    e.sw8(esp + 0x12u, (u8)eax);
    e.sw8(esp + 0x11u, (u8)eax);
    e.sw8(esp + 0x10u, (u8)eax);
    e.sw8(esp + 0x13u, (u8)eax);
    e.sw8(esp + 0x16u, (u8)eax);
    e.sw8(esp + 0x15u, (u8)eax);
    e.sw8(esp + 0x14u, (u8)eax);
    e.sw8(esp + 0x17u, (u8)eax);
L_70b7c8:;
    ebx = e.r32(esi + 0x40u);
    eax = ecx;
    edx = (u32)((i32)eax >> 31);
    if (!idiv32(eax, edx, ebx)) return e.trap(0x70b7ceu);
    { u32 A = eax; u32 R = (u32)(0u - A); eax = R; }
    e.sw32(esp + 0x1cu, eax);
    s2 = (double)(i32)e.sr32(esp + 0x1cu);
    { u32 A = edx; u32 R = (u32)(0u - A); edx = R; }
    e.sw32(esp + 0x1cu, edx);
    edx = e.r32(esi + 0x78u);
    s2 = xmul<PC>(s2, ld(e.rf(esi + 0x60u)));
    eax = e.r32(edx + 0xcu);
    eax = eax * ecx;
    e.swf(esp + 0x18u, st32(s2));
    s2 = (double)(i32)e.sr32(esp + 0x1cu);
    s2 = xmul<PC>(s2, ld(e.rf(esi + 0x5cu)));
    eax = (u32)(eax + e.r32(edx + 0x10u));
    e.swf(esp + 0x1cu, st32(s2));
    s2 = ld(e.srf(esp + 0x18u));
    eax = (u32)(eax + e.r32(edx + 0x8u));
    e.wf(eax + 0x4u, st32(s2));
    e.w32(eax, x1.u[0]);
    s3 = ld(e.srf(esp + 0x1cu));
    e.wf(eax + 0x8u, st32(s3));
    edx = e.r32(esi + 0x78u);
    eax = e.sr32(esp + 0x40u);
    { double T = s3; s3 = s2; s2 = T; }
    ebp = ecx + eax;
    eax = e.r32(edx + 0xcu);
    eax = eax * ebp;
    eax = (u32)(eax + e.r32(edx + 0x10u));
    eax = (u32)(eax + e.r32(edx + 0x8u));
    e.wf(eax + 0x4u, st32(s3));
    e.w32(eax, x1.u[0]);
    e.wf(eax + 0x8u, st32(s2));
    ebx = e.r32(edi);
    eax = ecx;
    s2 = ld(e.rf(esi + 0x64u));
    edx = (u32)((i32)eax >> 31);
    e.swf(esp + 0x18u, st32(s2));
    if (!idiv32(eax, edx, ebx)) return e.trap(0x70b841u);
    ebx = (u32)(ebx + 0xffffffffu);
    e.sw32(esp + 0x1cu, edx);
    s2 = (double)(i32)e.sr32(esp + 0x1cu);
    e.sw32(esp + 0x1cu, ebx);
    edx = e.r32(esi + 0x40u);
    e.sw32(esp + 0x24u, eax);
    s2 = xdiv<PC>(s2, (double)(i32)e.sr32(esp + 0x1cu));
    edx = (u32)(edx - 0x1u);
    e.swf(esp + 0x1cu, st32(s2));
    s2 = ld(e.srf(esp + 0x1cu));
    s2 = xsub<PC>(s2, s1);
    s3 = ld(e.rf(esi + 0x6cu));
    s4 = ld(e.srf(esp + 0x18u));
    s5 = s4;
    s3 = xsub<PC>(s3, s5);
    { double T = s4; s4 = s3; s3 = T; }
    s4 = xdiv<PC>(s4, s0);
    s2 = xmul<PC>(s2, s4);
    s2 = xadd<PC>(s2, s3);
    e.swf(esp + 0x18u, st32(s2));
    s2 = ld(e.rf(esi + 0x68u));
    e.swf(esp + 0x1cu, st32(s2));
    s2 = (double)(i32)e.sr32(esp + 0x24u);
    e.sw32(esp + 0x24u, edx);
    edx = e.r32(esi + 0x78u);
    eax = e.r32(edx + 0xcu);
    s2 = xdiv<PC>(s2, (double)(i32)e.sr32(esp + 0x24u));
    eax = eax * ecx;
    e.swf(esp + 0x24u, st32(s2));
    s2 = ld(e.srf(esp + 0x24u));
    s2 = xsub<PC>(s2, s1);
    s3 = ld(e.rf(esi + 0x70u));
    s4 = ld(e.srf(esp + 0x1cu));
    s5 = s4;
    s3 = xsub<PC>(s3, s5);
    { double T = s4; s4 = s3; s3 = T; }
    s4 = xdiv<PC>(s4, s0);
    s2 = xmul<PC>(s2, s4);
    s2 = xadd<PC>(s2, s3);
    e.swf(esp + 0x1cu, st32(s2));
    eax = (u32)(eax + e.r32(edx + 0x28u));
    s2 = ld(e.srf(esp + 0x18u));
    eax = (u32)(eax + e.r32(edx + 0x8u));
    e.wf(eax, st32(s2));
    s2 = ld(e.srf(esp + 0x1cu));
    e.wf(eax + 0x4u, st32(s2));
    eax = e.r32(esi + 0x78u);
    edx = e.r32(eax + 0x34u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf!=of)) goto L_70b8ed;
    ebx = e.r32(eax + 0xcu);
    ebx = ebx * ecx;
    ebx = (u32)(ebx + e.r32(eax + 0x8u));
    eax = e.sr32(esp + 0x10u);
    e.w32(ebx + edx, eax);
    goto L_70b916;
L_70b8ed:;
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
L_70b916:;
    edx = e.r32(esi + 0x78u);
    eax = e.r32(edx + 0xcu);
    x2 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    eax = eax * ebp;
    eax = (u32)(eax + e.r32(edx + 0x28u));
    eax = (u32)(eax + e.r32(edx + 0x8u));
    e.w32(eax, x2.u[0]);
    x2 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    e.w32(eax + 0x4u, x2.u[0]);
    eax = e.r32(esi + 0x78u);
    edx = e.r32(eax + 0x34u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf!=of)) goto L_70b956;
    ebx = e.r32(eax + 0xcu);
    ebx = ebx * ebp;
    ebx = (u32)(ebx + e.r32(eax + 0x8u));
    eax = e.sr32(esp + 0x14u);
    e.w32(ebx + edx, eax);
    goto L_70b97f;
L_70b956:;
    edx = e.r32(eax + 0xcu);
    ebx = e.r32(eax + 0x38u);
    edx = edx * ebp;
    edx = (u32)(edx + e.r32(eax + 0x8u));
    e.w32(edx + ebx, x0.u[0]);
    ebx = e.r32(eax + 0x3cu);
    e.w32(edx + ebx, x0.u[0]);
    ebx = e.r32(eax + 0x40u);
    e.w32(edx + ebx, x0.u[0]);
    eax = e.r32(eax + 0x44u);
    e.w32(edx + eax, x0.u[0]);
L_70b97f:;
    ecx = (u32)(ecx + 0x1u);
    { u32 A = ecx, B = (u32)(e.sr32(esp + 0x40u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_70b7c8; }
L_70b990:;
    esi = e.r32(esi + 0x78u);
    edx = e.r32(esi);
    eax = e.r32(edx + 0x14u);
    ecx = esi;
    { e.retslot(esp - 4, 0x70b99cu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x70b99cu, 0); eax = r.eax; edx = r.edx; }   // 
    esi = e.sr32(esp + 0x20u);
    ecx = esi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x70b9aau); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0x70b9aau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_70b9b6;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0x70b9b6u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x70b9b6u, 0); eax = r.eax; edx = r.edx; }   // 
L_70b9b6:;
    ecx = e.sr32(esp + 0x30u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x2cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

}  // namespace ac
