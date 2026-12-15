#pragma once
// SINH TU DONG boi tools\fxlift.py - khong sua tay
#include "../../render_rest/src/rr_lift.h"
namespace rl {
using namespace rr;

// 0x480a90 BSP_WeightedIndex_PickBySeed: 54 lenh exe, ret 0x0
template <int PC, class E> CallRet l_480a90(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x8u);
    eax = ecx;
    eax = eax * 0x7b913u;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = edx;
    eax = (u32)(eax + 0x67933u);
    edx = 0u;
    ecx = 0x5a1c9u;
    if (!div32(eax, edx, ecx)) return e.trap(0x480aaau);
    x0 = X{{0u, 0u, 0u, 0u}};
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    edi = 0u;
    e.sw32(esp + 0x8u, edx);
    s0 = (double)(i32)e.sr32(esp + 0x8u);
    e.sw32(esp + 0x8u, x0.u[0]);
    s0 = xdiv<PC>(s0, e.r64f(0xce6428u));
    e.swf(esp + 0xcu, st32(s0));
    { e.retslot(esp - 4, 0x480ad1u); CallRet r = e.call(0x43ec30u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x480ad1u, 0); eax = r.eax; edx = r.edx; }   // STL_Vector_Size_0043ec30
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    if ((cf||zf)) goto L_480b17;
L_480ad5:;
    ecx = e.r32(esi + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_480ae8;
    eax = e.r32(esi + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_480aed;
L_480ae8:;
    { e.retslot(esp - 4, 0x480aedu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x480aedu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_480aed:;
    edx = e.r32(esi + 0x4u);
    s0 = ld(e.rf(edx + edi * 4));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x8u)));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s1 = ld(e.srf(esp + 0x8u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_480b1f;
    ecx = esi;
    edi = (u32)(edi + 0x1u);
    { e.retslot(esp - 4, 0x480b13u); CallRet r = e.call(0x43ec30u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x480b13u, 0); eax = r.eax; edx = r.edx; }   // STL_Vector_Size_0043ec30
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_480ad5; }
L_480b17:;
    edi = e.sr32(esp); esp += 4;
    eax = 0u;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_480b1f:;
    eax = edi;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x4bacd0 BSP_Lighting_ApplyConfiguration: 245 lenh exe, ret 0x4
template <int PC, class E> CallRet l_4bacd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x28u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x3cu);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebp = ecx;
    ebx = edx;
    e.sw32(esp + 0x14u, ebp);
    if (zf) goto L_4baf0b;
    { u8 A = e.r8(0xf88a0cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4bad5e;
    x0 = X{{e.r32(edi + 0xf54u), 0u, 0u, 0u}};
    s0 = ld(e.rf(edi + 0xf48u));
    e.sw32(esp + 0x3cu, x0.u[0]);
    s1 = ld(e.srf(esp + 0x3cu));
    e.sw32(esp + 0x10u, x0.u[0]);
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x18u, st32(s1));
    eax = e.sr32(esp + 0x18u);
    s1 = ld(e.rf(edi + 0xf4cu));
    e.sw32(esp + 0x28u, eax);
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x1cu, st32(s1));
    ecx = e.sr32(esp + 0x1cu);
    s1 = ld(e.rf(edi + 0xf50u));
    e.sw32(esp + 0x2cu, ecx);
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x20u, st32(s1));
    edx = e.sr32(esp + 0x20u);
    e.sw32(esp + 0x30u, edx);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0x24u, st32(s0));
    eax = e.sr32(esp + 0x24u);
    e.sw32(esp + 0x34u, eax);
    goto L_4bad86;
L_4bad5e:;
    ecx = e.r32(edi + 0xf48u);
    edx = e.r32(edi + 0xf4cu);
    eax = e.r32(edi + 0xf50u);
    e.sw32(esp + 0x28u, ecx);
    ecx = e.r32(edi + 0xf54u);
    e.sw32(esp + 0x2cu, edx);
    e.sw32(esp + 0x30u, eax);
    e.sw32(esp + 0x34u, ecx);
L_4bad86:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    edx = esp + 0x28u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.sw32(esp + 0x38u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4bada0u); CallRet r = e.call(0xb7af20u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4bada0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AmbientLight_SetAmbient
    eax = edi + 0xf58u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4badaeu); CallRet r = e.call(0xb7af40u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4badaeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AmbientLight_SetMode3Ambient
    ebp = 0u;
    esi = edi + 0xf70u;
    goto L_4badc0;
L_4badc0:;
    s0 = ld(e.rf(esi + 0x4u));
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.swf(esp + 0x3cu, st32(s0));
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(esi - 0x8u));
    s1 = ld(e.srf(esp + 0x40u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x1cu, st32(s1));
    ecx = e.sr32(esp + 0x1cu);
    s1 = ld(e.rf(esi - 0x4u));
    e.sw32(esp + 0x2cu, ecx);
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x20u, st32(s1));
    edx = e.sr32(esp + 0x20u);
    s1 = ld(e.rf(esi));
    e.sw32(esp + 0x30u, edx);
    s1 = xmul<PC>(s1, s0);
    edx = esp + 0x2cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x28u, st32(s1));
    eax = e.sr32(esp + 0x28u);
    e.sw32(esp + 0x38u, eax);
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x4u)));
    e.swf(esp + 0x2cu, st32(s0));
    ecx = e.sr32(esp + 0x2cu);
    e.sw32(esp + 0x3cu, ecx);
    ecx = e.sr32(esp + 0x1cu);
    e.sw32(esp + 0x3cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4bae2du); CallRet r = e.call(0xb7af60u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4bae2du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AmbientLight_SetCubeFace
    ebp = (u32)(ebp + 0x1u);
    esi = (u32)(esi + 0x10u);
    { u32 A = ebp, B = (u32)(0x6u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_4badc0; }
    eax = edi + 0xfc8u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4bae46u); CallRet r = e.call(0x4b62e0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4bae46u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Light_SetBaseDiffuse
    ecx = e.r32(edi + 0xfd8u);
    e.w32(ebx + 0x1b4u, ecx);
    edx = e.r32(edi + 0xfdcu);
    e.w32(ebx + 0x1b8u, edx);
    eax = e.r32(edi + 0xfe0u);
    e.w32(ebx + 0x1bcu, eax);
    ecx = e.r32(edi + 0xfe4u);
    e.w32(ebx + 0x1c0u, ecx);
    s0 = ld(e.rf(edi + 0x1004u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = esp + 0x20u;
    s0 = ld(e.rf(edi + 0x1008u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4bae95u); CallRet r = e.call(0x4b4d80u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4bae95u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Lighting_DirectionFromAngles
    s0 = ld(e.rf(eax));
    e.wf(ebx + 0x1e0u, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.wf(ebx + 0x1e4u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(ebx + 0x1e8u, st32(s0));
    edx = e.r32(edi + 0xfe8u);
    e.w32(ebx + 0x1c4u, edx);
    eax = e.r32(edi + 0xfecu);
    e.w32(ebx + 0x1c8u, eax);
    ecx = e.r32(edi + 0xff0u);
    e.w32(ebx + 0x1ccu, ecx);
    edx = e.r32(edi + 0xff4u);
    e.w32(ebx + 0x1d0u, edx);
    s0 = ld(e.rf(edi + 0xffcu));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4baef0u); CallRet r = e.call(0xb7af90u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4baef0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Light_SetDiffuseScale
    s0 = ld(e.rf(edi + 0x1000u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4baf01u); CallRet r = e.call(0xb7b010u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4baf01u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Light_SetSpecularScale
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x28u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_4baf0b:;
    esi = 0u;
    ecx = ecx;
L_4baf10:;
    { u8 A = e.r8(0xe18b18u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    x0 = X{{e.r32(0xce3800u), 0u, 0u, 0u}};
    if (!zf) goto L_4baf50;
    e.w32(0xe18b18u, (u32)(e.r32(0xe18b18u) | 0x1u));
    e.w32(0xe18b08u, x0.u[0]);
    e.w32(0xe18b0cu, x0.u[0]);
    e.w32(0xe18b10u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(0xe18b14u, x0.u[0]);
L_4baf50:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xe18b08u; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4baf5du); CallRet r = e.call(0xb7af60u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4baf5du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AmbientLight_SetCubeFace
    esi = (u32)(esi + 0x1u);
    { u32 A = esi, B = (u32)(0x6u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_4baf10; }
    { u8 A = e.r8(0xe18b18u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    esi = 0x1u;
    if (!zf) goto L_4bafa9;
    x0 = X{{e.r32(0xce3800u), 0u, 0u, 0u}};
    e.w32(0xe18b18u, (u32)(e.r32(0xe18b18u) | esi));
    e.w32(0xe18b08u, x0.u[0]);
    e.w32(0xe18b0cu, x0.u[0]);
    e.w32(0xe18b10u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(0xe18b14u, x0.u[0]);
L_4bafa9:;
    { u32 V = 0xe18b08u; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4bafb5u); CallRet r = e.call(0xb7af20u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4bafb5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AmbientLight_SetAmbient
    { u8 A = e.r8(0xe18b18u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_4baff4;
    x0 = X{{e.r32(0xce3800u), 0u, 0u, 0u}};
    e.w32(0xe18b18u, (u32)(e.r32(0xe18b18u) | esi));
    e.w32(0xe18b08u, x0.u[0]);
    e.w32(0xe18b0cu, x0.u[0]);
    e.w32(0xe18b10u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(0xe18b14u, x0.u[0]);
L_4baff4:;
    { u32 V = 0xe18b08u; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4bb000u); CallRet r = e.call(0xb7af40u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4bb000u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AmbientLight_SetMode3Ambient
    { u8 A = e.r8(0xe18b18u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_4bb041;
    x0 = X{{e.r32(0xce3800u), 0u, 0u, 0u}};
    e.w32(0xe18b18u, (u32)(e.r32(0xe18b18u) | esi));
    e.w32(0xe18b08u, x0.u[0]);
    e.w32(0xe18b0cu, x0.u[0]);
    e.w32(0xe18b10u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(0xe18b14u, x0.u[0]);
    goto L_4bb049;
L_4bb041:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
L_4bb049:;
    { u8 A = e.r8(0xe18b04u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    eax = e.r32(0xe18b08u);
    e.w32(ebx + 0x1b4u, eax);
    ecx = e.r32(0xe18b0cu);
    e.w32(ebx + 0x1b8u, ecx);
    edx = e.r32(0xe18b10u);
    e.w32(ebx + 0x1bcu, edx);
    eax = e.r32(0xe18b14u);
    e.w32(ebx + 0x1c0u, eax);
    if (!zf) goto L_4bb0a6;
    e.w32(0xe18b04u, (u32)(e.r32(0xe18b04u) | esi));
    e.w32(0xe18af4u, x0.u[0]);
    e.w32(0xe18af8u, x0.u[0]);
    e.w32(0xe18afcu, x0.u[0]);
    e.w32(0xe18b00u, x0.u[0]);
L_4bb0a6:;
    { u32 V = 0xe18af4u; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4bb0b2u); CallRet r = e.call(0x4b62e0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4bb0b2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Light_SetBaseDiffuse
    { u8 A = e.r8(0xe18af0u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    x0 = X{{e.r32(0xf8758cu), 0u, 0u, 0u}};
    e.w32(ebx + 0x1e0u, x0.u[0]);
    x0 = X{{e.r32(0xf87590u), 0u, 0u, 0u}};
    e.w32(ebx + 0x1e4u, x0.u[0]);
    x0 = X{{e.r32(0xf87594u), 0u, 0u, 0u}};
    e.w32(ebx + 0x1e8u, x0.u[0]);
    if (!zf) goto L_4bb11c;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(0xe18af0u, (u32)(e.r32(0xe18af0u) | esi));
    e.w32(0xe18ae0u, x0.u[0]);
    e.w32(0xe18ae4u, x0.u[0]);
    e.w32(0xe18ae8u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(0xe18aecu, x0.u[0]);
L_4bb11c:;
    ecx = e.r32(0xe18ae0u);
    e.w32(ebx + 0x1c4u, ecx);
    edx = e.r32(0xe18ae4u);
    e.w32(ebx + 0x1c8u, edx);
    eax = e.r32(0xe18ae8u);
    edi = e.sr32(esp); esp += 4;
    e.w32(ebx + 0x1ccu, eax);
    ecx = e.r32(0xe18aecu);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.w32(ebx + 0x1d0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x28u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x4c11f0 BSP_RenderCommandQueue_GetSingleton: 51 lenh exe, ret 0x0
template <int PC, class E> CallRet l_4c11f0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc64f13u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    eax = e.r32(0xf8d440u);
    esp = (u32)(esp - 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_4c129e;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x4c121bu); CallRet r = e.call(0x415350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4c121bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonLifetime_GetManager
    esi = e.r32(eax + 0x10u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x8u, 0xce37fcu);
    e.sw32(esp + 0xcu, esi);
    if (zf) goto L_4c1239;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4c1235u); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0x4c1235u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0x1u));
L_4c1239:;
    e.sw32(esp + 0x18u, 0x0u);
    { u32 A = e.r32(0xf8d440u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4c1289;
    { u32 V = 0x34u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4c1251u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x4c1251u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x4u, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x18u, 0x1u);
    if (zf) goto L_4c126a;
    ecx = eax;
    { e.retslot(esp - 4, 0x4c1268u); CallRet r = e.call(0xb1f280u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4c1268u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderCommandQueue_Construct
    goto L_4c126c;
L_4c126a:;
    eax = 0u;
L_4c126c:;
    e.sw8(esp + 0x18u, 0x0u);
    e.w32(0xf8d440u, eax);
    { e.retslot(esp - 4, 0x4c127bu); CallRet r = e.call(0x415350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4c127bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonLifetime_GetManager
    ecx = e.r32(0xf8d440u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4c1289u); CallRet r = e.call(0xbd0c30u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4c1289u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SingletonLifetime_Register
L_4c1289:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_4c1298;
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0xffffffffu));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4c1298u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0x4c1298u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_4c1298:;
    eax = e.r32(0xf8d440u);
    esi = e.sr32(esp); esp += 4;
L_4c129e:;
    ecx = e.sr32(esp + 0xcu);
    ;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x4f3ef0 BSP_Geometry_BarycentricCoordinates2D: 108 lenh exe, ret 0x24
template <int PC, class E> CallRet l_4f3ef0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x10u);
    s0 = ld(e.srf(esp + 0x1cu));
    s1 = ld(e.srf(esp + 0x14u));
    s2 = s1;
    s0 = xsub<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp, st32(s1));
    s1 = ld(e.srf(esp + 0x20u));
    s2 = ld(e.srf(esp + 0x18u));
    s3 = s2;
    s1 = xsub<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x4u, st32(s2));
    s2 = ld(e.srf(esp + 0x24u));
    s2 = xsub<PC>(s2, s0);
    e.swf(esp + 0x1cu, st32(s2));
    s2 = ld(e.srf(esp + 0x28u));
    s2 = xsub<PC>(s2, s1);
    e.swf(esp + 0x20u, st32(s2));
    s2 = ld(e.srf(esp + 0x2cu));
    s0 = xsub<PC>(s2, s0);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x8u, st32(s1));
    s0 = xsub<PC>(ld(e.srf(esp + 0x30u)), s0);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp));
    s1 = s0;
    s2 = ld(e.srf(esp + 0x4u));
    s3 = s2;
    s3 = xmul<PC>(s3, s3);
    s4 = s1;
    s1 = xmul<PC>(s1, s4);
    s1 = xadd<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x24u, st32(s2));
    s2 = ld(e.srf(esp + 0x20u));
    s3 = s2;
    s3 = xmul<PC>(s3, s1);
    s4 = ld(e.srf(esp + 0x1cu));
    s5 = s4;
    s5 = xmul<PC>(s5, s0);
    s3 = xadd<PC>(s3, s5);
    { double T = s4; s4 = s3; s3 = T; }
    e.swf(esp + 0x1cu, st32(s4));
    s4 = s2;
    s5 = s3;
    s5 = xmul<PC>(s5, s5);
    s6 = s4;
    s4 = xmul<PC>(s4, s6);
    s4 = xadd<PC>(s4, s5);
    e.swf(esp + 0x14u, st32(s4));
    s4 = ld(e.srf(esp + 0x8u));
    s5 = s4;
    s0 = xmul<PC>(s0, s5);
    s5 = ld(e.srf(esp + 0xcu));
    s6 = s5;
    s1 = xmul<PC>(s1, s6);
    { double T = s5; s5 = s0; s0 = T; }
    s1 = xadd<PC>(s1, s5);
    { double T = s4; s4 = s1; s1 = T; }
    e.swf(esp + 0x2cu, st32(s4));
    { double T = s3; s3 = s0; s0 = T; }
    s2 = xmul<PC>(s2, s3);
    { double T = s2; s2 = s1; s1 = T; }
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    s1 = s0;
    s2 = ld(e.srf(esp + 0x14u));
    s3 = s2;
    s4 = ld(e.srf(esp + 0x24u));
    s5 = s4;
    s3 = xmul<PC>(s3, s5);
    s5 = s1;
    s1 = xmul<PC>(s1, s5);
    { double T = s4; s4 = s3; s3 = T; }
    s1 = xsub<PC>(s4, s1);
    { double T = s3; s3 = s1; s1 = T; }
    e.swf(esp + 0x1cu, st32(s3));
    s3 = ld(e.srf(esp + 0x2cu));
    s4 = s3;
    s2 = xmul<PC>(s2, s4);
    eax = e.sr32(esp + 0x34u);
    s4 = ld(e.srf(esp));
    s5 = s4;
    s5 = xmul<PC>(s5, s0);
    s2 = xsub<PC>(s2, s5);
    s5 = ld(e.srf(esp + 0x1cu));
    s6 = s5;
    s2 = xdiv<PC>(s2, s6);
    { double T = s5; s5 = s2; s2 = T; }
    e.wf(edx, st32(s5));
    s1 = xmul<PC>(s1, s4);
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s1; s1 = T; }
    s0 = xsub<PC>(s2, s0);
    s0 = xdiv<PC>(s0, s1);
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.wf(eax, st32(s0));
    s1 = ld(e.rf(edx));
    s2 = 1.0;
    s1 = xsub<PC>(s2, s1);
    s0 = xsub<PC>(s1, s0);
    e.wf(ecx, st32(s0));
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 40u); return CallRet{eax, 0.0, edx};
}

// 0x533fa0 BSP_DrawSection_Create: 23 lenh exe, ret 0x0
template <int PC, class E> CallRet l_533fa0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc6c228u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = 0x60u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x533fc0u); CallRet r = e.call(0xb85ee0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x533fc0u, 0); eax = r.eax; edx = r.edx; }   // BSP_DrawSectionPool_AllocateStaticSlot
    e.sw32(esp, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xcu, 0x0u);
    if (zf) goto L_533fe5;
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x533fd6u); CallRet r = e.call(0xb857f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x533fd6u, 0); eax = r.eax; edx = r.edx; }   // BSP_DrawSection_Construct
    ecx = e.sr32(esp + 0x4u);
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_533fe5:;
    ecx = e.sr32(esp + 0x4u);
    eax = 0u;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x68a0d0 BSP_Game_SubmitMainSceneRender: 17 lenh exe, ret 0x0
template <int PC, class E> CallRet l_68a0d0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(0xe188a8u);
    s0 = ld(e.rf(0xf876a4u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(eax + 0x19fcu);
    e.swf(esp, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(eax + 0x19f0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68a0f1u); CallRet r = e.call(0x78cff0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68a0f1u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Environment_ApplyToCamera
    eax = e.r32(0xe188a8u);
    edx = e.r32(eax + 0x19fcu);
    eax = e.r32(eax + 0x19ecu);
    ecx = e.r32(0xf8d39cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68a10fu); CallRet r = e.call(0xb101c0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x68a10fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SceneRenderer_SubmitSceneRender
    ecx = e.r32(0xe188a8u);
    { e.ret_esp(esp + 4u); return e.call(0x4c7e60u, ecx, nullptr, 0, RET_EAX, edx); }   // jmp 
}

// 0x7a0a30 BSP_ModifierCurve_PushBack: 53 lenh exe, ret 0x4
template <int PC, class E> CallRet l_7a0a30(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    edx = e.r32(esi + 0x4u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    if (!zf) goto L_7a0a42;
    ecx = 0u;
    goto L_7a0a4a;
L_7a0a42:;
    ecx = e.r32(esi + 0x8u);
    ecx = (u32)(ecx - edx);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 3); ecx = R; }
L_7a0a4a:;
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_7a0a8c;
    eax = e.r32(esi + 0xcu);
    eax = (u32)(eax - edx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_7a0a8c;
    ecx = e.sr32(esp + 0x14u);
    edx = e.sr32(esp + 0x14u);
    edi = e.r32(esi + 0x8u);
    e.sw8(esp + 0x8u, 0x0u);
    eax = e.sr32(esp + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = 0x1u;
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x7a0a7eu); CallRet r = e.call(0x796d90u, ecx, A, 4, RET_EAX, edx); e.popchk(0x7a0a7eu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // STL_Pod8Range_UninitFillN_00796d90
    edi = (u32)(edi + 0x8u);
    e.w32(esi + 0x8u, edi);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_7a0a8c:;
    edi = e.r32(esi + 0x8u);
    { u32 A = edx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_7a0a98;
    { e.retslot(esp - 4, 0x7a0a98u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7a0a98u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_7a0a98:;
    eax = e.sr32(esp + 0x14u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x7a0aabu); CallRet r = e.call(0x79ebd0u, ecx, A, 4, RET_EAX, edx); e.popchk(0x7a0aabu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x7f0280 BSP_Bot_NearFieldUnitAvoidanceProbe: 614 lenh exe, ret 0x18
template <int PC, class E> CallRet l_7f0280(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{}, x3{}, x4{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0, s7 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc8f35bu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x104u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x11cu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = ecx;
    e.sw32(esp + 0xcu, ebp);
    if (zf) goto L_7f0b08;
    x0 = X{{0u, 0u, 0u, 0u}};
    eax = e.sr32(esp + 0x128u);
    e.w32(eax + 0x8u, x0.u[0]);
    e.w32(eax + 0x4u, x0.u[0]);
    e.w32(eax, x0.u[0]);
    eax = e.sr32(esp + 0x12cu);
    e.w32(eax + 0x8u, x0.u[0]);
    e.w32(eax + 0x4u, x0.u[0]);
    e.w32(eax, x0.u[0]);
    { u8 A = e.r8(esi + 0x10cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    eax = e.sr32(esp + 0x124u);
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    x1 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    x2 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x40u, x0.u[0]);
    e.sw32(esp + 0x44u, x1.u[0]);
    e.sw32(esp + 0x48u, x2.u[0]);
    e.sw32(esp + 0x4cu, x0.u[0]);
    e.sw32(esp + 0x50u, x1.u[0]);
    e.sw32(esp + 0x54u, x2.u[0]);
    if (!zf) goto L_7f0343;
    ecx = esi;
    { e.retslot(esp - 4, 0x7f032bu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7f032bu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
    edx = esi + 0xccu;
    ecx = esi + 0x110u;
    e.w8(esi + 0x10cu, 0x1u);
    { e.retslot(esp - 4, 0x7f0343u); CallRet r = e.call(0xb63d50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7f0343u, 0); edx = r.edx; }   // BSP_Matrix_BuildOrthogonalScaledAffineInverse
L_7f0343:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    eax = esi + 0x110u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7f0357u); CallRet r = e.call(0x4134f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7f0357u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Matrix_Copy4x4X87
    e.sw32(esp + 0x1cu, edi);
    e.sw8(esp + 0x1bu, 0x0u);
    e.sw32(esp + 0x20u, edi);
    ecx = 0u;
    eax = 0x8u;
    e.sw32(esp + 0x24u, eax);
    edx = 0x4u;
    { u64 P = (u64)eax * (u32)(edx); eax = (u32)P; edx = (u32)(P >> 32); cf = of = edx != 0; }
    ecx = (ecx & 0xFFFFFF00u) | (u8)((of) ? 1 : 0);
    e.sw32(esp + 0x11cu, edi);
    { u32 A = ecx; u32 R = (u32)(0u - A); ecx = R; }
    ecx = (u32)(ecx | eax);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7f038au); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0x7f038au, 0); eax = r.eax; edx = r.edx; }   // operator_new
    esp = (u32)(esp + 0x4u);
    { u8 A = e.sr8(esp + 0x138u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1cu, eax);
    if (zf) goto L_7f0481;
    ebx = e.r32(esi + 0xc50u);
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x40u, ebx);
    if (zf) goto L_7f0481;
    ebp = e.r32(ebx + 0x30u);
    eax = e.r32(ebx + 0x34u);
    ecx = ebp;
    edx = ecx + eax * 4;
    { u32 A = ebp, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7f0547;
L_7f03c4:;
    edi = e.r32(ebp);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_7f0468;
    eax = e.r32(edi);
    edx = e.r32(eax + 0x5cu);
    { u32 V = 0xfu; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7f03dau); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x7f03dau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_7f0468;
    eax = e.sr32(esp + 0x20u);
    ecx = e.sr32(esp + 0x24u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7f0458;
    eax = ecx + ecx + 0x2u;
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_7f0458;
    ecx = 0u;
    e.sw32(esp + 0x24u, eax);
    edx = 0x4u;
    { u64 P = (u64)eax * (u32)(edx); eax = (u32)P; edx = (u32)(P >> 32); cf = of = edx != 0; }
    ecx = (ecx & 0xFFFFFF00u) | (u8)((of) ? 1 : 0);
    { u32 A = ecx; u32 R = (u32)(0u - A); ecx = R; }
    ecx = (u32)(ecx | eax);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7f0410u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0x7f0410u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    esp = (u32)(esp + 0x4u);
    { u32 A = e.sr32(esp + 0x1cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = eax;
    if (zf) goto L_7f0454;
    eax = e.sr32(esp + 0x20u);
    ecx = 0u;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    if ((cf||zf)) goto L_7f0447;
    edx = e.sr32(esp + 0x1cu);
    eax = esi;
    edx = (u32)(edx - esi);
    edi = edi;
L_7f0430:;
    ebx = e.r32(edx + eax);
    e.w32(eax, ebx);
    ebx = e.sr32(esp + 0x20u);
    ecx = (u32)(ecx + 0x1u);
    eax = (u32)(eax + 0x4u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_7f0430; }
    ebx = e.sr32(esp + 0x40u);
L_7f0447:;
    ecx = e.sr32(esp + 0x1cu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7f0451u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7f0451u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_7f0454:;
    e.sw32(esp + 0x1cu, esi);
L_7f0458:;
    edx = e.sr32(esp + 0x20u);
    eax = e.sr32(esp + 0x1cu);
    e.w32(eax + edx * 4, edi);
    e.sw32(esp + 0x20u, (u32)(e.sr32(esp + 0x20u) + 0x1u));
L_7f0468:;
    ecx = e.r32(ebx + 0x34u);
    edx = e.r32(ebx + 0x30u);
    ebp = (u32)(ebp + 0x4u);
    eax = edx + ecx * 4;
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_7f03c4; }
    goto L_7f0547;
L_7f0481:;
    { u32 A = e.r32(ebp + 0x3ccu), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_7f0547;
    ebp = e.sr32(esp + 0x10u);
    ebp = (u32)(ebp + 0x3d0u);
L_7f0497:;
    ebx = e.r32(ebp);
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x40u, ebx);
    if (zf) goto L_7f0531;
    edx = e.sr32(esp + 0x20u);
    ecx = e.sr32(esp + 0x24u);
    { u32 A = edx, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7f0521;
    eax = ecx + ecx + 0x2u;
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_7f0521;
    ecx = 0u;
    e.sw32(esp + 0x24u, eax);
    edx = 0x4u;
    { u64 P = (u64)eax * (u32)(edx); eax = (u32)P; edx = (u32)(P >> 32); cf = of = edx != 0; }
    ecx = (ecx & 0xFFFFFF00u) | (u8)((of) ? 1 : 0);
    { u32 A = ecx; u32 R = (u32)(0u - A); ecx = R; }
    ecx = (u32)(ecx | eax);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7f04d4u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0x7f04d4u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    esp = (u32)(esp + 0x4u);
    { u32 A = e.sr32(esp + 0x1cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = eax;
    if (zf) goto L_7f0516;
    eax = e.sr32(esp + 0x20u);
    ecx = 0u;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    if ((cf||zf)) goto L_7f0509;
    edx = e.sr32(esp + 0x1cu);
    eax = esi;
    edx = (u32)(edx - esi);
L_7f04f2:;
    ebx = e.r32(edx + eax);
    e.w32(eax, ebx);
    ebx = e.sr32(esp + 0x20u);
    ecx = (u32)(ecx + 0x1u);
    eax = (u32)(eax + 0x4u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_7f04f2; }
    ebx = e.sr32(esp + 0x40u);
L_7f0509:;
    ecx = e.sr32(esp + 0x1cu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7f0513u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7f0513u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_7f0516:;
    e.sw32(esp + 0x1cu, esi);
    esi = e.sr32(esp + 0x124u);
L_7f0521:;
    edx = e.sr32(esp + 0x20u);
    eax = e.sr32(esp + 0x1cu);
    e.w32(eax + edx * 4, ebx);
    e.sw32(esp + 0x20u, (u32)(e.sr32(esp + 0x20u) + 0x1u));
L_7f0531:;
    ecx = e.sr32(esp + 0x10u);
    edi = (u32)(edi + 0x1u);
    ebp = (u32)(ebp + 0x4u);
    { u32 A = edi, B = (u32)(e.r32(ecx + 0x3ccu)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_7f0497; }
L_7f0547:;
    edx = e.sr32(esp + 0x20u);
    ebp = 0u;
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    if ((cf||zf)) goto L_7f0af6;
    s0 = 1.0;
    x0 = X{{0u, 0u, 0u, 0u}};
    ebx = e.sr32(esp + 0x128u);
    edi = e.sr32(esp + 0x124u);
L_7f0568:;
    eax = e.sr32(esp + 0x1cu);
    esi = e.r32(eax + ebp * 4);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7f0927;
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, x0.u[0]);
    e.sw32(esp + 0x38u, x0.u[0]);
    e.sw32(esp + 0x3cu, x0.u[0]);
    if (!zf) goto L_7f05dc;
    ecx = e.r32(esi + 0x3cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_7f05a0;
    { e.retslot(esp - 4, 0x7f05a0u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7f05a0u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_7f05a0:;
    eax = e.r32(esi + 0x3cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_7f05bf;
    eax = (u32)(eax + 0xccu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xd8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7f05bdu); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0x7f05bdu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    goto L_7f05c2;
L_7f05bf:;
    eax = esi + 0x74u;
L_7f05c2:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0xccu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7f05ceu); CallRet r = e.call(0x4134f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7f05ceu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Matrix_Copy4x4X87
    e.w8(esi + 0xc8u, 0x1u);
    e.w8(esi + 0x10cu, 0x0u);
L_7f05dc:;
    edx = esp + 0x94u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x8cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0xfcu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7f05f7u); CallRet r = e.call(0x4142e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x7f05f7u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Vector3f_TransformAffinePoint
    s0 = ld(e.rf(ebx));
    x1 = X{{e.sr32(esp + 0x88u), 0u, 0u, 0u}};
    e.swf(esp + 0x10u, st32(s0));
    x2 = X{{e.sr32(esp + 0x8cu), 0u, 0u, 0u}};
    x4 = X{{e.sr32(esp + 0x90u), 0u, 0u, 0u}};
    e.sw32(esp + 0x40u, x1.u[0]);
    ecx = e.sr32(esp + 0x40u);
    ecx = (u32)(ecx & 0x7fffffffu);
    e.sw32(esp + 0x14u, ecx);
    s0 = ld(e.srf(esp + 0x14u));
    e.sw32(esp + 0x28u, x1.u[0]);
    s1 = ld(e.srf(esp + 0x10u));
    e.sw32(esp + 0x2cu, x2.u[0]);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    e.sw32(esp + 0x30u, x4.u[0]);
    if ((cf||zf)) goto L_7f0920;
    s1 = ld(e.rf(ebx + 0x4u));
    e.sw32(esp + 0x7cu, x2.u[0]);
    edx = e.sr32(esp + 0x7cu);
    e.swf(esp + 0x10u, st32(s1));
    edx = (u32)(edx & 0x7fffffffu);
    e.sw32(esp + 0x14u, edx);
    s1 = ld(e.srf(esp + 0x14u));
    s2 = ld(e.srf(esp + 0x10u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s1 = s2;
    if ((cf||zf)) goto L_7f0918;
    s2 = ld(e.rf(ebx + 0x8u));
    e.sw32(esp + 0x80u, x4.u[0]);
    eax = e.sr32(esp + 0x80u);
    e.swf(esp + 0x10u, st32(s2));
    eax = (u32)(eax & 0x7fffffffu);
    e.sw32(esp + 0x14u, eax);
    s2 = ld(e.srf(esp + 0x14u));
    s3 = ld(e.srf(esp + 0x10u));
    { double A = s3, B = s2; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s2 = s3;
    if ((cf||zf)) goto L_7f091c;
    eax = e.sr32(esp + 0x134u);
    x3 = X{{e.r32(eax), 0u, 0u, 0u}};
    x0 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x3.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw8(esp + 0x1bu, 0x1u);
    e.sw32(esp + 0x68u, x3.u[0]);
    if ((cf||zf)) goto L_7f06f9;
    e.sw32(esp + 0x60u, x1.u[0]);
    ecx = e.sr32(esp + 0x60u);
    ecx = (u32)(ecx & 0x7fffffffu);
    e.sw32(esp + 0x14u, ecx);
    s3 = ld(e.srf(esp + 0x14u));
    s0 = xdiv<PC>(s3, s0);
    s3 = ld(e.srf(esp + 0x68u));
    s0 = xmul<PC>(s0, s3);
    s3 = 1.0;
    s0 = xadd<PC>(s0, s3);
    { double T = s3; s3 = s0; s0 = T; }
    e.swf(esp + 0x34u, st32(s3));
    goto L_7f06ff;
L_7f06f9:;
    s0 = s2;
    s2 = 1.0;
    { double T = s2; s2 = s0; s0 = T; }
L_7f06ff:;
    x3 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    { float A = fbits(x3.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x78u, x3.u[0]);
    if ((cf||zf)) goto L_7f0739;
    e.sw32(esp + 0x70u, x2.u[0]);
    edx = e.sr32(esp + 0x70u);
    edx = (u32)(edx & 0x7fffffffu);
    e.sw32(esp + 0x14u, edx);
    s3 = ld(e.srf(esp + 0x14u));
    s1 = xdiv<PC>(s3, s1);
    s3 = ld(e.srf(esp + 0x78u));
    s1 = xmul<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    s2 = xadd<PC>(s2, s0);
    e.swf(esp + 0x38u, st32(s2));
    goto L_7f073b;
L_7f0739:;
    s1 = s2;
L_7f073b:;
    x3 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    { float A = fbits(x3.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x5cu, x3.u[0]);
    if ((cf||zf)) goto L_7f076e;
    e.sw32(esp + 0x64u, x4.u[0]);
    eax = e.sr32(esp + 0x64u);
    eax = (u32)(eax & 0x7fffffffu);
    e.sw32(esp + 0x14u, eax);
    s1 = xdiv<PC>(ld(e.srf(esp + 0x14u)), s1);
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x5cu)));
    s1 = xadd<PC>(s1, s0);
    e.swf(esp + 0x3cu, st32(s1));
    goto L_7f0770;
L_7f076e:;
L_7f0770:;
    e.sw32(esp + 0x6cu, x1.u[0]);
    ecx = e.sr32(esp + 0x6cu);
    ecx = (u32)(ecx & 0x7fffffffu);
    e.sw32(esp + 0x14u, ecx);
    s1 = ld(e.srf(esp + 0x14u));
    s2 = ld(e.srf(esp + 0x34u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7f07bc;
    edx = e.r32(esi + 0x9d0u);
    { u32 A = edx, B = (u32)(e.r32(edi + 0x9d0u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_7f07a8;
    x1 = X{{e.sr32(esp + 0x34u), 0u, 0u, 0u}};
    goto L_7f07b6;
L_7f07a8:;
    x1 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(e.sr32(esp + 0x34u)));
L_7f07b6:;
    e.sw32(esp + 0x28u, x1.u[0]);
L_7f07bc:;
    e.sw32(esp + 0x84u, x2.u[0]);
    eax = e.sr32(esp + 0x84u);
    eax = (u32)(eax & 0x7fffffffu);
    e.sw32(esp + 0x14u, eax);
    s1 = ld(e.srf(esp + 0x14u));
    s2 = ld(e.srf(esp + 0x38u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7f080d;
    ecx = e.r32(esi + 0x9d0u);
    { u32 A = ecx, B = (u32)(e.r32(edi + 0x9d0u)); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_7f07f9;
    x2 = X{{e.sr32(esp + 0x38u), 0u, 0u, 0u}};
    goto L_7f0807;
L_7f07f9:;
    x2 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x2.u[0] = bitsf(fbits(x2.u[0]) - fbits(e.sr32(esp + 0x38u)));
L_7f0807:;
    e.sw32(esp + 0x2cu, x2.u[0]);
L_7f080d:;
    e.sw32(esp + 0x74u, x4.u[0]);
    edx = e.sr32(esp + 0x74u);
    edx = (u32)(edx & 0x7fffffffu);
    e.sw32(esp + 0x14u, edx);
    s1 = ld(e.srf(esp + 0x14u));
    s2 = ld(e.srf(esp + 0x3cu));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7f0859;
    eax = e.r32(esi + 0x9d0u);
    { u32 A = eax, B = (u32)(e.r32(edi + 0x9d0u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_7f0845;
    x4 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    goto L_7f0853;
L_7f0845:;
    x4 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x4.u[0] = bitsf(fbits(x4.u[0]) - fbits(e.sr32(esp + 0x3cu)));
L_7f0853:;
    e.sw32(esp + 0x30u, x4.u[0]);
L_7f0859:;
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_7f0874;
    s1 = ld(e.srf(esp + 0x50u));
    s2 = ld(e.srf(esp + 0x28u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_7f0898;
    e.sw32(esp + 0x50u, x1.u[0]);
    goto L_7f0898;
L_7f0874:;
    s1 = ld(e.srf(esp + 0x28u));
    s1 = -s1;
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.srf(esp + 0x44u));
    s2 = ld(e.srf(esp + 0x10u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_7f0898;
    x1 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    e.sw32(esp + 0x44u, x1.u[0]);
L_7f0898:;
    { float A = fbits(x2.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_7f08b3;
    s1 = ld(e.srf(esp + 0x54u));
    s2 = ld(e.srf(esp + 0x2cu));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_7f08d7;
    e.sw32(esp + 0x54u, x2.u[0]);
    goto L_7f08d7;
L_7f08b3:;
    s1 = ld(e.srf(esp + 0x2cu));
    s1 = -s1;
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.srf(esp + 0x48u));
    s2 = ld(e.srf(esp + 0x10u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_7f08d7;
    x1 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    e.sw32(esp + 0x48u, x1.u[0]);
L_7f08d7:;
    { float A = fbits(x4.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_7f08f2;
    s1 = ld(e.srf(esp + 0x58u));
    s2 = ld(e.srf(esp + 0x30u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_7f0927;
    e.sw32(esp + 0x58u, x4.u[0]);
    goto L_7f0927;
L_7f08f2:;
    s1 = ld(e.srf(esp + 0x30u));
    s1 = -s1;
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.srf(esp + 0x4cu));
    s2 = ld(e.srf(esp + 0x10u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_7f0927;
    x1 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    e.sw32(esp + 0x4cu, x1.u[0]);
    goto L_7f0927;
L_7f0918:;
    s0 = s1;
    goto L_7f0920;
L_7f091c:;
    s0 = s2;
L_7f0920:;
    x0 = X{{0u, 0u, 0u, 0u}};
    s0 = 1.0;
L_7f0927:;
    ecx = e.sr32(esp + 0x20u);
    ebp = (u32)(ebp + 0x1u);
    { u32 A = ebp, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_7f0568; }
    { u8 A = e.sr8(esp + 0x1bu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7f0af4;
    s1 = ld(e.rf(ebx));
    e.sw32(esp + 0x28u, x0.u[0]);
    e.swf(esp + 0x10u, st32(s1));
    e.sw32(esp + 0x2cu, x0.u[0]);
    s1 = ld(e.srf(esp + 0x50u));
    e.sw32(esp + 0x30u, x0.u[0]);
    s2 = ld(e.srf(esp + 0x10u));
    e.sw32(esp + 0x34u, x0.u[0]);
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x38u, x0.u[0]);
    e.sw32(esp + 0x3cu, x0.u[0]);
    if ((cf||zf)) goto L_7f0987;
    s3 = s2;
    s1 = xdiv<PC>(s1, s3);
    s3 = s0;
    s1 = xsub<PC>(s3, s1);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x28u, st32(s2));
    goto L_7f0989;
L_7f0987:;
    s1 = s2;
L_7f0989:;
    s2 = ld(e.srf(esp + 0x44u));
    { double T = s2; s2 = s1; s1 = T; }
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7f099d;
    s1 = xdiv<PC>(s1, s2);
    s1 = xsub<PC>(s1, s0);
    e.swf(esp + 0x34u, st32(s1));
    goto L_7f09a1;
L_7f099d:;
L_7f09a1:;
    s1 = ld(e.rf(ebx + 0x4u));
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.srf(esp + 0x54u));
    s2 = ld(e.srf(esp + 0x10u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7f09c4;
    s3 = s2;
    s1 = xdiv<PC>(s1, s3);
    s3 = s0;
    s1 = xsub<PC>(s3, s1);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x2cu, st32(s2));
    goto L_7f09c6;
L_7f09c4:;
    s1 = s2;
L_7f09c6:;
    s2 = ld(e.srf(esp + 0x48u));
    { double T = s2; s2 = s1; s1 = T; }
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7f09da;
    s1 = xdiv<PC>(s1, s2);
    s1 = xsub<PC>(s1, s0);
    e.swf(esp + 0x38u, st32(s1));
    goto L_7f09de;
L_7f09da:;
L_7f09de:;
    s1 = ld(e.rf(ebx + 0x8u));
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.srf(esp + 0x58u));
    s2 = ld(e.srf(esp + 0x10u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7f0a01;
    s3 = s2;
    s1 = xdiv<PC>(s1, s3);
    s3 = s0;
    s1 = xsub<PC>(s3, s1);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x30u, st32(s2));
    goto L_7f0a03;
L_7f0a01:;
    s1 = s2;
L_7f0a03:;
    s2 = ld(e.srf(esp + 0x4cu));
    { double T = s2; s2 = s1; s1 = T; }
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7f0a17;
    s1 = xdiv<PC>(s1, s2);
    s0 = xsub<PC>(s1, s0);
    e.swf(esp + 0x3cu, st32(s0));
    goto L_7f0a1d;
L_7f0a17:;
L_7f0a1d:;
    s0 = ld(e.srf(esp + 0x34u));
    eax = e.sr32(esp + 0x12cu);
    s1 = s0;
    s2 = ld(e.srf(esp + 0x28u));
    s3 = s2;
    s1 = xadd<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x44u, st32(s2));
    s2 = ld(e.srf(esp + 0x38u));
    s3 = s2;
    s4 = ld(e.srf(esp + 0x2cu));
    s5 = s4;
    s3 = xadd<PC>(s3, s5);
    { double T = s4; s4 = s3; s3 = T; }
    e.swf(esp + 0x48u, st32(s4));
    s4 = ld(e.srf(esp + 0x3cu));
    s5 = s4;
    s6 = ld(e.srf(esp + 0x30u));
    s7 = s6;
    s5 = xadd<PC>(s5, s7);
    { double T = s6; s6 = s5; s5 = T; }
    e.swf(esp + 0x4cu, st32(s6));
    s6 = ld(e.srf(esp + 0x44u));
    e.wf(eax, st32(s6));
    s6 = ld(e.srf(esp + 0x48u));
    e.wf(eax + 0x4u, st32(s6));
    s6 = ld(e.srf(esp + 0x4cu));
    e.wf(eax + 0x8u, st32(s6));
    { double T = s5; s5 = s0; s0 = T; }
    s5 = -s5;
    e.swf(esp + 0x10u, st32(s5));
    s5 = ld(e.srf(esp + 0x10u));
    { double T = s5; s5 = s1; s1 = T; }
    { double A = s5, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s1 = s4;
    if ((cf||zf)) goto L_7f0a90;
    x0 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
    goto L_7f0a96;
L_7f0a90:;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
L_7f0a96:;
    ecx = e.sr32(esp + 0x130u);
    { double T = s3; s3 = s2; s2 = T; }
    s3 = -s3;
    e.w32(ecx, x0.u[0]);
    e.swf(esp + 0x10u, st32(s3));
    s3 = ld(e.srf(esp + 0x10u));
    { double T = s3; s3 = s2; s2 = T; }
    { double A = s3, B = s2; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7f0abd;
    x0 = X{{e.sr32(esp + 0x2cu), 0u, 0u, 0u}};
    goto L_7f0ac3;
L_7f0abd:;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
L_7f0ac3:;
    s1 = -s1;
    e.w32(ecx + 0x4u, x0.u[0]);
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.srf(esp + 0x10u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7f0ae7;
    x0 = X{{e.sr32(esp + 0x30u), 0u, 0u, 0u}};
    e.w32(ecx + 0x8u, x0.u[0]);
    goto L_7f0af6;
L_7f0ae7:;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    e.w32(ecx + 0x8u, x0.u[0]);
    goto L_7f0af6;
L_7f0af4:;
L_7f0af6:;
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp); esp += 4;
    if (zf) goto L_7f0b08;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7f0b05u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7f0b05u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_7f0b08:;
    ecx = e.sr32(esp + 0x110u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x110u);
    e.ret_esp(esp + 28u); return CallRet{eax, 0.0, edx};
}

// 0x80e490 BSP_UnitInstance_GetPartsObject: 2 lenh exe, ret 0x0
template <int PC, class E> CallRet l_80e490(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(ecx + 0x1018u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x9fd570 BSP_Bot_FlyToPointHeading: 654 lenh exe, ret 0x18 -> st0
template <int PC, class E> CallRet l_9fd570(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb1068u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0xa8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0xc0u);
    eax = e.r32(esi);
    edx = e.r32(eax + 0x34u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    ecx = esp + 0x4cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x18u, edi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9fd5a8u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x9fd5a8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    s0 = ld(e.rf(eax));
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    s1 = e.r64f(0xd7a2b0u);
    s0 = xmul<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0xcu, st32(s1));
    s1 = ld(e.rf(eax + 0x4u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x10u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(eax + 0x8u)));
    e.swf(esp + 0x38u, st32(s0));
    if (!zf) goto L_9fd5d8;
    ecx = esi;
    { e.retslot(esp - 4, 0x9fd5d8u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9fd5d8u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9fd5d8:;
    s0 = ld(e.rf(esi + 0xfcu));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x10u)));
    ebx = e.r32(esi + 0x54u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x50u, st32(s0));
    s0 = ld(e.rf(esi + 0x100u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(esi + 0x104u));
    { u32 A = e.r32(edi + 0x8u), B = (u32)(0xffffffffu); u32 R = (u32)(A + B); sf = ((R >> 31) & 1) != 0; e.w32(edi + 0x8u, R); (void)R; }
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x40u)));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0x50u));
    e.swf(esp + 0x6cu, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp + 0x70u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    e.swf(esp + 0x74u, st32(s0));
    if (!sf) goto L_9fd7d9;
    ebp = edi + 0xcu;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.w32(edi + 0x8u, 0x14u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9fd63cu); CallRet r = e.call(0x7b4500u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9fd63cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LandStateObserverVector_Resize
    esi = e.r32(0xe188a8u);
    eax = e.r32(esi + 0x19ccu);
    edi = e.r32(eax + 0x64u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9fd749;
L_9fd653:;
    esi = e.r32(edi + 0x8u);
    { u32 A = e.r32(esi + 0x54u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9fd738;
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9fd66f;
    ecx = esi;
    { e.retslot(esp - 4, 0x9fd66fu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9fd66fu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9fd66f:;
    s0 = ld(e.srf(esp + 0x50u));
    edx = esi + 0x444u;
    s0 = xsub<PC>(s0, ld(e.rf(esi + 0xfcu)));
    ecx = esi + 0x448u;
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s0 = xsub<PC>(s0, ld(e.rf(esi + 0x104u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = ld(e.srf(esp + 0x18u));
    s2 = s0;
    s0 = xmul<PC>(s0, s2);
    s2 = 0.0;
    s2 = xmul<PC>(s2, s2);
    s0 = xadd<PC>(s0, s2);
    s1 = xmul<PC>(s1, s1);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(edx));
    s1 = ld(e.rf(ecx));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9fd6bd;
    ecx = edx;
L_9fd6bd:;
    s0 = ld(e.rf(esi + 0x434u));
    edx = esi + 0x434u;
    s1 = ld(e.rf(ecx));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9fd6d3;
    ecx = edx;
L_9fd6d3:;
    s0 = ld(e.rf(ecx));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s0 = xadd<PC>(s0, e.r64f(0xd7a220u));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = ld(e.srf(esp + 0x18u));
    s2 = s0;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9fd738;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9fd705u); CallRet r = e.call(0x9a1ca0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9fd705u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PointObserverElement_Construct
    e.sw32(esp + 0x54u, 0xcf5c94u);
    ecx = esp + 0x54u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.sw32(esp + 0xc4u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9fd724u); CallRet r = e.call(0x9fcfd0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9fd724u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LandStateObserverVector_PushBack
    ecx = esp + 0x54u;
    e.sw32(esp + 0xc0u, 0xffffffffu);
    { e.retslot(esp - 4, 0x9fd738u); CallRet r = e.call(0x64a610u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9fd738u, 0); eax = r.eax; edx = r.edx; }   // BSP_ObservedOwnerBase_Destroy
L_9fd738:;
    edi = e.r32(edi + 0x4u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_9fd653; }
    esi = e.r32(0xe188a8u);
L_9fd749:;
    edi = e.sr32(esp + 0x1cu);
L_9fd74d:;
    x0 = X{{e.r32(0xf87574u), 0u, 0u, 0u}};
    eax = e.r32(edi + 0x10u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x28u, x0.u[0]);
    x0 = X{{e.r32(0xf87578u), 0u, 0u, 0u}};
    e.sw32(esp + 0x2cu, x0.u[0]);
    x0 = X{{e.r32(0xf8757cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x30u, x0.u[0]);
    x0 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    e.sw32(esp + 0x20u, x0.u[0]);
    if ((zf||sf!=of)) goto L_9fda87;
    ebp = 0u;
    ebx = eax;
L_9fd794:;
    edx = e.r32(edi + 0xcu);
    { u32 A = e.r32(edx + ebp + 0x14u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = edx + ebp + 0x14u;
    if (zf) goto L_9fd9ce;
    esi = e.r32(eax);
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9fd801;
    ecx = e.r32(esi + 0x3cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9fd7bd;
    { e.retslot(esp - 4, 0x9fd7bdu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9fd7bdu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9fd7bd:;
    eax = e.r32(esi + 0x3cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9fd7e4;
    eax = (u32)(eax + 0xccu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x7cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9fd7d7u); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9fd7d7u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    goto L_9fd7e7;
L_9fd7d9:;
    esi = e.r32(0xe188a8u);
    e.tick(); goto L_9fd74d;
L_9fd7e4:;
    eax = esi + 0x74u;
L_9fd7e7:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0xccu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9fd7f3u); CallRet r = e.call(0x4134f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9fd7f3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Matrix_Copy4x4X87
    e.w8(esi + 0xc8u, 0x1u);
    e.w8(esi + 0x10cu, 0x0u);
L_9fd801:;
    s0 = ld(e.srf(esp + 0x50u));
    s0 = xsub<PC>(s0, ld(e.rf(esi + 0xfcu)));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s0 = xsub<PC>(s0, ld(e.rf(esi + 0x104u)));
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    s1 = ld(e.srf(esp + 0x4cu));
    s2 = s0;
    s0 = xmul<PC>(s0, s2);
    s2 = 0.0;
    s2 = xmul<PC>(s2, s2);
    s0 = xadd<PC>(s0, s2);
    s1 = xmul<PC>(s1, s1);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x14u, st32(s0));
    s0 = e.r64f(0xce3820u);
    s1 = ld(e.srf(esp + 0x14u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_9fd85a;
    s0 = std::sqrt(s0);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp + 0x24u, st32(s0));
    goto L_9fd865;
L_9fd85a:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x24u, x0.u[0]);
L_9fd865:;
    ecx = e.r32(edi + 0xcu);
    edi = ecx + ebp + 0x14u;
    ecx = e.r32(edi);
    s0 = ld(e.rf(ecx + 0x444u));
    esi = ecx + 0x444u;
    s1 = ld(e.rf(ecx + 0x448u));
    edx = ecx + 0x448u;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9fd88e;
    edx = esi;
L_9fd88e:;
    s0 = ld(e.rf(ecx + 0x434u));
    ecx = (u32)(ecx + 0x434u);
    s1 = ld(e.rf(edx));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9fd8a4;
    ecx = edx;
L_9fd8a4:;
    x0 = X{{e.r32(ecx), 0u, 0u, 0u}};
    e.sw32(esp + 0x10u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x24u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a24cu)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9fd9ca;
    s0 = ld(e.srf(esp + 0x10u));
    s0 = xadd<PC>(s0, e.r64f(0xd7a220u));
    s1 = ld(e.srf(esp + 0x24u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9fd9c6;
    s2 = ld(e.srf(esp + 0x44u));
    esp = (u32)(esp - 0x14u);
    s2 = xdiv<PC>(s2, s0);
    e.swf(esp + 0x48u, st32(s2));
    s2 = s0;
    s3 = 0.0;
    s2 = xdiv<PC>(s3, s2);
    e.swf(esp + 0x4cu, st32(s2));
    s2 = ld(e.srf(esp + 0x60u));
    s2 = xdiv<PC>(s2, s0);
    e.swf(esp + 0x50u, st32(s2));
    s0 = xdiv<PC>(s0, s1);
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = 0.0;
    e.swf(esp + 0xcu, st32(s0));
    s0 = 1.0;
    e.swf(esp + 0x8u, st32(s0));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xce3e18u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9fd926u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9fd926u, 5); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    eax = e.r32(edi);
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x34u)));
    e.swf(esp + 0x34u, st32(s1));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x38u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x3cu)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.rf(eax + 0x474u));
    s0 = xadd<PC>(s0, ld(e.rf(eax + 0x464u)));
    s0 = xadd<PC>(s0, ld(e.rf(eax + 0x478u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    s1 = ld(e.srf(esp + 0x18u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x34u, st32(s1));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x38u, st32(s1));
    s1 = ld(e.srf(esp + 0x3cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.srf(esp + 0x20u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9fd9a0;
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    e.sw32(esp + 0x20u, x0.u[0]);
L_9fd9a0:;
    s0 = ld(e.srf(esp + 0x34u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x28u)));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x30u, st32(s0));
    goto L_9fd9ca;
L_9fd9c6:;
    s0 = s1;
L_9fd9ca:;
    edi = e.sr32(esp + 0x1cu);
L_9fd9ce:;
    ebp = (u32)(ebp + 0x18u);
    { u32 A = ebx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ebx = R; (void)R; }
    if (!zf) { e.tick(); goto L_9fd794; }
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9fda81;
    s0 = ld(e.srf(esp + 0x28u));
    s1 = ld(e.srf(esp + 0x2cu));
    s2 = ld(e.srf(esp + 0x30u));
    s3 = s1;
    s1 = xmul<PC>(s1, s3);
    s3 = s0;
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s1; s1 = T; }
    s0 = xadd<PC>(s0, s2);
    s1 = xmul<PC>(s1, s1);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x10u, st32(s0));
    s0 = e.r64f(0xce3820u);
    s1 = ld(e.srf(esp + 0x10u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_9fda2f;
    s0 = std::sqrt(s0);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp + 0x24u, st32(s0));
    goto L_9fda37;
L_9fda2f:;
    e.sw32(esp + 0x24u, x0.u[0]);
L_9fda37:;
    s0 = ld(e.srf(esp + 0x20u));
    s1 = ld(e.srf(esp + 0x24u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9fda4d;
    x0 = X{{e.sr32(esp + 0x24u), 0u, 0u, 0u}};
    goto L_9fda53;
L_9fda4d:;
    x0 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
L_9fda53:;
    e.sw32(esp + 0x18u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x18u));
    s0 = xdiv<PC>(s0, e.r64f(0xd7a2b0u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s1 = ld(e.srf(esp + 0x10u));
    s2 = s1;
    s0 = xdiv<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x28u, st32(s1));
    s0 = xdiv<PC>(ld(e.srf(esp + 0x30u)), s0);
    e.swf(esp + 0x30u, st32(s0));
L_9fda81:;
    esi = e.r32(0xe188a8u);
L_9fda87:;
    eax = e.sr32(esp + 0xc8u);
    s0 = ld(e.srf(esp + 0x50u));
    s0 = xsub<PC>(s0, ld(e.rf(eax)));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s0 = xsub<PC>(s0, ld(e.rf(eax + 0x8u)));
    e.swf(esp + 0x4cu, st32(s0));
    s0 = 0.0;
    s0 = xmul<PC>(s0, s0);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    s1 = ld(e.srf(esp + 0x4cu));
    s2 = s0;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.srf(esp + 0x10u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x14u)));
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
    ebp = e.sr32(esp); esp += 4;
    e.swf(esp + 0xcu, st32(s0));
    ebx = e.sr32(esp); esp += 4;
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x8u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_9fdb04;
    s1 = 1.0;
    s0 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x10u, st32(s0));
    goto L_9fdb0f;
L_9fdb04:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x10u, x0.u[0]);
L_9fdb0f:;
    s0 = ld(e.srf(esp + 0x3cu));
    s1 = ld(e.srf(esp + 0x10u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x4cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x44u)));
    e.swf(esp + 0x54u, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    e.swf(esp + 0x2cu, st32(s0));
    s1 = ld(e.srf(esp + 0x54u));
    e.swf(esp + 0x34u, st32(s1));
    s2 = ld(e.srf(esp + 0xd0u));
    s2 = xsub<PC>(s2, ld(e.srf(esp + 0xc8u)));
    e.swf(esp + 0x1cu, st32(s2));
    s2 = e.r64f(0xd21ce8u);
    s3 = ld(e.srf(esp + 0x1cu));
    { double A = s3, B = s2; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s2 = s3;
    if ((cf||zf)) goto L_9fdd33;
    s2 = xmul<PC>(s2, ld(e.srf(esp + 0xd4u)));
    e.swf(esp + 0x1cu, st32(s2));
    { double T = s1; s1 = s0; s0 = T; }
    s0 = std::atan2(s0, s1);
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    s0 = xsub<PC>(e.r64f(0xce3830u), s0);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9fdb99;
    s0 = xadd<PC>(s0, e.r64f(0xce3828u));
    e.swf(esp + 0x14u, st32(s0));
    goto L_9fdb9b;
L_9fdb99:;
L_9fdb9b:;
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    esi = e.sr32(esp + 0xccu);
    if ((cf||zf)) goto L_9fdc4c;
    s0 = ld(e.srf(esp + 0x28u));
    s1 = ld(e.srf(esp + 0x20u));
    s0 = std::atan2(s0, s1);
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    s0 = xsub<PC>(e.r64f(0xce3830u), s0);
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9fdbec;
    s0 = xadd<PC>(s0, e.r64f(0xce3828u));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
L_9fdbec:;
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9fdbffu); CallRet r = e.call(0x438b10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9fdbffu, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_SubtractWrappedAngle
    e.swf(esp + 0x8u, st32(s0));
    s0 = e.r64f(0xd7a3a0u);
    s1 = ld(e.srf(esp + 0x8u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_9fdc2c;
    x0 = X{{e.r32(esi), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9fdc2c;
    x0 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    goto L_9fdc48;
L_9fdc2c:;
    s1 = e.r64f(0xce3928u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9fdc4c;
    x0 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(esi)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9fdc4c;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
L_9fdc48:;
    e.w32(esi, x0.u[0]);
L_9fdc4c:;
    s0 = ld(e.srf(esp + 0x1cu));
    esp = (u32)(esp - 0x14u);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(0xd7a264u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(0xce3ae8u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = 0.0;
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xce77e4u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9fdc7fu); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9fdc7fu, 5); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    s0 = xmul<PC>(s0, ld(e.rf(esi)));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9fdc9cu); CallRet r = e.call(0x438aa0u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9fdc9cu, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_AddWrappedAngle
    s0 = xsub<PC>(e.r64f(0xce3830u), s0);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9fdcbc;
    s0 = xadd<PC>(s0, e.r64f(0xce3828u));
    e.swf(esp + 0x14u, st32(s0));
    goto L_9fdcbe;
L_9fdcbc:;
L_9fdcbe:;
    s0 = ld(e.srf(esp + 0x14u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    esp = (u32)(esp - 0x14u);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(0xce3d34u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(0xce3ae8u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = 1.0;
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xce77e4u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9fdd0du); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9fdd0du, 5); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    esi = e.r32(0xe188a8u);
    s1 = ld(e.srf(esp + 0x8u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x2cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0x34u, st32(s0));
    goto L_9fdd39;
L_9fdd33:;
    s0 = s2;
L_9fdd39:;
    s0 = ld(e.srf(esp + 0x2cu));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x24u)));
    edx = esp + 0x68u;
    ecx = esi;
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x2cu)));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.rf(0xce397cu));
    e.swf(esp, st32(s0));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9fdd67u); CallRet r = e.call(0x681f40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9fdd67u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GGame_NearWorldEdge
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9fde8f;
    s0 = ld(e.rf(0xce397cu));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x68u;
    e.swf(esp, st32(s0));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9fdd85u); CallRet r = e.call(0x9fa510u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9fdd85u, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_GGame_WorldEdgeOverrun
    s0 = xdiv<PC>(s0, e.r64f(0xce3d68u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(esi + 0x7128u));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x711cu)));
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.rf(esi + 0x7130u));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x7124u)));
    e.swf(esp + 0x54u, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    s1 = e.r64f(0xd7a280u);
    s0 = xmul<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x64u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x54u)));
    e.swf(esp + 0x6cu, st32(s0));
    s0 = ld(e.srf(esp + 0x64u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x6cu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s1 = ld(e.srf(esp + 0x44u));
    s2 = s0;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x8u, st32(s1));
    s1 = ld(e.srf(esp + 0x8u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0xcu)));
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
    e.swf(esp + 0x8u, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x8u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_9fde38;
    s1 = 1.0;
    s0 = xdiv<PC>(s1, s0);
    e.swf(esp + 0xcu, st32(s0));
    goto L_9fde43;
L_9fde38:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0xcu, x0.u[0]);
L_9fde43:;
    s0 = ld(e.srf(esp + 0x3cu));
    s1 = ld(e.srf(esp + 0xcu));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x4cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x44u)));
    e.swf(esp + 0x54u, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    s1 = ld(e.srf(esp + 0x10u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x2cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x54u)));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x28u)));
    e.swf(esp + 0x28u, st32(s0));
L_9fde8f:;
    s0 = ld(e.srf(esp + 0x28u));
    s1 = ld(e.srf(esp + 0x20u));
    s0 = std::atan2(s0, s1);
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    edi = e.sr32(esp); esp += 4;
    s0 = xsub<PC>(e.r64f(0xce3830u), s0);
    esi = e.sr32(esp); esp += 4;
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9fdec8;
    s0 = xadd<PC>(s0, e.r64f(0xce3828u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
L_9fdec8:;
    ecx = e.sr32(esp + 0xa8u);
    ;
    esp = (u32)(esp + 0xb4u);
    e.ret_esp(esp + 28u); return CallRet{eax, s0, edx};
}

// 0xa2cdd0 BSP_AiDebug_GroupTargetText: 473 lenh exe, ret 0x0
template <int PC, class E> CallRet l_a2cdd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0;
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xffffffc0u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb2789u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x1a4u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    eax = e.r32(edi + 0x560cu);
    ebp = 0u;
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x60u, edi);
    if (zf) goto L_a2d427;
    { u32 A = e.r32(eax + 0x5644u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2d427;
    e.sw32(esp + 0x34u, ebp);
    e.sw32(esp + 0x38u, ebp);
    e.sw32(esp + 0x1bcu, ebp);
    e.sw32(esp + 0x2cu, ebp);
    e.sw32(esp + 0x30u, ebp);
    { u32 V = 0xd23064u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    e.sw8(esp + 0x1c0u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2ce44u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xa2ce44u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = e.r32(edi + 0x560cu);
    eax = e.r32(eax + 0x5658u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x68u;
    e.sw8(esp + 0x1c0u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2ce62u); CallRet r = e.call(0x4260b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2ce62u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_FromInt
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x3u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = 0xd2305cu;
    ecx = esp + 0x44u;
    e.sw8(esp + 0x1c0u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2ce7au); CallRet r = e.call(0x43c130u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2ce7au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_ConstructPrefixedHeader
    ecx = esp + 0x48u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x58u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1c4u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2ce93u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2ce93u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    esi = eax;
    eax = esp + 0x34u;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1bcu, 0x5u);
    if (zf) goto L_a2cecd;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2ceb3u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2ceb3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2cecd;
    ecx = e.sr32(esp + 0x34u);
    edx = e.r32(esi + 0x4u);
    eax = e.sr32(esp + 0x38u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2cecau); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2cecau, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a2cecd:;
    ecx = e.sr32(esp + 0x58u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1bcu, 0x4u);
    if (zf) goto L_a2cef4;
    eax = e.sr32(esp + 0x54u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2ceedu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2ceedu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2cef4u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2cef4u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a2cef4:;
    ecx = e.sr32(esp + 0x44u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1bcu, (u8)ebx);
    if (zf) goto L_a2cf1a;
    eax = e.sr32(esp + 0x40u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2cf13u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2cf13u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2cf1au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2cf1au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a2cf1a:;
    ecx = e.sr32(esp + 0x68u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1bcu, 0x2u);
    if (zf) goto L_a2cf41;
    eax = e.sr32(esp + 0x64u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2cf3au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2cf3au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2cf41u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2cf41u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a2cf41:;
    ecx = e.sr32(esp + 0x4cu);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1bcu, 0x1u);
    if (zf) goto L_a2cf68;
    eax = e.sr32(esp + 0x48u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2cf61u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2cf61u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2cf68u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2cf68u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a2cf68:;
    ecx = e.r32(edi + 0x560cu);
    e.sw32(esp + 0x50u, ebp);
    { e.retslot(esp - 4, 0xa2cf77u); CallRet r = e.call(0xa10c20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2cf77u, 0); eax = r.eax; edx = r.edx; }   // BSP_AiGroup_LeaderPoint
    { u32 A = e.r32(edi + 0x5600u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x64u, ebp);
    if ((zf||sf!=of)) goto L_a2d32f;
    ebp = edi + 0xa8u;
    e.sw32(esp + 0x3cu, ebp);
L_a2cf91:;
    eax = e.r32(edi + 0x5608u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a2cfb9;
    { u32 A = e.sr32(ebp), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2cfb9;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_a2cfac;
    { u8 A = e.sr8(ebp - 0x4u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2cfb9;
L_a2cfac:;
    { e.retslot(esp - 4, 0xa2cfb1u); CallRet r = e.call(0xa2c050u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2cfb1u, 0); eax = r.eax; edx = r.edx; }   // BSP_AiDebug_DefaultTextStyle
    ecx = e.sr32(ebp);
    { e.retslot(esp - 4, 0xa2cfb9u); CallRet r = e.call(0xa10c20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2cfb9u, 0); eax = r.eax; edx = r.edx; }   // BSP_AiGroup_LeaderPoint
L_a2cfb9:;
    eax = e.r32(edi + 0x5604u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((zf||sf!=of)) goto L_a2cfcd;
    { u32 A = e.sr32(esp + 0x50u), B = (u32)(eax); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_a2d327;
L_a2cfcd:;
    edx = (edx & 0xFFFFFF00u) | (u8)(e.sr8(ebp - 0x4u));
    { u8 A = (u8)edx, B = (u8)((u8)edx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2cfd9;
    e.sw32(esp + 0x50u, (u32)(e.sr32(esp + 0x50u) + 0x1u));
L_a2cfd9:;
    eax = e.sr32(ebp);
    edi = 0u;
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2cfea;
    ecx = e.r32(eax + 0x5658u);
    goto L_a2cfec;
L_a2cfea:;
    ecx = 0u;
L_a2cfec:;
    { u8 A = (u8)edx, B = (u8)((u8)edx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    eax = 0xd23058u;
    if (!zf) goto L_a2cffa;
    eax = 0xce3a0cu;
L_a2cffa:;
    s0 = ld(e.srf(ebp - 0xa8u));
    esp = (u32)(esp - 0x8u);
    e.sw64f(esp, s0);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x90u;
    { u32 V = 0xd23048u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xa2d01au); CallRet r = e.call(0xbf7a6au, ecx, A, 6, RET_EAX, edx); e.popchk(0xa2d01au, 0); eax = r.eax; edx = r.edx; }   // _sprintf
    eax = esp + 0x98u;
    esp = (u32)(esp + 0x18u);
    e.sw32(esp + 0x54u, edi);
    e.sw32(esp + 0x58u, edi);
    edx = eax + 0x1u;
L_a2d030:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a2d030; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2d047u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2d047u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x58u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x54u);
    if (zf) goto L_a2d068;
    edx = edi + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x84u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2d065u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2d065u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a2d068:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.sw8(esp + 0x1c4u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2d07cu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2d07cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a2d093;
    ecx = e.sr32(esp + 0x2cu);
    edx = e.sr32(esp + 0x30u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2d090u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2d090u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a2d093:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1bcu, 0x1u);
    if (zf) goto L_a2d0b2;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2d0abu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2d0abu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2d0b2u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2d0b2u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a2d0b2:;
    { u32 A = e.sr32(ebp - 0x8u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_a2d229;
    eax = ebp - 0x68u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2d0c9u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xa2d0c9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    esi = e.sr32(esp + 0x70u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x74u);
    e.sw8(esp + 0x1bcu, 0x7u);
    if (zf) goto L_a2d107;
    ebp = e.sr32(esp + 0x2cu);
    ecx = ebp;
    edx = esi + ecx;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2d0f2u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2d0f2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x30u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + ebp);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2d100u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2d100u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    ebp = e.sr32(esp + 0x48u);
    esp = (u32)(esp + 0xcu);
L_a2d107:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1bcu, 0x1u);
    if (zf) goto L_a2d126;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2d11fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2d11fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2d126u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2d126u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a2d126:;
    eax = 0x1u;
    { u32 A = e.sr32(ebp - 0x8u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x6cu, eax);
    if ((zf||sf!=of)) goto L_a2d229;
    ecx = ebp - 0x62u;
    ebx = ebp - 0xa4u;
    e.sw32(esp + 0x5cu, ecx);
L_a2d145:;
    edx = e.sr32(esp + 0x5cu);
    s0 = ld(e.rf(ebx));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    e.sw64f(esp, s0);
    eax = esp + 0x8cu;
    { u32 V = 0xd23040u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0xa2d164u); CallRet r = e.call(0xbf7a6au, ecx, A, 5, RET_EAX, edx); e.popchk(0xa2d164u, 0); eax = r.eax; edx = r.edx; }   // _sprintf
    esp = (u32)(esp + 0x14u);
    edi = 0u;
    eax = esp + 0x80u;
    e.sw32(esp + 0x48u, edi);
    e.sw32(esp + 0x4cu, edi);
    edx = eax + 0x1u;
    goto L_a2d180;
L_a2d180:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a2d180; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x50u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2d197u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2d197u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x4cu);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x48u);
    if (zf) goto L_a2d1b8;
    ecx = edi + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x84u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2d1b5u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2d1b5u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a2d1b8:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1bcu, 0x8u);
    if (zf) goto L_a2d1ee;
    ebp = e.sr32(esp + 0x2cu);
    eax = ebp;
    ecx = edi + eax;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2d1d9u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2d1d9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edx = e.sr32(esp + 0x30u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + ebp);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2d1e7u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2d1e7u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    ebp = e.sr32(esp + 0x48u);
    esp = (u32)(esp + 0xcu);
L_a2d1ee:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1bcu, 0x1u);
    if (zf) goto L_a2d20d;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2d206u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2d206u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2d20du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2d20du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a2d20d:;
    eax = e.sr32(esp + 0x6cu);
    e.sw32(esp + 0x5cu, (u32)(e.sr32(esp + 0x5cu) + 0x6u));
    eax = (u32)(eax + 0x1u);
    ebx = (u32)(ebx + 0x4u);
    { u32 A = eax, B = (u32)(e.sr32(ebp - 0x8u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x6cu, eax);
    if ((sf!=of)) { e.tick(); goto L_a2d145; }
L_a2d229:;
    eax = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    e.sw32(esp + 0x48u, eax);
    e.sw32(esp + 0x4cu, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2d240u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2d240u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebx = e.sr32(esp + 0x44u);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a2d25e;
    eax = e.sr32(esp + 0x40u);
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce4390u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2d25bu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2d25bu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a2d25e:;
    ecx = esp + 0x40u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x7cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.sw8(esp + 0x1c4u, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2d279u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2d279u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edi = eax;
    esi = e.r32(edi);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1bcu, 0xau);
    if (zf) goto L_a2d2b6;
    ebp = e.sr32(esp + 0x34u);
    eax = ebp;
    ecx = esi + eax;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2d29eu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2d29eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edx = e.r32(edi + 0x4u);
    eax = e.sr32(esp + 0x38u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + ebp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2d2afu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2d2afu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    ebp = e.sr32(esp + 0x48u);
    esp = (u32)(esp + 0xcu);
L_a2d2b6:;
    ecx = e.sr32(esp + 0x7cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1bcu, 0x9u);
    if (zf) goto L_a2d2dd;
    eax = e.sr32(esp + 0x78u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2d2d6u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2d2d6u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2d2ddu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2d2ddu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a2d2dd:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1bcu, 0x1u);
    if (zf) goto L_a2d300;
    eax = e.sr32(esp + 0x40u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2d2f9u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2d2f9u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2d300u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2d300u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a2d300:;
    eax = e.sr32(esp + 0x64u);
    ecx = e.sr32(esp + 0x60u);
    eax = (u32)(eax + 0x1u);
    ebp = (u32)(ebp + 0xacu);
    { u32 A = eax, B = (u32)(e.r32(ecx + 0x5600u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x64u, eax);
    e.sw32(esp + 0x3cu, ebp);
    edi = ecx;
    if ((sf!=of)) { e.tick(); goto L_a2cf91; }
L_a2d327:;
    ebp = 0u;
    { u32 A = e.r32(edi + 0x5600u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
L_a2d32f:;
    if (zf) goto L_a2d36b;
    { u8 A = e.r8(0xf8aa94u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2d3a6;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(0xf8aa94u, (u32)(e.r32(0xf8aa94u) | 0x1u));
    e.w32(0xf8aa84u, x0.u[0]);
    e.w32(0xf8aa88u, x0.u[0]);
    e.w32(0xf8aa8cu, x0.u[0]);
    e.w32(0xf8aa90u, x0.u[0]);
    goto L_a2d3a6;
L_a2d36b:;
    { u8 A = e.r8(0xf8aae4u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2d3a6;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    x1 = X{{0u, 0u, 0u, 0u}};
    e.w32(0xf8aae4u, (u32)(e.r32(0xf8aae4u) | 0x1u));
    e.w32(0xf8aad4u, x0.u[0]);
    e.w32(0xf8aad8u, x0.u[0]);
    e.w32(0xf8aadcu, x1.u[0]);
    e.w32(0xf8aae0u, x0.u[0]);
L_a2d3a6:;
    eax = e.r32(edi + 0x560cu);
    { u32 A = e.r32(eax + 0x5644u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2d3d6;
    ecx = e.r32(eax + 0x5640u);
    esi = e.r32(ecx);
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2d3c5;
    { e.retslot(esp - 4, 0xa2d3c5u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2d3c5u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2d3c5:;
    ecx = e.r32(esi + 0x8u);
    { u8 A = e.r8(ecx + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2d3d6;
    { e.retslot(esp - 4, 0xa2d3d6u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2d3d6u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_a2d3d6:;
    ecx = e.sr32(esp + 0x30u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1bcu, 0x0u);
    if (zf) goto L_a2d3fd;
    eax = e.sr32(esp + 0x2cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2d3f6u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2d3f6u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2d3fdu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2d3fdu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a2d3fd:;
    eax = e.sr32(esp + 0x38u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1bcu, 0xffffffffu);
    if (zf) goto L_a2d427;
    edx = e.sr32(esp + 0x34u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2d420u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2d420u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2d427u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2d427u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a2d427:;
    ecx = e.sr32(esp + 0x1b4u);
    edi = e.sr32(esp); esp += 4;
    ;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xa81860 BSP_SoundSample_GetOptions: 2 lenh exe, ret 0x0
template <int PC, class E> CallRet l_a81860(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = ecx + 0x8u;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xa8f3b0 BSP_ShadowMap_UpdateViewFromCamera: 357 lenh exe, ret 0x4
template <int PC, class E> CallRet l_a8f3b0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0xb4u);
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x44u;
    e.sw32(esp + 0x14u, x1.u[0]);
    e.sw32(esp + 0x18u, x0.u[0]);
    e.sw32(esp + 0x1cu, x0.u[0]);
    e.sw32(esp + 0x20u, x0.u[0]);
    e.sw32(esp + 0x24u, x0.u[0]);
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
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8f434u); CallRet r = e.call(0x4134f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8f434u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Matrix_Copy4x4X87
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x84u;
    e.sw32(esp + 0x14u, x1.u[0]);
    e.sw32(esp + 0x18u, x0.u[0]);
    e.sw32(esp + 0x1cu, x0.u[0]);
    e.sw32(esp + 0x20u, x0.u[0]);
    e.sw32(esp + 0x24u, x0.u[0]);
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
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8f4afu); CallRet r = e.call(0x4134f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8f4afu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Matrix_Copy4x4X87
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0xc4u;
    e.sw32(esp + 0x14u, x1.u[0]);
    e.sw32(esp + 0x18u, x0.u[0]);
    e.sw32(esp + 0x1cu, x0.u[0]);
    e.sw32(esp + 0x20u, x0.u[0]);
    e.sw32(esp + 0x24u, x0.u[0]);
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
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8f52au); CallRet r = e.call(0x4134f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8f52au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Matrix_Copy4x4X87
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x10u, x1.u[0]);
    e.sw32(esp + 0x14u, x0.u[0]);
    e.sw32(esp + 0x18u, x0.u[0]);
    e.sw32(esp + 0x1cu, x0.u[0]);
    e.sw32(esp + 0x20u, x0.u[0]);
    e.sw32(esp + 0x24u, x1.u[0]);
    e.sw32(esp + 0x28u, x0.u[0]);
    e.sw32(esp + 0x2cu, x0.u[0]);
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x104u;
    e.sw32(esp + 0x34u, x0.u[0]);
    e.sw32(esp + 0x38u, x0.u[0]);
    e.sw32(esp + 0x3cu, x1.u[0]);
    e.sw32(esp + 0x40u, x0.u[0]);
    e.sw32(esp + 0x44u, x0.u[0]);
    e.sw32(esp + 0x48u, x0.u[0]);
    e.sw32(esp + 0x4cu, x0.u[0]);
    e.sw32(esp + 0x50u, x1.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8f5a5u); CallRet r = e.call(0x4134f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8f5a5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Matrix_Copy4x4X87
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x144u;
    e.sw32(esp + 0x14u, x1.u[0]);
    e.sw32(esp + 0x18u, x0.u[0]);
    e.sw32(esp + 0x1cu, x0.u[0]);
    e.sw32(esp + 0x20u, x0.u[0]);
    e.sw32(esp + 0x24u, x0.u[0]);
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
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8f620u); CallRet r = e.call(0x4134f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8f620u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Matrix_Copy4x4X87
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x184u;
    e.sw32(esp + 0x14u, x1.u[0]);
    e.sw32(esp + 0x18u, x0.u[0]);
    e.sw32(esp + 0x1cu, x0.u[0]);
    e.sw32(esp + 0x20u, x0.u[0]);
    e.sw32(esp + 0x24u, x0.u[0]);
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
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8f69bu); CallRet r = e.call(0x4134f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8f69bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Matrix_Copy4x4X87
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x1c4u;
    e.sw32(esp + 0x14u, x1.u[0]);
    e.sw32(esp + 0x18u, x0.u[0]);
    e.sw32(esp + 0x1cu, x0.u[0]);
    e.sw32(esp + 0x20u, x0.u[0]);
    e.sw32(esp + 0x24u, x0.u[0]);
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
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8f716u); CallRet r = e.call(0x4134f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8f716u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Matrix_Copy4x4X87
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x10u, x1.u[0]);
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x204u;
    e.sw32(esp + 0x18u, x0.u[0]);
    e.sw32(esp + 0x1cu, x0.u[0]);
    e.sw32(esp + 0x20u, x0.u[0]);
    e.sw32(esp + 0x24u, x0.u[0]);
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
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8f791u); CallRet r = e.call(0x4134f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8f791u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Matrix_Copy4x4X87
    eax = e.r32(0xf8bbf0u);
    { u8 A = e.r8(eax + 0xcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a8f9ef;
    { u8 A = e.r8(eax + 0xdu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a8f9ef;
    edx = e.r32(esi + 0x10u);
    ecx = e.r32(esi + 0x20u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8f7b6u); CallRet r = e.call(0xb71990u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8f7b6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetViewport
    eax = e.r32(esi + 0x14u);
    ecx = e.r32(esi + 0x24u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8f7c2u); CallRet r = e.call(0xb71990u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8f7c2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetViewport
    ecx = e.r32(esi + 0x18u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x28u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8f7ceu); CallRet r = e.call(0xb71990u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8f7ceu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetViewport
    edx = e.r32(esi + 0x1cu);
    ecx = e.r32(esi + 0x2cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8f7dau); CallRet r = e.call(0xb71990u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8f7dau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetViewport
    edi = e.r32(esi + 0x30u);
    ebx = e.sr32(esp + 0xc8u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.r32(0xce2220u);
    if (zf) goto L_a8f815;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x30u, ebx);
    if (zf) goto L_a8f7ff;
    eax = ebx + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8f7ffu); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xa8f7ffu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_a8f7ff:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a8f815;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8f809u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8f809u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a8f815;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xa8f815u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8f815u, 0); eax = r.eax; edx = r.edx; }   // 
L_a8f815:;
    ecx = e.r32(esi + 0xcu);
    edi = e.r32(ecx);
    { e.retslot(esp - 4, 0xa8f81fu); CallRet r = e.call(0xb7aae0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8f81fu, 0); eax = r.eax; edx = r.edx; }   // BSP_Render_GetOverrideContextWord
    ecx = e.r32(esi + 0xcu);
    edx = e.r32(edi + 0xcu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8f828u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8f828u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a8f8de;
    edx = e.r32(esi + 0xcu);
    edx = (u32)(edx + 0x1e0u);
    ecx = esp + 0x50u;
    { e.retslot(esp - 4, 0xa8f842u); CallRet r = e.call(0x419510u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8f842u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vector3f_Normalize
    s0 = ld(e.rf(eax));
    e.wf(esi + 0x38u, st32(s0));
    edi = esi + 0x3cu;
    s0 = ld(e.rf(eax + 0x4u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.wf(esi + 0x3cu, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(esi + 0x40u, st32(s0));
    x0 = X{{e.r32(edi), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = ld(e.rf(0xd5b564u));
    e.swf(esp, st32(s0));
    if (cf) goto L_a8f88e;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8f872u); CallRet r = e.call(0x412e20u, ecx, A, 1, RET_ST0, edx); e.popchk(0xa8f872u, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_TangentX87Float
    e.swf(esp + 0x5cu, st32(s0));
    x0 = X{{e.r32(esi + 0x38u), 0u, 0u, 0u}};
    edx = esp + 0x5cu;
    ecx = edi;
    e.sw32(esp + 0x50u, x0.u[0]);
    { e.retslot(esp - 4, 0xa8f88cu); CallRet r = e.call(0x415550u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xa8f88cu, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_MaxFloatByRef
    goto L_a8f8af;
L_a8f88e:;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8f893u); CallRet r = e.call(0x412e20u, ecx, A, 1, RET_ST0, edx); e.popchk(0xa8f893u, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_TangentX87Float
    s0 = -s0;
    x0 = X{{e.r32(esi + 0x38u), 0u, 0u, 0u}};
    e.swf(esp + 0x5cu, st32(s0));
    edx = esp + 0x5cu;
    ecx = edi;
    e.sw32(esp + 0x50u, x0.u[0]);
    { e.retslot(esp - 4, 0xa8f8afu); CallRet r = e.call(0x415510u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xa8f8afu, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_MinFloatByRef
L_a8f8af:;
    x0 = X{{e.r32(esi + 0x40u), 0u, 0u, 0u}};
    e.swf(esp + 0x54u, st32(s0));
    edx = esp + 0x50u;
    ecx = esp + 0x78u;
    e.sw32(esp + 0x58u, x0.u[0]);
    { e.retslot(esp - 4, 0xa8f8cbu); CallRet r = e.call(0x419510u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8f8cbu, 0); eax = r.eax; edx = r.edx; }   // BSP_Vector3f_Normalize
    s0 = ld(e.rf(eax));
    e.wf(esi + 0x38u, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.wf(esi + 0x3cu, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(esi + 0x40u, st32(s0));
    goto L_a8f8f8;
L_a8f8de:;
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(esi + 0x38u, x0.u[0]);
    e.w32(esi + 0x3cu, x1.u[0]);
    e.w32(esi + 0x40u, x0.u[0]);
L_a8f8f8:;
    edi = e.r32(esi + 0x30u);
    { u8 A = e.r8(edi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a8f908;
    ecx = edi;
    { e.retslot(esp - 4, 0xa8f908u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8f908u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_a8f908:;
    s0 = ld(e.rf(edi + 0x120u));
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.swf(esp + 0x60u, st32(s0));
    x0 = X{{e.r32(edi + 0x124u), 0u, 0u, 0u}};
    s0 = ld(e.rf(esi + 0x38u));
    e.sw32(esp + 0x64u, x0.u[0]);
    s1 = e.r64f(0xcf81f0u);
    x0 = X{{e.r32(edi + 0x128u), 0u, 0u, 0u}};
    s0 = xmul<PC>(s0, s1);
    e.sw32(esp + 0x68u, x0.u[0]);
    { double T = s1; s1 = s0; s0 = T; }
    x0 = X{{0u, 0u, 0u, 0u}};
    esp = (u32)(esp - 0xcu);
    e.swf(esp + 0x5cu, st32(s1));
    eax = esp;
    s1 = ld(e.rf(esi + 0x3cu));
    edx = esp + 0x78u;
    s1 = xmul<PC>(s1, s0);
    ecx = esp + 0x1cu;
    e.swf(esp + 0x60u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x40u)));
    e.swf(esp + 0x64u, st32(s0));
    s0 = ld(e.srf(esp + 0x5cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x6cu)));
    e.swf(esp + 0x78u, st32(s0));
    s0 = ld(e.srf(esp + 0x60u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x70u)));
    e.swf(esp + 0x7cu, st32(s0));
    s0 = ld(e.srf(esp + 0x64u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x74u)));
    e.swf(esp + 0x80u, st32(s0));
    e.w32(eax, x0.u[0]);
    e.w32(eax + 0x4u, x1.u[0]);
    e.w32(eax + 0x8u, x0.u[0]);
    eax = esp + 0x6cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa8f9a6u); CallRet r = e.call(0xb63f10u, ecx, A, 4, RET_EAX, edx); e.popchk(0xa8f9a6u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Matrix_BuildLookAt
    edx = esp + 0x10u;
    ecx = esp + 0x84u;
    { e.retslot(esp - 4, 0xa8f9b6u); CallRet r = e.call(0xb63b30u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8f9b6u, 0); eax = r.eax; edx = r.edx; }   // BSP_Matrix_InvertOrthogonalScaledAffine
    s0 = 1.0;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    ecx = e.r32(0xf8c210u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8f9c8u); CallRet r = e.call(0xad7a30u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8f9c8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_FoliageSystem_RenderForCamera_Provisional
    ecx = esi;
    { e.retslot(esp - 4, 0xa8f9cfu); CallRet r = e.call(0xa8ea20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8f9cfu, 0); eax = r.eax; edx = r.edx; }   // BSP_DirectionalShadowOwner_SubmitCascades
    edi = e.r32(esi + 0x30u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a8f9ef;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8f9dcu); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8f9dcu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a8f9e8;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xa8f9e8u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8f9e8u, 0); eax = r.eax; edx = r.edx; }   // 
L_a8f9e8:;
    e.w32(esi + 0x30u, 0x0u);
L_a8f9ef:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xb4u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb101c0 BSP_SceneRenderer_SubmitSceneRender: 215 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b101c0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = 0xcbbc6bu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x20u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0x1c0u);
    ebx = 0u;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    if (zf) goto L_b101f8;
    { u8 A = e.r8(eax + 0x44u), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b101f8;
    e.w8(esi + 0x22cu, 0x1u);
    goto L_b101fe;
L_b101f8:;
    e.w8(esi + 0x22cu, (u8)ebx);
L_b101fe:;
    { u8 A = e.r8(esi + 0x22cu), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1034e;
    ecx = e.r32(0x1090ab0u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x1cu);
    { e.retslot(esp - 4, 0xb10217u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb10217u, 0); eax = r.eax; edx = r.edx; }   // 
    s0 = (double)(i64)e.r64(eax);
    s1 = (double)(i64)e.r64(eax + 0x8u);
    edi = e.r32(esi + 0x1c0u);
    { u8 A = e.r8(edi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    s0 = xdiv<PC>(s0, s1);
    e.swf(esp + 0x14u, st32(s0));
    if (!zf) goto L_b10235;
    ecx = edi;
    { e.retslot(esp - 4, 0xb10235u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb10235u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_b10235:;
    s0 = ld(e.rf(edi + 0x120u));
    x0 = X{{0u, 0u, 0u, 0u}};
    e.swf(esp + 0x20u, st32(s0));
    ecx = esi + 0x19cu;
    s0 = ld(e.rf(edi + 0x124u));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.rf(edi + 0x128u));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s0 = xsub<PC>(s0, ld(e.rf(esi + 0x1b4u)));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s0 = xsub<PC>(s0, ld(e.rf(esi + 0x1b8u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = xsub<PC>(s0, ld(e.rf(esi + 0x1bcu)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = ld(e.srf(esp + 0x14u));
    s2 = s1;
    s0 = xdiv<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x14u, st32(s1));
    s1 = ld(e.srf(esp + 0x18u));
    s1 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x18u, st32(s1));
    s0 = xdiv<PC>(ld(e.srf(esp + 0x1cu)), s0);
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(esi + 0x244u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(esi + 0x248u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(esi + 0x24cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.wf(ecx, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.wf(ecx + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.wf(ecx + 0x8u, st32(s0));
    e.w32(esi + 0x244u, x0.u[0]);
    e.w32(esi + 0x248u, x0.u[0]);
    e.w32(esi + 0x24cu, x0.u[0]);
    { e.retslot(esp - 4, 0xb10305u); CallRet r = e.call(0x419440u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xb10305u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector3f_Length
    e.wf(esi + 0x1b0u, st32(s0));
    edi = e.r32(esi + 0x1c0u);
    { u8 A = e.r8(edi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1031e;
    ecx = edi;
    { e.retslot(esp - 4, 0xb1031eu); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1031eu, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_b1031e:;
    x0 = X{{e.r32(edi + 0x120u), 0u, 0u, 0u}};
    x1 = X{{e.r32(edi + 0x124u), 0u, 0u, 0u}};
    x2 = X{{e.r32(edi + 0x128u), 0u, 0u, 0u}};
    e.w32(esi + 0x1b4u, x0.u[0]);
    e.w32(esi + 0x1b8u, x1.u[0]);
    e.w32(esi + 0x1bcu, x2.u[0]);
L_b1034e:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(esi + 0x22cu));
    { u8 A = (u8)ecx, B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b103ac;
    s0 = ld(e.rf(esi + 0x238u));
    s1 = ld(e.rf(esi + 0x1b0u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_b1037b;
    { u8 A = e.r8(esi + 0x219u), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1037b;
    e.w8(esi + 0x22du, 0x1u);
    goto L_b103b2;
L_b1037b:;
    { u8 A = (u8)ecx, B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b103ac;
    { u8 A = e.r8(esi + 0x22du), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b103ac;
    s0 = ld(e.rf(esi + 0x238u));
    s1 = ld(e.rf(esi + 0x1b0u));
    s2 = s0;
    s2 = xmul<PC>(s2, e.r64f(0xd5e1c8u));
    s0 = xsub<PC>(s0, s2);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_b103ac;
    e.w8(esi + 0x22du, 0x1u);
    goto L_b103b2;
L_b103ac:;
    e.w8(esi + 0x22du, (u8)ebx);
L_b103b2:;
    { u8 A = e.r8(esi + 0x22du), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b103be;
    s0 = 0.0;
    goto L_b103c4;
L_b103be:;
    { u8 A = (u8)ecx, B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b103d4;
    s0 = 1.0;
L_b103c4:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x1c0u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb103d4u); CallRet r = e.call(0xb6da70u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb103d4u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SceneNode_SetVisibilityFactor
L_b103d4:;
    { u32 V = 0x44u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb103dbu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb103dbu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x1cu, edi);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x44u);
    e.sw32(esp + 0x38u, ebx);
    if (zf) goto L_b1040c;
    eax = e.r32(esi + 0x1d4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.sr32(esp + 0x44u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb10404u); CallRet r = e.call(0xb1f170u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb10404u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_RenderCommand_Construct
    e.w32(edi, 0xd5e13cu);
    goto L_b1040e;
L_b1040c:;
    edi = 0u;
L_b1040e:;
    { u8 A = e.r8(ebp + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x38u, 0xffffffffu);
    if (!zf) goto L_b10423;
    ecx = ebp;
    { e.retslot(esp - 4, 0xb10423u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb10423u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_b10423:;
    x0 = X{{e.r32(0xcfbc84u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(ebp + 0x124u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_b1046d;
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, x0.u[0]);
    e.sw32(esp + 0x28u, x0.u[0]);
    x0 = X{{e.r32(0xce3958u), 0u, 0u, 0u}};
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.sw32(esp + 0x28u, x1.u[0]);
    e.sw32(esp + 0x30u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1046bu); CallRet r = e.call(0xb70410u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1046bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetExtraClipPlane
    goto L_b10474;
L_b1046d:;
    ecx = ebp;
    { e.retslot(esp - 4, 0xb10474u); CallRet r = e.call(0xb70470u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb10474u, 0); eax = r.eax; edx = r.edx; }   // BSP_Camera_ClearExtraClipPlane
L_b10474:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1047cu); CallRet r = e.call(0x4c11f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1047cu, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderCommandQueue_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb10483u); CallRet r = e.call(0xb1eb80u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb10483u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ShadowQueue_AppendCommand
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x24u, ebx);
    e.sw32(esp + 0x28u, 0x24u);
    e.sw32(esp + 0x2cu, 0x5cu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb104a1u); CallRet r = e.call(0x4c11f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb104a1u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderCommandQueue_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb104a8u); CallRet r = e.call(0xb1cb50u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb104a8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RenderCommandQueue_SetLastCommandMetadata
    { u8 A = e.r8(esi + 0xb0u), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b104de;
    edi = e.r32(esi + 0x10u);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b104de;
    e.w32(esi + 0x10u, ebp);
    ebp = (u32)(ebp + 0x4u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb104c4u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xb104c4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b104de;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb104d2u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb104d2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b104de;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb104deu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb104deu, 0); eax = r.eax; edx = r.edx; }   // 
L_b104de:;
    ecx = e.sr32(esp + 0x30u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x2cu);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb107f0 BSP_RenderResources_InitializeMembers_PartialEntry: 2623 lenh exe, ret 0xc
template <int PC, class E> CallRet l_b107f0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{}, x3{};
    double s0 = 0.0;
    bool zf = false, sf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbc1e1u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x264u);
    eax = (eax & 0xFFFFFF00u) | (u8)(e.sr8(esp + 0x278u));
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = 0u;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.sw32(esp + 0x8u, ebp);
    { u8 A = e.r8(esi + 0x1c4u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.w8(esi + 0x219u, (u8)eax);
    if (zf) goto L_b1084e;
    ecx = e.r32(esi + 0x20u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b10837;
    { e.retslot(esp - 4, 0xb10837u); CallRet r = e.call(0xb50010u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb10837u, 0); edx = r.edx; }   // 
L_b10837:;
    { u8 A = e.r8(esi + 0x1c4u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b13010;
    ecx = e.r32(esi + 0x30u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    goto L_b13009;
L_b1084e:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(esi + 0x1d4u);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b10876;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb10864u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb10864u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b10870;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb10870u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb10870u, 0); eax = r.eax; edx = r.edx; }   // 
L_b10870:;
    e.w32(esi + 0x1d4u, ebp);
L_b10876:;
    { u32 V = 0x40u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1087du); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1087du, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x20u, eax);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebp);
    if (zf) goto L_b10898;
    ecx = eax;
    { e.retslot(esp - 4, 0xb10896u); CallRet r = e.call(0xb1fbb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb10896u, 0); eax = r.eax; edx = r.edx; }   // BSP_FrameTargets_Construct
    goto L_b1089a;
L_b10898:;
    eax = 0u;
L_b1089a:;
    e.w32(esi + 0x1d4u, eax);
    ecx = e.r32(0xf8d394u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x128u);
    ebx = (u32)(ebx | 0xffffffffu);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x280u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb108bbu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xb108bbu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.r32(esi + 0x1d4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb108c8u); CallRet r = e.call(0xb1fab0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb108c8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_FrameTargets_SetColorSurface
    ecx = e.r32(0xf8d394u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x12cu);
    { e.retslot(esp - 4, 0xb108d8u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb108d8u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(esi + 0x1d4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb108e4u); CallRet r = e.call(0xb1fb00u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb108e4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_FrameTargets_SetDepthSurface
    x0 = X{{e.r32(esi + 0x294u), 0u, 0u, 0u}};
    x1 = X{{e.r32(esi + 0x290u), 0u, 0u, 0u}};
    x2 = X{{e.r32(esi + 0x28cu), 0u, 0u, 0u}};
    x3 = X{{e.r32(esi + 0x298u), 0u, 0u, 0u}};
    e.w8(esi + 0x1c4u, 0x1u);
    e.w8(esi + 0x218u, 0x1u);
    e.w8(esi + 0xb0u, 0x1u);
    e.w32(esi + 0x628u, x0.u[0]);
    e.w32(esi + 0x62cu, x1.u[0]);
    e.w32(esi + 0x630u, x2.u[0]);
    e.w32(esi + 0x634u, x3.u[0]);
    x0 = X{{e.r32(esi + 0x2a4u), 0u, 0u, 0u}};
    x1 = X{{e.r32(esi + 0x2a0u), 0u, 0u, 0u}};
    x2 = X{{e.r32(esi + 0x29cu), 0u, 0u, 0u}};
    x3 = X{{e.r32(esi + 0x2a8u), 0u, 0u, 0u}};
    e.w32(esi + 0x638u, x0.u[0]);
    e.w32(esi + 0x63cu, x1.u[0]);
    e.w32(esi + 0x640u, x2.u[0]);
    e.w32(esi + 0x644u, x3.u[0]);
    ecx = e.r32(0xf8d394u);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x80u);
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1098eu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1098eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.sr32(esp + 0x1cu);
    ecx = eax;
    { u32 A = ecx, B = (u32)(0x80000007u); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; ecx = R; (void)R; }
    if (!sf) goto L_b109a1;
    { u32 A = ecx, B = 1; u32 R = (u32)(A - B); ecx = R; (void)B; }
    ecx = (u32)(ecx | 0xfffffff8u);
    { u32 A = ecx, B = 1; u32 R = (u32)(A + B); ecx = R; (void)B; }
L_b109a1:;
    eax = (u32)(eax - ecx);
    e.sw32(esp + 0x24u, eax);
    eax = e.sr32(esp + 0x18u);
    edx = eax;
    { u32 A = edx, B = (u32)(0x80000007u); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; edx = R; (void)R; }
    if (!sf) goto L_b109ba;
    { u32 A = edx, B = 1; u32 R = (u32)(A - B); edx = R; (void)B; }
    edx = (u32)(edx | 0xfffffff8u);
    { u32 A = edx, B = 1; u32 R = (u32)(A + B); edx = R; (void)B; }
L_b109ba:;
    eax = (u32)(eax - edx);
    { u32 V = 0x18u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x5cu, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb109c7u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb109c7u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x20u, eax);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, 0x1u);
    if (zf) goto L_b109f5;
    ecx = e.sr32(esp + 0x1cu);
    edx = e.sr32(esp + 0x18u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x15u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xb109f3u); CallRet r = e.call(0xb4e020u, ecx, A, 6, RET_EAX, edx); e.popchk(0xb109f3u, 6); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_RenderTextureSurfaceOwner_Construct_D61EB8
    goto L_b109f7;
L_b109f5:;
    eax = 0u;
L_b109f7:;
    { u32 V = 0x18u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x280u, ebx);
    e.w32(esi + 0x4cu, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb10a08u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb10a08u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x20u, eax);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, 0x2u);
    if (zf) goto L_b10a36;
    ecx = e.sr32(esp + 0x1cu);
    edx = e.sr32(esp + 0x18u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x15u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xb10a34u); CallRet r = e.call(0xb4e020u, ecx, A, 6, RET_EAX, edx); e.popchk(0xb10a34u, 6); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_RenderTextureSurfaceOwner_Construct_D61EB8
    goto L_b10a38;
L_b10a36:;
    eax = 0u;
L_b10a38:;
    { u32 V = 0x18u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x280u, ebx);
    e.w32(esi + 0x38u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb10a49u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb10a49u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x20u, eax);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, 0x3u);
    if (zf) goto L_b10a77;
    ecx = e.sr32(esp + 0x1cu);
    edx = e.sr32(esp + 0x18u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x15u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xb10a75u); CallRet r = e.call(0xb4e020u, ecx, A, 6, RET_EAX, edx); e.popchk(0xb10a75u, 6); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_RenderTextureSurfaceOwner_Construct_D61EB8
    goto L_b10a79;
L_b10a77:;
    eax = 0u;
L_b10a79:;
    ebp = e.r32(0xce221cu);
    e.w32(esi + 0x3cu, eax);
    edi = e.r32(esi + 0x40u);
    eax = e.r32(esi + 0x4cu);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b10aba;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x40u, eax);
    if (zf) goto L_b10aa0;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb10aa0u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xb10aa0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b10aa0:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b10aba;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb10aaeu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb10aaeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b10aba;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb10abau); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb10abau, 0); eax = r.eax; edx = r.edx; }   // 
L_b10aba:;
    edi = e.sr32(esp + 0x28cu);
    ecx = e.sr32(esp + 0x1cu);
    edx = e.sr32(esp + 0x18u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x71u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(0xf8d394u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb10ad9u); CallRet r = e.call(0xb2a7c0u, ecx, A, 4, RET_EAX, edx); e.popchk(0xb10ad9u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_D3D9Renderer_CreateRegisteredRenderTarget
    { u32 V = 0x18u; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x50u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb10ae3u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb10ae3u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x20u, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, 0x4u);
    if (zf) goto L_b10b15;
    ecx = e.r32(esi + 0x50u);
    edx = e.sr32(esp + 0x1cu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x71u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xb10b13u); CallRet r = e.call(0xb4e020u, ecx, A, 6, RET_EAX, edx); e.popchk(0xb10b13u, 6); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_RenderTextureSurfaceOwner_Construct_D61EB8
    goto L_b10b17;
L_b10b15:;
    eax = 0u;
L_b10b17:;
    { u32 V = 0x18u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x280u, ebx);
    e.w32(esi + 0x44u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb10b28u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb10b28u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x20u, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, 0x5u);
    if (zf) goto L_b10b5a;
    edx = e.r32(esi + 0x50u);
    ecx = e.sr32(esp + 0x1cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x71u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xb10b58u); CallRet r = e.call(0xb4e020u, ecx, A, 6, RET_EAX, edx); e.popchk(0xb10b58u, 6); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_RenderTextureSurfaceOwner_Construct_D61EB8
    goto L_b10b5c;
L_b10b5a:;
    eax = 0u;
L_b10b5c:;
    e.w32(esi + 0x48u, eax);
    eax = e.sr32(esp + 0x1cu);
    ecx = e.r32(0xf8d394u);
    edi = e.r32(ecx);
    edx = (u32)((i32)eax >> 31);
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax - edx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 1); eax = R; }
    { u32 V = 0x71u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.sr32(esp + 0x28u);
    edx = (u32)((i32)eax >> 31);
    eax = (u32)(eax - edx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 1); eax = R; }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edi + 0x88u);
    e.sw32(esp + 0x290u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0xb10b90u); CallRet r = e.call(eax, ecx, A, 5, RET_EAX, edx); e.popchk(0xb10b90u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // 
    e.w32(esi + 0x54u, eax);
    edx = e.r32(eax);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    eax = e.r32(edx + 0x30u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb10ba0u); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); e.popchk(0xb10ba0u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    e.w32(esi + 0x5cu, eax);
    eax = e.r32(esi + 0x50u);
    edi = e.r32(esi + 0x58u);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b10bd4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x58u, eax);
    if (zf) goto L_b10bba;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb10bbau); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xb10bbau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b10bba:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b10bd4;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb10bc8u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb10bc8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b10bd4;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb10bd4u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb10bd4u, 0); eax = r.eax; edx = r.edx; }   // 
L_b10bd4:;
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb10bdbu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb10bdbu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    ebp = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b10c01;
    e.w32(eax, 0xceb130u);
    e.w32(eax + 0x4u, 0x1u);
    e.w32(eax + 0x8u, ebp);
    e.w32(eax + 0xcu, ebp);
    e.w32(eax, 0xd5e164u);
    ecx = eax;
    goto L_b10c03;
L_b10c01:;
    ecx = 0u;
L_b10c03:;
    eax = e.sr32(esp + 0x1cu);
    edx = (u32)((i32)eax >> 31);
    eax = (u32)(eax - edx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 1); eax = R; }
    { u32 V = 0x73u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.sr32(esp + 0x20u);
    edx = (u32)((i32)eax >> 31);
    eax = (u32)(eax - edx);
    edx = e.r32(esi + 0x3cu);
    { u32 A = eax; u32 R = (u32)((i32)A >> 1); eax = R; }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x60u, ecx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb10c25u); CallRet r = e.call(0xb540b0u, ecx, A, 4, RET_EAX, edx); e.popchk(0xb10c25u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_DepthDownscalePass_Initialize
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb10c2cu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb10c2cu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b10c4e;
    e.w32(eax, 0xceb130u);
    e.w32(eax + 0x4u, 0x1u);
    e.w32(eax + 0x8u, ebp);
    e.w32(eax + 0xcu, ebp);
    e.w32(eax, 0xd5e178u);
    goto L_b10c50;
L_b10c4e:;
    eax = 0u;
L_b10c50:;
    ecx = e.sr32(esp + 0x28cu);
    edx = e.sr32(esp + 0x1cu);
    e.w32(esi + 0x64u, eax);
    eax = e.r32(esi + 0x50u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x60u);
    { u32 V = 0x71u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xb10c75u); CallRet r = e.call(0xb4d170u, ecx, A, 6, RET_EAX, edx); e.popchk(0xb10c75u, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeShadowMap_GetTextureHolder
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xb10c7cu); CallRet r = e.call(0xb4cb10u, ecx, A, 6, RET_EAX, edx); e.popchk(0xb10c7cu, 0); eax = r.eax; edx = r.edx; }   // BSP_ShadowTextureHolder_GetTexture
    ecx = e.r32(esi + 0x54u);
    edx = e.r32(esi + 0x44u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x64u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28), e.sr32(esp + 32)}; e.retslot(esp - 4, 0xb10c8du); CallRet r = e.call(0xb542d0u, ecx, A, 9, RET_EAX, edx); e.popchk(0xb10c8du, 9); eax = r.eax; edx = r.edx; esp += 36; }   // BSP_ParticleBlendPass_Initialize
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb10c94u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb10c94u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x20u, edi);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, 0x6u);
    if (zf) goto L_b10cdb;
    { u32 V = 0xd5e448u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb10cbau); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb10cbau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x40u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x288u, 0x7u);
    e.sw32(esp + 0x1cu, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb10cd9u); CallRet r = e.call(0xb4e470u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb10cd9u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_PostEffect20h_Construct
    goto L_b10cdd;
L_b10cdb:;
    eax = 0u;
L_b10cdd:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x68u, eax);
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b10d12;
    ecx = e.sr32(esp + 0x3cu);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffffeu));
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b10d12;
    eax = e.sr32(esp + 0x38u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb10d0bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb10d0bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb10d12u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb10d12u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b10d12:;
    { u32 V = 0xd5e430u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x15cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb10d23u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb10d23u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ebp = esi + 0x4u;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x15cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x68u);
    e.sw32(esp + 0x284u, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb10d42u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb10d42u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb10d49u); CallRet r = e.call(0xb18b00u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb10d49u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat2Parameter
    eax = e.sr32(esp + 0x15cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b10d75;
    ecx = e.sr32(esp + 0x158u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb10d6eu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb10d6eu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb10d75u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb10d75u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b10d75:;
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb10d7cu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb10d7cu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x20u, edi);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, 0xau);
    if (zf) goto L_b10dc1;
    { u32 V = 0xd5e41cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb10da2u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb10da2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x2u));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x50u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x288u, 0xbu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb10dbfu); CallRet r = e.call(0xb4e470u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb10dbfu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_PostEffect20h_Construct
    goto L_b10dc3;
L_b10dc1:;
    eax = 0u;
L_b10dc3:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x6cu, eax);
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b10df8;
    ecx = e.sr32(esp + 0x4cu);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffffdu));
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b10df8;
    eax = e.sr32(esp + 0x48u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb10df1u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb10df1u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb10df8u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb10df8u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b10df8:;
    { u32 V = 0xd5e40cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1e8u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb10e09u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb10e09u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x6cu);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1e8u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0xdu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb10e25u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb10e25u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb10e2cu); CallRet r = e.call(0xb18b00u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb10e2cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat2Parameter
    eax = e.sr32(esp + 0x1e8u);
    edi = 0u;
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b10e5a;
    ecx = e.sr32(esp + 0x1e4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb10e53u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb10e53u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb10e5au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb10e5au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b10e5a:;
    { u32 V = 0x220u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb10e64u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb10e64u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b10e86;
    e.w32(eax, 0xceb130u);
    e.w32(eax + 0x4u, 0x1u);
    e.w32(eax + 0x8u, edi);
    e.w32(eax + 0xcu, edi);
    e.w32(eax, 0xd5e18cu);
    goto L_b10e88;
L_b10e86:;
    eax = 0u;
L_b10e88:;
    ecx = e.r32(esi + 0x64u);
    e.w32(esi + 0x18u, eax);
    eax = e.sr32(esp + 0x24u);
    edx = (u32)((i32)eax >> 31);
    edx = (u32)(edx & 0x3u);
    eax = (u32)(eax + edx);
    edi = eax;
    eax = e.sr32(esp + 0x58u);
    edx = (u32)((i32)eax >> 31);
    edx = (u32)(edx & 0x3u);
    eax = (u32)(eax + edx);
    { u32 V = 0x71u; esp -= 4; e.sw32(esp, V); }
    ebp = eax;
    { u32 A = edi; u32 R = (u32)((i32)A >> 2); edi = R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 A = ebp; u32 R = (u32)((i32)A >> 2); ebp = R; }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb10eb5u); CallRet r = e.call(0xb4d170u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb10eb5u, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeShadowMap_GetTextureHolder
    ecx = e.r32(esi + 0x18u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb10ebeu); CallRet r = e.call(0xb544f0u, ecx, A, 4, RET_EAX, edx); e.popchk(0xb10ebeu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Downscale4x4Pass_Initialize
    { u32 V = 0x90u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb10ec8u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb10ec8u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b10eec;
    ecx = 0u;
    e.w32(eax, 0xceb130u);
    e.w32(eax + 0x4u, 0x1u);
    e.w32(eax + 0x8u, ecx);
    e.w32(eax + 0xcu, ecx);
    e.w32(eax, 0xd5e1a0u);
    goto L_b10eee;
L_b10eec:;
    eax = 0u;
L_b10eee:;
    e.w32(esi + 0x1cu, eax);
    eax = e.sr32(esp + 0x24u);
    edx = (u32)((i32)eax >> 31);
    eax = (u32)(eax - edx);
    ecx = eax;
    eax = e.sr32(esp + 0x58u);
    edx = (u32)((i32)eax >> 31);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 1); ecx = R; }
    { u32 V = 0x71u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax - edx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 1); eax = R; }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x1e0u, ecx);
    ecx = e.r32(esi + 0x64u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x2cu, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb10f1cu); CallRet r = e.call(0xb4d170u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb10f1cu, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeShadowMap_GetTextureHolder
    ecx = e.r32(esi + 0x1cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb10f25u); CallRet r = e.call(0xb546f0u, ecx, A, 4, RET_EAX, edx); e.popchk(0xb10f25u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Downscale2x2Pass_Initialize
    { u32 V = 0x250u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb10f2fu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb10f2fu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x14u, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, 0xeu);
    if (zf) goto L_b10f4e;
    ecx = eax;
    { e.retslot(esp - 4, 0xb10f4cu); CallRet r = e.call(0xb50d40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb10f4cu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuminanceOwner_Construct_D61FE0
    goto L_b10f50;
L_b10f4e:;
    eax = 0u;
L_b10f50:;
    ecx = e.r32(esi + 0x18u);
    e.sw32(esp + 0x27cu, ebx);
    e.w32(esi + 0x20u, eax);
    { e.retslot(esp - 4, 0xb10f62u); CallRet r = e.call(0xb4d170u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb10f62u, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeShadowMap_GetTextureHolder
    ecx = e.r32(esi + 0x20u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb10f6bu); CallRet r = e.call(0xb51090u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb10f6bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuminanceOwner_Initialize_D61FE0
    { u32 V = 0x224u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb10f75u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb10f75u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b10f99;
    ecx = 0u;
    e.w32(eax, 0xceb130u);
    e.w32(eax + 0x4u, 0x1u);
    e.w32(eax + 0x8u, ecx);
    e.w32(eax + 0xcu, ecx);
    e.w32(eax, 0xd5e1b4u);
    goto L_b10f9b;
L_b10f99:;
    eax = 0u;
L_b10f9b:;
    ecx = e.r32(esi + 0x18u);
    { u32 V = 0x15u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x24u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb10faau); CallRet r = e.call(0xb4d170u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb10faau, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeShadowMap_GetTextureHolder
    ecx = e.r32(esi + 0x24u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb10fb3u); CallRet r = e.call(0xb54940u, ecx, A, 4, RET_EAX, edx); e.popchk(0xb10fb3u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_BrightPass_Initialize_D5E1B4
    { u32 V = 0x43cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb10fbdu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb10fbdu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x14u, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, 0xfu);
    if (zf) goto L_b10fdc;
    ecx = eax;
    { e.retslot(esp - 4, 0xb10fdau); CallRet r = e.call(0xb54e70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb10fdau, 0); eax = r.eax; edx = r.edx; }   // BSP_BloomOwner_Construct_D62150
    goto L_b10fde;
L_b10fdc:;
    eax = 0u;
L_b10fde:;
    s0 = ld(e.rf(0xce3854u));
    e.w32(esi + 0x28u, eax);
    eax = e.sr32(esp + 0x24u);
    edx = (u32)((i32)eax >> 31);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x24u);
    edx = (u32)(edx & 0x7u);
    e.swf(esp, st32(s0));
    eax = (u32)(eax + edx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 V = 0x15u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.sr32(esp + 0x64u);
    edx = (u32)((i32)eax >> 31);
    edx = (u32)(edx & 0x7u);
    eax = (u32)(eax + edx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x28cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb11018u); CallRet r = e.call(0xb4d170u, ecx, A, 4, RET_EAX, edx); e.popchk(0xb11018u, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeShadowMap_GetTextureHolder
    ecx = e.r32(esi + 0x28u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0xb11021u); CallRet r = e.call(0xb54f90u, ecx, A, 5, RET_EAX, edx); e.popchk(0xb11021u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_BloomOwner_Initialize_D62150
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb11028u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb11028u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x14u, edi);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, 0x10u);
    if (zf) goto L_b11073;
    { u32 V = 0xd5e3fcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x16cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb11051u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb11051u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x4u));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x170u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x288u, 0x11u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11071u); CallRet r = e.call(0xb4e470u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11071u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_PostEffect20h_Construct
    goto L_b11075;
L_b11073:;
    eax = 0u;
L_b11075:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x4u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x80u, eax);
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b110b3;
    ecx = e.sr32(esp + 0x16cu);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffffbu));
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b110b3;
    eax = e.sr32(esp + 0x168u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb110acu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb110acu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb110b3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb110b3u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b110b3:;
    ecx = e.r32(esi + 0x44u);
    { e.retslot(esp - 4, 0xb110bbu); CallRet r = e.call(0xb4cb10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb110bbu, 0); eax = r.eax; edx = r.edx; }   // BSP_ShadowTextureHolder_GetTexture
    ecx = e.r32(esi + 0x80u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb110c9u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb110c9u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb110d0u); CallRet r = e.call(0xb189f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb110d0u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_SetTextureSlot
    ecx = e.r32(esi + 0x28u);
    { e.retslot(esp - 4, 0xb110d8u); CallRet r = e.call(0xb54cd0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb110d8u, 0); eax = r.eax; edx = r.edx; }   // BSP_BloomOwner_GetOutputHolder
    ecx = eax;
    { e.retslot(esp - 4, 0xb110dfu); CallRet r = e.call(0xb4cb10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb110dfu, 0); eax = r.eax; edx = r.edx; }   // BSP_ShadowTextureHolder_GetTexture
    ecx = e.r32(esi + 0x80u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb110edu); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb110edu, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb110f4u); CallRet r = e.call(0xb189f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb110f4u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_SetTextureSlot
    { u32 V = 0xd5e3f0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x6cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb11102u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb11102u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x80u);
    eax = esi + 0x8cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x6cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x13u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11124u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11124u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1112bu); CallRet r = e.call(0xb18b20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1112bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloatParameter
    eax = e.sr32(esp + 0x6cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b11151;
    ecx = e.sr32(esp + 0x68u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1114au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1114au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11151u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11151u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b11151:;
    { u32 V = 0xd5e3e4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x268u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb11162u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb11162u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x80u);
    eax = esi + 0x94u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x268u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x14u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11187u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11187u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1118eu); CallRet r = e.call(0xb18b20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1118eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloatParameter
    eax = e.sr32(esp + 0x268u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b111ba;
    ecx = e.sr32(esp + 0x264u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb111b3u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb111b3u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb111bau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb111bau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b111ba:;
    { u32 V = 0xd5e3d0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x7cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb111c8u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb111c8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x28u);
    ecx = (u32)(ecx + 0x428u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x80u);
    edx = esp + 0x7cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x15u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb111edu); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb111edu, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb111f4u); CallRet r = e.call(0xb18b00u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb111f4u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat2Parameter
    eax = e.sr32(esp + 0x7cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b1121a;
    ecx = e.sr32(esp + 0x78u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11213u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11213u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1121au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1121au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b1121a:;
    { u32 V = 0xd5e3c0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x17cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1122bu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb1122bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x80u);
    eax = esi + 0x98u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x17cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x16u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11250u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11250u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11257u); CallRet r = e.call(0xb18b20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11257u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloatParameter
    eax = e.sr32(esp + 0x17cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b11283;
    ecx = e.sr32(esp + 0x178u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1127cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1127cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11283u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11283u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b11283:;
    { u32 V = 0xd5e3b0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x8cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb11294u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb11294u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = esi + 0x9cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x8cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x80u);
    e.sw32(esp + 0x284u, 0x17u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb112b9u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb112b9u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb112c0u); CallRet r = e.call(0xb18b20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb112c0u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloatParameter
    eax = e.sr32(esp + 0x8cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b112ec;
    ecx = e.sr32(esp + 0x88u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb112e5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb112e5u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb112ecu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb112ecu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b112ec:;
    { u32 V = 0xd5e430u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1f8u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb112fdu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb112fdu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x80u);
    eax = esi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1f8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x18u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1131fu); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1131fu, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11326u); CallRet r = e.call(0xb18b00u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11326u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat2Parameter
    eax = e.sr32(esp + 0x1f8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b11352;
    ecx = e.sr32(esp + 0x1f4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1134bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1134bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11352u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11352u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b11352:;
    { u32 V = 0xd5e3a8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x9cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb11363u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb11363u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = esi + 0x250u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x9cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x80u);
    e.sw32(esp + 0x284u, 0x19u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11388u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11388u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1138fu); CallRet r = e.call(0xb18b20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1138fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloatParameter
    ecx = e.sr32(esp + 0x9cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b113bb;
    eax = e.sr32(esp + 0x98u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb113b4u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb113b4u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb113bbu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb113bbu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b113bb:;
    { u32 V = 0xd5e3a0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb113ccu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb113ccu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x80u);
    edx = esi + 0x254u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x1au);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb113f1u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb113f1u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb113f8u); CallRet r = e.call(0xb18b20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb113f8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloatParameter
    ecx = e.sr32(esp + 0x18cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b11424;
    eax = e.sr32(esp + 0x188u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1141du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1141du, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11424u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11424u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b11424:;
    { u32 V = 0xd5e384u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xacu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb11435u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb11435u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = esi + 0x18cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xacu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x80u);
    e.sw32(esp + 0x284u, 0x1bu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1145au); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1145au, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11461u); CallRet r = e.call(0xb18b00u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11461u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat2Parameter
    eax = e.sr32(esp + 0xacu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b1148d;
    ecx = e.sr32(esp + 0xa8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11486u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11486u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1148du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1148du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b1148d:;
    { u32 V = 0xd5e374u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x238u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1149eu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb1149eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x80u);
    ebp = esi + 0xa0u;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x238u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x1cu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb114c3u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb114c3u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb114cau); CallRet r = e.call(0xb18b00u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb114cau, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat2Parameter
    eax = e.sr32(esp + 0x238u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b114f6;
    ecx = e.sr32(esp + 0x234u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb114efu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb114efu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb114f6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb114f6u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b114f6:;
    ecx = e.r32(esi + 0x4cu);
    { e.retslot(esp - 4, 0xb114feu); CallRet r = e.call(0xb4cb20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb114feu, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderTextureSurfaceOwner_GetPrimarySurface
    ecx = e.r32(esi + 0x80u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1150au); CallRet r = e.call(0xb4cb70u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1150au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PostEffect_SetColor0Surface
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb11511u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb11511u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x14u, edi);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, 0x1du);
    if (zf) goto L_b1155c;
    { u32 V = 0xd5e360u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xbcu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1153au); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb1153au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x8u));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xc0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x288u, 0x1eu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1155au); CallRet r = e.call(0xb4e470u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1155au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_PostEffect20h_Construct
    goto L_b1155e;
L_b1155c:;
    eax = 0u;
L_b1155e:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x8u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x70u, eax);
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b11599;
    ecx = e.sr32(esp + 0xbcu);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffff7u));
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b11599;
    eax = e.sr32(esp + 0xb8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11592u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11592u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11599u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11599u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b11599:;
    ecx = e.r32(esi + 0x64u);
    { e.retslot(esp - 4, 0xb115a1u); CallRet r = e.call(0xb4d170u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb115a1u, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeShadowMap_GetTextureHolder
    ecx = eax;
    { e.retslot(esp - 4, 0xb115a8u); CallRet r = e.call(0xb4cb10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb115a8u, 0); eax = r.eax; edx = r.edx; }   // BSP_ShadowTextureHolder_GetTexture
    ecx = e.r32(esi + 0x70u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb115b3u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb115b3u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb115bau); CallRet r = e.call(0xb189f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb115bau, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_SetTextureSlot
    ecx = e.r32(esi + 0x28u);
    { e.retslot(esp - 4, 0xb115c2u); CallRet r = e.call(0xb54cd0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb115c2u, 0); eax = r.eax; edx = r.edx; }   // BSP_BloomOwner_GetOutputHolder
    ecx = eax;
    { e.retslot(esp - 4, 0xb115c9u); CallRet r = e.call(0xb4cb10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb115c9u, 0); eax = r.eax; edx = r.edx; }   // BSP_ShadowTextureHolder_GetTexture
    ecx = e.r32(esi + 0x70u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb115d4u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb115d4u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb115dbu); CallRet r = e.call(0xb189f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb115dbu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_SetTextureSlot
    { u32 V = 0xd5e3f0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x19cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb115ecu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb115ecu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = esi + 0x8cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x19cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x70u);
    e.sw32(esp + 0x284u, 0x20u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1160eu); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1160eu, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11615u); CallRet r = e.call(0xb18b20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11615u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloatParameter
    eax = e.sr32(esp + 0x19cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b11641;
    ecx = e.sr32(esp + 0x198u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1163au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1163au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11641u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11641u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b11641:;
    { u32 V = 0xd5e3e4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xccu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb11652u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb11652u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x70u);
    eax = esi + 0x94u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xccu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x21u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11674u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11674u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1167bu); CallRet r = e.call(0xb18b20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1167bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloatParameter
    eax = e.sr32(esp + 0xccu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b116a7;
    ecx = e.sr32(esp + 0xc8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb116a0u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb116a0u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb116a7u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb116a7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b116a7:;
    { u32 V = 0xd5e3d0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x208u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb116b8u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb116b8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = e.r32(esi + 0x28u);
    eax = (u32)(eax + 0x428u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x208u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x70u);
    e.sw32(esp + 0x284u, 0x22u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb116dcu); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb116dcu, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb116e3u); CallRet r = e.call(0xb18b00u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb116e3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat2Parameter
    eax = e.sr32(esp + 0x208u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b1170f;
    ecx = e.sr32(esp + 0x204u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11708u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11708u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1170fu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1170fu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b1170f:;
    { u32 V = 0xd5e3c0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xdcu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb11720u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb11720u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x70u);
    eax = esi + 0x98u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xdcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x23u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11742u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11742u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11749u); CallRet r = e.call(0xb18b20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11749u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloatParameter
    eax = e.sr32(esp + 0xdcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b11775;
    ecx = e.sr32(esp + 0xd8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1176eu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1176eu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11775u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11775u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b11775:;
    { u32 V = 0xd5e3b0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1acu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb11786u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb11786u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x70u);
    eax = esi + 0x9cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1acu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x24u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb117a8u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb117a8u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb117afu); CallRet r = e.call(0xb18b20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb117afu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloatParameter
    eax = e.sr32(esp + 0x1acu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b117db;
    ecx = e.sr32(esp + 0x1a8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb117d4u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb117d4u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb117dbu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb117dbu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b117db:;
    { u32 V = 0xd5e374u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xecu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb117ecu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb117ecu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xecu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x70u);
    e.sw32(esp + 0x284u, 0x25u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11808u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11808u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1180fu); CallRet r = e.call(0xb18b00u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1180fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat2Parameter
    eax = e.sr32(esp + 0xecu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b1183b;
    ecx = e.sr32(esp + 0xe8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11834u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11834u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1183bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1183bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b1183b:;
    { u32 V = 0xd5e430u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x258u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1184cu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb1184cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x70u);
    eax = esi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x258u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x26u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1186bu); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1186bu, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11872u); CallRet r = e.call(0xb18b00u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11872u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat2Parameter
    eax = e.sr32(esp + 0x258u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b1189e;
    ecx = e.sr32(esp + 0x254u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11897u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11897u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1189eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1189eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b1189e:;
    ecx = e.r32(esi + 0x4cu);
    { e.retslot(esp - 4, 0xb118a6u); CallRet r = e.call(0xb4cb20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb118a6u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderTextureSurfaceOwner_GetPrimarySurface
    ecx = e.r32(esi + 0x70u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb118afu); CallRet r = e.call(0xb4cb70u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb118afu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PostEffect_SetColor0Surface
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb118b6u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb118b6u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x14u, edi);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, 0x27u);
    if (zf) goto L_b11901;
    { u32 V = 0xd5e348u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xfcu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb118dfu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb118dfu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x10u));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x100u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x288u, 0x28u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb118ffu); CallRet r = e.call(0xb4e470u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb118ffu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_PostEffect20h_Construct
    goto L_b11903;
L_b11901:;
    eax = 0u;
L_b11903:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x10u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x74u, eax);
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b1193e;
    ecx = e.sr32(esp + 0xfcu);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xffffffefu));
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b1193e;
    eax = e.sr32(esp + 0xf8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11937u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11937u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1193eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1193eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b1193e:;
    ecx = e.r32(esi + 0x64u);
    { e.retslot(esp - 4, 0xb11946u); CallRet r = e.call(0xb4d170u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb11946u, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeShadowMap_GetTextureHolder
    ecx = eax;
    { e.retslot(esp - 4, 0xb1194du); CallRet r = e.call(0xb4cb10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1194du, 0); eax = r.eax; edx = r.edx; }   // BSP_ShadowTextureHolder_GetTexture
    ecx = e.r32(esi + 0x74u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11958u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11958u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1195fu); CallRet r = e.call(0xb189f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1195fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_SetTextureSlot
    ecx = e.r32(esi + 0x28u);
    { e.retslot(esp - 4, 0xb11967u); CallRet r = e.call(0xb54cd0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb11967u, 0); eax = r.eax; edx = r.edx; }   // BSP_BloomOwner_GetOutputHolder
    ecx = eax;
    { e.retslot(esp - 4, 0xb1196eu); CallRet r = e.call(0xb4cb10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1196eu, 0); eax = r.eax; edx = r.edx; }   // BSP_ShadowTextureHolder_GetTexture
    ecx = e.r32(esi + 0x74u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11979u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11979u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11980u); CallRet r = e.call(0xb189f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11980u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_SetTextureSlot
    { u32 V = 0xd5e3f0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1bcu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb11991u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb11991u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = esi + 0x8cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1bcu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x74u);
    e.sw32(esp + 0x284u, 0x2au);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb119b3u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb119b3u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb119bau); CallRet r = e.call(0xb18b20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb119bau, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloatParameter
    eax = e.sr32(esp + 0x1bcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b119e6;
    ecx = e.sr32(esp + 0x1b8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb119dfu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb119dfu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb119e6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb119e6u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b119e6:;
    { u32 V = 0xd5e3e4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb119f7u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb119f7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x74u);
    eax = esi + 0x94u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x10cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x2bu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11a19u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11a19u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11a20u); CallRet r = e.call(0xb18b20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11a20u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloatParameter
    eax = e.sr32(esp + 0x10cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b11a4c;
    ecx = e.sr32(esp + 0x108u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11a45u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11a45u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11a4cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11a4cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b11a4c:;
    { u32 V = 0xd5e3d0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x218u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb11a5du); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb11a5du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = e.r32(esi + 0x28u);
    eax = (u32)(eax + 0x428u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x218u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x74u);
    e.sw32(esp + 0x284u, 0x2cu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11a81u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11a81u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11a88u); CallRet r = e.call(0xb18b00u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11a88u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat2Parameter
    eax = e.sr32(esp + 0x218u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b11ab4;
    ecx = e.sr32(esp + 0x214u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11aadu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11aadu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11ab4u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11ab4u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b11ab4:;
    { u32 V = 0xd5e3c0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x11cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb11ac5u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb11ac5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x74u);
    eax = esi + 0x98u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x11cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x2du);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11ae7u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11ae7u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11aeeu); CallRet r = e.call(0xb18b20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11aeeu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloatParameter
    eax = e.sr32(esp + 0x11cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b11b1a;
    ecx = e.sr32(esp + 0x118u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11b13u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11b13u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11b1au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11b1au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b11b1a:;
    { u32 V = 0xd5e3b0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1ccu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb11b2bu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb11b2bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x74u);
    eax = esi + 0x9cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1ccu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x2eu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11b4du); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11b4du, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11b54u); CallRet r = e.call(0xb18b20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11b54u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloatParameter
    eax = e.sr32(esp + 0x1ccu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b11b80;
    ecx = e.sr32(esp + 0x1c8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11b79u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11b79u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11b80u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11b80u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b11b80:;
    { u32 V = 0xd5e430u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x12cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb11b91u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb11b91u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = esi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x12cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x74u);
    e.sw32(esp + 0x284u, 0x2fu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11bb0u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11bb0u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11bb7u); CallRet r = e.call(0xb18b00u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11bb7u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat2Parameter
    eax = e.sr32(esp + 0x12cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b11be3;
    ecx = e.sr32(esp + 0x128u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11bdcu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11bdcu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11be3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11be3u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b11be3:;
    { u32 V = 0xd5e374u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x248u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb11bf4u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb11bf4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x74u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x248u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x30u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11c10u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11c10u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11c17u); CallRet r = e.call(0xb18b00u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11c17u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat2Parameter
    eax = e.sr32(esp + 0x248u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b11c43;
    ecx = e.sr32(esp + 0x244u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11c3cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11c3cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11c43u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11c43u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b11c43:;
    { u32 V = 0xd5e384u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x13cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb11c54u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb11c54u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x74u);
    eax = esi + 0x18cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x13cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x31u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11c76u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11c76u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11c7du); CallRet r = e.call(0xb18b00u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11c7du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat2Parameter
    eax = e.sr32(esp + 0x13cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b11ca9;
    ecx = e.sr32(esp + 0x138u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11ca2u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11ca2u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11ca9u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11ca9u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b11ca9:;
    { u32 V = 0xd5e338u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb11cb7u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb11cb7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x26cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x74u);
    edx = esp + 0x30u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x288u, 0x32u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11cd8u); CallRet r = e.call(0xb4cba0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11cd8u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11cdfu); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11cdfu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x2cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b11d05;
    ecx = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11cfeu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11cfeu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11d05u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11d05u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b11d05:;
    { u32 V = 0xd5e324u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb11d16u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb11d16u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esi + 0x27cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x150u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x74u);
    e.sw32(esp + 0x288u, 0x33u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11d3au); CallRet r = e.call(0xb4cba0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11d3au, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11d41u); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11d41u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x14cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b11d6d;
    ecx = e.sr32(esp + 0x148u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11d66u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11d66u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11d6du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11d6du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b11d6d:;
    ecx = e.r32(esi + 0x4cu);
    { e.retslot(esp - 4, 0xb11d75u); CallRet r = e.call(0xb4cb20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb11d75u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderTextureSurfaceOwner_GetPrimarySurface
    ecx = e.r32(esi + 0x74u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb11d7eu); CallRet r = e.call(0xb4cb70u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb11d7eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PostEffect_SetColor0Surface
    { u32 V = 0x40u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb11d85u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb11d85u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x14u, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, 0x34u);
    if (zf) goto L_b11da4;
    ecx = eax;
    { e.retslot(esp - 4, 0xb11da2u); CallRet r = e.call(0xb1fbb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb11da2u, 0); eax = r.eax; edx = r.edx; }   // BSP_FrameTargets_Construct
    goto L_b11da6;
L_b11da4:;
    eax = 0u;
L_b11da6:;
    ecx = e.r32(esi + 0x44u);
    e.sw32(esp + 0x27cu, ebx);
    e.w32(esi + 0x1ccu, eax);
    { e.retslot(esp - 4, 0xb11dbbu); CallRet r = e.call(0xb4cb20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb11dbbu, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderTextureSurfaceOwner_GetPrimarySurface
    ecx = e.r32(esi + 0x1ccu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11dc9u); CallRet r = e.call(0xb1fab0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11dc9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_FrameTargets_SetColorSurface
    ecx = e.r32(0xf8d394u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x12cu);
    { e.retslot(esp - 4, 0xb11dd9u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb11dd9u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(esi + 0x1ccu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb11de5u); CallRet r = e.call(0xb1fb00u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb11de5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_FrameTargets_SetDepthSurface
    { u32 V = 0x43cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb11defu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb11defu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x14u, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, 0x35u);
    if (zf) goto L_b11e0e;
    ecx = eax;
    { e.retslot(esp - 4, 0xb11e0cu); CallRet r = e.call(0xb54e70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb11e0cu, 0); eax = r.eax; edx = r.edx; }   // BSP_BloomOwner_Construct_D62150
    goto L_b11e10;
L_b11e0e:;
    eax = 0u;
L_b11e10:;
    s0 = 1.0;
    edi = e.sr32(esp + 0x1d8u);
    ebp = e.sr32(esp + 0x20u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x1cu);
    e.swf(esp, st32(s0));
    { u32 V = 0x71u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x28cu, ebx);
    e.w32(esi + 0x2cu, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb11e37u); CallRet r = e.call(0xb4d170u, ecx, A, 4, RET_EAX, edx); e.popchk(0xb11e37u, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeShadowMap_GetTextureHolder
    ecx = e.r32(esi + 0x2cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0xb11e40u); CallRet r = e.call(0xb54f90u, ecx, A, 5, RET_EAX, edx); e.popchk(0xb11e40u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_BloomOwner_Initialize_D62150
    { u32 V = 0x26cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb11e4au); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb11e4au, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x14u, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, 0x36u);
    if (zf) goto L_b11e69;
    ecx = eax;
    { e.retslot(esp - 4, 0xb11e67u); CallRet r = e.call(0xb4f0c0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb11e67u, 0); eax = r.eax; edx = r.edx; }   // BSP_DistortionOwner_Construct_D61F1C
    goto L_b11e6b;
L_b11e69:;
    eax = 0u;
L_b11e6b:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw32(esp + 0x284u, ebx);
    e.w32(esi + 0x30u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11e7eu); CallRet r = e.call(0xb4f560u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11e7eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_DistortionOwner_Initialize_D61F1C
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b11ea6;
    edi = e.r32(esi + 0x30u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b11ea6;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb11e93u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb11e93u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b11e9f;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb11e9fu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb11e9fu, 0); eax = r.eax; edx = r.edx; }   // 
L_b11e9f:;
    e.w32(esi + 0x30u, 0x0u);
L_b11ea6:;
    { u32 V = 0x40u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb11eadu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb11eadu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x14u, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, 0x37u);
    if (zf) goto L_b11ecc;
    ecx = eax;
    { e.retslot(esp - 4, 0xb11ecau); CallRet r = e.call(0xb1fbb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb11ecau, 0); eax = r.eax; edx = r.edx; }   // BSP_FrameTargets_Construct
    goto L_b11ece;
L_b11ecc:;
    eax = 0u;
L_b11ece:;
    ecx = e.sr32(esp + 0x28cu);
    edx = e.sr32(esp + 0x1cu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x1c8u, eax);
    eax = e.sr32(esp + 0x1cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x288u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11ef4u); CallRet r = e.call(0xb0fc10u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11ef4u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_RenderResources_ResizeDepthTarget
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb11efbu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb11efbu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x14u, edi);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, 0x38u);
    if (zf) goto L_b11f46;
    { u32 V = 0xd5e314u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x228u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb11f24u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb11f24u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x20u));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x22cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x288u, 0x39u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11f44u); CallRet r = e.call(0xb4e470u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11f44u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_PostEffect20h_Construct
    goto L_b11f48;
L_b11f46:;
    eax = 0u;
L_b11f48:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x20u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x650u, eax);
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b11f86;
    ecx = e.sr32(esp + 0x228u);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xffffffdfu));
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b11f86;
    eax = e.sr32(esp + 0x224u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11f7fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11f7fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11f86u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11f86u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b11f86:;
    { u32 V = 0xd5e430u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb11f94u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb11f94u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x650u);
    eax = esi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x34u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x3bu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11fb3u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11fb3u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb11fbau); CallRet r = e.call(0xb18b00u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb11fbau, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat2Parameter
    eax = e.sr32(esp + 0x34u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebx);
    if (zf) goto L_b11fe0;
    ecx = e.sr32(esp + 0x30u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11fd9u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11fd9u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb11fe0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb11fe0u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b11fe0:;
    { u32 V = 0xd5e2f8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x44u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb11feeu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb11feeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x650u);
    ebx = esi + 0x194u;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x44u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x3cu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb12010u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb12010u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb12017u); CallRet r = e.call(0xb18b00u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb12017u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat2Parameter
    eax = e.sr32(esp + 0x44u);
    edi = (u32)(edi | 0xffffffffu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, edi);
    if (zf) goto L_b12040;
    ecx = e.sr32(esp + 0x40u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12039u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12039u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12040u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12040u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b12040:;
    { u32 V = 0xd5e2e4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1204eu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb1204eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ebp = esi + 0xf4u;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x650u);
    e.sw32(esp + 0x288u, 0x3du);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12072u); CallRet r = e.call(0xb4cba0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12072u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12079u); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12079u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x54u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, edi);
    if (zf) goto L_b1209f;
    ecx = e.sr32(esp + 0x50u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12098u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12098u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1209fu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1209fu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b1209f:;
    edx = e.r32(esi + 0x1d4u);
    ecx = e.r32(esi + 0x650u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb120b1u); CallRet r = e.call(0xb4e2b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb120b1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PostEffect20_AssignFrameTargetOwner
    ecx = e.r32(esi + 0x34u);
    { e.retslot(esp - 4, 0xb120b9u); CallRet r = e.call(0xb52860u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb120b9u, 0); eax = r.eax; edx = r.edx; }   // BSP_PostEffectState_InitializeDust
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb120c0u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb120c0u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x14u, edi);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, 0x3eu);
    if (zf) goto L_b12105;
    { u32 V = 0xd5e2ccu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb120e6u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb120e6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x40u));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x68u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x288u, 0x3fu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12103u); CallRet r = e.call(0xb4e470u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12103u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_PostEffect20h_Construct
    goto L_b12107;
L_b12105:;
    eax = 0u;
L_b12107:;
    edi = (u32)(edi | 0xffffffffu);
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x40u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x658u, eax);
    e.sw32(esp + 0x27cu, edi);
    if (zf) goto L_b12142;
    ecx = e.sr32(esp + 0x64u);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xffffffbfu));
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b12142;
    eax = e.sr32(esp + 0x60u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1213bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1213bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12142u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12142u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b12142:;
    ecx = e.r32(esi + 0x67cu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x658u);
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb12156u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb12156u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1215du); CallRet r = e.call(0xb189f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1215du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_SetTextureSlot
    { u32 V = 0xd5e430u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1216bu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb1216bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x658u);
    eax = esi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x74u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x41u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1218au); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1218au, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb12191u); CallRet r = e.call(0xb18b00u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb12191u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat2Parameter
    eax = e.sr32(esp + 0x74u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, edi);
    if (zf) goto L_b121b7;
    ecx = e.sr32(esp + 0x70u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb121b0u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb121b0u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb121b7u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb121b7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b121b7:;
    { u32 V = 0xd5e2f8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x84u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb121c8u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb121c8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x658u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x84u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x42u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb121e7u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb121e7u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb121eeu); CallRet r = e.call(0xb18b00u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb121eeu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat2Parameter
    eax = e.sr32(esp + 0x84u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, edi);
    if (zf) goto L_b1221a;
    ecx = e.sr32(esp + 0x80u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12213u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12213u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1221au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1221au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b1221a:;
    { u32 V = 0xd5e2e4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x94u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1222bu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb1222bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x658u);
    e.sw32(esp + 0x288u, 0x43u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1224cu); CallRet r = e.call(0xb4cba0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1224cu, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12253u); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12253u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x94u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, edi);
    if (zf) goto L_b1227f;
    ecx = e.sr32(esp + 0x90u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12278u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12278u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1227fu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1227fu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b1227f:;
    { u32 V = 0xd5e2bcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa4u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb12290u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb12290u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x658u);
    ebx = esi + 0x228u;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xa4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x44u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb122b5u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb122b5u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb122bcu); CallRet r = e.call(0xb18b20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb122bcu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloatParameter
    eax = e.sr32(esp + 0xa4u);
    edi = (u32)(edi | 0xffffffffu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, edi);
    if (zf) goto L_b122eb;
    ecx = e.sr32(esp + 0xa0u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb122e4u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb122e4u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb122ebu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb122ebu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b122eb:;
    { u32 V = 0xd5e2acu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb4u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb122fcu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb122fcu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = e.r32(esi + 0x34u);
    eax = (u32)(eax + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x658u);
    e.sw32(esp + 0x284u, 0x45u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb12321u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb12321u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb12328u); CallRet r = e.call(0xb18b00u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb12328u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat2Parameter
    eax = e.sr32(esp + 0xb4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, edi);
    if (zf) goto L_b12354;
    ecx = e.sr32(esp + 0xb0u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1234du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1234du, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12354u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12354u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b12354:;
    { u32 V = 0xd5e2a0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xc4u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb12365u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb12365u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x658u);
    ebp = esi + 0x648u;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xc4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x46u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1238au); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1238au, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb12391u); CallRet r = e.call(0xb18b00u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb12391u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat2Parameter
    eax = e.sr32(esp + 0xc4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, edi);
    if (zf) goto L_b123bd;
    ecx = e.sr32(esp + 0xc0u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb123b6u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb123b6u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb123bdu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb123bdu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b123bd:;
    { u32 V = 0xd5e294u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xd4u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb123ceu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb123ceu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = e.r32(esi + 0x34u);
    eax = (u32)(eax + 0x10u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xd4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x658u);
    e.sw32(esp + 0x284u, 0x47u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb123f3u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb123f3u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb123fau); CallRet r = e.call(0xb18b20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb123fau, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloatParameter
    eax = e.sr32(esp + 0xd4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, edi);
    if (zf) goto L_b12426;
    ecx = e.sr32(esp + 0xd0u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1241fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1241fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12426u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12426u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b12426:;
    { u32 V = 0xd5e28cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xe4u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb12437u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb12437u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    edx = e.r32(esi + 0x34u);
    ecx = e.r32(esi + 0x658u);
    edx = (u32)(edx + 0x14u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xe4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x48u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1245cu); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1245cu, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb12463u); CallRet r = e.call(0xb18b20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb12463u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloatParameter
    eax = e.sr32(esp + 0xe4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, edi);
    if (zf) goto L_b1248f;
    ecx = e.sr32(esp + 0xe0u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12488u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12488u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1248fu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1248fu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b1248f:;
    ecx = e.r32(esi + 0x1d4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x658u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb124a1u); CallRet r = e.call(0xb4e2b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb124a1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PostEffect20_AssignFrameTargetOwner
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb124a8u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb124a8u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x14u, edi);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, 0x49u);
    if (zf) goto L_b124f6;
    { u32 V = 0xd5e26cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xf4u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb124d1u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb124d1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x80u));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xf8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x288u, 0x4au);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb124f4u); CallRet r = e.call(0xb4e470u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb124f4u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_PostEffect20h_Construct
    goto L_b124f8;
L_b124f6:;
    eax = 0u;
L_b124f8:;
    edi = (u32)(edi | 0xffffffffu);
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x80u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x65cu, eax);
    e.sw32(esp + 0x27cu, edi);
    if (zf) goto L_b1253c;
    ecx = e.sr32(esp + 0xf4u);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xffffff7fu));
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b1253c;
    eax = e.sr32(esp + 0xf0u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12535u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12535u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1253cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1253cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b1253c:;
    eax = e.r32(esi + 0x67cu);
    ecx = e.r32(esi + 0x65cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb12550u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb12550u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb12557u); CallRet r = e.call(0xb189f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb12557u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_SetTextureSlot
    { u32 V = 0xd5e430u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x104u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb12568u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb12568u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = esi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x104u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x65cu);
    e.sw32(esp + 0x284u, 0x4cu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1258au); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1258au, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb12591u); CallRet r = e.call(0xb18b00u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb12591u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat2Parameter
    eax = e.sr32(esp + 0x104u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, edi);
    if (zf) goto L_b125bd;
    ecx = e.sr32(esp + 0x100u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb125b6u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb125b6u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb125bdu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb125bdu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b125bd:;
    { u32 V = 0xd5e2f8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x114u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb125ceu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb125ceu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x65cu);
    eax = esi + 0x194u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x114u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x4du);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb125f3u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb125f3u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb125fau); CallRet r = e.call(0xb18b00u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb125fau, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat2Parameter
    eax = e.sr32(esp + 0x114u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, edi);
    if (zf) goto L_b12626;
    ecx = e.sr32(esp + 0x110u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1261fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1261fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12626u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12626u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b12626:;
    { u32 V = 0xd5e2e4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x124u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb12637u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb12637u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x65cu);
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    eax = esi + 0xf4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x128u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x288u, 0x4eu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1265eu); CallRet r = e.call(0xb4cba0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1265eu, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12665u); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12665u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x124u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, edi);
    if (zf) goto L_b12691;
    ecx = e.sr32(esp + 0x120u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1268au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1268au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12691u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12691u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b12691:;
    { u32 V = 0xd5e260u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x134u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb126a2u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb126a2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esi + 0x628u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x138u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x65cu);
    e.sw32(esp + 0x288u, 0x4fu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb126c9u); CallRet r = e.call(0xb4cba0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb126c9u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb126d0u); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb126d0u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x134u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, edi);
    if (zf) goto L_b126fc;
    ecx = e.sr32(esp + 0x130u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb126f5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb126f5u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb126fcu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb126fcu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b126fc:;
    { u32 V = 0xd5e254u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x144u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1270du); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb1270du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x65cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esi + 0x638u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x148u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x288u, 0x50u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12734u); CallRet r = e.call(0xb4cba0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12734u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1273bu); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1273bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x144u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, edi);
    if (zf) goto L_b12767;
    ecx = e.sr32(esp + 0x140u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12760u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12760u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12767u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12767u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b12767:;
    { u32 V = 0xd5e2bcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x154u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb12778u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb12778u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x65cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x154u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x51u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb12797u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb12797u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1279eu); CallRet r = e.call(0xb18b20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1279eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloatParameter
    eax = e.sr32(esp + 0x154u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, edi);
    if (zf) goto L_b127ca;
    ecx = e.sr32(esp + 0x150u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb127c3u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb127c3u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb127cau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb127cau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b127ca:;
    { u32 V = 0xd5e2acu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x164u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb127dbu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb127dbu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x34u);
    ecx = (u32)(ecx + 0x8u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x65cu);
    edx = esp + 0x164u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x52u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb12800u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb12800u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb12807u); CallRet r = e.call(0xb18b00u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb12807u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat2Parameter
    eax = e.sr32(esp + 0x164u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, edi);
    if (zf) goto L_b12833;
    ecx = e.sr32(esp + 0x160u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1282cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1282cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12833u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12833u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b12833:;
    { u32 V = 0xd5e2a0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x174u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb12844u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb12844u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x65cu);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x174u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x53u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb12863u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb12863u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1286au); CallRet r = e.call(0xb18b00u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1286au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat2Parameter
    eax = e.sr32(esp + 0x174u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, edi);
    if (zf) goto L_b12896;
    ecx = e.sr32(esp + 0x170u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1288fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1288fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12896u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12896u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b12896:;
    { u32 V = 0xd5e294u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x184u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb128a7u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb128a7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x34u);
    ecx = (u32)(ecx + 0x10u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x65cu);
    edx = esp + 0x184u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x54u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb128ccu); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb128ccu, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb128d3u); CallRet r = e.call(0xb18b20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb128d3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloatParameter
    eax = e.sr32(esp + 0x184u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, edi);
    if (zf) goto L_b128ff;
    ecx = e.sr32(esp + 0x180u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb128f8u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb128f8u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb128ffu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb128ffu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b128ff:;
    { u32 V = 0xd5e28cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x194u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb12910u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb12910u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = e.r32(esi + 0x34u);
    eax = (u32)(eax + 0x14u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x194u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x65cu);
    e.sw32(esp + 0x284u, 0x55u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb12935u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb12935u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1293cu); CallRet r = e.call(0xb18b20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1293cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloatParameter
    eax = e.sr32(esp + 0x194u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, edi);
    if (zf) goto L_b12968;
    ecx = e.sr32(esp + 0x190u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12961u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12961u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12968u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12968u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b12968:;
    edx = e.r32(esi + 0x1d4u);
    ecx = e.r32(esi + 0x65cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1297au); CallRet r = e.call(0xb4e2b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1297au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PostEffect20_AssignFrameTargetOwner
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb12981u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb12981u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x14u, edi);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, 0x56u);
    ebx = 0x100u;
    if (zf) goto L_b129d0;
    { u32 V = 0xd5e240u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1a4u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb129afu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb129afu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | ebx));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1a8u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x288u, 0x57u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb129ceu); CallRet r = e.call(0xb4e470u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb129ceu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_PostEffect20h_Construct
    goto L_b129d2;
L_b129d0:;
    eax = 0u;
L_b129d2:;
    ebp = (u32)(ebp | 0xffffffffu);
    { u32 A = e.sr32(esp + 0x10u), B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x664u, eax);
    e.sw32(esp + 0x27cu, ebp);
    if (zf) goto L_b12a15;
    ecx = e.sr32(esp + 0x1a4u);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffeffu));
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b12a15;
    eax = e.sr32(esp + 0x1a0u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12a0eu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12a0eu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12a15u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12a15u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b12a15:;
    { u32 V = 0xd5e230u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1b4u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb12a26u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb12a26u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esi + 0x1a8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x664u);
    edx = esp + 0x1b4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x59u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb12a4bu); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb12a4bu, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb12a52u); CallRet r = e.call(0xb18b00u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb12a52u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat2Parameter
    ecx = e.sr32(esp + 0x1b4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebp);
    if (zf) goto L_b12a7e;
    eax = e.sr32(esp + 0x1b0u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12a77u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12a77u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12a7eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12a7eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b12a7e:;
    { u32 V = 0xd5e220u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1c4u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb12a8fu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb12a8fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = esi + 0x1b0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1c4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x664u);
    e.sw32(esp + 0x284u, 0x5au);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb12ab4u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb12ab4u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb12abbu); CallRet r = e.call(0xb18b20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb12abbu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloatParameter
    ecx = e.sr32(esp + 0x1c4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebp);
    if (zf) goto L_b12ae7;
    eax = e.sr32(esp + 0x1c0u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12ae0u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12ae0u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12ae7u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12ae7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b12ae7:;
    { u32 V = 0xd5e214u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1d4u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb12af8u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb12af8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x664u);
    edx = esi + 0x238u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1d4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x5bu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb12b1du); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb12b1du, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb12b24u); CallRet r = e.call(0xb18b20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb12b24u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloatParameter
    ecx = e.sr32(esp + 0x1d4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebp);
    if (zf) goto L_b12b50;
    eax = e.sr32(esp + 0x1d0u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12b49u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12b49u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12b50u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12b50u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b12b50:;
    { u32 V = 0xd5e208u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1e0u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb12b61u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb12b61u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esi + 0x240u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x664u);
    edx = esp + 0x1e0u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x5cu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb12b86u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb12b86u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb12b8du); CallRet r = e.call(0xb18b20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb12b8du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloatParameter
    ecx = e.sr32(esp + 0x1e0u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebp);
    if (zf) goto L_b12bb9;
    eax = e.sr32(esp + 0x1dcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12bb2u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12bb2u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12bb9u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12bb9u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b12bb9:;
    { u32 V = 0xd5e1fcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1f0u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb12bcau); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb12bcau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = esi + 0x23cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1f0u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x664u);
    e.sw32(esp + 0x284u, 0x5du);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb12befu); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb12befu, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb12bf6u); CallRet r = e.call(0xb18b20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb12bf6u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloatParameter
    ecx = e.sr32(esp + 0x1f0u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebp);
    if (zf) goto L_b12c22;
    eax = e.sr32(esp + 0x1ecu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12c1bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12c1bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12c22u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12c22u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b12c22:;
    { u32 V = 0xd5e430u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x200u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb12c33u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb12c33u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x664u);
    ebx = esi + 0x4u;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x200u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x5eu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb12c55u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb12c55u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb12c5cu); CallRet r = e.call(0xb18b00u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb12c5cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat2Parameter
    eax = e.sr32(esp + 0x200u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebp);
    if (zf) goto L_b12c88;
    ecx = e.sr32(esp + 0x1fcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12c81u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12c81u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12c88u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12c88u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b12c88:;
    eax = e.r32(esi + 0x1d4u);
    ecx = e.r32(esi + 0x664u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb12c9au); CallRet r = e.call(0xb4e2b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb12c9au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PostEffect20_AssignFrameTargetOwner
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb12ca1u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb12ca1u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x14u, edi);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, 0x5fu);
    if (zf) goto L_b12cef;
    { u32 V = 0xd5e1e4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x210u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb12ccau); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb12ccau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x200u));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x214u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x288u, 0x60u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12cedu); CallRet r = e.call(0xb4e470u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12cedu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_PostEffect20h_Construct
    goto L_b12cf1;
L_b12cef:;
    eax = 0u;
L_b12cf1:;
    { u32 A = e.sr32(esp + 0x10u), B = (u32)(0x200u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x654u, eax);
    e.sw32(esp + 0x27cu, ebp);
    if (zf) goto L_b12d35;
    ecx = e.sr32(esp + 0x210u);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffdffu));
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b12d35;
    eax = e.sr32(esp + 0x20cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12d2eu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12d2eu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12d35u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12d35u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b12d35:;
    { u32 V = 0xd5e430u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x220u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb12d46u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb12d46u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x654u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x220u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x62u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb12d65u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb12d65u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb12d6cu); CallRet r = e.call(0xb18b00u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb12d6cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat2Parameter
    eax = e.sr32(esp + 0x220u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebp);
    if (zf) goto L_b12d98;
    ecx = e.sr32(esp + 0x21cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12d91u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12d91u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12d98u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12d98u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b12d98:;
    { u32 V = 0xd5e2f8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x230u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb12da9u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb12da9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x654u);
    eax = esi + 0x194u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x230u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x284u, 0x63u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb12dceu); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb12dceu, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb12dd5u); CallRet r = e.call(0xb18b00u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb12dd5u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat2Parameter
    eax = e.sr32(esp + 0x230u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebp);
    if (zf) goto L_b12e01;
    ecx = e.sr32(esp + 0x22cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12dfau); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12dfau, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12e01u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12e01u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b12e01:;
    { u32 V = 0xd5e260u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x240u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb12e12u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb12e12u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esi + 0x628u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x244u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x654u);
    e.sw32(esp + 0x288u, 0x64u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12e39u); CallRet r = e.call(0xb4cba0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12e39u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12e40u); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12e40u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x240u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebp);
    if (zf) goto L_b12e6c;
    ecx = e.sr32(esp + 0x23cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12e65u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12e65u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12e6cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12e6cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b12e6c:;
    { u32 V = 0xd5e254u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x250u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb12e7du); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb12e7du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x654u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esi + 0x638u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x254u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x288u, 0x65u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12ea4u); CallRet r = e.call(0xb4cba0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12ea4u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12eabu); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12eabu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x250u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebp);
    if (zf) goto L_b12ed7;
    ecx = e.sr32(esp + 0x24cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12ed0u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12ed0u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12ed7u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12ed7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b12ed7:;
    { u32 V = 0xd5e2e4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x260u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb12ee8u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb12ee8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0x654u);
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    eax = esi + 0xf4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x264u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x288u, 0x66u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12f0fu); CallRet r = e.call(0xb4cba0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12f0fu, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12f16u); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12f16u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x260u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, ebp);
    if (zf) goto L_b12f42;
    ecx = e.sr32(esp + 0x25cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12f3bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12f3bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12f42u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12f42u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b12f42:;
    ecx = e.r32(esi + 0x1d4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x654u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb12f54u); CallRet r = e.call(0xb4e2b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb12f54u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PostEffect20_AssignFrameTargetOwner
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb12f5bu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb12f5bu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x14u, edi);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x27cu, 0x67u);
    ebx = 0x400u;
    if (zf) goto L_b12faa;
    { u32 V = 0xd5e1d0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x270u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb12f89u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb12f89u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | ebx));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x274u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x288u, 0x68u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12fa8u); CallRet r = e.call(0xb4e470u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12fa8u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_PostEffect20h_Construct
    goto L_b12fac;
L_b12faa:;
    eax = 0u;
L_b12fac:;
    { u32 A = e.sr32(esp + 0x10u), B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(esp); esp += 4;
    e.w32(esi + 0x660u, eax);
    e.sw32(esp + 0x278u, ebp);
    ebx = e.sr32(esp); esp += 4;
    if (zf) goto L_b12fe6;
    ecx = e.sr32(esp + 0x268u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b12fe6;
    eax = e.sr32(esp + 0x264u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12fdfu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12fdfu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb12fe6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb12fe6u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b12fe6:;
    { u8 A = e.r8(esi + 0x1c4u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b13010;
    ecx = e.r32(esi + 0x20u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b12ffb;
    { e.retslot(esp - 4, 0xb12ffbu); CallRet r = e.call(0xb50010u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb12ffbu, 0); edx = r.edx; }   // 
L_b12ffb:;
    { u8 A = e.r8(esi + 0x1c4u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b13010;
    ecx = e.r32(esi + 0x30u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
L_b13009:;
    if (zf) goto L_b13010;
    { e.retslot(esp - 4, 0xb13010u); CallRet r = e.call(0xb4ecc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb13010u, 0); eax = r.eax; edx = r.edx; }   // 
L_b13010:;
    ecx = e.sr32(esp + 0x26cu);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x270u);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0xb179f0 BSP_Material_GetDiffuseColor: 2 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b179f0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = ecx + 0x38u;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb1ebe0 BSP_RenderCommandQueue_Execute: 71 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b1ebe0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ebx = 0u;
    { u32 A = e.r32(esi + 0x18u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b1ec88;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
L_b1ebf0:;
    eax = e.r32(esi + 0x14u);
    ecx = e.r32(eax + ebx * 4);
    eax = e.r32(ecx + 0x28u);
    edi = e.r32(esi + 0x30u);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1ec2b;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x30u, eax);
    if (zf) goto L_b1ec11;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1ec11u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xb1ec11u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b1ec11:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b1ec2b;
    edx = edi + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1ec1fu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb1ec1fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1ec2b;
    eax = e.r32(edi);
    edx = e.r32(eax);
    ecx = edi;
    { e.retslot(esp - 4, 0xb1ec2bu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1ec2bu, 0); eax = r.eax; edx = r.edx; }   // 
L_b1ec2b:;
    eax = e.r32(esi + 0x14u);
    ecx = e.r32(eax + ebx * 4);
    edx = e.r32(ecx);
    eax = e.r32(edx);
    { e.retslot(esp - 4, 0xb1ec37u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1ec37u, 0); eax = r.eax; edx = r.edx; }   // 
    edi = e.r32(esi + 0x30u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b1ec5b;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1ec48u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb1ec48u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1ec54;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb1ec54u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1ec54u, 0); eax = r.eax; edx = r.edx; }   // 
L_b1ec54:;
    e.w32(esi + 0x30u, 0x0u);
L_b1ec5b:;
    { u32 A = e.r32(esi + 0x20u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1ec7b;
    ecx = e.r32(esi + 0x14u);
    edi = e.r32(ecx + ebx * 4);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b1ec7b;
    ecx = edi;
    { e.retslot(esp - 4, 0xb1ec72u); CallRet r = e.call(0xb1ddd0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1ec72u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderCommand_Destroy
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1ec78u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1ec78u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_b1ec7b:;
    ebx = (u32)(ebx + 0x1u);
    { u32 A = ebx, B = (u32)(e.r32(esi + 0x18u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b1ebf0; }
    edi = e.sr32(esp); esp += 4;
L_b1ec88:;
    { u32 A = e.r32(esi + 0x20u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1ec98;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x14u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1ec98u); CallRet r = e.call(0xb1cc80u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1ec98u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RenderCommandPointers_ResizeCleared
L_b1ec98:;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb1f4d0 BSP_RenderCommandQueue_SubmitScene: 92 lenh exe, ret 0x14
template <int PC, class E> CallRet l_b1f4d0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbcc83u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
    edi = 0u;
    { u32 V = 0x44u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x20u, edi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1f4f9u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1f4f9u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1cu, 0x1u);
    if (zf) goto L_b1f521;
    ecx = e.sr32(esp + 0x2cu);
    edx = e.sr32(esp + 0x28u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x28u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1f51fu); CallRet r = e.call(0xb1f170u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1f51fu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_RenderCommand_Construct
    edi = eax;
L_b1f521:;
    ebp = e.sr32(esp + 0x34u);
    esi = edi + 0x14u;
    edx = esp + 0x30u;
    { u32 A = esi, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1cu, 0x0u);
    if (zf) goto L_b1f55a;
    eax = e.sr32(esp + 0x30u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1f543u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1f543u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.sr32(esp + 0x30u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1f55a;
    eax = e.r32(esi);
    ecx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1f557u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1f557u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b1f55a:;
    eax = e.r32(ebx + 0x1cu);
    { u32 A = e.r32(ebx + 0x18u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = ebx + 0x14u;
    if (!zf) goto L_b1f579;
    eax = (u32)(eax + eax);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_b1f571;
    eax = 0x1u;
L_b1f571:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1f579u); CallRet r = e.call(0xb1c6c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1f579u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RenderCommandPointers_Reserve
L_b1f579:;
    edx = e.r32(esi + 0x4u);
    eax = e.r32(esi);
    eax = eax + edx * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b1f587;
    e.w32(eax, edi);
L_b1f587:;
    e.w32(esi + 0x4u, (u32)(e.r32(esi + 0x4u) + 0x1u));
    eax = e.r32(edi + 0x28u);
    ecx = e.sr32(esp + 0x24u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1f598u); CallRet r = e.call(0xb72190u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1f598u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Scene_TraverseVisibleNodes
    ecx = edi;
    { e.retslot(esp - 4, 0xb1f59fu); CallRet r = e.call(0xb1e990u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1f59fu, 0); eax = r.eax; edx = r.edx; }   // BSP_InstanceGroups_UploadAndQueue
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1cu, 0xffffffffu);
    if (zf) goto L_b1f5c2;
    ecx = e.sr32(esp + 0x30u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1f5bbu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1f5bbu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1f5c2u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1f5c2u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b1f5c2:;
    ecx = e.sr32(esp + 0x14u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
}

// 0xb1f740 BSP_Viewport_GetSize: 2 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b1f740(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = ecx + 0x10u;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb1fab0 BSP_FrameTargets_SetColorSurface: 25 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b1fab0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    edx = e.sr32(esp + 0x4u);
    eax = e.sr32(esp + 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(ecx + edx * 4 + 0x8u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1faed;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(ecx + edx * 4 + 0x8u, eax);
    if (zf) goto L_b1fad3;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1fad3u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xb1fad3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b1fad3:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b1faed;
    eax = esi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1fae1u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb1fae1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1faed;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0xb1faedu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1faedu, 0); eax = r.eax; edx = r.edx; }   // 
L_b1faed:;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb1feb0 BSP_D3D9Renderer_GetSharedVertexBuffer: 2 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b1feb0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(ecx + 0x1974u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb21c20 BSP_D3D9Renderer_BindPixelShader: 66 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b21c20(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbce18u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x8u);
    { u8 A = e.r8(0x108d6dcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    if (zf) goto L_b21c56;
    edi = esi;
    e.sw32(esp + 0xcu, edi);
    { e.retslot(esp - 4, 0xb21c50u); CallRet r = e.call(0xb33ad0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb21c50u, 0); eax = r.eax; edx = r.edx; }   // BSP_Renderer_EnterOptionalGuard
    e.sw8(esp + 0x8u, (u8)eax);
    goto L_b21c5a;
L_b21c56:;
    edi = e.sr32(esp + 0xcu);
L_b21c5a:;
    ecx = e.r32(esi + 0x176cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = e.sr32(esp + 0x20u);
    e.sw32(esp + 0x18u, 0x0u);
    if (zf) goto L_b21c7c;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b21c7c;
    edx = e.r32(ecx + 0x8u);
    { u32 A = edx, B = (u32)(e.r32(eax + 0x8u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b21cd2;
L_b21c7c:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x176cu, eax);
    if (zf) goto L_b21c9d;
    ecx = e.r32(esi + 0x1a10u);
    eax = e.r32(eax + 0x8u);
    edx = e.r32(ecx);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(edx + 0x1acu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb21c9bu); CallRet r = e.call(ecx, ecx, A, 2, RET_EAX, edx); e.popchk(0xb21c9bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    goto L_b21ccb;
L_b21c9d:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b21cb8;
    { u8 A = e.r8(0x108d6dcu), B = (u8)((u8)ecx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, 0xffffffffu);
    if (zf) goto L_b21cef;
    edx = e.sr32(esp + 0x8u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    goto L_b21ce8;
L_b21cb8:;
    eax = e.r32(esi + 0x1a10u);
    ecx = e.r32(eax);
    edx = e.r32(ecx + 0x1acu);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb21ccbu); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); e.popchk(0xb21ccbu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
L_b21ccb:;
    e.w32(esi + 0x1bbcu, (u32)(e.r32(esi + 0x1bbcu) + 0x1u));
L_b21cd2:;
    { u8 A = e.r8(0x108d6dcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, 0xffffffffu);
    if (zf) goto L_b21cef;
    eax = e.sr32(esp + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
L_b21ce8:;
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb21cefu); CallRet r = e.call(0xb33b00u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb21cefu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Renderer_LeaveOptionalGuard
L_b21cef:;
    ecx = e.sr32(esp + 0x10u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb21d10 BSP_D3D9Renderer_BindVertexShader: 66 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b21d10(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbce38u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x8u);
    { u8 A = e.r8(0x108d6dcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    if (zf) goto L_b21d46;
    edi = esi;
    e.sw32(esp + 0xcu, edi);
    { e.retslot(esp - 4, 0xb21d40u); CallRet r = e.call(0xb33ad0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb21d40u, 0); eax = r.eax; edx = r.edx; }   // BSP_Renderer_EnterOptionalGuard
    e.sw8(esp + 0x8u, (u8)eax);
    goto L_b21d4a;
L_b21d46:;
    edi = e.sr32(esp + 0xcu);
L_b21d4a:;
    ecx = e.r32(esi + 0x1770u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = e.sr32(esp + 0x20u);
    e.sw32(esp + 0x18u, 0x0u);
    if (zf) goto L_b21d6c;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b21d6c;
    edx = e.r32(ecx + 0x8u);
    { u32 A = edx, B = (u32)(e.r32(eax + 0x8u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b21dc2;
L_b21d6c:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x1770u, eax);
    if (zf) goto L_b21d8d;
    ecx = e.r32(esi + 0x1a10u);
    eax = e.r32(eax + 0x8u);
    edx = e.r32(ecx);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(edx + 0x170u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb21d8bu); CallRet r = e.call(ecx, ecx, A, 2, RET_EAX, edx); e.popchk(0xb21d8bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    goto L_b21dbb;
L_b21d8d:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b21da8;
    { u8 A = e.r8(0x108d6dcu), B = (u8)((u8)ecx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, 0xffffffffu);
    if (zf) goto L_b21ddf;
    edx = e.sr32(esp + 0x8u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    goto L_b21dd8;
L_b21da8:;
    eax = e.r32(esi + 0x1a10u);
    ecx = e.r32(eax);
    edx = e.r32(ecx + 0x170u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb21dbbu); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); e.popchk(0xb21dbbu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
L_b21dbb:;
    e.w32(esi + 0x1bc0u, (u32)(e.r32(esi + 0x1bc0u) + 0x1u));
L_b21dc2:;
    { u8 A = e.r8(0x108d6dcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, 0xffffffffu);
    if (zf) goto L_b21ddf;
    eax = e.sr32(esp + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
L_b21dd8:;
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb21ddfu); CallRet r = e.call(0xb33b00u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb21ddfu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Renderer_LeaveOptionalGuard
L_b21ddf:;
    ecx = e.sr32(esp + 0x10u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb24610 BSP_D3D9Renderer_SetSamplerStateCached: 69 lenh exe, ret 0xc
template <int PC, class E> CallRet l_b24610(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = 0xcbcfd8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x8u);
    { u8 A = e.r8(0x108d6dcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    if (zf) goto L_b24648;
    ebx = esi;
    e.sw32(esp + 0x14u, ebx);
    { e.retslot(esp - 4, 0xb24642u); CallRet r = e.call(0xb33ad0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb24642u, 0); eax = r.eax; edx = r.edx; }   // BSP_Renderer_EnterOptionalGuard
    e.sw8(esp + 0x10u, (u8)eax);
    goto L_b2464c;
L_b24648:;
    ebx = e.sr32(esp + 0x14u);
L_b2464c:;
    eax = e.sr32(esp + 0x28u);
    edx = e.sr32(esp + 0x2cu);
    edi = e.sr32(esp + 0x30u);
    ecx = eax + eax * 8;
    ecx = edx + ecx * 8;
    { u8 A = e.r8(ecx + esi + 0x11ccu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    ecx = ecx + esi + 0x11ccu;
    e.sw32(esp + 0x20u, 0x0u);
    if (zf) goto L_b2469e;
    ebp = eax + eax * 8;
    ebp = edx + ebp * 2;
    { u32 A = e.r32(esi + ebp * 4 + 0x11dcu), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b2469e;
    { u8 A = e.r8(0x108d6dcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0xffffffffu);
    if (zf) goto L_b246f0;
    edx = e.sr32(esp + 0x10u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    goto L_b246e9;
L_b2469e:;
    { u32 A = eax, B = (u32)(0x10u); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.w8(ecx, 0x1u);
    ecx = eax + eax * 8;
    ecx = edx + ecx * 2;
    e.w32(esi + ecx * 4 + 0x11dcu, edi);
    if (cf) goto L_b246b8;
    eax = (u32)(eax + 0xf1u);
L_b246b8:;
    ecx = e.r32(esi + 0x1a10u);
    ebp = e.r32(ecx);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.r32(ebp + 0x114u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb246ccu); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); e.popchk(0xb246ccu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    e.w32(esi + 0x1ba4u, (u32)(e.r32(esi + 0x1ba4u) + 0x1u));
    { u8 A = e.r8(0x108d6dcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0xffffffffu);
    if (zf) goto L_b246f0;
    eax = e.sr32(esp + 0x10u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
L_b246e9:;
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb246f0u); CallRet r = e.call(0xb33b00u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb246f0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Renderer_LeaveOptionalGuard
L_b246f0:;
    ecx = e.sr32(esp + 0x18u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0xb24a40 BSP_D3D9Renderer_SetStreamFrequencyCached: 52 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b24a40(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbd038u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x8u);
    { u8 A = e.r8(0x108d6dcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    if (zf) goto L_b24a76;
    edi = esi;
    e.sw32(esp + 0xcu, edi);
    { e.retslot(esp - 4, 0xb24a70u); CallRet r = e.call(0xb33ad0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb24a70u, 0); eax = r.eax; edx = r.edx; }   // BSP_Renderer_EnterOptionalGuard
    e.sw8(esp + 0x8u, (u8)eax);
    goto L_b24a7a;
L_b24a76:;
    edi = e.sr32(esp + 0xcu);
L_b24a7a:;
    edx = e.sr32(esp + 0x20u);
    eax = edx + 0x178u;
    { u32 A = eax; u32 R = A << 4; eax = R; }
    ecx = eax + esi;
    eax = e.sr32(esp + 0x24u);
    { u32 A = e.r32(ecx), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, 0x0u);
    if (!zf) goto L_b24ab2;
    { u8 A = e.r8(0x108d6dcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, 0xffffffffu);
    if (zf) goto L_b24ae4;
    ecx = e.sr32(esp + 0x8u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    goto L_b24add;
L_b24ab2:;
    e.w32(ecx, eax);
    esi = e.r32(esi + 0x1a10u);
    ecx = e.r32(esi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.r32(ecx + 0x198u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb24ac7u); CallRet r = e.call(edx, ecx, A, 3, RET_EAX, edx); e.popchk(0xb24ac7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    { u8 A = e.r8(0x108d6dcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, 0xffffffffu);
    if (zf) goto L_b24ae4;
    eax = e.sr32(esp + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
L_b24add:;
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb24ae4u); CallRet r = e.call(0xb33b00u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb24ae4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Renderer_LeaveOptionalGuard
L_b24ae4:;
    ecx = e.sr32(esp + 0x10u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb33b00 BSP_Renderer_LeaveOptionalGuard: 17 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b33b00(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(0x108d6dcu));
    e.w32(0x108d6e0u, (u32)(e.r32(0x108d6e0u) - 0x1u));
    { u8 A = (u8)edx, B = (u8)((u8)edx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b33b29;
    eax = e.r32(ecx + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b33b29;
    e.w32(eax + 0x18u, (u32)(e.r32(eax + 0x18u) + 0xffffffffu));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb33b23u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb33b23u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(0x108d6dcu));
L_b33b29:;
    { u32 A = e.r32(0x108d6e0u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b33b40;
    { u8 A = e.r8(0x108d6ddu), B = (u8)((u8)edx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b33b40;
    e.w8(0x108d6ddu, (u8)edx);
L_b33b40:;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb44750 BSP_MaterialPass_BindGeometryAndDraw: 256 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b44750(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x150u);
    eax = e.sr32(esp + 0x154u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.r32(eax + 0x4u);
    { u32 A = e.r32(ebp + 0x4cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, ecx);
    e.sw32(esp + 0x4u, ebp);
    if (zf) goto L_b44afa;
    ecx = e.r32(ebp + 0x3cu);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x28u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ebp + 0x3cu;
    { e.retslot(esp - 4, 0xb44781u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb44781u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b44af9;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { e.retslot(esp - 4, 0xb44793u); CallRet r = e.call(0xb855a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb44793u, 0); eax = r.eax; edx = r.edx; }   // BSP_DrawSection_GetInstanceCount
    esi = 0u;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b44804;
    { u32 A = e.r32(ebp + 0x4cu), B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b4484d;
L_b447a2:;
    ecx = e.r32(0xf8d394u);
    eax = e.r32(edi);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x134u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb447b6u); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); e.popchk(0xb447b6u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    eax = e.r32(edi);
    { u32 A = e.r32(eax + 0x54u), B = (u32)(0x80000000u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b447d6;
    eax = e.r32(eax + 0x54u);
    ecx = e.r32(0xf8d394u);
    eax = (u32)(eax | 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb447d4u); CallRet r = e.call(0xb24a40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb447d4u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_D3D9Renderer_SetStreamFrequencyCached
    goto L_b447f7;
L_b447d6:;
    ecx = e.sr32(esp + 0x10u);
    ebx = e.r32(eax + 0x54u);
    ebp = e.r32(0xf8d394u);
    { e.retslot(esp - 4, 0xb447e8u); CallRet r = e.call(0xb855a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb447e8u, 0); eax = r.eax; edx = r.edx; }   // BSP_DrawSection_GetInstanceCount
    eax = (u32)(eax | ebx);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb447f3u); CallRet r = e.call(0xb24a40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb447f3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_D3D9Renderer_SetStreamFrequencyCached
    ebp = e.sr32(esp + 0x10u);
L_b447f7:;
    esi = (u32)(esi + 0x1u);
    edi = (u32)(edi + 0x4u);
    { u32 A = esi, B = (u32)(e.r32(ebp + 0x4cu)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b447a2; }
    goto L_b4484d;
L_b44804:;
    { u32 A = e.r32(ebp + 0x4cu), B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b4482f;
L_b44810:;
    ecx = e.r32(0xf8d394u);
    eax = e.r32(edi);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x134u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb44824u); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); e.popchk(0xb44824u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    esi = (u32)(esi + 0x1u);
    edi = (u32)(edi + 0x4u);
    { u32 A = esi, B = (u32)(e.r32(ebp + 0x4cu)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b44810; }
L_b4482f:;
    ecx = e.r32(0xf8d394u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4483eu); CallRet r = e.call(0xb24a40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4483eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_D3D9Renderer_SetStreamFrequencyCached
    ecx = e.r32(0xf8d394u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4484du); CallRet r = e.call(0xb24a40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4484du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_D3D9Renderer_SetStreamFrequencyCached
L_b4484d:;
    eax = e.sr32(esp + 0x24u);
    edi = e.r32(eax + 0x14u);
    { u32 A = edi, B = (u32)(e.r32(0x108fbf4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ecx = e.r32(0xf8d394u);
    e.sw32(esp + 0x20u, ecx);
    if (zf) goto L_b44a5b;
    edx = e.sr32(esp + 0x164u);
    e.w32(0x108fbf4u, edi);
    { u8 A = e.r8(edi + 0x13cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    ebx = e.r32(edx + 0x10u);
    if (zf) goto L_b44a56;
    eax = e.r32(ebx + 0x198u);
    x0 = X{{e.r32(edi + eax * 4 + 0x140u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_b44a56;
    { e.retslot(esp - 4, 0xb448a8u); CallRet r = e.call(0x4c11f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb448a8u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderCommandQueue_GetSingleton
    ecx = eax;
    { e.retslot(esp - 4, 0xb448afu); CallRet r = e.call(0xb1bfa0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb448afu, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderCommandQueue_GetCurrentContext
    esi = e.r32(eax + 0xcu);
    { u8 A = e.r8(esi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b448bf;
    ecx = esi;
    { e.retslot(esp - 4, 0xb448bfu); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb448bfu, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_b448bf:;
    x0 = X{{0u, 0u, 0u, 0u}};
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0xf0u;
    e.sw32(esp + 0x38u, x0.u[0]);
    e.sw32(esp + 0x3cu, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x3cu;
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x44u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb448f2u); CallRet r = e.call(0x42d0d0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb448f2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Vector3f_TransformDirectionOptionalNormalize
    { u8 A = e.r8(esi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    edx = e.r32(ebx + 0x198u);
    s0 = ld(e.rf(edi + edx * 4 + 0x140u));
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    e.swf(esp + 0x10u, st32(s0));
    x1 = x0;
    s0 = ld(e.srf(esp + 0x14u));
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(e.sr32(esp + 0x14u)));
    s1 = ld(e.srf(esp + 0x10u));
    x2 = x0;
    x2.u[0] = bitsf(fbits(x2.u[0]) - fbits(e.sr32(esp + 0x18u)));
    s2 = s1;
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x1cu)));
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.sw32(esp + 0x28u, x1.u[0]);
    e.sw32(esp + 0x2cu, x2.u[0]);
    e.swf(esp + 0x44u, st32(s1));
    e.sw32(esp + 0x30u, x0.u[0]);
    s1 = ld(e.srf(esp + 0x18u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x48u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x4cu, st32(s0));
    if (!zf) goto L_b44972;
    ecx = esi;
    { e.retslot(esp - 4, 0xb44966u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb44966u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
    x2 = X{{e.sr32(esp + 0x2cu), 0u, 0u, 0u}};
    x1 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
L_b44972:;
    s0 = ld(e.rf(esi + 0x120u));
    x0 = X{{e.sr32(esp + 0x30u), 0u, 0u, 0u}};
    e.swf(esp + 0x14u, st32(s0));
    ecx = ebx;
    s0 = ld(e.rf(esi + 0x124u));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(esi + 0x128u));
    e.sw32(esp + 0x50u, x1.u[0]);
    e.swf(esp + 0x1cu, st32(s0));
    e.sw32(esp + 0x54u, x2.u[0]);
    s0 = ld(e.srf(esp + 0x44u));
    e.sw32(esp + 0x58u, x0.u[0]);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x4cu)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x2cu)));
    s1 = ld(e.srf(esp + 0x34u));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x28u)));
    s0 = xadd<PC>(s0, s1);
    s1 = ld(e.srf(esp + 0x3cu));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x30u)));
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s0 = -s0;
    e.swf(esp + 0x5cu, st32(s0));
    { e.retslot(esp - 4, 0xb449fdu); CallRet r = e.call(0xb6fcb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb449fdu, 0); eax = r.eax; edx = r.edx; }   // BSP_Camera_GetViewMatrix
    edx = eax;
    ecx = esp + 0xe0u;
    { e.retslot(esp - 4, 0xb44a0bu); CallRet r = e.call(0xb63b30u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb44a0bu, 0); eax = r.eax; edx = r.edx; }   // BSP_Matrix_InvertOrthogonalScaledAffine
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x64u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb44a18u); CallRet r = e.call(0xb6fcf0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb44a18u, 0); eax = r.eax; edx = r.edx; }   // BSP_Camera_GetProjectionMatrix
    edx = eax;
    ecx = esp + 0xa8u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb44a26u); CallRet r = e.call(0xb632d0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb44a26u, 0); eax = r.eax; edx = r.edx; }   // BSP_Matrix4f_InvertGeneral
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb44a2du); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb44a2du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    edx = eax;
    ecx = esp + 0x120u;
    { e.retslot(esp - 4, 0xb44a3bu); CallRet r = e.call(0xb23360u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb44a3bu, 0); eax = r.eax; edx = r.edx; }   // BSP_Matrix4f_CopyTransposeMixedFloat
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb44a4au); CallRet r = e.call(0xb65ba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb44a4au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Plane_Transform
    ecx = e.sr32(esp + 0x20u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb44a54u); CallRet r = e.call(0xb25040u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb44a54u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Renderer_AppendClipPlane
    goto L_b44a5b;
L_b44a56:;
    { e.retslot(esp - 4, 0xb44a5bu); CallRet r = e.call(0xb25080u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb44a5bu, 0); eax = r.eax; edx = r.edx; }   // BSP_Renderer_RestorePendingClipPlanes
L_b44a5b:;
    esi = e.sr32(esp + 0x164u);
    ecx = e.r32(0xf8d394u);
    eax = e.r32(esi + 0x4u);
    edx = e.r32(ecx);
    eax = e.r32(eax + 0x50u);
    edx = e.r32(edx + 0xe0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb44a79u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb44a79u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.r32(esi + 0x8u);
    esi = e.r32(eax + 0x60u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, 0x0u);
    if (zf) goto L_b44a96;
    ecx = esi;
    { e.retslot(esp - 4, 0xb44a92u); CallRet r = e.call(0xb48de0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb44a92u, 0); eax = r.eax; edx = r.edx; }   // BSP_LogicalIndexStream_GetBaseIndex
    e.sw32(esp + 0x10u, eax);
L_b44a96:;
    ebx = e.r32(0xf8d394u);
    ecx = e.r32(ebp + 0x3cu);
    edi = e.r32(ebx);
    e.sw32(esp + 0x20u, ecx);
    edi = (u32)(edi + 0x138u);
    { e.retslot(esp - 4, 0xb44ab0u); CallRet r = e.call(0xb48d50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb44ab0u, 0); eax = r.eax; edx = r.edx; }   // BSP_LogicalVertexStream_GetBaseVertex
    edx = e.r32(edi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb44ab8u); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); e.popchk(0xb44ab8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b44acb;
    ecx = ebp;
    { e.retslot(esp - 4, 0xb44ac3u); CallRet r = e.call(0xb855f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb44ac3u, 0); eax = r.eax; edx = r.edx; }   // BSP_DrawSection_IsIndexed
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b44acb;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
    goto L_b44acd;
L_b44acb:;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0u);
L_b44acd:;
    ecx = e.sr32(esp + 0x20u);
    { e.retslot(esp - 4, 0xb44ad6u); CallRet r = e.call(0xb48d50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb44ad6u, 0); eax = r.eax; edx = r.edx; }   // BSP_LogicalVertexStream_GetBaseVertex
    ecx = e.sr32(esp + 0x168u);
    edx = e.sr32(esp + 0x164u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.sr32(esp + 0x14u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x38u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xb44af7u); CallRet r = e.call(0xb43410u, ecx, A, 6, RET_EAX, edx); e.popchk(0xb44af7u, 6); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_MaterialPass_ApplyStateAndDraw
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
L_b44af9:;
    edi = e.sr32(esp); esp += 4;
L_b44afa:;
    ebp = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x150u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb46a70 BSP_ShaderConstants_GatherAndUploadSystemPrefix: 518 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b46a70(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{}, x3{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x4d4u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebp = ecx;
    ecx = e.r32(0xf8d39cu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = edx;
    e.sw32(esp + 0x10u, ebp);
    { e.retslot(esp - 4, 0xb46a8du); CallRet r = e.call(0xb0d100u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb46a8du, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderService_GetSystemMatrix1D8
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb46a97u); CallRet r = e.call(0xb404a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb46a97u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ShaderConstants_WriteTransposedMatrix
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x2u);
    { u8 A = e.r8(edi + 0x5cu), B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b46aa5;
    ecx = edi;
    { e.retslot(esp - 4, 0xb46aa5u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb46aa5u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_b46aa5:;
    x0 = X{{e.r32(edi + 0x120u), 0u, 0u, 0u}};
    x1 = X{{e.r32(edi + 0x124u), 0u, 0u, 0u}};
    x2 = X{{e.r32(edi + 0x128u), 0u, 0u, 0u}};
    ecx = edi;
    e.sw32(esp + 0x74u, x0.u[0]);
    e.sw32(esp + 0x78u, x1.u[0]);
    e.sw32(esp + 0x7cu, x2.u[0]);
    { e.retslot(esp - 4, 0xb46ad6u); CallRet r = e.call(0xb6fcb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb46ad6u, 0); eax = r.eax; edx = r.edx; }   // BSP_Camera_GetViewMatrix
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x88u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb46ae3u); CallRet r = e.call(0xb404a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb46ae3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ShaderConstants_WriteTransposedMatrix
    { u8 A = e.r8(edi + 0x5cu), B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b46aef;
    ecx = edi;
    { e.retslot(esp - 4, 0xb46aefu); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb46aefu, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_b46aef:;
    eax = edi + 0xf0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xc8u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb46b02u); CallRet r = e.call(0xb404a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb46b02u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ShaderConstants_WriteTransposedMatrix
    ecx = edi;
    { e.retslot(esp - 4, 0xb46b09u); CallRet r = e.call(0xb70490u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb46b09u, 0); eax = r.eax; edx = r.edx; }   // BSP_Camera_GetViewProjectionMatrix
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x108u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb46b16u); CallRet r = e.call(0xb404a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb46b16u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ShaderConstants_WriteTransposedMatrix
    ecx = edi;
    { e.retslot(esp - 4, 0xb46b1du); CallRet r = e.call(0xb6fcf0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb46b1du, 0); eax = r.eax; edx = r.edx; }   // BSP_Camera_GetProjectionMatrix
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x188u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb46b2au); CallRet r = e.call(0xb404a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb46b2au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ShaderConstants_WriteTransposedMatrix
    ecx = edi;
    { e.retslot(esp - 4, 0xb46b31u); CallRet r = e.call(0xb70510u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb46b31u, 0); eax = r.eax; edx = r.edx; }   // BSP_Camera_GetInverseViewProjection
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x148u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb46b3eu); CallRet r = e.call(0xb404a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb46b3eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ShaderConstants_WriteTransposedMatrix
    x0 = X{{e.r32(0x108fc30u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1c4u, x0.u[0]);
    x0 = X{{e.r32(0x108fc34u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1c8u, x0.u[0]);
    x0 = X{{e.r32(0x108fc38u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1ccu, x0.u[0]);
    x0 = X{{e.r32(0x108fc3cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x1d0u, x0.u[0]);
    x0 = X{{e.r32(0x108fc40u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1d4u, x0.u[0]);
    x0 = X{{e.r32(0x108fc44u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1d8u, x0.u[0]);
    x0 = X{{e.r32(0x108fc48u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1dcu, x0.u[0]);
    x0 = X{{e.r32(0x108fc4cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x1e0u, x0.u[0]);
    x0 = X{{e.r32(0x108fc50u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1e4u, x0.u[0]);
    x0 = X{{e.r32(0x108fc54u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1e8u, x0.u[0]);
    x0 = X{{e.r32(0x108fc58u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1ecu, x0.u[0]);
    x0 = X{{e.r32(0x108fc5cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x1f0u, x0.u[0]);
    x0 = X{{e.r32(0x108fc60u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1f4u, x0.u[0]);
    x0 = X{{e.r32(0x108fc64u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1f8u, x0.u[0]);
    x0 = X{{e.r32(0x108fc68u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1fcu, x0.u[0]);
    x0 = X{{e.r32(0x108fc6cu), 0u, 0u, 0u}};
    ecx = edi;
    e.sw32(esp + 0x200u, x0.u[0]);
    { e.retslot(esp - 4, 0xb46c55u); CallRet r = e.call(0xb70fe0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb46c55u, 0); eax = r.eax; edx = r.edx; }   // BSP_Camera_GetProjectedXAxis
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    e.sw32(esp + 0x204u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x208u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    ecx = edi;
    e.sw32(esp + 0x20cu, x0.u[0]);
    { e.retslot(esp - 4, 0xb46c85u); CallRet r = e.call(0xb70ea0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb46c85u, 0); eax = r.eax; edx = r.edx; }   // BSP_Camera_GetProjectedYAxis
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    ecx = e.r32(0x1090ab0u);
    e.sw32(esp + 0x214u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x218u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x21cu, x0.u[0]);
    x0 = X{{e.r32(ecx + 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x224u, x0.u[0]);
    { e.retslot(esp - 4, 0xb46cc7u); CallRet r = e.call(0x4de4b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb46cc7u, 0); eax = r.eax; edx = r.edx; }   // BSP_ParticleClock_GetSingleton
    x0 = X{{e.r32(eax + 0x18u), 0u, 0u, 0u}};
    ecx = e.r32(0xf8c274u);
    e.sw32(esp + 0x228u, x0.u[0]);
    { e.retslot(esp - 4, 0xb46ce0u); CallRet r = e.call(0xaf0460u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xb46ce0u, 0); edx = r.edx; s0 = r.st0; }   // BSP_FoliageGroupManager_GetShaderTime
    e.swf(esp + 0x22cu, st32(s0));
    ecx = e.r32(0xf8c210u);
    { e.retslot(esp - 4, 0xb46cf2u); CallRet r = e.call(0xad5700u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xb46cf2u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Foliage_GetScalar08
    e.swf(esp + 0x230u, st32(s0));
    ecx = e.r32(0x1090ab0u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x1cu);
    { e.retslot(esp - 4, 0xb46d06u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb46d06u, 0); eax = r.eax; edx = r.edx; }   // 
    s0 = (double)(i64)e.r64(eax);
    s1 = (double)(i64)e.r64(eax + 0x8u);
    ecx = e.r32(0xf8d39cu);
    s0 = xdiv<PC>(s0, s1);
    e.swf(esp + 0x234u, st32(s0));
    { e.retslot(esp - 4, 0xb46d1fu); CallRet r = e.call(0xb0cf30u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb46d1fu, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderService_GetRegion84
    ecx = (u32)e.r8(eax + 0x24u);
    x0.u[0] = bitsf((float)(i32)(ecx));
    ecx = e.r32(0xf8d39cu);
    e.sw32(esp + 0x238u, x0.u[0]);
    { e.retslot(esp - 4, 0xb46d3bu); CallRet r = e.call(0xb0cf30u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb46d3bu, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderService_GetRegion84
    s0 = ld(e.rf(edi + 0x1c4u));
    s1 = 1.0;
    x0 = X{{e.r32(eax + 0x28u), 0u, 0u, 0u}};
    s0 = xdiv<PC>(s1, s0);
    edx = (u32)e.r8(edi + 0x174u);
    ecx = e.r32(0xf8c210u);
    e.sw32(esp + 0x23cu, x0.u[0]);
    x0.u[0] = bitsf((float)(i32)(edx));
    e.sw32(esp + 0x4c4u, x0.u[0]);
    e.swf(esp + 0x240u, st32(s0));
    { e.retslot(esp - 4, 0xb46d79u); CallRet r = e.call(0xad5740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb46d79u, 0); eax = r.eax; edx = r.edx; }   // BSP_Foliage_GetByte11
    esi = e.r32(edi + 0x184u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = (u32)(u8)eax;
    x0.u[0] = bitsf((float)(i32)(eax));
    e.sw32(esp + 0x4c8u, x0.u[0]);
    if (zf) goto L_b46ed1;
    ecx = esi;
    { e.retslot(esp - 4, 0xb46d9eu); CallRet r = e.call(0xb84da0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xb46d9eu, 0); edx = r.edx; s0 = r.st0; }   // BSP_FogOwner_LoadScalar80_X87
    e.swf(esp + 0x494u, st32(s0));
    ecx = esi;
    { e.retslot(esp - 4, 0xb46dacu); CallRet r = e.call(0xb84db0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xb46dacu, 0); edx = r.edx; s0 = r.st0; }   // BSP_FogOwner_LoadScalar84_X87
    e.swf(esp + 0x498u, st32(s0));
    ecx = esi;
    { e.retslot(esp - 4, 0xb46dbau); CallRet r = e.call(0xb84e20u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xb46dbau, 0); edx = r.edx; s0 = r.st0; }   // BSP_FogOwner_LoadScalar88_X87
    e.swf(esp + 0x4a4u, st32(s0));
    ecx = esi;
    { e.retslot(esp - 4, 0xb46dc8u); CallRet r = e.call(0xb84e30u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xb46dc8u, 0); edx = r.edx; s0 = r.st0; }   // BSP_FogOwner_LoadScalar8C_X87
    e.swf(esp + 0x4a8u, st32(s0));
    ecx = esi;
    { e.retslot(esp - 4, 0xb46dd6u); CallRet r = e.call(0xb84e40u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xb46dd6u, 0); edx = r.edx; s0 = r.st0; }   // BSP_FogOwner_LoadScalar90_X87
    e.swf(esp + 0x4acu, st32(s0));
    ecx = esi;
    { e.retslot(esp - 4, 0xb46de4u); CallRet r = e.call(0xb84cb0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xb46de4u, 0); edx = r.edx; s0 = r.st0; }   // BSP_FogOwner_LoadScalar6C_X87
    e.swf(esp + 0x244u, st32(s0));
    ecx = esi;
    { e.retslot(esp - 4, 0xb46df2u); CallRet r = e.call(0xb84cc0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xb46df2u, 0); edx = r.edx; s0 = r.st0; }   // BSP_FogOwner_LoadScalar70_X87
    e.swf(esp + 0x248u, st32(s0));
    ecx = esi;
    { e.retslot(esp - 4, 0xb46e00u); CallRet r = e.call(0xb84ca0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xb46e00u, 0); edx = r.edx; s0 = r.st0; }   // BSP_FogOwner_LoadScalar68_X87
    e.swf(esp + 0x24cu, st32(s0));
    ecx = esi;
    { e.retslot(esp - 4, 0xb46e0eu); CallRet r = e.call(0xb84cd0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xb46e0eu, 0); edx = r.edx; s0 = r.st0; }   // BSP_FogOwner_LoadScalar74_X87
    e.swf(esp + 0x254u, st32(s0));
    ecx = esi;
    { e.retslot(esp - 4, 0xb46e1cu); CallRet r = e.call(0xb84ce0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xb46e1cu, 0); edx = r.edx; s0 = r.st0; }   // BSP_FogOwner_LoadScalar78_X87
    e.swf(esp + 0x258u, st32(s0));
    ecx = esi;
    { e.retslot(esp - 4, 0xb46e2au); CallRet r = e.call(0xb84cf0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xb46e2au, 0); edx = r.edx; s0 = r.st0; }   // BSP_FogOwner_LoadScalar7C_X87
    e.swf(esp + 0x25cu, st32(s0));
    ebp = 0u;
    ebx = esp + 0x274u;
    ebx = ebx;
L_b46e40:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb46e48u); CallRet r = e.call(0xb84fd0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb46e48u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_FogOwner_GetDirectionalColor
    ecx = e.r32(eax);
    e.w32(ebx, ecx);
    edx = e.r32(eax + 0x4u);
    e.w32(ebx + 0x4u, edx);
    ecx = e.r32(eax + 0x8u);
    e.w32(ebx + 0x8u, ecx);
    edx = e.r32(eax + 0xcu);
    e.w32(ebx + 0xcu, edx);
    ebp = (u32)(ebp + 0x1u);
    ebx = (u32)(ebx + 0x10u);
    { u32 A = ebp, B = (u32)(0x4u); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b46e40; }
    ecx = e.r32(edi + 0x184u);
    { e.retslot(esp - 4, 0xb46e74u); CallRet r = e.call(0xb84c60u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb46e74u, 0); eax = r.eax; edx = r.edx; }   // BSP_AmbientLight_GetColor
    ecx = e.r32(eax);
    e.sw32(esp + 0x264u, ecx);
    edx = e.r32(eax + 0x4u);
    e.sw32(esp + 0x268u, edx);
    ecx = e.r32(eax + 0x8u);
    e.sw32(esp + 0x26cu, ecx);
    edx = e.r32(eax + 0xcu);
    ecx = e.r32(edi + 0x184u);
    e.sw32(esp + 0x270u, edx);
    { e.retslot(esp - 4, 0xb46ea6u); CallRet r = e.call(0xb84c90u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb46ea6u, 0); eax = r.eax; edx = r.edx; }   // BSP_FogOwner_GetUnderwaterColor
    ecx = e.r32(eax);
    ebp = e.sr32(esp + 0x10u);
    e.sw32(esp + 0x4b4u, ecx);
    edx = e.r32(eax + 0x4u);
    e.sw32(esp + 0x4b8u, edx);
    ecx = e.r32(eax + 0x8u);
    e.sw32(esp + 0x4bcu, ecx);
    edx = e.r32(eax + 0xcu);
    e.sw32(esp + 0x4c0u, edx);
L_b46ed1:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b475b4;
    ecx = ebp;
    { e.retslot(esp - 4, 0xb46ee0u); CallRet r = e.call(0xb72110u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb46ee0u, 0); eax = r.eax; edx = r.edx; }   // BSP_Scene_GetLightingOwner
    esi = eax;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b475b4;
    eax = e.r32(esi + 0x1cu);
    ebx = e.r32(eax);
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b46ef8;
    { e.retslot(esp - 4, 0xb46ef8u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb46ef8u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b46ef8:;
    { u32 A = e.r32(edi + 0x198u), B = (u32)(0x3u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ecx = e.r32(esi + 0x10u);
    ebx = e.r32(ebx + 0x8u);
    e.sw32(esp + 0x10u, ecx);
    if (!zf) goto L_b46f66;
    { e.retslot(esp - 4, 0xb46f10u); CallRet r = e.call(0xb7aa30u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb46f10u, 0); eax = r.eax; edx = r.edx; }   // BSP_LightEnvironment_GetMode3AmbientColor
    ecx = e.r32(eax);
    e.sw32(esp + 0x2c4u, ecx);
    edx = e.r32(eax + 0x4u);
    e.sw32(esp + 0x2c8u, edx);
    ecx = e.r32(eax + 0x8u);
    e.sw32(esp + 0x2ccu, ecx);
    edx = e.r32(eax + 0xcu);
    e.sw32(esp + 0x2d0u, edx);
    eax = e.r32(ebx + 0x1b4u);
    e.sw32(esp + 0x2d4u, eax);
    ecx = e.r32(ebx + 0x1b8u);
    e.sw32(esp + 0x2d8u, ecx);
    edx = e.r32(ebx + 0x1bcu);
    e.sw32(esp + 0x2dcu, edx);
    eax = e.r32(ebx + 0x1c0u);
    goto L_b46fbf;
L_b46f66:;
    { e.retslot(esp - 4, 0xb46f6bu); CallRet r = e.call(0xb7aa20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb46f6bu, 0); eax = r.eax; edx = r.edx; }   // BSP_LightEnvironment_GetAmbientColor
    ecx = e.r32(eax);
    e.sw32(esp + 0x2c4u, ecx);
    edx = e.r32(eax + 0x4u);
    e.sw32(esp + 0x2c8u, edx);
    ecx = e.r32(eax + 0x8u);
    e.sw32(esp + 0x2ccu, ecx);
    edx = e.r32(eax + 0xcu);
    e.sw32(esp + 0x2d0u, edx);
    eax = e.r32(ebx + 0x184u);
    e.sw32(esp + 0x2d4u, eax);
    ecx = e.r32(ebx + 0x188u);
    e.sw32(esp + 0x2d8u, ecx);
    edx = e.r32(ebx + 0x18cu);
    e.sw32(esp + 0x2dcu, edx);
    eax = e.r32(ebx + 0x190u);
L_b46fbf:;
    e.sw32(esp + 0x2e0u, eax);
    ecx = e.r32(ebx + 0x194u);
    e.sw32(esp + 0x2e4u, ecx);
    edx = e.r32(ebx + 0x198u);
    e.sw32(esp + 0x2e8u, edx);
    eax = e.r32(ebx + 0x19cu);
    e.sw32(esp + 0x2ecu, eax);
    ecx = e.r32(ebx + 0x1a0u);
    e.sw32(esp + 0x2f0u, ecx);
    x0 = X{{e.r32(ebx + 0x1e0u), 0u, 0u, 0u}};
    e.sw32(esp + 0x354u, x0.u[0]);
    x0 = X{{e.r32(ebx + 0x1e4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x358u, x0.u[0]);
    x0 = X{{e.r32(ebx + 0x1e8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x35cu, x0.u[0]);
    x0 = X{{e.r32(0xcfad80u), 0u, 0u, 0u}};
    e.sw32(esp + 0x2b4u, x0.u[0]);
    ebp = 0u;
    esi = esp + 0x2f4u;
    goto L_b47050;
L_b47050:;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4705au); CallRet r = e.call(0xb7aa40u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4705au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LightEnvironment_GetAmbientCubeFace
    edx = e.r32(eax);
    e.w32(esi, edx);
    ecx = e.r32(eax + 0x4u);
    e.w32(esi + 0x4u, ecx);
    edx = e.r32(eax + 0x8u);
    e.w32(esi + 0x8u, edx);
    eax = e.r32(eax + 0xcu);
    e.w32(esi + 0xcu, eax);
    ebp = (u32)(ebp + 0x1u);
    esi = (u32)(esi + 0x10u);
    { u32 A = ebp, B = (u32)(0x6u); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b47050; }
    ecx = ebx;
    { e.retslot(esp - 4, 0xb47082u); CallRet r = e.call(0xb7aab0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb47082u, 0); eax = r.eax; edx = r.edx; }   // BSP_Light_GetShadowMapOwner
    esi = eax;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b475b4;
    x0 = X{{e.r32(esi + 0x144u), 0u, 0u, 0u}};
    e.sw32(esp + 0x364u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x154u), 0u, 0u, 0u}};
    e.sw32(esp + 0x368u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x164u), 0u, 0u, 0u}};
    e.sw32(esp + 0x36cu, x0.u[0]);
    x0 = X{{e.r32(esi + 0x174u), 0u, 0u, 0u}};
    e.sw32(esp + 0x370u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x148u), 0u, 0u, 0u}};
    e.sw32(esp + 0x374u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x158u), 0u, 0u, 0u}};
    e.sw32(esp + 0x378u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x168u), 0u, 0u, 0u}};
    e.sw32(esp + 0x37cu, x0.u[0]);
    x0 = X{{e.r32(esi + 0x178u), 0u, 0u, 0u}};
    e.sw32(esp + 0x380u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x14cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x384u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x15cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x388u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x16cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x38cu, x0.u[0]);
    x0 = X{{e.r32(esi + 0x17cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x390u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x150u), 0u, 0u, 0u}};
    e.sw32(esp + 0x394u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x160u), 0u, 0u, 0u}};
    e.sw32(esp + 0x398u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x170u), 0u, 0u, 0u}};
    e.sw32(esp + 0x39cu, x0.u[0]);
    x0 = X{{e.r32(esi + 0x180u), 0u, 0u, 0u}};
    e.sw32(esp + 0x3a0u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x184u), 0u, 0u, 0u}};
    e.sw32(esp + 0x3a4u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x194u), 0u, 0u, 0u}};
    e.sw32(esp + 0x3a8u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x1a4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x3acu, x0.u[0]);
    x0 = X{{e.r32(esi + 0x1b4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x3b0u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x188u), 0u, 0u, 0u}};
    e.sw32(esp + 0x3b4u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x198u), 0u, 0u, 0u}};
    e.sw32(esp + 0x3b8u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x1a8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x3bcu, x0.u[0]);
    x0 = X{{e.r32(esi + 0x1b8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x3c0u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x18cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x3c4u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x19cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x3c8u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x1acu), 0u, 0u, 0u}};
    e.sw32(esp + 0x3ccu, x0.u[0]);
    x0 = X{{e.r32(esi + 0x1bcu), 0u, 0u, 0u}};
    e.sw32(esp + 0x3d0u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x190u), 0u, 0u, 0u}};
    e.sw32(esp + 0x3d4u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x1a0u), 0u, 0u, 0u}};
    e.sw32(esp + 0x3d8u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x1b0u), 0u, 0u, 0u}};
    e.sw32(esp + 0x3dcu, x0.u[0]);
    x0 = X{{e.r32(esi + 0x1c0u), 0u, 0u, 0u}};
    e.sw32(esp + 0x3e0u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x1c4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x3e4u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x1d4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x3e8u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x1e4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x3ecu, x0.u[0]);
    x0 = X{{e.r32(esi + 0x1f4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x3f0u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x1c8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x3f4u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x1d8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x3f8u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x1e8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x3fcu, x0.u[0]);
    x0 = X{{e.r32(esi + 0x1f8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x400u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x1ccu), 0u, 0u, 0u}};
    e.sw32(esp + 0x404u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x1dcu), 0u, 0u, 0u}};
    e.sw32(esp + 0x408u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x1ecu), 0u, 0u, 0u}};
    e.sw32(esp + 0x40cu, x0.u[0]);
    x0 = X{{e.r32(esi + 0x1fcu), 0u, 0u, 0u}};
    e.sw32(esp + 0x410u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x1d0u), 0u, 0u, 0u}};
    e.sw32(esp + 0x414u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x1e0u), 0u, 0u, 0u}};
    e.sw32(esp + 0x418u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x1f0u), 0u, 0u, 0u}};
    e.sw32(esp + 0x41cu, x0.u[0]);
    x0 = X{{e.r32(esi + 0x200u), 0u, 0u, 0u}};
    e.sw32(esp + 0x420u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x204u), 0u, 0u, 0u}};
    e.sw32(esp + 0x424u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x214u), 0u, 0u, 0u}};
    e.sw32(esp + 0x428u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x224u), 0u, 0u, 0u}};
    e.sw32(esp + 0x42cu, x0.u[0]);
    x0 = X{{e.r32(esi + 0x234u), 0u, 0u, 0u}};
    e.sw32(esp + 0x430u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x208u), 0u, 0u, 0u}};
    e.sw32(esp + 0x434u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x218u), 0u, 0u, 0u}};
    e.sw32(esp + 0x438u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x228u), 0u, 0u, 0u}};
    e.sw32(esp + 0x43cu, x0.u[0]);
    x0 = X{{e.r32(esi + 0x238u), 0u, 0u, 0u}};
    e.sw32(esp + 0x440u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x20cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x444u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x21cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x448u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x22cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x44cu, x0.u[0]);
    x0 = X{{e.r32(esi + 0x23cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x450u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x210u), 0u, 0u, 0u}};
    e.sw32(esp + 0x454u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x220u), 0u, 0u, 0u}};
    e.sw32(esp + 0x458u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x230u), 0u, 0u, 0u}};
    e.sw32(esp + 0x45cu, x0.u[0]);
    x0 = X{{e.r32(esi + 0x240u), 0u, 0u, 0u}};
    e.sw32(esp + 0x460u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x38u), 0u, 0u, 0u}};
    x1 = X{{e.r32(esi + 0x3cu), 0u, 0u, 0u}};
    x2 = X{{e.r32(esi + 0x40u), 0u, 0u, 0u}};
    e.sw32(esp + 0x464u, x0.u[0]);
    e.sw32(esp + 0x468u, x1.u[0]);
    e.sw32(esp + 0x46cu, x2.u[0]);
    x0 = X{{e.r32(esi + 0x390u), 0u, 0u, 0u}};
    x1 = X{{e.r32(esi + 0x394u), 0u, 0u, 0u}};
    x2 = X{{e.r32(esi + 0x398u), 0u, 0u, 0u}};
    x3 = X{{e.r32(esi + 0x39cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x474u, x0.u[0]);
    e.sw32(esp + 0x478u, x1.u[0]);
    e.sw32(esp + 0x47cu, x2.u[0]);
    e.sw32(esp + 0x480u, x3.u[0]);
    edx = e.r32(esi);
    eax = e.r32(edx + 0x8u);
    ecx = esi;
    { e.retslot(esp - 4, 0xb47543u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb47543u, 0); eax = r.eax; edx = r.edx; }   // 
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x3cu);
    { e.retslot(esp - 4, 0xb4754cu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4754cu, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x10u, eax);
    s0 = (double)(i32)e.sr32(esp + 0x10u);
    if ((sf==of)) goto L_b4755e;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_b4755e:;
    e.swf(esp + 0x4d4u, st32(s0));
    edx = e.r32(esi);
    eax = e.r32(edx + 0x8u);
    ecx = esi;
    { e.retslot(esp - 4, 0xb4756eu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4756eu, 0); eax = r.eax; edx = r.edx; }   // 
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x40u);
    { e.retslot(esp - 4, 0xb47577u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb47577u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x10u, eax);
    s0 = (double)(i32)e.sr32(esp + 0x10u);
    if ((sf==of)) goto L_b47589;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_b47589:;
    e.swf(esp + 0x4d8u, st32(s0));
    s0 = ld(e.srf(esp + 0x4d4u));
    s1 = 1.0;
    s2 = s1;
    s0 = xdiv<PC>(s2, s0);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x4dcu, st32(s1));
    s0 = xdiv<PC>(s0, ld(e.srf(esp + 0x4d8u)));
    e.swf(esp + 0x4e0u, st32(s0));
L_b475b4:;
    ecx = edi;
    { e.retslot(esp - 4, 0xb475bbu); CallRet r = e.call(0xb6feb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb475bbu, 0); eax = r.eax; edx = r.edx; }   // BSP_Camera_GetContextDepthScale43C
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b475fd;
    ecx = edi;
    { e.retslot(esp - 4, 0xb475c6u); CallRet r = e.call(0xb6feb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb475c6u, 0); eax = r.eax; edx = r.edx; }   // BSP_Camera_GetContextDepthScale43C
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    e.sw32(esp + 0x484u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x488u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x48cu, x0.u[0]);
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
    e.sw32(esp + 0x490u, x0.u[0]);
L_b475fd:;
    ecx = e.r32(0xe13078u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(0xf8d394u);
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb47616u); CallRet r = e.call(0xb21820u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb47616u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_D3D9Renderer_SetVertexShaderConstantsF
    eax = e.r32(0xe13078u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(0xf8d394u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4762eu); CallRet r = e.call(0xb218c0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4762eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_D3D9Renderer_SetPixelShaderConstantsF
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x4d4u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb4cb10 BSP_ShadowTextureHolder_GetTexture: 2 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b4cb10(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(ecx + 0x8u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb4cb20 BSP_RenderTextureSurfaceOwner_GetPrimarySurface: 2 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b4cb20(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(ecx + 0xcu);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb4cba0 BSP_RenderChild_GetMaterial14: 2 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b4cba0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(ecx + 0x14u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb5b870 BSP_ShaderConstant_GetRegisterIndex: 2 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b5b870(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(ecx);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb63d50 BSP_Matrix_BuildOrthogonalScaledAffineInverse: 145 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b63d50(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x18u);
    s0 = ld(e.rf(edx + 0x4u));
    x0 = X{{e.r32(edx), 0u, 0u, 0u}};
    e.swf(esp, st32(s0));
    e.sw32(esp + 0x4u, x0.u[0]);
    s0 = ld(e.rf(edx + 0x8u));
    e.sw32(esp + 0xcu, x0.u[0]);
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp));
    s1 = ld(e.srf(esp + 0x4u));
    s2 = ld(e.srf(esp + 0x8u));
    s3 = s1;
    s1 = xmul<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x8u, st32(s2));
    s2 = ld(e.srf(esp + 0x8u));
    s3 = s0;
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x8u, st32(s2));
    s2 = ld(e.srf(esp + 0x8u));
    s0 = xadd<PC>(s0, s2);
    s1 = xmul<PC>(s1, s1);
    e.swf(esp + 0x8u, st32(s1));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x8u)));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(edx + 0x10u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(edx + 0x14u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(edx + 0x18u));
    e.swf(esp, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    s1 = ld(e.srf(esp + 0x4u));
    s2 = ld(e.srf(esp));
    s3 = s1;
    s1 = xmul<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x8u, st32(s2));
    s2 = ld(e.srf(esp + 0x8u));
    s3 = s0;
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x8u, st32(s2));
    s2 = ld(e.srf(esp + 0x8u));
    s0 = xadd<PC>(s0, s2);
    s1 = xmul<PC>(s1, s1);
    e.swf(esp + 0x8u, st32(s1));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x8u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(edx + 0x20u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(edx + 0x24u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(edx + 0x28u));
    e.swf(esp, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    s1 = ld(e.srf(esp + 0x4u));
    s2 = ld(e.srf(esp));
    s3 = s1;
    s1 = xmul<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x8u, st32(s2));
    s2 = ld(e.srf(esp + 0x8u));
    s3 = s0;
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x8u, st32(s2));
    s2 = ld(e.srf(esp + 0x8u));
    s0 = xadd<PC>(s0, s2);
    s1 = xmul<PC>(s1, s1);
    e.swf(esp + 0x8u, st32(s1));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x8u)));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s1 = ld(e.srf(esp + 0x10u));
    s2 = s1;
    s0 = xdiv<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.wf(ecx, st32(s1));
    s1 = ld(e.rf(edx + 0x4u));
    s1 = xdiv<PC>(s1, s0);
    e.wf(ecx + 0x10u, st32(s1));
    x0 = X{{0u, 0u, 0u, 0u}};
    s0 = xdiv<PC>(ld(e.rf(edx + 0x8u)), s0);
    e.wf(ecx + 0x20u, st32(s0));
    s0 = ld(e.rf(edx + 0x10u));
    s1 = ld(e.srf(esp + 0x14u));
    s2 = s1;
    s0 = xdiv<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.wf(ecx + 0x4u, st32(s1));
    s1 = ld(e.rf(edx + 0x14u));
    s1 = xdiv<PC>(s1, s0);
    e.wf(ecx + 0x14u, st32(s1));
    s0 = xdiv<PC>(ld(e.rf(edx + 0x18u)), s0);
    e.wf(ecx + 0x24u, st32(s0));
    s0 = ld(e.rf(edx + 0x20u));
    s1 = ld(e.srf(esp + 0x8u));
    s2 = s1;
    s0 = xdiv<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.wf(ecx + 0x8u, st32(s1));
    s1 = ld(e.rf(edx + 0x24u));
    s1 = xdiv<PC>(s1, s0);
    e.wf(ecx + 0x18u, st32(s1));
    s0 = xdiv<PC>(ld(e.rf(edx + 0x28u)), s0);
    e.wf(ecx + 0x28u, st32(s0));
    s0 = ld(e.rf(ecx));
    s0 = -s0;
    s0 = xmul<PC>(s0, ld(e.rf(edx + 0x30u)));
    s1 = ld(e.rf(edx + 0x34u));
    s1 = xmul<PC>(s1, ld(e.rf(ecx + 0x10u)));
    s0 = xsub<PC>(s0, s1);
    s1 = ld(e.rf(edx + 0x38u));
    s1 = xmul<PC>(s1, ld(e.rf(ecx + 0x20u)));
    s0 = xsub<PC>(s0, s1);
    e.wf(ecx + 0x30u, st32(s0));
    s0 = ld(e.rf(ecx + 0x4u));
    s0 = -s0;
    s0 = xmul<PC>(s0, ld(e.rf(edx + 0x30u)));
    s1 = ld(e.rf(edx + 0x34u));
    s1 = xmul<PC>(s1, ld(e.rf(ecx + 0x14u)));
    s0 = xsub<PC>(s0, s1);
    s1 = ld(e.rf(edx + 0x38u));
    s1 = xmul<PC>(s1, ld(e.rf(ecx + 0x24u)));
    s0 = xsub<PC>(s0, s1);
    e.wf(ecx + 0x34u, st32(s0));
    s0 = ld(e.rf(ecx + 0x8u));
    s0 = -s0;
    s0 = xmul<PC>(s0, ld(e.rf(edx + 0x30u)));
    s1 = ld(e.rf(edx + 0x34u));
    s1 = xmul<PC>(s1, ld(e.rf(ecx + 0x18u)));
    s0 = xsub<PC>(s0, s1);
    s1 = ld(e.rf(edx + 0x38u));
    e.w32(ecx + 0xcu, x0.u[0]);
    s1 = xmul<PC>(s1, ld(e.rf(ecx + 0x28u)));
    e.w32(ecx + 0x1cu, x0.u[0]);
    e.w32(ecx + 0x2cu, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    s0 = xsub<PC>(s0, s1);
    e.w32(ecx + 0x3cu, x0.u[0]);
    e.wf(ecx + 0x38u, st32(s0));
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb6fde0 BSP_Camera_GetViewport: 2 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b6fde0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(ecx + 0x180u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb72110 BSP_Scene_GetLightingOwner: 2 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b72110(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(ecx + 0x1cu);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb72b20 BSP_Geometry_GetVertexStreamCount: 2 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b72b20(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(ecx + 0x7cu);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb72f80 BSP_NativeMesh_CreateRenderEntries: 243 lenh exe, ret 0x14
template <int PC, class E> CallRet l_b72f80(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x18u);
    eax = e.sr32(esp + 0x1cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(eax + 0x8u);
    eax = e.sr32(esp + 0x38u);
    ebp = eax;
    eax = (u32)(eax & 0x555u);
    { u32 A = eax, B = (u32)(0x555u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    e.sw32(esp + 0x10u, esi);
    if (zf) goto L_b72fe1;
    { u8 A = e.r8(edi + 0x80u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b72fe1;
    ebx = e.sr32(esp + 0x30u);
    { u8 A = e.r8(ebx + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b72fc0;
    ecx = ebx;
    { e.retslot(esp - 4, 0xb72fc0u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb72fc0u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_b72fc0:;
    ebx = (u32)(ebx + 0xf0u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi + 0x84u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb72fd7u); CallRet r = e.call(0x7c1180u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb72fd7u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Sphere_TransformAffine
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb72fdfu); CallRet r = e.call(0xb71530u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb72fdfu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeCamera_ClassifySphere
    ebp = eax;
L_b72fe1:;
    { u32 A = ebp, B = (u32)(0xaaau); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b73251;
    { u32 A = e.r32(edi + 0x50u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b7314f;
    edx = e.r32(edi + 0x50u);
    ecx = edi + 0x10u;
    { u32 A = edx; u32 R = A << 4; edx = R; }
    edx = (u32)(edx + ecx);
    { u32 A = ecx, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b73251;
    s0 = ld(e.srf(esp + 0x34u));
L_b7300e:;
    s1 = ld(e.rf(ecx));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_b7301f;
    s1 = ld(e.rf(ecx + 0x4u));
    { double A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (!cf) goto L_b73032;
L_b7301f:;
    ecx = (u32)(ecx + 0x10u);
    { u32 A = ecx, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b7300e; }
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
L_b73032:;
    ebx = e.r32(ecx + 0x8u);
    { u32 A = ebx, B = (u32)(e.r32(ecx + 0xcu)); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x3cu, ecx);
    e.sw32(esp + 0x14u, ebx);
    if ((!zf&&sf==of)) goto L_b73251;
    goto L_b73050;
L_b73050:;
    { u32 A = ebx, B = (u32)(e.r32(edi + 0x58u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_b73135;
    edx = e.r32(edi + 0x54u);
    eax = e.r32(edx + ebx * 4);
    { u32 A = e.r32(eax + 0x18u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b73135;
    esi = e.r32(0x108fe88u);
    esi = (u32)(esi + 0x4u);
    ecx = esi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb7307cu); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xb7307cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    s0 = 0.0;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    edx = eax + eax * 4;
    eax = e.r32(esi);
    s0 = ld(e.srf(esp + 0x44u));
    e.swf(esp, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + 0x44u));
    esi = eax + edx * 8 - 0x28u;
    edx = e.sr32(esp + 0x40u);
    eax = e.r32(edi + 0x54u);
    ecx = e.r32(eax + ebx * 4);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0xb730b7u); CallRet r = e.call(0xb51a20u, ecx, A, 8, RET_EAX, edx); e.popchk(0xb730b7u, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_RenderEntry_Initialize
    edx = e.sr32(esp + 0x2cu);
    ecx = e.r32(edx + 0x10u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb730c4u); CallRet r = e.call(0xb1dff0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb730c4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RenderContext_CollectInstanceEntry
    eax = e.r32(edi + 0x54u);
    ecx = e.r32(eax + ebx * 4);
    esi = e.r32(ecx + 0x38u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b73131;
L_b730d1:;
    ebx = e.r32(0x108fe88u);
    ebx = (u32)(ebx + 0x4u);
    edx = ebx + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb730e4u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xb730e4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    s0 = 0.0;
    ecx = e.r32(ebx);
    edx = e.sr32(esp + 0x10u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    eax = eax + eax * 4;
    s0 = ld(e.srf(esp + 0x44u));
    ebx = ecx + eax * 8 - 0x28u;
    eax = e.sr32(esp + 0x3cu);
    e.swf(esp, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0xb73119u); CallRet r = e.call(0xb51a20u, ecx, A, 8, RET_EAX, edx); e.popchk(0xb73119u, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_RenderEntry_Initialize
    ecx = e.sr32(esp + 0x2cu);
    ecx = e.r32(ecx + 0x10u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb73126u); CallRet r = e.call(0xb1dff0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb73126u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RenderContext_CollectInstanceEntry
    esi = e.r32(esi + 0x38u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b730d1; }
    ebx = e.sr32(esp + 0x14u);
L_b73131:;
    ecx = e.sr32(esp + 0x3cu);
L_b73135:;
    ebx = (u32)(ebx + 0x1u);
    { u32 A = ebx, B = (u32)(e.r32(ecx + 0xcu)); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x14u, ebx);
    if ((zf||sf!=of)) { e.tick(); goto L_b73050; }
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
L_b7314f:;
    ebx = e.r32(edi + 0x54u);
    edx = e.r32(edi + 0x58u);
    eax = ebx;
    eax = eax + edx * 4;
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x3cu, ebx);
    e.sw32(esp + 0x14u, eax);
    if (zf) goto L_b73251;
    ebx = ebx;
L_b73170:;
    ecx = e.r32(ebx);
    { u32 A = e.r32(ecx + 0x18u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b73240;
    esi = e.r32(0x108fe88u);
    esi = (u32)(esi + 0x4u);
    edx = esi + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb7318fu); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xb7318fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    s0 = 0.0;
    ecx = e.r32(esi);
    edx = e.sr32(esp + 0x10u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    eax = eax + eax * 4;
    s0 = ld(e.srf(esp + 0x44u));
    esi = ecx + eax * 8 - 0x28u;
    eax = e.sr32(esp + 0x3cu);
    e.swf(esp, st32(s0));
    ecx = e.r32(ebx);
    s0 = ld(e.srf(esp + 0x40u));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0xb731c6u); CallRet r = e.call(0xb51a20u, ecx, A, 8, RET_EAX, edx); e.popchk(0xb731c6u, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_RenderEntry_Initialize
    edx = e.sr32(esp + 0x2cu);
    ecx = e.r32(edx + 0x10u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb731d3u); CallRet r = e.call(0xb1dff0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb731d3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RenderContext_CollectInstanceEntry
    eax = e.r32(ebx);
    esi = e.r32(eax + 0x38u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b73240;
L_b731e0:;
    ebx = e.r32(0x108fe88u);
    ebx = (u32)(ebx + 0x4u);
    ecx = ebx + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb731f3u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xb731f3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    s0 = 0.0;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    edx = eax + eax * 4;
    eax = e.r32(ebx);
    s0 = ld(e.srf(esp + 0x44u));
    e.swf(esp, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + 0x44u));
    ebx = eax + edx * 8 - 0x28u;
    edx = e.sr32(esp + 0x40u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0xb73228u); CallRet r = e.call(0xb51a20u, ecx, A, 8, RET_EAX, edx); e.popchk(0xb73228u, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_RenderEntry_Initialize
    eax = e.sr32(esp + 0x2cu);
    ecx = e.r32(eax + 0x10u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb73235u); CallRet r = e.call(0xb1dff0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb73235u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RenderContext_CollectInstanceEntry
    esi = e.r32(esi + 0x38u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b731e0; }
    ebx = e.sr32(esp + 0x3cu);
L_b73240:;
    ebx = (u32)(ebx + 0x4u);
    { u32 A = ebx, B = (u32)(e.sr32(esp + 0x14u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x3cu, ebx);
    if (!zf) { e.tick(); goto L_b73170; }
L_b73251:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
}

// 0xb73c10 BSP_MeshObject_ClearDrawSectionOwners: 31 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b73c10(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
    esi = 0u;
    { u32 A = e.r32(ebx + 0x58u), B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b73c45;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.r32(0xce2220u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
L_b73c23:;
    eax = e.r32(ebx + 0x54u);
    edi = e.r32(eax + esi * 4);
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb73c2fu); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xb73c2fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b73c3b;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb73c3bu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb73c3bu, 0); eax = r.eax; edx = r.edx; }   // 
L_b73c3b:;
    esi = (u32)(esi + 0x1u);
    { u32 A = esi, B = (u32)(e.r32(ebx + 0x58u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b73c23; }
    edi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
L_b73c45:;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = ebx + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb73c4fu); CallRet r = e.call(0xb73840u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb73c4fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PointerVector_ResizeZeroed
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb73c60 BSP_Geometry_AppendDrawSection: 24 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b73c60(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(ecx + 0x5cu);
    { u32 A = e.r32(ecx + 0x58u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx + 0x54u;
    if (!zf) goto L_b73c80;
    eax = (u32)(eax + eax);
    { u32 A = eax, B = (u32)(0x4u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_b73c78;
    eax = 0x4u;
L_b73c78:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb73c80u); CallRet r = e.call(0xb72e10u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb73c80u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_MeshSectionPointers_Reserve
L_b73c80:;
    ecx = e.r32(esi);
    eax = e.r32(esi + 0x4u);
    eax = ecx + eax * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ecx = e.sr32(esp + 0x8u);
    if (zf) goto L_b73c92;
    e.w32(eax, ecx);
L_b73c92:;
    e.w32(esi + 0x4u, (u32)(e.r32(esi + 0x4u) + 0x1u));
    ecx = (u32)(ecx + 0x4u);
    esi = e.sr32(esp); esp += 4;
    e.sw32(esp + 0x4u, ecx);
    { const u32 A[] = {e.sr32(esp + 4)}; e.ret_esp(esp + 8u); return e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); }   // jmp 
}

// 0xb748e0 BSP_NativeGeneratedModel_Render: 175 lenh exe, ret 0x10
template <int PC, class E> CallRet l_b748e0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x34u);
    eax = e.sr32(esp + 0x38u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.r32(eax + 0x8u);
    eax = e.r32(eax + 0xcu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    x0 = X{{e.r32(esi + 0xacu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0xcu, eax);
    if ((cf||zf)) goto L_b74b53;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = 0x2u;
    { u32 A = e.r32(ebp + 0x198u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b749c2;
    { u8 A = e.r8(ebp + 0x5cu), B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b74928;
    ecx = ebp;
    { e.retslot(esp - 4, 0xb74928u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb74928u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_b74928:;
    { u8 A = e.r8(esi + 0x5cu), B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    x0 = X{{e.r32(ebp + 0x120u), 0u, 0u, 0u}};
    e.sw32(esp + 0x24u, x0.u[0]);
    x0 = X{{e.r32(ebp + 0x124u), 0u, 0u, 0u}};
    e.sw32(esp + 0x28u, x0.u[0]);
    x0 = X{{e.r32(ebp + 0x128u), 0u, 0u, 0u}};
    e.sw32(esp + 0x2cu, x0.u[0]);
    if (!zf) goto L_b7495e;
    ecx = esi;
    { e.retslot(esp - 4, 0xb7495eu); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb7495eu, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_b7495e:;
    s0 = ld(e.rf(esi + 0x120u));
    ecx = esp + 0x30u;
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(esi + 0x124u));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(esi + 0x128u));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x28u)));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x2cu)));
    e.swf(esp + 0x38u, st32(s0));
    { e.retslot(esp - 4, 0xb749a9u); CallRet r = e.call(0x419440u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xb749a9u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector3f_Length
    ecx = esi;
    e.swf(esp + 0xcu, st32(s0));
    { e.retslot(esp - 4, 0xb749b4u); CallRet r = e.call(0xb6dcb0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xb749b4u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Node_GetBoundsScalar
    s1 = ld(e.srf(esp + 0xcu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_b74b52;
L_b749c2:;
    ebx = e.sr32(esp + 0x50u);
    ecx = ebx;
    ecx = (u32)(ecx & 0x555u);
    { u32 A = ecx, B = (u32)(0x555u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ebx;
    if (zf) goto L_b749f5;
    { u8 A = e.r8(esi + 0x138u), B = (u8)(0x3u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b749f5;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x48u);
    ecx = esi;
    { e.retslot(esp - 4, 0xb749ebu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb749ebu, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb749f3u); CallRet r = e.call(0xb71530u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb749f3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeCamera_ClassifySphere
    edi = eax;
L_b749f5:;
    { u32 A = edi, B = (u32)(0xaaau); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b74b02;
    x0 = X{{e.sr32(esp + 0x4cu), 0u, 0u, 0u}};
    ecx = esi;
    e.sw32(esp + 0x10u, x0.u[0]);
    { e.retslot(esp - 4, 0xb74a14u); CallRet r = e.call(0xb6d810u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb74a14u, 0); eax = r.eax; edx = r.edx; }   // BSP_Node_GetNotificationContext
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b74ab6;
    ebx = e.sr32(esp + 0x14u);
    ecx = ebx;
    { e.retslot(esp - 4, 0xb74a27u); CallRet r = e.call(0xb70490u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb74a27u, 0); eax = r.eax; edx = r.edx; }   // BSP_Camera_GetViewProjectionMatrix
    edx = e.r32(esi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x48u);
    ecx = esp + 0x38u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { e.retslot(esp - 4, 0xb74a36u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb74a36u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb74a3du); CallRet r = e.call(0x7c1180u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb74a3du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Sphere_TransformAffine
    s0 = ld(e.srf(esp + 0x40u));
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.sw64f(esp + 0x1cu, s0);
    e.sw32(esp + 0x10u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x18u, x0.u[0]);
    x0 = X{{e.r32(0xd7a238u), 0u, 0u, 0u}};
    edx = esp + 0x14u;
    ecx = esp + 0x3cu;
    e.sw32(esp + 0x14u, x0.u[0]);
    { e.retslot(esp - 4, 0xb74a77u); CallRet r = e.call(0x415550u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xb74a77u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_MaxFloatByRef
    s0 = xdiv<PC>(e.sr64f(esp + 0x1cu), s0);
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(ebx + 0x4cu));
    ecx = e.sr32(esp + 0x18u);
    ecx = (u32)(ecx & 0x7fffffffu);
    e.sw32(esp + 0x18u, ecx);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x18u)));
    s1 = 1.0;
    ecx = esp + 0x18u;
    s0 = xsub<PC>(s1, s0);
    e.swf(esp + 0x18u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb74aaeu); CallRet r = e.call(0x4155b0u, ecx, A, 1, RET_ST0, edx); e.popchk(0xb74aaeu, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Float_ClampByPointer
    ebx = e.sr32(esp + 0x54u);
    e.swf(esp + 0x10u, st32(s0));
L_b74ab6:;
    eax = e.r32(esi);
    s0 = ld(e.srf(esp + 0x10u));
    edx = e.r32(eax + 0x58u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb74ac8u); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); e.popchk(0xb74ac8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b74b02;
    ecx = e.r32(esi + 0x180u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b74b02;
    s0 = ld(e.rf(esi + 0xacu));
    eax = e.sr32(esp + 0x48u);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x50u)));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x60u, st32(s0));
    s0 = ld(e.srf(esp + 0x60u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.swf(esp, st32(s0));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0xb74b02u); CallRet r = e.call(0xb72f80u, ecx, A, 5, RET_EAX, edx); e.popchk(0xb74b02u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_NativeMesh_CreateRenderEntries
L_b74b02:;
    edi = e.r32(esi + 0x34u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b74b51;
L_b74b10:;
    ecx = e.r32(edi + 0x48u);
    { u32 A = e.r32(ebp + 0x19cu), B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b74b4a;
    s0 = ld(e.rf(esi + 0xacu));
    edx = e.r32(edi);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x50u)));
    eax = e.sr32(esp + 0x48u);
    edx = e.r32(edx + 0x20u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x58u, st32(s0));
    esp = (u32)(esp - 0x8u);
    s0 = ld(e.srf(esp + 0x60u));
    ecx = edi;
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x58u));
    e.swf(esp, st32(s0));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb74b4au); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); e.popchk(0xb74b4au, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
L_b74b4a:;
    edi = e.r32(edi + 0x3cu);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b74b10; }
L_b74b51:;
    edi = e.sr32(esp); esp += 4;
L_b74b52:;
    ebx = e.sr32(esp); esp += 4;
L_b74b53:;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x34u);
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0xb7aab0 BSP_Light_GetShadowMapOwner: 2 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b7aab0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(ecx + 0x174u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb857f0 BSP_DrawSection_Construct: 27 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b857f0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xce4970u), 0u, 0u, 0u}};
    eax = ecx;
    ecx = 0u;
    e.w32(eax, 0xceb130u);
    e.w32(eax, 0xd63194u);
    e.w32(eax + 0x20u, ecx);
    edx = 0x1u;
    e.w32(eax + 0x4u, edx);
    e.w32(eax + 0x24u, x0.u[0]);
    e.w32(eax + 0x28u, x0.u[0]);
    e.w32(eax + 0x2cu, x0.u[0]);
    e.w32(eax + 0x30u, x1.u[0]);
    e.w32(eax + 0x34u, x0.u[0]);
    e.w32(eax + 0x38u, ecx);
    e.w32(eax + 0x4cu, ecx);
    e.w32(eax + 0x50u, ecx);
    e.w32(eax + 0x54u, ecx);
    e.w8(eax + 0x58u, (u8)edx);
    e.w32(eax + 0x5cu, ecx);
    e.w32(eax + 0x8u, 0x4u);
    e.w32(eax + 0xcu, ecx);
    e.w32(eax + 0x10u, ecx);
    e.w32(eax + 0x14u, ecx);
    e.w32(eax + 0x18u, ecx);
    e.w32(eax + 0x1cu, ecx);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb85b80 BSP_DrawSection_AppendVertexStream: 13 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b85b80(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0xcu);
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb85b92u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xb85b92u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.r32(esi + 0x4cu);
    e.w32(esi + ecx * 4 + 0x3cu, edi);
    e.w32(esi + 0x4cu, (u32)(e.r32(esi + 0x4cu) + 0x1u));
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb864c0 BSP_DrawSection_SetMaterial: 24 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b864c0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.sr32(esp + 0x4u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(ecx + 0x20u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b864f7;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(ecx + 0x20u, eax);
    if (zf) goto L_b864dd;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb864ddu); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xb864ddu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b864dd:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b864f7;
    eax = esi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb864ebu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb864ebu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b864f7;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0xb864f7u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb864f7u, 0); eax = r.eax; edx = r.edx; }   // 
L_b864f7:;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb86650 BSP_DrawSection_SetVertexLayout: 24 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b86650(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.sr32(esp + 0x4u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(ecx + 0x50u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b86687;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(ecx + 0x50u, eax);
    if (zf) goto L_b8666d;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb8666du); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xb8666du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b8666d:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b86687;
    eax = esi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb8667bu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb8667bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b86687;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0xb86687u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb86687u, 0); eax = r.eax; edx = r.edx; }   // 
L_b86687:;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

}  // namespace rl
