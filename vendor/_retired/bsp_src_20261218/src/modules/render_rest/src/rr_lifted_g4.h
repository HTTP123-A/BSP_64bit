#pragma once
// SINH TU DONG boi tools\fxlift.py - khong sua tay
#include "rr_lift.h"
namespace rr {

// 0xb55550 BSP_RenderBatch_ExecuteEntries: 28 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b55550(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    ecx = e.r32(0xf8d394u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x2cu);
    { e.retslot(esp - 4, 0xb55560u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb55560u, 0); eax = r.eax; edx = r.edx; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b55592;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = 0u;
    e.w32(0x108fbf4u, esi);
    { u32 A = e.r32(edi + 0x10u), B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b55591;
L_b55572:;
    eax = e.r32(edi + 0xcu);
    eax = e.r32(eax + esi * 4);
    ecx = e.r32(eax + 0x4u);
    edx = e.r32(ecx + 0x20u);
    ecx = e.r32(edx + 0x7cu);
    edx = e.r32(ecx);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x14u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb55589u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xb55589u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    esi = (u32)(esi + 0x1u);
    { u32 A = esi, B = (u32)(e.r32(edi + 0x10u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b55572; }
L_b55591:;
    esi = e.sr32(esp); esp += 4;
L_b55592:;
    edi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb6d990 BSP_Node_RenderChildren: 36 lenh exe, ret 0x10
template <int PC, class E> CallRet l_b6d990(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    x0 = X{{e.r32(edi + 0xacu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_b6d9f5;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(edi + 0x34u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b6d9f4;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0x1cu);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0x14u);
    goto L_b6d9c0;
L_b6d9c0:;
    s0 = ld(e.srf(esp + 0x1cu));
    eax = e.r32(esi);
    s0 = xmul<PC>(s0, ld(e.rf(edi + 0xacu)));
    edx = e.r32(eax + 0x20u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x2cu, st32(s0));
    ecx = esi;
    s0 = ld(e.srf(esp + 0x2cu));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp, st32(s0));
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb6d9ebu); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); e.popchk(0xb6d9ebu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    esi = e.r32(esi + 0x3cu);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b6d9c0; }
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
L_b6d9f4:;
    esi = e.sr32(esp); esp += 4;
L_b6d9f5:;
    edi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0xb48cf0 BSP_D3D9LogicalVertexStream_GetBuffer: 4 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b48cf0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    ecx = e.r32(ecx + 0x58u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x1cu);
    { e.ret_esp(esp + 4u); return e.call(edx, ecx, nullptr, 0, RET_EAX, edx); }   // jmp 
}

// 0xb51df0 BSP_RenderBatch_PrepareSort: 96 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b51df0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x10u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x1cu);
    esi = ecx;
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xfu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x18u, esi);
    e.sw8(esp + 0x17u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb51e14u); CallRet r = e.call(0x4c11f0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb51e14u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderCommandQueue_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb51e1bu); CallRet r = e.call(0xb1cb30u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb51e1bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_RenderCommandQueue_GetBatchSortConfiguration
    { u8 A = e.sr8(esp + 0xbu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b51f04;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b51ee6;
    { u32 A = e.r32(esi + 0x10u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b51ed4;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
L_b51e40:;
    edx = e.r32(esi + 0xcu);
    esi = e.r32(edx + edi * 4);
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(eax + 0x20u);
    { u16 A = e.r16(ecx + 0x34u), B = (u16)(0x0u); u16 R = (u16)(A - B); zf = R == 0; sf = ((R >> 15) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 15) & 1) != 0; (void)R; }
    ebx = e.r32(ecx + 0x7cu);
    eax = e.r32(ebx + 0xb0u);
    edx = (u32)((i32)eax >> 31);
    e.sw32(esp + 0x1cu, edx);
    if ((zf||sf!=of)) goto L_b51e6d;
    ecx = e.r32(ecx + 0x10u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b51e6d;
    ecx = e.r32(ecx + 0x20u);
    goto L_b51e6f;
L_b51e6d:;
    ecx = 0u;
L_b51e6f:;
    eax = (u32)(eax & 0x3fu);
    edx = 0x1000u;
    { u64 P = (u64)eax * (u32)(edx); eax = (u32)P; edx = (u32)(P >> 32); cf = of = edx != 0; }
    ecx = (u32)(ecx & 0xfffu);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ebp = 0u;
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A + B); cf = R < A; ecx = R; (void)R; }
    { u32 V = 0x100u; esp -= 4; e.sw32(esp, V); }
    ebp = (u32)(ebp + edx + (cf ? 1u : 0u));
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb51e93u); CallRet r = e.call(0xbf7df0u, ecx, A, 4, RET_EAX, edx); e.popchk(0xb51e93u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    ecx = (u32)e.r8(ebx + 0xc0u);
    ebx = 0u;
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A + B); cf = R < A; eax = R; (void)R; }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + ebx + (cf ? 1u : 0u));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb51eaau); CallRet r = e.call(0xbf7df0u, ecx, A, 4, RET_EAX, edx); e.popchk(0xb51eaau, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    ebx = eax;
    s0 = ld(e.rf(esi + 0x14u));
    ebp = edx;
    { const u64 Q = (u64)ftol64_x87(s0); eax = (u32)Q; edx = (u32)(Q >> 32); }
    edx = 0u;
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A + B); cf = R < A; ebx = R; (void)R; }
    ebp = (u32)(ebp + edx + (cf ? 1u : 0u));
    e.w32(esi + 0x20u, ebx);
    e.w32(esi + 0x24u, ebp);
    esi = e.sr32(esp + 0x14u);
    edi = (u32)(edi + 0x1u);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x10u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b51e40; }
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
L_b51ed4:;
    eax = e.r32(esi + 0xcu);
    edx = e.r32(esi + 0x10u);
    edx = eax + edx * 4;
    ecx = eax;
    { u32 V = 0xb51b00u; esp -= 4; e.sw32(esp, V); }
    goto L_b51ef7;
L_b51ee6:;
    ecx = e.r32(esi + 0x10u);
    edx = e.r32(esi + 0xcu);
    edx = edx + ecx * 4;
    ecx = e.r32(esi + 0xcu);
    { u32 V = 0xb51ab0u; esp -= 4; e.sw32(esp, V); }
L_b51ef7:;
    eax = edx;
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb51f04u); CallRet r = e.call(0xb1dce0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb51f04u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_RenderEntries_SortIntrospective
L_b51f04:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb51ab0 BSP_RenderEntry_LessSignedMaterialThenFloatDescending: 28 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b51ab0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(ecx + 0x4u);
    eax = e.r32(eax + 0x20u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(eax + 0x7cu);
    eax = e.r32(edx + 0x4u);
    eax = e.r32(eax + 0x20u);
    eax = e.r32(eax + 0x7cu);
    eax = e.r32(eax + 0xb0u);
    esi = e.r32(esi + 0xb0u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b51aea;
    s0 = ld(e.rf(edx + 0x14u));
    s1 = ld(e.rf(ecx + 0x14u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_b51ae6;
    eax = 0x1u;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_b51ae6:;
    eax = 0u;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_b51aea:;
    ecx = 0u;
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    ecx = (ecx & 0xFFFFFF00u) | (u8)(((sf!=of)) ? 1 : 0);
    eax = (eax & 0xFFFFFF00u) | (u8)((u8)ecx);
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb51b00 BSP_RenderEntry_LessUnsignedKey64: 11 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b51b00(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(ecx + 0x24u);
    { u32 A = eax, B = (u32)(e.r32(edx + 0x24u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) goto L_b51b18;
    if (cf) goto L_b51b12;
    ecx = e.r32(ecx + 0x20u);
    { u32 A = ecx, B = (u32)(e.r32(edx + 0x20u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_b51b18;
L_b51b12:;
    eax = 0x1u;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_b51b18:;
    eax = 0u;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb51a20 BSP_RenderEntry_Initialize: 46 lenh exe, ret 0x20
template <int PC, class E> CallRet l_b51a20(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    x0 = X{{e.sr32(esp + 0x4u), 0u, 0u, 0u}};
    eax = e.sr32(esp + 0xcu);
    edx = e.sr32(esp + 0x20u);
    esp = (u32)(esp - 0xcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0x18u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ecx = e.sr32(esp + 0x28u);
    e.w32(esi, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x2cu), 0u, 0u, 0u}};
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x28u);
    e.w32(esi + 0x18u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x34u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.w32(esi + 0x4u, ebx);
    e.w32(esi + 0x8u, eax);
    e.w32(esi + 0xcu, edi);
    e.w32(esi + 0x10u, ecx);
    e.w32(esi + 0x1cu, edx);
    if ((cf||zf)) goto L_b51a7d;
    edi = e.sr32(esp); esp += 4;
    e.w32(esi + 0x14u, x0.u[0]);
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 36u); return CallRet{eax, 0.0, edx};
L_b51a7d:;
    { e.retslot(esp - 4, 0xb51a82u); CallRet r = e.call(0xb6fcb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb51a82u, 0); eax = r.eax; edx = r.edx; }   // BSP_Camera_GetViewMatrix
    edx = e.r32(edi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x48u);
    ecx = edi;
    { e.retslot(esp - 4, 0xb51a91u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb51a91u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb51a98u); CallRet r = e.call(0x4142e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb51a98u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector3f_TransformAffinePoint
    s0 = ld(e.rf(ebx + 0x34u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x14u)));
    edi = e.sr32(esp); esp += 4;
    e.wf(esi + 0x14u, st32(s0));
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 36u); return CallRet{eax, 0.0, edx};
}

// 0xb48dc0 BSP_D3D9LogicalIndexStream_GetBuffer: 4 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b48dc0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    ecx = e.r32(ecx + 0x8u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x1cu);
    { e.ret_esp(esp + 4u); return e.call(edx, ecx, nullptr, 0, RET_EAX, edx); }   // jmp 
}

// 0xb49980 BSP_LogicalVertexStream_Lock: 81 lenh exe, ret 0xc
template <int PC, class E> CallRet l_b49980(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbf798u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x8u);
    { u8 A = e.r8(0x108d6dcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    if (zf) goto L_b499bc;
    edi = e.r32(0xf8d394u);
    ecx = edi;
    e.sw32(esp + 0xcu, edi);
    { e.retslot(esp - 4, 0xb499b6u); CallRet r = e.call(0xb33ad0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb499b6u, 0); eax = r.eax; edx = r.edx; }   // BSP_Renderer_EnterOptionalGuard
    e.sw8(esp + 0x8u, (u8)eax);
    goto L_b499c0;
L_b499bc:;
    edi = e.sr32(esp + 0xcu);
L_b499c0:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(esi + 0x60u);
    eax = (u32)(eax & 0xf000u);
    { u32 A = eax, B = (u32)(0x1000u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0x0u);
    if (!zf) goto L_b49a02;
    ecx = e.r32(esi + 0x58u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b49a02;
    edx = e.sr32(esp + 0x28u);
    eax = e.r32(esi + 0x68u);
    ebp = esi + 0x5cu;
    e.w32(esi + 0x64u, edx);
    eax = e.r32(eax + 0xccu);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = eax;
    ebp = ebp * e.sr32(esp + 0x34u);
    eax = eax * edx;
    goto L_b49a37;
L_b49a02:;
    ecx = e.r32(esi + 0x58u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b49a45;
    eax = e.r32(esi + 0x68u);
    edx = e.r32(eax + 0xccu);
    eax = edx;
    eax = eax * e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b49a23;
    eax = e.r32(esi + 0x64u);
    eax = eax * edx;
L_b49a23:;
    ebp = e.sr32(esp + 0x30u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp + 0x2cu;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.r32(esi + 0x70u);
    ebp = (u32)(ebp + e.sr32(esp + 0x34u));
    ebp = ebp * edx;
L_b49a37:;
    ebx = e.r32(ecx);
    edx = e.r32(ebx + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0xb49a42u); CallRet r = e.call(edx, ecx, A, 5, RET_EAX, edx); e.popchk(0xb49a42u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // 
    e.w32(esi + 0x8u, eax);
L_b49a45:;
    { u8 A = e.r8(0x108d6dcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    esi = e.r32(esi + 0x8u);
    ebp = e.sr32(esp); esp += 4;
    e.sw32(esp + 0x1cu, 0xffffffffu);
    ebx = e.sr32(esp); esp += 4;
    if (zf) goto L_b49a67;
    eax = e.sr32(esp + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb49a67u); CallRet r = e.call(0xb33b00u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb49a67u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Renderer_LeaveOptionalGuard
L_b49a67:;
    ecx = e.sr32(esp + 0x10u);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0xb4ba00 BSP_D3D9VertexBuffer_Lock: 58 lenh exe, ret 0x14
template <int PC, class E> CallRet l_b4ba00(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0xcu);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0x1cu);
    eax = (u32)(eax + ebx);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x18u)); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b4ba18;
    { e.retslot(esp - 4, 0xb4ba18u); CallRet r = e.call(0x4c14c0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4ba18u, 0); eax = r.eax; edx = r.edx; }   // BSP_DiagnosticSink_GetOrCreate
L_b4ba18:;
    { u8 A = e.sr8(esp + 0x20u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x18u, 0x0u);
    edi = 0x800u;
    if (zf) goto L_b4ba32;
    edi = 0x810u;
L_b4ba32:;
    { u32 A = e.r32(esi + 0x14u), B = (u32)(0x1000u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b4ba58;
    { u32 A = e.r32(esi + 0x1cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = 0x1000u;
    if (!zf) goto L_b4ba4b;
    edi = 0x2000u;
L_b4ba4b:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b4ba54;
    { e.retslot(esp - 4, 0xb4ba54u); CallRet r = e.call(0x4c14c0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4ba54u, 0); eax = r.eax; edx = r.edx; }   // BSP_DiagnosticSink_GetOrCreate
L_b4ba54:;
    e.w32(esi + 0x24u, (u32)(e.r32(esi + 0x24u) + 0x1u));
L_b4ba58:;
    eax = e.r32(esi + 0x28u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x14u);
    if (zf) goto L_b4ba7e;
    ecx = e.r32(eax);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.r32(esi + 0x1cu);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + ebx);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(ecx + 0x2cu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0xb4ba78u); CallRet r = e.call(eax, ecx, A, 5, RET_EAX, edx); e.popchk(0xb4ba78u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // 
    eax = e.sr32(esp + 0x18u);
    goto L_b4ba8a;
L_b4ba7e:;
    eax = 0xf8d4b8u;
    e.w32(esi + 0x1cu, 0x0u);
L_b4ba8a:;
    ecx = e.r32(esi + 0x1cu);
    edx = e.sr32(esp + 0x20u);
    e.w32(edx, ecx);
    { u32 A = e.r32(esi + 0x14u), B = (u32)(0x1000u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(esp); esp += 4;
    if (zf) goto L_b4baa2;
    ebp = (u32)(ebp + ebx);
    e.w32(esi + 0x1cu, (u32)(e.r32(esi + 0x1cu) + ebp));
L_b4baa2:;
    e.w32(esi + 0x20u, (u32)(e.r32(esi + 0x20u) + 0x1u));
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
}

// 0xb47c90 BSP_VertexDeclaration_HasSemantic: 32 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b47c90(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    edx = e.r32(ecx + 0x10u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = 0u;
    eax = 0u;
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    if ((zf||sf!=of)) goto L_b47cc5;
    ecx = e.r32(ecx + 0xcu);
    edi = e.sr32(esp + 0x14u);
    ebx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0xcu);
L_b47cb0:;
    { u32 A = e.r32(ecx), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b47cbb;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b47ccd;
    esi = (u32)(esi + 0x1u);
L_b47cbb:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x14u);
    { u32 A = eax, B = (u32)(edx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b47cb0; }
L_b47cc5:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
L_b47ccd:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb51cb0 BSP_RenderBatch_AppendEntry: 22 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b51cb0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(ecx + 0x14u);
    { u32 A = e.r32(ecx + 0x10u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx + 0xcu;
    if (!zf) goto L_b51cd2;
    eax = (u32)(eax + eax);
    { u32 A = eax, B = (u32)(0x100u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_b51cca;
    eax = 0x100u;
L_b51cca:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb51cd2u); CallRet r = e.call(0xb51b50u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb51cd2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RenderBatch_ReserveEntryPointers
L_b51cd2:;
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(esi);
    eax = ecx + eax * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b51ce4;
    edx = e.sr32(esp + 0x8u);
    e.w32(eax, edx);
L_b51ce4:;
    e.w32(esi + 0x4u, (u32)(e.r32(esi + 0x4u) + 0x1u));
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb4ae80 BSP_VertexStreamSlabPool_Allocate: 111 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b4ae80(E& e, u32 ecx, u32 edx, u32 esp) {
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
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4ae90u); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb4ae90u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(ebx + 0x18u, (u32)(e.r32(ebx + 0x18u) + 0x1u));
    ebp = (u32)(ebp | 0xffffffffu);
    { u32 A = e.r32(esi + 0x34u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b4af32;
    eax = e.r32(esi + 0x2cu);
    { u32 V = 0xf44u; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x34u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4aeb0u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4aeb0u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b4aec6;
    ecx = e.r32(esi + 0x34u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4aec2u); CallRet r = e.call(0xb48eb0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4aec2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_VertexStreamSlab_Initialize
    ebp = eax;
    goto L_b4aec8;
L_b4aec6:;
    ebp = 0u;
L_b4aec8:;
    eax = e.r32(esi + 0x30u);
    { u32 A = e.r32(esi + 0x2cu), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b4af1c;
    eax = eax + eax + 0x2u;
    edx = eax * 4;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x30u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4aee4u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4aee4u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0x2cu), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_b4af09;
    ecx = edi;
L_b4aef2:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b4aefe;
    edx = e.r32(esi + 0x28u);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_b4aefe:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b4aef2; }
L_b4af09:;
    eax = e.r32(esi + 0x28u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b4af19;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4af16u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4af16u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_b4af19:;
    e.w32(esi + 0x28u, edi);
L_b4af1c:;
    eax = e.r32(esi + 0x2cu);
    ecx = e.r32(esi + 0x28u);
    eax = ecx + eax * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b4af2b;
    e.w32(eax, ebp);
L_b4af2b:;
    e.w32(esi + 0x2cu, (u32)(e.r32(esi + 0x2cu) + 0x1u));
    ebp = (u32)(ebp | 0xffffffffu);
L_b4af32:;
    edx = e.r32(esi + 0x34u);
    eax = e.r32(esi + 0x28u);
    eax = e.r32(eax + edx * 4);
    e.w16(eax + 0xf40u, (u16)(e.r16(eax + 0xf40u) + 0xffffu));
    ecx = (u32)e.r16(eax + 0xf40u);
    edx = (u32)(u16)ecx;
    edx = (u32)e.r16(eax + edx * 2 + 0xf00u);
    edi = edx;
    { u32 A = edi; u32 R = A << 4; edi = R; }
    edi = (u32)(edi - edx);
    { u16 A = (u16)ecx, B = (u16)((u16)ecx); u16 R = (u16)(A & B); zf = R == 0; (void)R; }
    edi = eax + edi * 8;
    if (!zf) goto L_b4afab;
    eax = e.r32(esi + 0x34u);
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.w32(esi + 0x34u, ebp);
    if (!cf) goto L_b4afab;
    ecx = e.r32(esi + 0x28u);
    ecx = ecx + eax * 4;
L_b4af80:;
    edx = e.r32(ecx);
    { u16 A = e.r16(edx + 0xf40u), B = (u16)(0x0u); u16 R = (u16)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b4afa8;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b4af80; }
    e.w32(ebx + 0x18u, (u32)(e.r32(ebx + 0x18u) + ebp));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4afa1u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb4afa1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = edi;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_b4afa8:;
    e.w32(esi + 0x34u, eax);
L_b4afab:;
    e.w32(ebx + 0x18u, (u32)(e.r32(ebx + 0x18u) + ebp));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4afb5u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb4afb5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = edi;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb4bc00 BSP_D3D9LogicalVertexStream_Construct: 228 lenh exe, ret 0xc
template <int PC, class E> CallRet l_b4bc00(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbf9b0u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x10u);
    eax = e.sr32(esp + 0x24u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x10u, esi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4bc2au); CallRet r = e.call(0xb61e20u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4bc2au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LogicalVertexStreamBase_Construct
    edi = 0u;
    e.w32(esi, 0xd61d6cu);
    e.w32(esi + 0x58u, edi);
    e.w32(esi + 0x68u, edi);
    e.w32(esi + 0x6cu, edi);
    e.w32(esi + 0x70u, edi);
    { u8 A = e.r8(0x108d6dcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, edi);
    if (zf) goto L_b4bc5e;
    ecx = e.r32(0xf8d394u);
    e.sw32(esp + 0x14u, ecx);
    { e.retslot(esp - 4, 0xb4bc5au); CallRet r = e.call(0xb33ad0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4bc5au, 0); eax = r.eax; edx = r.edx; }   // BSP_Renderer_EnterOptionalGuard
    e.sw8(esp + 0x10u, (u8)eax);
L_b4bc5e:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0x34u);
    eax = ebx;
    eax = (u32)(eax & 0xfu);
    { u32 A = eax, B = (u32)(0x3u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw8(esp + 0x24u, 0x1u);
    ecx = ebx;
    if (!(cf||zf)) goto L_b4bca3;
    switch (e.r32(eax * 4 + 0xb4bef8u)) { case 0xb4bc7bu: goto L_b4bc7b; case 0xb4bc87u: goto L_b4bc87; case 0xb4bc91u: goto L_b4bc91; case 0xb4bc9bu: goto L_b4bc9b; default: return e.trap(0xb4bc74u); }
L_b4bc7b:;
    e.sw32(esp + 0xcu, edi);
    ecx = (u32)(ecx | 0x10000u);
    goto L_b4bca3;
L_b4bc87:;
    e.sw32(esp + 0xcu, 0x1u);
    goto L_b4bca3;
L_b4bc91:;
    e.sw32(esp + 0xcu, 0x2u);
    goto L_b4bca3;
L_b4bc9b:;
    e.sw32(esp + 0xcu, 0x3u);
L_b4bca3:;
    { u8 A = (u8)ecx, B = (u8)(0x10u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b4bcad;
    edi = 0x1u;
L_b4bcad:;
    eax = ecx;
    eax = (u32)(eax & 0xf00u);
    { u32 A = eax, B = (u32)(0x300u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) goto L_b4bcdd;
    if (zf) goto L_b4bcd8;
    { u32 A = eax, B = (u32)(0x100u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4bcd3;
    { u32 A = eax, B = (u32)(0x200u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b4bcf9;
    edi = (u32)(edi | 0x4000u);
    goto L_b4bcf9;
L_b4bcd3:;
    edi = (u32)(edi | 0x2u);
    goto L_b4bcf9;
L_b4bcd8:;
    edi = (u32)(edi | 0x40u);
    goto L_b4bcf9;
L_b4bcdd:;
    { u32 A = eax, B = (u32)(0x400u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4bcf3;
    { u32 A = eax, B = (u32)(0x500u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b4bcf9;
    edi = (u32)(edi | 0x80u);
    goto L_b4bcf9;
L_b4bcf3:;
    edi = (u32)(edi | 0x100u);
L_b4bcf9:;
    edx = ecx;
    edx = (u32)(edx & 0xf000u);
    { u32 A = edx, B = (u32)(0x1000u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b4bd0f;
    edi = (u32)(edi | 0x200u);
L_b4bd0f:;
    ecx = (u32)(ecx & 0xf0000u);
    { u32 A = ecx, B = (u32)(0x10000u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b4bd20;
    edi = (u32)(edi | 0x8u);
L_b4bd20:;
    ecx = e.r32(0xf8d394u);
    eax = ebx;
    eax = (u32)(eax & 0xf000u);
    { u32 A = eax, B = (u32)(0x1000u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0x30u);
    if (!zf) goto L_b4bd8e;
    { e.retslot(esp - 4, 0xb4bd3eu); CallRet r = e.call(0xb1feb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4bd3eu, 0); edx = r.edx; eax = r.eax; }   // BSP_D3D9Renderer_GetSharedVertexBuffer
    e.w32(esi + 0x58u, eax);
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4bd4bu); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xb4bd4bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edi = e.r32(0xf8d394u);
    edi = (u32)(edi + 0x19f4u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4bd5eu); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb4bd5eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(edi + 0x18u, (u32)(e.r32(edi + 0x18u) + 0x1u));
    ecx = e.r32(esi + 0x58u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4bd6bu); CallRet r = e.call(0xb4b1e0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4bd6bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PhysicalBuffer_RegisterLogicalStream
    eax = e.r32(0xf8d394u);
    eax = (u32)(eax + 0x19f4u);
    edi = (u32)(edi | 0xffffffffu);
    e.w32(eax + 0x18u, (u32)(e.r32(eax + 0x18u) + edi));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4bd82u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb4bd82u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0x5cu, edi);
    edi = e.sr32(esp + 0x34u);
    goto L_b4be8b;
L_b4bd8e:;
    e.sw32(esp + 0x30u, 0x0u);
    { e.retslot(esp - 4, 0xb4bd9bu); CallRet r = e.call(0xb1fef0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4bd9bu, 0); edx = r.edx; eax = r.eax; }   // BSP_D3D9Renderer_GetDevice
    ecx = e.sr32(esp + 0x34u);
    ecx = e.r32(ecx + 0xccu);
    edx = e.r32(eax);
    ecx = ecx * ebp;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ebx = esp + 0x34u;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0x18u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x68u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0xb4bdc1u); CallRet r = e.call(eax, ecx, A, 7, RET_EAX, edx); e.popchk(0xb4bdc1u, 7); eax = r.eax; edx = r.edx; esp += 28; }   // 
    { u32 A = e.sr32(esp + 0x30u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b4be14;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4be14;
    { u32 A = eax, B = (u32)(0x8876017cu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4be14;
    { u32 A = eax, B = (u32)(0x8007000eu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4be14;
    ecx = e.r32(0xf8d394u);
    { e.retslot(esp - 4, 0xb4bde4u); CallRet r = e.call(0xb29670u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4bde4u, 0); eax = r.eax; edx = r.edx; }   // BSP_D3D9Renderer_RecreateDevice
    ecx = e.r32(0xf8d394u);
    { e.retslot(esp - 4, 0xb4bdefu); CallRet r = e.call(0xb1fef0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4bdefu, 0); edx = r.edx; eax = r.eax; }   // BSP_D3D9Renderer_GetDevice
    ecx = e.sr32(esp + 0x34u);
    ecx = e.r32(ecx + 0xccu);
    edx = e.r32(eax);
    ecx = ecx * ebp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = esp + 0x34u;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0x18u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x68u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0xb4be14u); CallRet r = e.call(eax, ecx, A, 7, RET_EAX, edx); e.popchk(0xb4be14u, 7); eax = r.eax; edx = r.edx; esp += 28; }   // 
L_b4be14:;
    { u32 V = 0x2cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4be1bu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4be1bu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4be52;
    e.w32(eax, 0xceb130u);
    e.w32(eax + 0x4u, 0x1u);
    e.w32(eax + 0x8u, ebx);
    e.w32(eax + 0xcu, ebx);
    e.w32(eax + 0x10u, ebx);
    e.w32(eax, 0xd61e34u);
    e.w32(eax + 0x14u, ebx);
    e.w32(eax + 0x18u, ebx);
    e.w32(eax + 0x1cu, ebx);
    e.w32(eax + 0x20u, ebx);
    e.w32(eax + 0x28u, ebx);
    e.w32(eax + 0x24u, ebx);
    goto L_b4be54;
L_b4be52:;
    eax = 0u;
L_b4be54:;
    edi = e.sr32(esp + 0x34u);
    ebx = e.sr32(esp + 0x38u);
    e.w32(esi + 0x58u, eax);
    edx = e.r32(edi + 0xccu);
    edx = edx * ebp;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(esp + 0x34u);
    ecx = eax;
    eax = e.r32(eax);
    eax = e.r32(eax + 0x14u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4be78u); CallRet r = e.call(eax, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4be78u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    eax = e.sr32(esp + 0x30u);
    ecx = e.r32(eax);
    edx = e.r32(ecx + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4be84u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4be84u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0x5cu, 0x0u);
L_b4be8b:;
    e.w32(esi + 0x64u, ebp);
    e.w32(esi + 0x60u, ebx);
    ebx = e.r32(esi + 0x68u);
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp); esp += 4;
    if (zf) goto L_b4bec4;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x68u, edi);
    if (zf) goto L_b4beaa;
    edi = (u32)(edi + 0x4u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4beaau); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xb4beaau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b4beaa:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b4bec4;
    eax = ebx + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4beb8u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb4beb8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b4bec4;
    edx = e.r32(ebx);
    eax = e.r32(edx);
    ecx = ebx;
    { e.retslot(esp - 4, 0xb4bec4u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4bec4u, 0); eax = r.eax; edx = r.edx; }   // 
L_b4bec4:;
    { u8 A = e.r8(0x108d6dcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24u, 0x0u);
    ebx = e.sr32(esp); esp += 4;
    if (zf) goto L_b4bee1;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x18u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4bee1u); CallRet r = e.call(0xb33b00u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4bee1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Renderer_LeaveOptionalGuard
L_b4bee1:;
    ecx = e.sr32(esp + 0x18u);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x1cu);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0xb3cda0 BSP_D3D9Surface_StretchFrom: 45 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b3cda0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x14u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0x2cu);
    edx = esp + 0x4u;
    e.sw32(esp + 0x4u, 0x0u);
    ecx = e.r32(eax);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(ecx + 0xcu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb3cdbeu); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); e.popchk(0xb3cdbeu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    edx = e.r32(esi);
    eax = e.r32(edx + 0x1cu);
    ecx = esi;
    e.sw32(esp + 0x8u, 0x0u);
    e.sw32(esp + 0xcu, 0x0u);
    { e.retslot(esp - 4, 0xb3cdd7u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb3cdd7u, 0); eax = r.eax; edx = r.edx; }   // 
    edx = e.r32(esi);
    e.sw32(esp + 0x10u, eax);
    eax = e.r32(edx + 0x20u);
    ecx = esi;
    { e.retslot(esp - 4, 0xb3cde4u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb3cde4u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.r32(esi + 0x2cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(esp + 0x28u);
    edx = e.r32(edx + 0x2cu);
    e.sw32(esp + 0x20u, eax);
    eax = e.sr32(esp + 0x10u);
    ecx = e.r32(eax);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(ecx + 0x88u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xb3ce0cu); CallRet r = e.call(eax, ecx, A, 6, RET_EAX, edx); e.popchk(0xb3ce0cu, 6); eax = r.eax; edx = r.edx; esp += 24; }   // 
    eax = e.sr32(esp + 0x4u);
    ecx = e.r32(eax);
    edx = e.r32(ecx + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3ce18u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3ce18u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb4b9d0 BSP_D3D9VertexBuffer_Unlock: 12 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b4b9d0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0x28u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b4b9e6;
    ecx = e.r32(eax);
    edx = e.r32(ecx + 0x30u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4b9e2u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4b9e2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0x20u, (u32)(e.r32(esi + 0x20u) + 0xffffffffu));
L_b4b9e6:;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb404a0 BSP_ShaderConstants_WriteTransposedMatrix: 34 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b404a0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.sr32(esp + 0x4u);
    s0 = ld(e.rf(eax));
    e.wf(ecx, st32(s0));
    s0 = ld(e.rf(eax + 0x10u));
    e.wf(ecx + 0x4u, st32(s0));
    s0 = ld(e.rf(eax + 0x20u));
    e.wf(ecx + 0x8u, st32(s0));
    s0 = ld(e.rf(eax + 0x30u));
    e.wf(ecx + 0xcu, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.wf(ecx + 0x10u, st32(s0));
    s0 = ld(e.rf(eax + 0x14u));
    e.wf(ecx + 0x14u, st32(s0));
    s0 = ld(e.rf(eax + 0x24u));
    e.wf(ecx + 0x18u, st32(s0));
    s0 = ld(e.rf(eax + 0x34u));
    e.wf(ecx + 0x1cu, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(ecx + 0x20u, st32(s0));
    s0 = ld(e.rf(eax + 0x18u));
    e.wf(ecx + 0x24u, st32(s0));
    s0 = ld(e.rf(eax + 0x28u));
    e.wf(ecx + 0x28u, st32(s0));
    s0 = ld(e.rf(eax + 0x38u));
    e.wf(ecx + 0x2cu, st32(s0));
    s0 = ld(e.rf(eax + 0xcu));
    e.wf(ecx + 0x30u, st32(s0));
    s0 = ld(e.rf(eax + 0x1cu));
    e.wf(ecx + 0x34u, st32(s0));
    s0 = ld(e.rf(eax + 0x2cu));
    e.wf(ecx + 0x38u, st32(s0));
    s0 = ld(e.rf(eax + 0x3cu));
    e.wf(ecx + 0x3cu, st32(s0));
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb51c60 BSP_RenderBatch_ResizeEntryPointers: 31 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b51c60(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0xcu);
    esi = ecx;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x8u)); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b51c73;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb51c73u); CallRet r = e.call(0xb51b50u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb51c73u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RenderBatch_ReserveEntryPointers
L_b51c73:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_b51c96;
    ebx = ebx;
L_b51c80:;
    ecx = e.r32(esi);
    ecx = ecx + eax * 4;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b51c8f;
    e.w32(ecx, 0x0u);
L_b51c8f:;
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b51c80; }
L_b51c96:;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_b51ca8;
    eax = (u32)(eax | 0xffffffffu);
    edi = edi;
L_b51ca0:;
    e.w32(esi + 0x4u, (u32)(e.r32(esi + 0x4u) + eax));
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b51ca0; }
L_b51ca8:;
    e.w32(esi + 0x4u, edi);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb4b5d0 BSP_LogicalVertexStream_Destruct: 81 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b4b5d0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbf930u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0xcu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.sw32(esp + 0x4u, esi);
    e.w32(esi, 0xd61d6cu);
    { u8 A = e.r8(0x108d6dcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, 0x0u);
    if (zf) goto L_b4b619;
    ecx = e.r32(0xf8d394u);
    e.sw32(esp + 0xcu, ecx);
    { e.retslot(esp - 4, 0xb4b615u); CallRet r = e.call(0xb33ad0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4b615u, 0); eax = r.eax; edx = r.edx; }   // BSP_Renderer_EnterOptionalGuard
    e.sw8(esp + 0x8u, (u8)eax);
L_b4b619:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(esi + 0x60u);
    eax = (u32)(eax & 0xf000u);
    { u32 A = eax, B = (u32)(0x1000u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1cu, 0x1u);
    if (!zf) goto L_b4b668;
    edi = e.r32(0xf8d394u);
    edi = (u32)(edi + 0x19f4u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4b641u); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb4b641u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(edi + 0x18u, (u32)(e.r32(edi + 0x18u) + 0x1u));
    ecx = e.r32(esi + 0x58u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4b64eu); CallRet r = e.call(0xb4b3f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4b64eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PhysicalVertexBuffer_UnregisterLogicalStream
    eax = e.r32(0xf8d394u);
    e.w32(eax + 0x1a0cu, (u32)(e.r32(eax + 0x1a0cu) + 0xffffffffu));
    eax = (u32)(eax + 0x19f4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4b666u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb4b666u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    goto L_b4b66e;
L_b4b668:;
    ecx = e.r32(esi + 0x58u);
    edx = e.r32(ecx + 0x4u);
L_b4b66e:;
    ecx = e.r32(0xf8d394u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4b67bu); CallRet r = e.call(0xb268e0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4b67bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Renderer_UnregisterLogicalVertexStream
    edi = e.r32(esi + 0x68u);
    ebp = e.r32(0xce2220u);
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4b68au); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4b68au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b4b696;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb4b696u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4b696u, 0); eax = r.eax; edx = r.edx; }   // 
L_b4b696:;
    edi = e.r32(esi + 0x58u);
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4b69fu); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4b69fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp); esp += 4;
    if (!zf) goto L_b4b6ac;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb4b6acu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4b6acu, 0); eax = r.eax; edx = r.edx; }   // 
L_b4b6ac:;
    { u8 A = e.r8(0x108d6dcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1cu, 0x0u);
    edi = e.sr32(esp); esp += 4;
    if (zf) goto L_b4b6c9;
    ecx = e.sr32(esp + 0x8u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x10u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4b6c9u); CallRet r = e.call(0xb33b00u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4b6c9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Renderer_LeaveOptionalGuard
L_b4b6c9:;
    ecx = esi;
    e.sw32(esp + 0x18u, 0xffffffffu);
    { e.retslot(esp - 4, 0xb4b6d8u); CallRet r = e.call(0xb62010u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4b6d8u, 0); eax = r.eax; edx = r.edx; }   // BSP_DestroyNativeLogicalVertexBase
    ecx = e.sr32(esp + 0x10u);
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb49a80 BSP_LogicalVertexStream_Unlock: 39 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b49a80(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbf7b8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x8u);
    { u8 A = e.r8(0x108d6dcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    if (zf) goto L_b49abc;
    edi = e.r32(0xf8d394u);
    ecx = edi;
    e.sw32(esp + 0xcu, edi);
    { e.retslot(esp - 4, 0xb49ab6u); CallRet r = e.call(0xb33ad0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb49ab6u, 0); eax = r.eax; edx = r.edx; }   // BSP_Renderer_EnterOptionalGuard
    e.sw8(esp + 0x8u, (u8)eax);
    goto L_b49ac0;
L_b49abc:;
    edi = e.sr32(esp + 0xcu);
L_b49ac0:;
    ecx = e.r32(esi + 0x58u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, 0x0u);
    if (zf) goto L_b49ad6;
    eax = e.r32(ecx);
    edx = e.r32(eax + 0xcu);
    { e.retslot(esp - 4, 0xb49ad6u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb49ad6u, 0); eax = r.eax; edx = r.edx; }   // 
L_b49ad6:;
    e.w32(esi + 0x8u, 0x0u);
    { u8 A = e.r8(0x108d6dcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, 0xffffffffu);
    if (zf) goto L_b49afa;
    eax = e.sr32(esp + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb49afau); CallRet r = e.call(0xb33b00u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb49afau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Renderer_LeaveOptionalGuard
L_b49afa:;
    ecx = e.sr32(esp + 0x10u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb3d590 BSP_D3D9Texture2D_LockLevel: 15 lenh exe, ret 0x10
template <int PC, class E> CallRet l_b3d590(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    edx = e.sr32(esp + 0x10u);
    eax = e.r32(ecx + 0x10u);
    ecx = e.r32(eax);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(esp + 0x10u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(esp + 0x10u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(esp + 0x10u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(ecx + 0x4cu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0xb3d5afu); CallRet r = e.call(eax, ecx, A, 5, RET_EAX, edx); e.popchk(0xb3d5afu, 5); eax = r.eax; edx = r.edx; esp += 20; }   // 
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0xb61e20 BSP_LogicalVertexStreamBase_Construct: 127 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b61e20(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc1488u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.w32(esi, 0xceb130u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0xcu, esi);
    e.w32(esi + 0x4u, 0x1u);
    eax = e.r32(0x108fee0u);
    edi = e.sr32(esp + 0x20u);
    ebx = 0u;
    e.w32(esi + 0x48u, eax);
    eax = (u32)(eax + 0x1u);
    e.w32(0x108fee0u, eax);
    eax = (u32)(eax | 0xffffffffu);
    e.w32(esi, 0xd62b68u);
    e.w32(esi + 0x50u, ebx);
    e.w32(esi + 0x10u, eax);
    e.w32(esi + 0x1cu, eax);
    e.w32(esi + 0x28u, eax);
    e.w32(esi + 0x18u, ebx);
    e.w32(esi + 0x24u, ebx);
    e.w32(esi + 0x30u, ebx);
    e.w32(esi + 0x34u, eax);
    e.w32(esi + 0x38u, eax);
    e.w32(esi + 0x3cu, eax);
    e.w32(esi + 0x40u, eax);
    e.w32(esi + 0x44u, eax);
    e.w32(esi + 0x8u, ebx);
    e.w32(esi + 0x4cu, ebx);
    eax = e.r32(edi + 0xccu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x20u, ebx);
    e.w32(esi + 0xcu, eax);
    e.w32(esi + 0x54u, 0x40000000u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb61eb2u); CallRet r = e.call(0xb47c90u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb61eb2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_VertexDeclaration_HasSemantic
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b61eda;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb61ebfu); CallRet r = e.call(0xb47c40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb61ebfu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_VertexDeclaration_GetSemanticOffset
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.w32(esi + 0x10u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb61ecbu); CallRet r = e.call(0xb47ce0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb61ecbu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_VertexDeclaration_FindSemantic
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.w32(esi + 0x18u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb61ed7u); CallRet r = e.call(0xb47c20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb61ed7u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_VertexDeclaration_GetSemanticType
    e.w32(esi + 0x14u, eax);
L_b61eda:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb61ee4u); CallRet r = e.call(0xb47c90u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb61ee4u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_VertexDeclaration_HasSemantic
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b61f0f;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb61ef2u); CallRet r = e.call(0xb47c40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb61ef2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_VertexDeclaration_GetSemanticOffset
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.w32(esi + 0x1cu, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb61effu); CallRet r = e.call(0xb47ce0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb61effu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_VertexDeclaration_FindSemantic
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.w32(esi + 0x24u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb61f0cu); CallRet r = e.call(0xb47c20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb61f0cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_VertexDeclaration_GetSemanticType
    e.w32(esi + 0x20u, eax);
L_b61f0f:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb61f19u); CallRet r = e.call(0xb47c90u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb61f19u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_VertexDeclaration_HasSemantic
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b61f44;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb61f27u); CallRet r = e.call(0xb47c40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb61f27u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_VertexDeclaration_GetSemanticOffset
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.w32(esi + 0x28u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb61f34u); CallRet r = e.call(0xb47ce0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb61f34u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_VertexDeclaration_FindSemantic
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.w32(esi + 0x30u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb61f41u); CallRet r = e.call(0xb47c20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb61f41u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_VertexDeclaration_GetSemanticType
    e.w32(esi + 0x2cu, eax);
L_b61f44:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb61f4eu); CallRet r = e.call(0xb47c90u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb61f4eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_VertexDeclaration_HasSemantic
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b61f6e;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb61f5cu); CallRet r = e.call(0xb47c60u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb61f5cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_VertexDeclaration_GetSemanticSize
    { u32 A = eax, B = (u32)(0x4u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b61f6e;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb61f6bu); CallRet r = e.call(0xb47c40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb61f6bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_VertexDeclaration_GetSemanticOffset
    e.w32(esi + 0x34u, eax);
L_b61f6e:;
    ecx = e.sr32(esp + 0x10u);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb6f310 BSP_Node_ReleasePointLightsChildrenAndSelf: 64 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b6f310(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ebx = 0u;
    edi = 0u;
    { u32 A = e.r32(esi + 0x168u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_b6f33b;
L_b6f321:;
    eax = e.r32(esi + 0x164u);
    ecx = e.r32(eax + edi * 4);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6f330u); CallRet r = e.call(0xb7c1a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb6f330u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PointLight_RemoveModelBacklink
    edi = (u32)(edi + 0x1u);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x168u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b6f321; }
L_b6f33b:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x164u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6f347u); CallRet r = e.call(0xb6ec70u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb6f347u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PointLightPointers_ResizeCleared
    { u32 A = e.r32(esi + 0x34u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6f372;
L_b6f350:;
    ecx = e.r32(esi + 0x34u);
    eax = e.r32(ecx + 0x3cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(esi + 0x34u, eax);
    if (zf) goto L_b6f360;
    e.w32(eax + 0x40u, ebx);
L_b6f360:;
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x18u);
    e.w32(ecx + 0x30u, ebx);
    e.w32(ecx + 0x3cu, ebx);
    { e.retslot(esp - 4, 0xb6f36du); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb6f36du, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 A = e.r32(esi + 0x34u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b6f350; }
L_b6f372:;
    { u8 A = e.r8(esi + 0x44u), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b6f3bc;
    ecx = e.r32(esi + 0xa0u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(esi + 0xa4u, ebx);
    e.w32(esi + 0x30u, ebx);
    e.w32(esi + 0x34u, ebx);
    e.w32(esi + 0x40u, ebx);
    e.w32(esi + 0x3cu, ebx);
    e.w8(esi + 0x44u, 0x1u);
    if (zf) goto L_b6f3a3;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6f39du); CallRet r = e.call(0xb8f4c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb6f39du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NodeAttachment_UnregisterModel
    e.w32(esi + 0xa0u, ebx);
L_b6f3a3:;
    ecx = esi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6f3adu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb6f3adu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b6f3bc;
    edx = e.r32(esi);
    eax = e.r32(edx);
    edi = e.sr32(esp); esp += 4;
    ecx = esi;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    { e.ret_esp(esp + 4u); return e.call(eax, ecx, nullptr, 0, RET_EAX, edx); }   // jmp 
L_b6f3bc:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb48d40 BSP_LogicalVertexStream_InvalidateOffset: 2 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b48d40(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    e.w32(ecx + 0x5cu, 0xffffffffu);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb49570 BSP_LogicalVertexPool_ReturnSlot: 36 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b49570(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    edi = esi + 0xcu;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb49580u); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb49580u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(edi + 0x18u, (u32)(e.r32(edi + 0x18u) + 0x1u));
    eax = e.sr32(esp + 0x14u);
    ebx = e.r32(eax + 0x74u);
    ecx = e.r32(esi + 0x28u);
    ecx = e.r32(ecx + ebx * 4);
    eax = (u32)(eax - ecx);
    ebp = eax;
    eax = 0x88888889u;
    { i64 P = (i64)(i32)eax * (i32)(ebp); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    edx = (u32)(edx + ebp);
    { u32 A = edx; u32 R = (u32)((i32)A >> 6); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    edx = (u32)e.r16(ecx + 0xf40u);
    e.w16(ecx + edx * 2 + 0xf00u, (u16)eax);
    e.w16(ecx + 0xf40u, (u16)(e.r16(ecx + 0xf40u) + 0x1u));
    { u32 A = ebx, B = (u32)(e.r32(esi + 0x34u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_b495c7;
    e.w32(esi + 0x34u, ebx);
L_b495c7:;
    e.w32(edi + 0x18u, (u32)(e.r32(edi + 0x18u) + 0xffffffffu));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb495d2u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb495d2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb54ce0 BSP_BloomOwner_Render: 135 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b54ce0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    s0 = 1.0;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.swf(esp, st32(s0));
    edx = e.r32(esi + 0x14u);
    eax = esi + 0x328u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(esi + 0x10u);
    ecx = esi + 0x228u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0xb54d09u); CallRet r = e.call(0xb4d980u, ecx, A, 5, RET_EAX, edx); e.popchk(0xb54d09u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_PostEffect_SampleOffsetsGaussBlur5x5
    ecx = e.r32(esi + 0x18u);
    { e.retslot(esp - 4, 0xb54d11u); CallRet r = e.call(0xb4cb20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb54d11u, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderTextureSurfaceOwner_GetPrimarySurface
    ecx = e.r32(esi + 0x24u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb54d1au); CallRet r = e.call(0xb4cb70u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb54d1au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PostEffect_SetColor0Surface
    ecx = e.r32(esi + 0x24u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb54d24u); CallRet r = e.call(0xb4dcc0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb54d24u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PostEffect_DrawFullscreenPrimitive
    ecx = e.r32(esi + 0x18u);
    { e.retslot(esp - 4, 0xb54d2cu); CallRet r = e.call(0xb4cb10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb54d2cu, 0); edx = r.edx; eax = r.eax; }   // BSP_ShadowTextureHolder_GetTexture
    ecx = e.r32(esi + 0x18u);
    ebx = eax;
    { e.retslot(esp - 4, 0xb54d36u); CallRet r = e.call(0xb4cb10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb54d36u, 0); edx = r.edx; eax = r.eax; }   // BSP_ShadowTextureHolder_GetTexture
    s0 = 1.0;
    edx = e.r32(ebx);
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ebp = eax;
    s0 = ld(e.rf(esi + 0x438u));
    eax = esi + 0x128u;
    e.swf(esp, st32(s0));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x40u);
    edi = esi + 0x28u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { e.retslot(esp - 4, 0xb54d5eu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb54d5eu, 0); eax = r.eax; edx = r.edx; }   // 
    edx = e.r32(ebp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x3cu);
    ecx = ebp;
    { e.retslot(esp - 4, 0xb54d69u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb54d69u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xb54d71u); CallRet r = e.call(0xb4d500u, ecx, A, 6, RET_EAX, edx); e.popchk(0xb54d71u, 6); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_PostEffect_SampleOffsetsBloom15
    x0 = X{{0u, 0u, 0u, 0u}};
    eax = esi + 0x2cu;
    ecx = 0x10u;
L_b54d80:;
    e.w32(eax, x0.u[0]);
    eax = (u32)(eax + 0x10u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) { e.tick(); goto L_b54d80; }
    ecx = e.r32(esi + 0x18u);
    { e.retslot(esp - 4, 0xb54d94u); CallRet r = e.call(0xb4cb10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb54d94u, 0); edx = r.edx; eax = r.eax; }   // BSP_ShadowTextureHolder_GetTexture
    ecx = e.r32(esi + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb54d9fu); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb54d9fu, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb54da6u); CallRet r = e.call(0xb189f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb54da6u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_SetTextureSlot
    ecx = e.r32(esi + 0x1cu);
    { e.retslot(esp - 4, 0xb54daeu); CallRet r = e.call(0xb4cb20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb54daeu, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderTextureSurfaceOwner_GetPrimarySurface
    ecx = e.r32(esi + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb54db7u); CallRet r = e.call(0xb4cb70u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb54db7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PostEffect_SetColor0Surface
    ecx = e.r32(esi + 0x8u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb54dc1u); CallRet r = e.call(0xb4dcc0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb54dc1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PostEffect_DrawFullscreenPrimitive
    ecx = e.r32(esi + 0x18u);
    { e.retslot(esp - 4, 0xb54dc9u); CallRet r = e.call(0xb4cb10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb54dc9u, 0); edx = r.edx; eax = r.eax; }   // BSP_ShadowTextureHolder_GetTexture
    ecx = e.r32(esi + 0x1cu);
    ebx = eax;
    { e.retslot(esp - 4, 0xb54dd3u); CallRet r = e.call(0xb4cb10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb54dd3u, 0); edx = r.edx; eax = r.eax; }   // BSP_ShadowTextureHolder_GetTexture
    s0 = 1.0;
    edx = e.r32(ebx);
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ebp = eax;
    s0 = ld(e.rf(esi + 0x438u));
    eax = esi + 0x128u;
    e.swf(esp, st32(s0));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x40u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { e.retslot(esp - 4, 0xb54df8u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb54df8u, 0); eax = r.eax; edx = r.edx; }   // 
    edx = e.r32(ebp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x3cu);
    ecx = ebp;
    { e.retslot(esp - 4, 0xb54e03u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb54e03u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xb54e0bu); CallRet r = e.call(0xb4d500u, ecx, A, 6, RET_EAX, edx); e.popchk(0xb54e0bu, 6); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_PostEffect_SampleOffsetsBloom15
    x0 = X{{0u, 0u, 0u, 0u}};
    eax = 0x10u;
L_b54e13:;
    e.w32(edi, x0.u[0]);
    edi = (u32)(edi + 0x10u);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; eax = R; (void)R; }
    if (!zf) { e.tick(); goto L_b54e13; }
    ecx = e.r32(0xf8d394u);
    edx = e.r32(ecx);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x98u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb54e30u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xb54e30u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.r32(esi + 0x1cu);
    { e.retslot(esp - 4, 0xb54e38u); CallRet r = e.call(0xb4cb10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb54e38u, 0); edx = r.edx; eax = r.eax; }   // BSP_ShadowTextureHolder_GetTexture
    ecx = e.r32(esi + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb54e43u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb54e43u, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb54e4au); CallRet r = e.call(0xb189f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb54e4au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_SetTextureSlot
    ecx = e.r32(esi + 0x20u);
    { e.retslot(esp - 4, 0xb54e52u); CallRet r = e.call(0xb4cb20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb54e52u, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderTextureSurfaceOwner_GetPrimarySurface
    ecx = e.r32(esi + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb54e5bu); CallRet r = e.call(0xb4cb70u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb54e5bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PostEffect_SetColor0Surface
    ecx = e.r32(esi + 0x8u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb54e65u); CallRet r = e.call(0xb4dcc0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb54e65u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PostEffect_DrawFullscreenPrimitive
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb55680 BSP_PooledRenderBatch_RecycleZeroReference: 13 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b55680(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi);
    edx = e.r32(eax + 0x4u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb5568cu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb5568cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb55692u); CallRet r = e.call(0xb1e870u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb55692u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderBatchPool_GetSingleton
    ecx = eax;
    ecx = (u32)(ecx + 0x4u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb5569cu); CallRet r = e.call(0xb555e0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb5569cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RenderBatchPool_AppendDeadSlot
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb6fb80 BSP_Camera_RenderChildren: 11 lenh exe, ret 0x10
template <int PC, class E> CallRet l_b6fb80(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.sr32(esp + 0x10u);
    s0 = ld(e.srf(esp + 0xcu));
    edx = e.sr32(esp + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp, st32(s0));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb6fba1u); CallRet r = e.call(0xb6d990u, ecx, A, 4, RET_EAX, edx); e.popchk(0xb6fba1u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Node_RenderChildren
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0xb4b370 BSP_LogicalVertexStream_AllocateCpuSlot: 2 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b4b370(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    ecx = 0x108fe18u;
    { e.ret_esp(esp + 4u); return e.call(0xb4ae80u, ecx, nullptr, 0, RET_EAX, edx); }   // jmp BSP_VertexStreamSlabPool_Allocate
}

// 0xb51b50 BSP_RenderBatch_ReserveEntryPointers: 38 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b51b50(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0xcu);
    { u32 A = edi, B = (u32)(0x100u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    esi = ecx;
    if ((sf==of)) goto L_b51b65;
    edi = 0x100u;
L_b51b65:;
    { u32 A = e.r32(esi + 0x8u), B = (u32)(edi); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_b51bad;
    eax = edi * 4;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb51b78u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb51b78u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    ebx = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b51b9c;
    ecx = ebx;
L_b51b86:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b51b91;
    edx = e.r32(esi);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_b51b91:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b51b86; }
L_b51b9c:;
    eax = e.r32(esi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb51ba4u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb51ba4u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    e.w32(esi, ebx);
    e.w32(esi + 0x8u, edi);
    ebx = e.sr32(esp); esp += 4;
L_b51bad:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb51d50 BSP_RenderBatch_Destruct: 33 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b51d50(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbff23u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x8u, esi);
    e.w32(esi, 0xd62064u);
    edi = esi + 0xcu;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x18u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb51d88u); CallRet r = e.call(0xb51c60u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb51d88u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RenderBatch_ResizeEntryPointers
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x18u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb51d96u); CallRet r = e.call(0xb51c60u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb51d96u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RenderBatch_ResizeEntryPointers
    edi = e.r32(edi);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb51d9eu); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb51d9eu, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    ecx = esi;
    e.sw32(esp + 0x14u, 0xffffffffu);
    { e.retslot(esp - 4, 0xb51db0u); CallRet r = e.call(0xbd30f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb51db0u, 0); edx = r.edx; }   // BSP_RefCounted_DestroyBase_00bd30f0
    ecx = e.sr32(esp + 0xcu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb4bab0 BSP_D3D9VertexBuffer_Destruct: 28 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b4bab0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbf988u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.sw32(esp + 0x4u, esi);
    e.w32(esi, 0xd61e34u);
    e.sw32(esp + 0x10u, 0x0u);
    { e.retslot(esp - 4, 0xb4bae0u); CallRet r = e.call(0xb3e730u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4bae0u, 0); eax = r.eax; edx = r.edx; }   // bsp_resource_support_get_singleton
    eax = e.r32(esi + 0x28u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b4baf6;
    ecx = e.r32(eax);
    edx = e.r32(ecx + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4baefu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4baefu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0x28u, 0x0u);
L_b4baf6:;
    ecx = esi;
    e.sw32(esp + 0x10u, 0xffffffffu);
    { e.retslot(esp - 4, 0xb4bb05u); CallRet r = e.call(0xb4b530u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4bb05u, 0); eax = r.eax; edx = r.edx; }   // BSP_NativePhysicalVertexBuffer_DestroyBase
    ecx = e.sr32(esp + 0x8u);
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb47c40 BSP_VertexDeclaration_GetSemanticOffset: 7 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b47c40(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.sr32(esp + 0x4u);
    edx = eax + eax * 2 + 0x6u;
    eax = e.sr32(esp + 0x8u);
    ecx = e.r32(ecx + edx * 4);
    eax = eax + eax * 4;
    eax = e.r32(ecx + eax * 4);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb6ec70 BSP_PointLightPointers_ResizeCleared: 31 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b6ec70(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0xcu);
    esi = ecx;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x8u)); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b6ec83;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6ec83u); CallRet r = e.call(0xb6e500u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb6ec83u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PointLightPointers_Reserve
L_b6ec83:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_b6eca6;
    ebx = ebx;
L_b6ec90:;
    ecx = e.r32(esi);
    ecx = ecx + eax * 4;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b6ec9f;
    e.w32(ecx, 0x0u);
L_b6ec9f:;
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b6ec90; }
L_b6eca6:;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_b6ecb8;
    eax = (u32)(eax | 0xffffffffu);
    edi = edi;
L_b6ecb0:;
    e.w32(esi + 0x4u, (u32)(e.r32(esi + 0x4u) + eax));
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b6ecb0; }
L_b6ecb8:;
    e.w32(esi + 0x4u, edi);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb47c20 BSP_VertexDeclaration_GetSemanticType: 7 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b47c20(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.sr32(esp + 0x4u);
    edx = eax + eax * 2 + 0x6u;
    eax = e.sr32(esp + 0x8u);
    ecx = e.r32(ecx + edx * 4);
    eax = eax + eax * 4;
    eax = e.r32(ecx + eax * 4 + 0x4u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb4bf10 BSP_DeleteNativeLogicalVertexStream: 11 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b4bf10(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { e.retslot(esp - 4, 0xb4bf18u); CallRet r = e.call(0xb4b5d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4bf18u, 0); eax = r.eax; edx = r.edx; }   // BSP_LogicalVertexStream_Destruct
    { u8 A = e.sr8(esp + 0x8u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b4bf2a;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = 0x108fe18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4bf2au); CallRet r = e.call(0xb49570u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4bf2au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LogicalVertexPool_ReturnSlot
L_b4bf2a:;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb4b3f0 BSP_PhysicalVertexBuffer_UnregisterLogicalStream: 26 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b4b3f0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x8u);
    { u8 A = e.r8(0x108d6dcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    if (zf) goto L_b4b413;
    edi = e.r32(0xf8d394u);
    ecx = edi;
    { e.retslot(esp - 4, 0xb4b40du); CallRet r = e.call(0xb33ad0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4b40du, 0); eax = r.eax; edx = r.edx; }   // BSP_Renderer_EnterOptionalGuard
    e.sw8(esp + 0x8u, (u8)eax);
    goto L_b4b417;
L_b4b413:;
    edi = e.sr32(esp + 0xcu);
L_b4b417:;
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x8u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4b424u); CallRet r = e.call(0xb4b2e0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4b424u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PointerArray_RemoveSwapLast
    { u8 A = e.r8(0x108d6dcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4b439;
    ecx = e.sr32(esp + 0x8u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4b439u); CallRet r = e.call(0xb33b00u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4b439u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Renderer_LeaveOptionalGuard
L_b4b439:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb3d5c0 BSP_D3D9Texture2D_UnlockLevel: 8 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b3d5c0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(ecx + 0x10u);
    edx = e.sr32(esp + 0x4u);
    ecx = e.r32(eax);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(ecx + 0x50u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb3d5d0u); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); e.popchk(0xb3d5d0u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb4b900 BSP_D3D9IndexBuffer_Destruct: 28 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b4b900(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbf968u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.sw32(esp + 0x4u, esi);
    e.w32(esi, 0xd61e10u);
    e.sw32(esp + 0x10u, 0x0u);
    { e.retslot(esp - 4, 0xb4b930u); CallRet r = e.call(0xb3e730u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4b930u, 0); eax = r.eax; edx = r.edx; }   // bsp_resource_support_get_singleton
    eax = e.r32(esi + 0x28u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b4b946;
    ecx = e.r32(eax);
    edx = e.r32(ecx + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4b93fu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4b93fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0x28u, 0x0u);
L_b4b946:;
    ecx = esi;
    e.sw32(esp + 0x10u, 0xffffffffu);
    { e.retslot(esp - 4, 0xb4b955u); CallRet r = e.call(0xb4b490u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4b955u, 0); eax = r.eax; edx = r.edx; }   // BSP_NativePhysicalIndexBuffer_DestroyBase
    ecx = e.sr32(esp + 0x8u);
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb56fc0 BSP_ShaderSampler_ScalarDelete: 11 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b56fc0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { e.retslot(esp - 4, 0xb56fc8u); CallRet r = e.call(0xb56ea0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb56fc8u, 0); eax = r.eax; edx = r.edx; }   // BSP_ShaderSampler_Destroy
    { u8 A = e.sr8(esp + 0x8u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b56fd8;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb56fd5u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb56fd5u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_b56fd8:;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb59e70 BSP_ShaderConstantList_ReadLua: 257 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b59e70(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc09a3u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x6cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb59e91u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb59e91u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x18u, eax);
    ebx = 0u;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x7cu, ebx);
    if (zf) goto L_b59eaf;
    ecx = eax;
    { e.retslot(esp - 4, 0xb59ea9u); CallRet r = e.call(0xb58400u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb59ea9u, 0); eax = r.eax; edx = r.edx; }   // BSP_ShaderConstantList_Construct
    e.sw32(esp + 0x14u, eax);
    goto L_b59eb3;
L_b59eaf:;
    e.sw32(esp + 0x14u, ebx);
L_b59eb3:;
    ecx = esp + 0x60u;
    e.sw32(esp + 0x7cu, 0xffffffffu);
    { e.retslot(esp - 4, 0xb59ec4u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb59ec4u, 0); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x38u;
    e.sw32(esp + 0x7cu, 0x1u);
    { e.retslot(esp - 4, 0xb59ed5u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb59ed5u, 0); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ebp = e.sr32(esp + 0x84u);
    eax = esp + 0x38u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.sw8(esp + 0x84u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb59ef5u); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb59ef5u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    edx = esp + 0x38u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb59f01u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb59f01u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b5a1ac;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    goto L_b59f10;
L_b59f10:;
    ecx = esp + 0x68u;
    { e.retslot(esp - 4, 0xb59f19u); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb59f19u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5a185;
    ecx = esp + 0x40u;
    { e.retslot(esp - 4, 0xb59f2au); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb59f2au, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5a185;
    ecx = esp + 0x54u;
    { e.retslot(esp - 4, 0xb59f3bu); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb59f3bu, 0); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x84u, 0x3u);
    { e.retslot(esp - 4, 0xb59f4cu); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb59f4cu, 0); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    esi = 0u;
    e.sw32(esp + 0x24u, ebx);
    e.sw32(esp + 0x28u, ebx);
    eax = esp + 0x2cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    ecx = esp + 0x48u;
    e.sw8(esp + 0x8cu, 0x5u);
    e.sw32(esp + 0x20u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    e.sw32(esp + 0x18u, 0x1u);
    e.sw32(esp + 0x28u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb59f87u); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb59f87u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    edx = esp + 0x2cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x44u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb59f95u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb59f95u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b5a11e;
    ecx = ecx;
L_b59fa0:;
    ecx = esp + 0x54u;
    { e.retslot(esp - 4, 0xb59fa9u); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb59fa9u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5a0e7;
    ecx = esp + 0x2cu;
    { e.retslot(esp - 4, 0xb59fbau); CallRet r = e.call(0xb660a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb59fbau, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsString
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x2cu;
    if (zf) goto L_b5a0a4;
    { e.retslot(esp - 4, 0xb59fcbu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb59fcbu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebp = eax;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b59fe3;
    edx = eax + 0x1u;
L_b59fd4:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b59fd4; }
    eax = (u32)(eax - edx);
    esi = eax;
    goto L_b59fe5;
L_b59fe3:;
    esi = 0u;
L_b59fe5:;
    eax = e.sr32(esp + 0x24u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b5a05c;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b5a016;
    ecx = e.sr32(esp + 0x28u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b5a00c;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5a005u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5a005u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5a00cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5a00cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b5a00c:;
    e.sw32(esp + 0x28u, ebx);
    e.sw32(esp + 0x24u, ebx);
    goto L_b5a06f;
L_b5a016:;
    edi = esi + 0x1u;
    { e.retslot(esp - 4, 0xb5a01eu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb5a01eu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a028u); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb5a028u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    edi = eax;
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b5a049;
    ecx = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5a042u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5a042u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5a049u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5a049u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b5a049:;
    e.sw32(esp + 0x28u, edi);
    e.sw32(esp + 0x24u, esi);
    e.w8(esi + edi, (u8)ebx);
    eax = e.sr32(esp + 0x24u);
    edi = e.sr32(esp + 0x20u);
L_b5a05c:;
    ecx = e.sr32(esp + 0x28u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b5a06f;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5a06cu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5a06cu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b5a06f:;
    ecx = e.r32(0x108fe94u);
    eax = esp + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb5a07fu); CallRet r = e.call(0xb5b960u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb5a07fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ShaderConstants_FindByName
    esi = eax;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b5a0e7;
    ecx = esi;
    { e.retslot(esp - 4, 0xb5a08cu); CallRet r = e.call(0xb5b840u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb5a08cu, 0); edx = r.edx; eax = r.eax; }   // BSP_ShaderConstant_GetSecondDimension
    ecx = esi;
    e.sw32(esp + 0x18u, eax);
    { e.retslot(esp - 4, 0xb5a097u); CallRet r = e.call(0xb5b850u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb5a097u, 0); edx = r.edx; eax = r.eax; }   // BSP_ShaderConstant_GetFirstDimension
    ecx = esi;
    e.sw32(esp + 0x14u, eax);
    { e.retslot(esp - 4, 0xb5a0a2u); CallRet r = e.call(0xb5b860u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb5a0a2u, 0); edx = r.edx; eax = r.eax; }   // BSP_ShaderConstant_GetArrayCount
    goto L_b5a0e3;
L_b5a0a4:;
    { e.retslot(esp - 4, 0xb5a0a9u); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb5a0a9u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5a0e7;
    { u32 A = edi, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b5a0c1;
    ecx = esp + 0x2cu;
    { e.retslot(esp - 4, 0xb5a0bbu); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb5a0bbu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    e.sw32(esp + 0x18u, eax);
    goto L_b5a0e7;
L_b5a0c1:;
    { u32 A = edi, B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b5a0d5;
    ecx = esp + 0x2cu;
    { e.retslot(esp - 4, 0xb5a0cfu); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb5a0cfu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    e.sw32(esp + 0x14u, eax);
    goto L_b5a0e7;
L_b5a0d5:;
    { u32 A = edi, B = (u32)(0x3u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b5a0e7;
    ecx = esp + 0x2cu;
    { e.retslot(esp - 4, 0xb5a0e3u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb5a0e3u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
L_b5a0e3:;
    e.sw32(esp + 0x10u, eax);
L_b5a0e7:;
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x58u;
    edi = (u32)(edi + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    e.sw32(esp + 0x28u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a101u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb5a101u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    eax = esp + 0x2cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x44u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb5a10fu); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb5a10fu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_b59fa0; }
    ebp = e.sr32(esp + 0x8cu);
L_b5a11e:;
    ecx = e.sr32(esp + 0x10u);
    edx = e.sr32(esp + 0x14u);
    eax = e.sr32(esp + 0x18u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x30u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0xb5a13cu); CallRet r = e.call(0xb58160u, ecx, A, 5, RET_EAX, edx); e.popchk(0xb5a13cu, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_ShaderConstantList_Append
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x84u, 0x4u);
    if (zf) goto L_b5a163;
    ecx = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5a15cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5a15cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5a163u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5a163u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b5a163:;
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x84u, 0x3u);
    { e.retslot(esp - 4, 0xb5a174u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb5a174u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x54u;
    e.sw8(esp + 0x84u, 0x2u);
    { e.retslot(esp - 4, 0xb5a185u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb5a185u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_b5a185:;
    edx = esp + 0x40u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x6cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a196u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb5a196u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    ecx = esp + 0x40u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb5a1a2u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb5a1a2u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_b59f10; }
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
L_b5a1ac:;
    ecx = esp + 0x38u;
    e.sw8(esp + 0x7cu, 0x1u);
    { e.retslot(esp - 4, 0xb5a1bau); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb5a1bau, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x60u;
    e.sw32(esp + 0x7cu, 0xffffffffu);
    { e.retslot(esp - 4, 0xb5a1cbu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb5a1cbu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x74u);
    eax = e.sr32(esp + 0x14u);
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x78u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb3ef60 BSP_D3D9Texture2DPool_AllocateRawSlot: 108 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b3ef60(E& e, u32 ecx, u32 edx, u32 esp) {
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
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3ef70u); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb3ef70u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(ebx + 0x18u, (u32)(e.r32(ebx + 0x18u) + 0x1u));
    edx = (u32)(edx | 0xffffffffu);
    { u32 A = e.r32(esi + 0x34u), B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b3f012;
    eax = e.r32(esi + 0x2cu);
    { u32 V = 0xac4u; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x34u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3ef90u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3ef90u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b3efa6;
    ecx = e.r32(esi + 0x34u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3efa2u); CallRet r = e.call(0xb3d1e0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3efa2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_D3D9Texture2DPool_InitializeSlab
    ebp = eax;
    goto L_b3efa8;
L_b3efa6:;
    ebp = 0u;
L_b3efa8:;
    eax = e.r32(esi + 0x30u);
    { u32 A = e.r32(esi + 0x2cu), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b3effc;
    eax = eax + eax + 0x2u;
    edx = eax * 4;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x30u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3efc4u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3efc4u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0x2cu), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_b3efe9;
    ecx = edi;
L_b3efd2:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b3efde;
    edx = e.r32(esi + 0x28u);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_b3efde:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b3efd2; }
L_b3efe9:;
    eax = e.r32(esi + 0x28u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b3eff9;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3eff6u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3eff6u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_b3eff9:;
    e.w32(esi + 0x28u, edi);
L_b3effc:;
    eax = e.r32(esi + 0x2cu);
    ecx = e.r32(esi + 0x28u);
    eax = ecx + eax * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b3f00b;
    e.w32(eax, ebp);
L_b3f00b:;
    e.w32(esi + 0x2cu, (u32)(e.r32(esi + 0x2cu) + 0x1u));
    edx = (u32)(edx | 0xffffffffu);
L_b3f012:;
    ecx = e.r32(esi + 0x28u);
    eax = e.r32(esi + 0x34u);
    eax = e.r32(ecx + eax * 4);
    e.w16(eax + 0xac0u, (u16)(e.r16(eax + 0xac0u) + 0xffffu));
    ecx = (u32)e.r16(eax + 0xac0u);
    edi = (u32)(u16)ecx;
    edi = (u32)e.r16(eax + edi * 2 + 0xa80u);
    edi = edi * 0x54u;
    edi = (u32)(edi + eax);
    { u16 A = (u16)ecx, B = (u16)((u16)ecx); u16 R = (u16)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b3f07f;
    eax = e.r32(esi + 0x34u);
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.w32(esi + 0x34u, edx);
    if (!cf) goto L_b3f07f;
    ecx = e.r32(esi + 0x28u);
    ecx = ecx + eax * 4;
L_b3f054:;
    ebp = e.r32(ecx);
    { u16 A = e.r16(ebp + 0xac0u), B = (u16)(0x0u); u16 R = (u16)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b3f07c;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b3f054; }
    e.w32(ebx + 0x18u, (u32)(e.r32(ebx + 0x18u) + edx));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3f075u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb3f075u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = edi;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_b3f07c:;
    e.w32(esi + 0x34u, eax);
L_b3f07f:;
    e.w32(ebx + 0x18u, (u32)(e.r32(ebx + 0x18u) + edx));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3f089u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb3f089u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = edi;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb61f90 BSP_VertexDeclarationCache_SetElement: 41 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b61f90(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool cf = false, zf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 A = e.r32(esi + 0x50u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b61fc3;
    eax = e.r32(esi);
    edx = e.r32(eax + 0x24u);
    { e.retslot(esp - 4, 0xb61fa0u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb61fa0u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = eax;
    { e.retslot(esp - 4, 0xb61fa7u); CallRet r = e.call(0xb47900u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb61fa7u, 0); edx = r.edx; eax = r.eax; }   // BSP_VertexDeclaration_GetElementCount
    ecx = 0u;
    edx = 0x20u;
    { u64 P = (u64)eax * (u32)(edx); eax = (u32)P; edx = (u32)(P >> 32); cf = of = edx != 0; }
    ecx = (ecx & 0xFFFFFF00u) | (u8)((of) ? 1 : 0);
    { u32 A = ecx; u32 R = (u32)(0u - A); ecx = R; }
    ecx = (u32)(ecx | eax);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb61fbdu); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb61fbdu, 0); eax = r.eax; edx = r.edx; }   // operator_new
    esp = (u32)(esp + 0x4u);
    e.w32(esi + 0x50u, eax);
L_b61fc3:;
    ecx = e.sr32(esp + 0xcu);
    s0 = ld(e.rf(ecx));
    eax = e.sr32(esp + 0x8u);
    { u32 A = eax; u32 R = A << 5; eax = R; }
    eax = (u32)(eax + e.r32(esi + 0x50u));
    esi = e.sr32(esp); esp += 4;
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
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb51fc0 BSP_TextureVector24_Reserve: 51 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b51fc0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x10u);
    { u32 A = esi, B = (u32)(0x1u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    ebx = ecx;
    if ((sf==of)) goto L_b51fda;
    e.sw32(esp + 0x10u, 0x1u);
    esi = e.sr32(esp + 0x10u);
L_b51fda:;
    { u32 A = e.r32(ebx + 0x8u), B = (u32)(esi); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_b52039;
    eax = esi + esi * 8;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + eax);
    eax = (u32)(eax + eax);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb51feeu); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb51feeu, 0); eax = r.eax; edx = r.edx; }   // operator_new
    ebp = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(ebx + 0x4u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    edi = eax;
    e.sw32(esp + 0x10u, edi);
    if ((zf||sf!=of)) goto L_b52027;
    edx = 0u;
L_b52000:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b52015;
    esi = e.r32(ebx);
    esi = (u32)(esi + edx);
    ecx = 0x9u;
    edi = eax;
    for (; ecx; --ecx, esi += 4, edi += 4) e.w32(edi, e.r32(esi));
    esi = e.sr32(esp + 0x18u);
L_b52015:;
    ebp = (u32)(ebp + 0x1u);
    edx = (u32)(edx + 0x24u);
    eax = (u32)(eax + 0x24u);
    { u32 A = ebp, B = (u32)(e.r32(ebx + 0x4u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b52000; }
    edi = e.sr32(esp + 0x10u);
L_b52027:;
    ecx = e.r32(ebx);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb5202fu); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb5202fu, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    e.w32(ebx, edi);
    edi = e.sr32(esp); esp += 4;
    e.w32(ebx + 0x8u, esi);
    ebp = e.sr32(esp); esp += 4;
L_b52039:;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb57fd0 BSP_ShaderConstantRows_PushBack: 36 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b57fd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc063cu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0x8u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x4u, esi);
    if (!zf) goto L_b58009;
    eax = (u32)(eax + eax);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_b58003;
    eax = 0x1u;
L_b58003:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb58009u); CallRet r = e.call(0xb576f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb58009u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ShaderConstantRows_Reserve
L_b58009:;
    eax = e.r32(esi + 0x4u);
    edx = e.r32(esi);
    ecx = eax * 8;
    ecx = (u32)(ecx - eax);
    ecx = edx + ecx * 4;
    e.sw32(esp + 0x8u, ecx);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14u, 0x0u);
    if (zf) goto L_b58034;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb58034u); CallRet r = e.call(0xb57680u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb58034u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ShaderConstantRow_Copy
L_b58034:;
    e.w32(esi + 0x4u, (u32)(e.r32(esi + 0x4u) + 0x1u));
    ecx = e.sr32(esp + 0xcu);
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb454d0 BSP_MaterialPass_DrawEntry: 5 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b454d0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.sr32(esp + 0x4u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb454dcu); CallRet r = e.call(0xb44750u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb454dcu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_MaterialPass_BindGeometryAndDraw
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb42000 BSP_MaterialRenderStates_Assign_Unreferenced: 12 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b42000(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.sr32(esp + 0x4u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ecx = e.r32(eax + 0x4u);
    eax = (u32)(eax + 0x8u);
    e.w32(esi + 0x4u, ecx);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x8u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb42019u); CallRet r = e.call(0xb41c10u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb42019u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_MaterialRenderRows_Copy
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb51000 BSP_LuminanceOwner_LockReadbackSurface: 40 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b51000(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbfdc8u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0x248u);
    ecx = e.r32(esi + 0x238u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(0xf8d394u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb51034u); CallRet r = e.call(0xb4cb20u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb51034u, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderTextureSurfaceOwner_GetPrimarySurface
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5103cu); CallRet r = e.call(0xb1ff70u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb5103cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_D3D9Renderer_GetRenderTargetData
    eax = 0u;
    e.sw32(esp + 0x8u, eax);
    e.sw32(esp + 0xcu, eax);
    ecx = e.r32(esi + 0x248u);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x2cu);
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x20u, eax);
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5105fu); CallRet r = e.call(edx, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5105fu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    ecx = e.r32(esi + 0x248u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x30u);
    { e.retslot(esp - 4, 0xb5106cu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb5106cu, 0); eax = r.eax; edx = r.edx; }   // 
    { e.retslot(esp - 4, 0xb51071u); CallRet r = e.call(0x4c14c0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb51071u, 0); eax = r.eax; edx = r.edx; }   // BSP_DiagnosticSink_GetOrCreate
    ecx = e.sr32(esp + 0x10u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb4bb40 BSP_NativePrivateVertexBuffer_ScalarDelete: 11 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b4bb40(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { e.retslot(esp - 4, 0xb4bb48u); CallRet r = e.call(0xb4bab0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4bb48u, 0); eax = r.eax; edx = r.edx; }   // BSP_D3D9VertexBuffer_Destruct
    { u8 A = e.sr8(esp + 0x8u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b4bb58;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4bb55u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4bb55u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_b4bb58:;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb5ff50 BSP_HardwareVertexLayoutPool_InitializeSlab: 23 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b5ff50(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.w16(eax + 0x940u, 0x20u);
    edx = 0u;
    edi = eax + 0x44u;
    esi = eax + 0x900u;
    ecx = ecx;
L_b5ff70:;
    ecx = 0x1fu;
    ecx = (u32)(ecx - edx);
    e.w16(esi, (u16)ecx);
    e.w32(edi, ebx);
    edx = (u32)(edx + 0x1u);
    esi = (u32)(esi + 0x2u);
    edi = (u32)(edi + 0x48u);
    { u32 A = edx, B = (u32)(0x20u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b5ff70; }
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb43b00 BSP_ShaderDescriptor_ReadShaderTable: 805 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b43b00(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbf388u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x510u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { e.retslot(esp - 4, 0xb43b2au); CallRet r = e.call(0xb66bd0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb43b2au, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Construct
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    e.sw32(esp + 0x52cu, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb43b40u); CallRet r = e.call(0xb6a020u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb43b40u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_Open
    eax = e.sr32(esp + 0x530u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb43b53u); CallRet r = e.call(0xb69d40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb43b53u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaStateOwner_RunScriptWithOverrides
    ecx = esp + 0x44u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb43b61u); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb43b61u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xcff268u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x34u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x530u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb43b7au); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb43b7au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ebx = 0x3u;
    ecx = esp + 0x44u;
    e.sw8(esp + 0x528u, (u8)ebx);
    { e.retslot(esp - 4, 0xb43b8fu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb43b8fu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd61be0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb43ba2u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb43ba2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x52cu, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb43bb3u); CallRet r = e.call(0xb66380u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb43bb3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaReference_GetIntegerOrDefault
    ecx = esp + 0x1cu;
    e.w32(esi + 0x4u, eax);
    e.sw8(esp + 0x528u, (u8)ebx);
    { e.retslot(esp - 4, 0xb43bc6u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb43bc6u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd5cb00u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb43bd9u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb43bd9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x52cu, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb43beau); CallRet r = e.call(0xb66380u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb43beau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaReference_GetIntegerOrDefault
    ecx = esp + 0x1cu;
    e.w32(esi + 0x8u, eax);
    e.sw8(esp + 0x528u, (u8)ebx);
    { e.retslot(esp - 4, 0xb43bfdu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb43bfdu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd61bd0u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb43c10u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb43c10u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0xd5efbcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x530u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb43c29u); CallRet r = e.call(0xb685c0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb43c29u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ConstructStringOrDefault
    edi = eax;
    ebp = esi + 0xcu;
    { u32 A = ebp, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x528u, 0x7u);
    if (zf) goto L_b43c5f;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb43c46u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb43c46u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b43c5f;
    eax = e.r32(ebp);
    edx = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(ebp + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb43c5cu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb43c5cu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b43c5f:;
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x528u, 0x6u);
    if (zf) goto L_b43c86;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb43c7fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb43c7fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb43c86u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb43c86u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b43c86:;
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x528u, (u8)ebx);
    { e.retslot(esp - 4, 0xb43c96u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb43c96u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd61bc0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb43ca9u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb43ca9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x52cu, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb43cbau); CallRet r = e.call(0xb662f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb43cbau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaReference_GetBooleanOrDefault
    ecx = esp + 0x1cu;
    e.w8(esi + 0x15u, (u8)eax);
    e.sw8(esp + 0x528u, (u8)ebx);
    { e.retslot(esp - 4, 0xb43ccdu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb43ccdu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd61bb0u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb43ce0u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb43ce0u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x530u, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb43cf9u); CallRet r = e.call(0xb685c0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb43cf9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ConstructStringOrDefault
    ebp = eax;
    edi = esi + 0x100u;
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x528u, 0xau);
    if (zf) goto L_b43d33;
    eax = e.r32(ebp);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb43d1au); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb43d1au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebp), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b43d33;
    eax = e.r32(edi);
    edx = e.r32(ebp + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edi + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb43d30u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb43d30u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b43d33:;
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x528u, 0x9u);
    if (zf) goto L_b43d5a;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb43d53u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb43d53u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb43d5au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb43d5au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b43d5a:;
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x528u, (u8)ebx);
    { e.retslot(esp - 4, 0xb43d6au); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb43d6au, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    { u32 V = 0xd61ba0u; esp -= 4; e.sw32(esp, V); }
    ecx = (ecx & 0xFFFFFF00u) | (u8)((!(cf||zf)) ? 1 : 0);
    edx = esp + 0x20u;
    e.w8(esi + 0x14u, (u8)ecx);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb43d86u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb43d86u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x52cu, 0xbu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb43d97u); CallRet r = e.call(0xb662f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb43d97u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaReference_GetBooleanOrDefault
    ecx = esp + 0x1cu;
    e.w8(esi + 0x16u, (u8)eax);
    e.sw8(esp + 0x528u, (u8)ebx);
    { e.retslot(esp - 4, 0xb43daau); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb43daau, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd61b88u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb43dbdu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb43dbdu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    s0 = ld(e.rf(0xd7a238u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.swf(esp, st32(s0));
    e.sw8(esp + 0x52cu, 0xcu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb43dd6u); CallRet r = e.call(0xb66330u, ecx, A, 1, RET_ST0, edx); e.popchk(0xb43dd6u, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_LuaReference_GetFloatOrDefault
    e.wf(esi + 0x18u, st32(s0));
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x528u, (u8)ebx);
    { e.retslot(esp - 4, 0xb43de9u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb43de9u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd61b80u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb43dfcu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb43dfcu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x52cu, 0xdu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb43e0du); CallRet r = e.call(0xb66380u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb43e0du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaReference_GetIntegerOrDefault
    ecx = esp + 0x1cu;
    e.w32(esi + 0x108u, eax);
    e.sw8(esp + 0x528u, (u8)ebx);
    { e.retslot(esp - 4, 0xb43e23u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb43e23u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd61b70u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb43e36u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb43e36u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x52cu, 0xeu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb43e47u); CallRet r = e.call(0xb662f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb43e47u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaReference_GetBooleanOrDefault
    ecx = esp + 0x1cu;
    e.w8(esi + 0x44u, (u8)eax);
    e.sw8(esp + 0x528u, (u8)ebx);
    { e.retslot(esp - 4, 0xb43e5au); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb43e5au, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd61b60u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb43e6du); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb43e6du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x52cu, 0xfu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb43e7eu); CallRet r = e.call(0xb662f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb43e7eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaReference_GetBooleanOrDefault
    ecx = esp + 0x1cu;
    e.w8(esi + 0x1cu, (u8)eax);
    e.sw8(esp + 0x528u, (u8)ebx);
    { e.retslot(esp - 4, 0xb43e91u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb43e91u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd61b50u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb43ea4u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb43ea4u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x52cu, 0x10u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb43eb5u); CallRet r = e.call(0xb662f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb43eb5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaReference_GetBooleanOrDefault
    ecx = esp + 0x1cu;
    e.w8(esi + 0x1du, (u8)eax);
    e.sw8(esp + 0x528u, (u8)ebx);
    { e.retslot(esp - 4, 0xb43ec8u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb43ec8u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd61b38u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb43edbu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb43edbu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x52cu, 0x11u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb43eecu); CallRet r = e.call(0xb662f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb43eecu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaReference_GetBooleanOrDefault
    ecx = esp + 0x1cu;
    e.w8(esi + 0x1eu, (u8)eax);
    e.sw8(esp + 0x528u, (u8)ebx);
    { e.retslot(esp - 4, 0xb43effu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb43effu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd61b24u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb43f12u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb43f12u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x52cu, 0x12u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb43f23u); CallRet r = e.call(0xb662f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb43f23u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaReference_GetBooleanOrDefault
    ecx = esp + 0x1cu;
    e.w8(esi + 0x1fu, (u8)eax);
    e.sw8(esp + 0x528u, (u8)ebx);
    { e.retslot(esp - 4, 0xb43f36u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb43f36u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd61b10u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb43f49u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb43f49u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0x3e7u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x52cu, 0x13u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb43f5du); CallRet r = e.call(0xb66380u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb43f5du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaReference_GetIntegerOrDefault
    ecx = esp + 0x1cu;
    e.w32(esi + 0x20u, eax);
    e.sw8(esp + 0x528u, (u8)ebx);
    { e.retslot(esp - 4, 0xb43f70u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb43f70u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd61afcu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb43f83u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb43f83u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x530u, 0x14u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb43f9cu); CallRet r = e.call(0xb685c0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb43f9cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ConstructStringOrDefault
    edi = eax;
    ebp = esi + 0x28u;
    { u32 A = ebp, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x528u, 0x15u);
    if (zf) goto L_b43fd2;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb43fb9u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb43fb9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b43fd2;
    eax = e.r32(ebp);
    edx = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(ebp + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb43fcfu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb43fcfu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b43fd2:;
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x528u, 0x14u);
    if (zf) goto L_b43ff9;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb43ff2u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb43ff2u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb43ff9u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb43ff9u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b43ff9:;
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x528u, (u8)ebx);
    { e.retslot(esp - 4, 0xb44009u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb44009u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd61ae4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4401cu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4401cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    edi = 0u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x52cu, 0x16u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4402eu); CallRet r = e.call(0xb662f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4402eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaReference_GetBooleanOrDefault
    ecx = esp + 0x1cu;
    e.w8(esi + 0x30u, (u8)eax);
    e.sw8(esp + 0x528u, (u8)ebx);
    { e.retslot(esp - 4, 0xb44041u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb44041u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd61ad8u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb44054u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb44054u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x52cu, 0x17u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb44065u); CallRet r = e.call(0xb662f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb44065u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaReference_GetBooleanOrDefault
    ecx = esp + 0x1cu;
    e.w8(esi + 0x31u, (u8)eax);
    e.sw8(esp + 0x528u, (u8)ebx);
    { e.retslot(esp - 4, 0xb44078u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb44078u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd61accu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4408bu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4408bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x52cu, 0x18u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4409bu); CallRet r = e.call(0xb662f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4409bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaReference_GetBooleanOrDefault
    ecx = esp + 0x1cu;
    e.w8(esi + 0x32u, (u8)eax);
    e.sw8(esp + 0x528u, (u8)ebx);
    { e.retslot(esp - 4, 0xb440aeu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb440aeu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd61ac0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb440c1u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb440c1u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x52cu, 0x19u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb440d1u); CallRet r = e.call(0xb662f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb440d1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaReference_GetBooleanOrDefault
    ecx = esp + 0x1cu;
    e.w8(esi + 0x45u, (u8)eax);
    e.sw8(esp + 0x528u, (u8)ebx);
    { e.retslot(esp - 4, 0xb440e4u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb440e4u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd61ab4u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb440f7u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb440f7u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x528u, 0x1au);
    { e.retslot(esp - 4, 0xb44106u); CallRet r = e.call(0xb660a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb44106u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsString
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x13u, (u8)eax);
    e.sw8(esp + 0x528u, (u8)ebx);
    { e.retslot(esp - 4, 0xb4411au); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4411au, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = e.sr8(esp + 0x13u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b44192;
    { u32 V = 0xd61ab4u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb44134u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb44134u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x528u, 0x1bu);
    { e.retslot(esp - 4, 0xb44143u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb44143u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    edi = eax;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebp = esi + 0x34u;
    if (zf) goto L_b4415d;
    edx = eax + 0x1u;
L_b44150:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b44150; }
    eax = (u32)(eax - edx);
    goto L_b4415f;
L_b4415d:;
    eax = 0u;
L_b4415f:;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb44169u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb44169u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.r32(ebp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b4417e;
    ebp = e.r32(ebp);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4417bu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4417bu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b4417e:;
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x528u, (u8)ebx);
    { e.retslot(esp - 4, 0xb4418eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4418eu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    edi = 0u;
    goto L_b441af;
L_b44192:;
    { u32 A = e.sr32(esp + 0x534u), B = (u32)(ebx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    ecx = esi + 0x34u;
    if (cf) goto L_b441a5;
    { u32 V = 0xd61aacu; esp -= 4; e.sw32(esp, V); }
    goto L_b441aa;
L_b441a5:;
    { u32 V = 0xd61aa4u; esp -= 4; e.sw32(esp, V); }
L_b441aa:;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb441afu); CallRet r = e.call(0x41e350u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb441afu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_AssignCString
L_b441af:;
    { u32 V = 0xd61a98u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb441c2u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb441c2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x528u, 0x1cu);
    { e.retslot(esp - 4, 0xb441d1u); CallRet r = e.call(0xb660a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb441d1u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsString
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x13u, (u8)eax);
    e.sw8(esp + 0x528u, (u8)ebx);
    { e.retslot(esp - 4, 0xb441e5u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb441e5u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = e.sr8(esp + 0x13u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b44262;
    { u32 V = 0xd61a98u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb441ffu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb441ffu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x528u, 0x1du);
    { e.retslot(esp - 4, 0xb4420eu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4420eu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    edi = eax;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebp = esi + 0x3cu;
    if (zf) goto L_b4422d;
    edx = eax + 0x1u;
    ebx = ebx;
L_b44220:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b44220; }
    eax = (u32)(eax - edx);
    goto L_b4422f;
L_b4422d:;
    eax = 0u;
L_b4422f:;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb44239u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb44239u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.r32(ebp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b4424e;
    ebp = e.r32(ebp);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4424bu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4424bu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b4424e:;
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x528u, (u8)ebx);
    { e.retslot(esp - 4, 0xb4425eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4425eu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    edi = 0u;
    goto L_b4427f;
L_b44262:;
    { u32 A = e.sr32(esp + 0x534u), B = (u32)(ebx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    ecx = esi + 0x3cu;
    if (cf) goto L_b44275;
    { u32 V = 0xd61a90u; esp -= 4; e.sw32(esp, V); }
    goto L_b4427a;
L_b44275:;
    { u32 V = 0xd61a88u; esp -= 4; e.sw32(esp, V); }
L_b4427a:;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4427fu); CallRet r = e.call(0x41e350u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4427fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_AssignCString
L_b4427f:;
    { u32 V = 0xd61a78u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb44292u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb44292u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x528u, 0x1eu);
    { e.retslot(esp - 4, 0xb442a1u); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb442a1u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x13u, (u8)eax);
    e.sw8(esp + 0x528u, (u8)ebx);
    { e.retslot(esp - 4, 0xb442b5u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb442b5u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = e.sr8(esp + 0x13u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b442fe;
    { u32 V = 0xd61a78u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb442cfu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb442cfu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = e.r32(0x108fe90u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = ecx + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esi + 0xb8u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x534u, 0x1fu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb442eeu); CallRet r = e.call(0xb579b0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb442eeu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderDescriptor_ReadRenderStates
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x528u, (u8)ebx);
    { e.retslot(esp - 4, 0xb442feu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb442feu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_b442fe:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x1cu, edi);
    e.sw32(esp + 0x20u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb44313u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb44313u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b44331;
    ecx = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd61a6cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4432eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4432eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b44331:;
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x34u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x48u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0x534u, 0x20u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4434eu); CallRet r = e.call(0xb439c0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4434eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderDescriptor_ReadCombinerTable
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x528u, (u8)ebx);
    if (zf) goto L_b44374;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4436du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4436du, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb44374u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb44374u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b44374:;
    edx = esp + 0x30u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb44380u); CallRet r = e.call(0xb41830u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb44380u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ShaderDescriptor_ReadSamplerTable
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xbu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x1cu, edi);
    e.sw32(esp + 0x20u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb44395u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb44395u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b443b3;
    ecx = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd61a60u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb443b0u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb443b0u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b443b3:;
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esi + 0xd0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0x534u, 0x21u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb443d3u); CallRet r = e.call(0xb419b0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb443d3u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderDescriptor_AppendFieldTable
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x528u, (u8)ebx);
    if (zf) goto L_b443f9;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb443f2u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb443f2u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb443f9u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb443f9u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b443f9:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xdu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x1cu, edi);
    e.sw32(esp + 0x20u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4440eu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4440eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4442c;
    edx = e.sr32(esp + 0x14u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd61a50u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb44429u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb44429u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b4442c:;
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0xdcu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x38u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0x534u, 0x22u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4444cu); CallRet r = e.call(0xb419b0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4444cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderDescriptor_AppendFieldTable
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x528u, (u8)ebx);
    if (zf) goto L_b44472;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4446bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4446bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb44472u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb44472u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b44472:;
    { u32 V = 0xd237a4u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb44485u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb44485u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x530u, 0x23u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4449eu); CallRet r = e.call(0xb685c0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4449eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ConstructStringOrDefault
    edi = eax;
    ebp = esi + 0xe8u;
    { u32 A = ebp, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x528u, 0x24u);
    if (zf) goto L_b444d7;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb444beu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb444beu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b444d7;
    eax = e.r32(ebp);
    edx = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(ebp + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb444d4u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb444d4u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b444d7:;
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x528u, 0x23u);
    if (zf) goto L_b444fe;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb444f7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb444f7u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb444feu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb444feu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b444fe:;
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x528u, (u8)ebx);
    { e.retslot(esp - 4, 0xb4450eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4450eu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd61a4cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb44521u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb44521u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x530u, 0x25u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4453au); CallRet r = e.call(0xb685c0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4453au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ConstructStringOrDefault
    edi = eax;
    ebp = esi + 0xf0u;
    { u32 A = ebp, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x528u, 0x26u);
    if (zf) goto L_b44573;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4455au); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4455au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b44573;
    eax = e.r32(ebp);
    ecx = e.r32(ebp + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb44570u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb44570u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b44573:;
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x528u, 0x25u);
    if (zf) goto L_b4459a;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb44593u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb44593u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4459au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4459au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b4459a:;
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x528u, (u8)ebx);
    { e.retslot(esp - 4, 0xb445aau); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb445aau, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd61a48u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb445bdu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb445bdu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x530u, 0x27u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb445d6u); CallRet r = e.call(0xb685c0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb445d6u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ConstructStringOrDefault
    edi = eax;
    esi = (u32)(esi + 0xf8u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x528u, 0x28u);
    if (zf) goto L_b4460e;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb445f6u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb445f6u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4460e;
    eax = e.r32(esi);
    edx = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(esi + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4460bu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4460bu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b4460e:;
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x528u, 0x27u);
    if (zf) goto L_b44635;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4462eu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4462eu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb44635u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb44635u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b44635:;
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x528u, (u8)ebx);
    { e.retslot(esp - 4, 0xb44645u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb44645u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x30u;
    e.sw8(esp + 0x528u, 0x0u);
    { e.retslot(esp - 4, 0xb44656u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb44656u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x58u;
    e.sw32(esp + 0x528u, 0xffffffffu);
    { e.retslot(esp - 4, 0xb4466au); CallRet r = e.call(0xb669a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4466au, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Close_00b669a0
    ecx = e.sr32(esp + 0x520u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x51cu);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb585a0 BSP_ShaderStateDefinitions_Initialize: 2091 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b585a0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc0959u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x14u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x14u, ebx);
    { e.retslot(esp - 4, 0xb585cdu); CallRet r = e.call(0xb56610u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb585cdu, 0); eax = r.eax; edx = r.edx; }   // BSP_ShaderStateDefinitionsBase_Construct
    esi = 0u;
    edi = ebx + 0x4u;
    e.w32(ebx, 0xd62260u);
    e.sw32(esp + 0x2cu, esi);
    e.w32(edi, esi);
    e.w32(edi + 0x4u, esi);
    e.w32(edi + 0x8u, esi);
    e.w32(ebx + 0x10u, esi);
    e.w32(ebx + 0x14u, esi);
    e.w32(ebx + 0x18u, esi);
    eax = ebx + 0x1cu;
    e.w32(eax, esi);
    e.w32(eax + 0x4u, esi);
    e.w32(eax + 0x8u, esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x6u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0x34u, 0x3u);
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb58612u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb58612u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b58630;
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd625d8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5862du); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5862du, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b58630:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58644u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58644u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b58660;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58659u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58659u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58660u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58660u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b58660:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb58675u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb58675u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b58693;
    edx = ebx + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd625d0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58690u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58690u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b58693:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x7u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb586a7u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb586a7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b586c3;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb586bcu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb586bcu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb586c3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb586c3u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b586c3:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb586d8u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb586d8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b586f6;
    ecx = ebx + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd625c8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb586f3u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb586f3u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b586f6:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x17u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5870au); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5870au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b58726;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5871fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5871fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58726u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58726u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b58726:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5873bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb5873bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b58759;
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd625bcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58756u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58756u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b58759:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1bu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5876du); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5876du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b58789;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58782u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58782u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58789u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58789u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b58789:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5879eu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb5879eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b587bc;
    edx = ebx + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd625b0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb587b9u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb587b9u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b587bc:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xfu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb587d0u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb587d0u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b587ec;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb587e5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb587e5u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb587ecu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb587ecu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b587ec:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb58801u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb58801u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b5881f;
    ecx = ebx + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd625a4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5881cu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5881cu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b5881f:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x19u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58833u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58833u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b5884f;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58848u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58848u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5884fu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5884fu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b5884f:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb58864u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb58864u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b58882;
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62598u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5887fu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5887fu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b58882:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x18u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0xau);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58896u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58896u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b588b2;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb588abu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb588abu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb588b2u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb588b2u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b588b2:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb588c7u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb588c7u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b588e5;
    edx = ebx + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd6258cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb588e2u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb588e2u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b588e5:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x16u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0xbu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb588f9u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb588f9u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b58915;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5890eu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5890eu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58915u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58915u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b58915:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x7u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5892au); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb5892au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b58948;
    ecx = ebx + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62584u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58945u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58945u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b58948:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xabu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0xcu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5895fu); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5895fu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b5897b;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58974u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58974u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5897bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5897bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b5897b:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb58990u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb58990u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b589ae;
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62578u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb589abu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb589abu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b589ae:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x13u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0xdu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb589c2u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb589c2u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b589de;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb589d7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb589d7u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb589deu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb589deu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b589de:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb589f3u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb589f3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b58a11;
    edx = ebx + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd6256cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58a0eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58a0eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b58a11:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x14u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0xeu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58a25u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58a25u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b58a41;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58a3au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58a3au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58a41u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58a41u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b58a41:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb58a56u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb58a56u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b58a74;
    ecx = ebx + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62558u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58a71u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58a71u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b58a74:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xa8u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0xfu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58a8bu); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58a8bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b58aa7;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58aa0u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58aa0u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58aa7u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58aa7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b58aa7:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x11u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb58abcu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb58abcu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b58ada;
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62544u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58ad7u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58ad7u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b58ada:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xbeu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0x10u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58af1u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58af1u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b58b0d;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58b06u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58b06u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58b0du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58b0du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b58b0d:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x11u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb58b22u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb58b22u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b58b40;
    edx = ebx + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62530u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58b3du); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58b3du, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b58b40:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xbfu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0x11u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58b57u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58b57u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b58b73;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58b6cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58b6cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58b73u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58b73u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b58b73:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x11u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb58b88u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb58b88u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b58ba6;
    ecx = ebx + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd6251cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58ba3u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58ba3u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b58ba6:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc0u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0x12u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58bbdu); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58bbdu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b58bd9;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58bd2u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58bd2u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58bd9u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58bd9u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b58bd9:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x14u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb58beeu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb58beeu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b58c0c;
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62504u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58c09u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58c09u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b58c0c:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xa1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0x13u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58c23u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58c23u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b58c3f;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58c38u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58c38u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58c3fu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58c3fu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b58c3f:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb58c54u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb58c54u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b58c72;
    edx = ebx + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd624f4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58c6fu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58c6fu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b58c72:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0x14u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58c89u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58c89u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b58ca5;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58c9eu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58c9eu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58ca5u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58ca5u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b58ca5:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x18u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb58cbau); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb58cbau, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b58cd8;
    ecx = ebx + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd624d8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58cd5u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58cd5u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b58cd8:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xceu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0x15u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58cefu); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58cefu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b58d0b;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58d04u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58d04u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58d0bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58d0bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b58d0b:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xdu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb58d20u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb58d20u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b58d3e;
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd624c8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58d3bu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58d3bu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b58d3e:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcfu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0x16u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58d55u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58d55u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b58d71;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58d6au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58d6au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58d71u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58d71u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b58d71:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb58d86u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb58d86u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b58da4;
    edx = ebx + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd624b8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58da1u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58da1u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b58da4:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0x17u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58dbbu); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58dbbu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b58dd7;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58dd0u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58dd0u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58dd7u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58dd7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b58dd7:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xdu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb58decu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb58decu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b58e0a;
    ecx = ebx + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd624a8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58e07u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58e07u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b58e0a:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x34u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0x18u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58e1eu); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58e1eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b58e3a;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58e33u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58e33u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58e3au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58e3au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b58e3a:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb58e4fu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb58e4fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b58e6d;
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd6249cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58e6au); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58e6au, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b58e6d:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x39u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0x19u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58e81u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58e81u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b58e9d;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58e96u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58e96u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58e9du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58e9du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b58e9d:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xbu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb58eb2u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb58eb2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b58ed0;
    edx = ebx + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62490u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58ecdu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58ecdu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b58ed0:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3au; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0x1au);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58ee4u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58ee4u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b58f00;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58ef9u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58ef9u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58f00u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58f00u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b58f00:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb58f15u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb58f15u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b58f33;
    ecx = ebx + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd6247cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58f30u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58f30u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b58f33:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3bu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0x1bu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58f47u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58f47u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b58f63;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58f5cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58f5cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58f63u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58f63u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b58f63:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb58f78u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb58f78u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b58f96;
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd6246cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58f93u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58f93u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b58f96:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x36u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0x1cu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58faau); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58faau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b58fc6;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58fbfu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58fbfu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58fc6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58fc6u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b58fc6:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xbu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb58fdbu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb58fdbu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b58ff9;
    edx = ebx + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62460u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb58ff6u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb58ff6u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b58ff9:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x35u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0x1du);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5900du); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5900du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b59029;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59022u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59022u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59029u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59029u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b59029:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xbu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5903eu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb5903eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b5905c;
    ecx = ebx + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62454u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59059u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59059u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b5905c:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x37u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0x1eu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59070u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59070u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b5908c;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59085u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59085u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5908cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5908cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b5908c:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xbu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb590a1u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb590a1u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b590bf;
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62448u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb590bcu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb590bcu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b590bf:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x38u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0x1fu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb590d3u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb590d3u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b590ef;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb590e8u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb590e8u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb590efu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb590efu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b590ef:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb59104u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb59104u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b59122;
    edx = ebx + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd6243cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5911fu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5911fu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b59122:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0x20u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59136u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59136u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b59152;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5914bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5914bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59152u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59152u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b59152:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb59167u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb59167u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b59185;
    ecx = ebx + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62430u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59182u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59182u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b59185:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc3u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0x21u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5919du); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5919du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b591b9;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb591b2u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb591b2u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb591b9u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb591b9u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b591b9:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x13u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb591ceu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb591ceu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b591ec;
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd6241cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb591e9u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb591e9u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b591ec:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xafu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0x22u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59204u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59204u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b59220;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59219u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59219u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59220u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59220u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b59220:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb59235u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb59235u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_b59253;
    edx = ebp + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62414u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59250u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59250u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b59253:;
    ebx = e.sr32(esp + 0x14u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    ebx = (u32)(ebx + 0x10u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x38u, 0x23u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5926eu); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5926eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b5928a;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59283u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59283u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5928au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5928au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b5928a:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5929fu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb5929fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_b592bd;
    ecx = ebp + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd6240cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb592bau); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb592bau, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b592bd:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x38u, 0x24u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb592d1u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb592d1u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b592ed;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb592e6u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb592e6u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb592edu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb592edu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b592ed:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb59302u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb59302u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_b59320;
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62404u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5931du); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5931du, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b59320:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x38u, 0x25u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59334u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59334u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b59350;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59349u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59349u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59350u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59350u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b59350:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xbu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb59365u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb59365u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_b59383;
    edx = ebp + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd623f8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59380u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59380u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b59383:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x38u, 0x26u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59397u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59397u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b593b3;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb593acu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb593acu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb593b3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb593b3u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b593b3:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb593c8u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb593c8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_b593e6;
    ecx = ebp + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd623ecu; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb593e3u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb593e3u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b593e6:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x38u, 0x27u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb593fau); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb593fau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b59416;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5940fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5940fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59416u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59416u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b59416:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5942bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb5942bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_b59449;
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd623e0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59446u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59446u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b59449:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x6u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x38u, 0x28u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5945du); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5945du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b59479;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59472u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59472u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59479u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59479u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b59479:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5948eu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb5948eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_b594ac;
    edx = ebp + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd623d4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb594a9u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb594a9u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b594ac:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x7u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x38u, 0x29u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb594c0u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb594c0u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b594dc;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb594d5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb594d5u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb594dcu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb594dcu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b594dc:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xdu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb594f1u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb594f1u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_b5950f;
    ecx = ebp + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd623c4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5950cu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5950cu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b5950f:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x38u, 0x2au);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59524u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59524u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b59540;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59539u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59539u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59540u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59540u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b59540:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb59555u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb59555u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_b59573;
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd623b4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59570u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59570u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b59573:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x38u, 0x2bu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59587u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59587u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b595a3;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5959cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5959cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb595a3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb595a3u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b595a3:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xdu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb595b8u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb595b8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_b595d6;
    edx = ebp + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd623a4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb595d3u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb595d3u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b595d6:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x38u, 0x2cu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb595eau); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb595eau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b59606;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb595ffu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb595ffu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59606u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59606u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b59606:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xbu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5961bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb5961bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_b59639;
    ecx = ebp + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62398u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59636u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59636u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b59639:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xbu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x38u, 0x2du);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5964du); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5964du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b59669;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59662u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59662u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59669u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59669u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b59669:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5967eu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb5967eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_b5969c;
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62388u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59699u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59699u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b5969c:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x38u, 0x2eu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb596b0u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb596b0u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b596cc;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb596c5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb596c5u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb596ccu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb596ccu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b596cc:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb596e1u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb596e1u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_b596ff;
    edx = ebp + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd6237cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb596fcu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb596fcu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b596ff:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xdu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x38u, 0x2fu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59713u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59713u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b5972f;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59728u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59728u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5972fu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5972fu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b5972f:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x7u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb59744u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb59744u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_b59762;
    ecx = ebp + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62374u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5975fu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5975fu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b59762:;
    ebx = e.sr32(esp + 0x14u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    ebx = (u32)(ebx + 0x1cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x38u, 0x30u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5977du); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5977du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b59799;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59792u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59792u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59799u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59799u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b59799:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb597aeu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb597aeu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_b597cc;
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62368u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb597c9u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb597c9u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b597cc:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x38u, 0x31u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb597e0u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb597e0u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b597fc;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb597f5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb597f5u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb597fcu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb597fcu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b597fc:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb59811u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb59811u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_b5982f;
    edx = ebp + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd6235cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5982cu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5982cu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b5982f:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x38u, 0x32u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59843u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59843u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b5985f;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59858u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59858u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5985fu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5985fu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b5985f:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x7u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb59874u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb59874u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_b59892;
    ecx = ebp + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62354u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5988fu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5988fu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b59892:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x38u, 0x33u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb598a6u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb598a6u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b598c2;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb598bbu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb598bbu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb598c2u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb598c2u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b598c2:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb598d7u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb598d7u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_b598f5;
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62348u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb598f2u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb598f2u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b598f5:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x38u, 0x34u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59909u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59909u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b59925;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5991eu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5991eu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59925u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59925u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b59925:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5993au); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb5993au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_b59958;
    edx = ebp + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd6233cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59955u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59955u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b59958:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x6u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x38u, 0x35u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5996cu); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5996cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b59988;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59981u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59981u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59988u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59988u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b59988:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5999du); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb5999du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_b599bb;
    ecx = ebp + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd6232cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb599b8u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb599b8u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b599bb:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x7u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x38u, 0x36u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb599d0u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb599d0u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b599ec;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb599e5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb599e5u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb599ecu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb599ecu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b599ec:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb59a01u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb59a01u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_b59a1f;
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd6231cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59a1cu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59a1cu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b59a1f:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x38u, 0x37u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59a34u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59a34u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b59a50;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59a49u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59a49u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59a50u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59a50u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b59a50:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb59a65u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb59a65u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_b59a83;
    edx = ebp + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd6230cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59a80u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59a80u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b59a83:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x38u, 0x38u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59a98u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59a98u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b59ab4;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59aadu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59aadu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59ab4u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59ab4u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b59ab4:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb59ac9u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb59ac9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_b59ae7;
    ecx = ebp + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd622fcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59ae4u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59ae4u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b59ae7:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x38u, 0x39u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59afcu); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59afcu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b59b18;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59b11u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59b11u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59b18u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59b18u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b59b18:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xdu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb59b2du); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb59b2du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_b59b4b;
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd622ecu; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59b48u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59b48u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b59b4b:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xbu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x38u, 0x3au);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59b5fu); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59b5fu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b59b7b;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59b74u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59b74u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59b7bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59b7bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b59b7b:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xdu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb59b90u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb59b90u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_b59bae;
    edx = ebp + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd622dcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59babu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59babu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b59bae:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x16u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x38u, 0x3bu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59bc3u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59bc3u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b59bdf;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59bd8u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59bd8u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59bdfu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59bdfu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b59bdf:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb59bf4u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb59bf4u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_b59c12;
    ecx = ebp + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd622ccu; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59c0fu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59c0fu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b59c12:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x17u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x38u, 0x3cu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59c27u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59c27u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b59c43;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59c3cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59c3cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59c43u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59c43u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b59c43:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x15u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb59c58u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb59c58u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_b59c76;
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd622b4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59c73u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59c73u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b59c76:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x18u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x38u, 0x3du);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59c8au); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59c8au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b59ca6;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59c9fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59c9fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59ca6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59ca6u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b59ca6:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb59cbbu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb59cbbu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_b59cd9;
    edx = ebp + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd622a0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59cd6u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59cd6u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b59cd9:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1au; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x38u, 0x3eu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59cedu); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59cedu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b59d09;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59d02u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59d02u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59d09u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59d09u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b59d09:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb59d1eu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb59d1eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_b59d3c;
    ecx = ebp + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd6228cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59d39u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59d39u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b59d3c:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1bu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x38u, 0x3fu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59d50u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59d50u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b59d6c;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59d65u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59d65u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59d6cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59d6cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b59d6c:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb59d81u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb59d81u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_b59d9f;
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62278u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59d9cu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59d9cu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b59d9f:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x38u, 0x40u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59db3u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59db3u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b59dcf;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59dc8u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59dc8u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59dcfu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59dcfu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b59dcf:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xfu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb59de4u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb59de4u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_b59e02;
    edx = ebp + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62268u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59dffu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59dffu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b59e02:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x38u, 0x41u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59e16u); CallRet r = e.call(0xb58200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59e16u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderStateDefinitions_Register
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x3u);
    if (zf) goto L_b59e32;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebp = (u32)(ebp + 0x1u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59e2bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59e2bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb59e32u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb59e32u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b59e32:;
    ecx = e.sr32(esp + 0x24u);
    eax = e.sr32(esp + 0x14u);
    edi = e.sr32(esp); esp += 4;
    ;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb6ef20 BSP_Node_PopulateIntersectingPointLight: 121 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b6ef20(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0xcu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    edi = e.r32(esi);
    edi = (u32)(edi + 0xcu);
    { e.retslot(esp - 4, 0xb6ef31u); CallRet r = e.call(0xb8e600u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb6ef31u, 0); edx = r.edx; eax = r.eax; }   // BSP_Group_GetCurrentType
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edi);
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6ef38u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xb6ef38u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x18u);
    if (zf) goto L_b6efb1;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x48u);
    ecx = esi;
    { e.retslot(esp - 4, 0xb6ef49u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb6ef49u, 0); eax = r.eax; edx = r.edx; }   // 
    s0 = ld(e.rf(edi + 0x1ecu));
    s0 = xsub<PC>(s0, ld(e.rf(eax)));
    ecx = esp + 0x8u;
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(edi + 0x1f0u));
    s0 = xsub<PC>(s0, ld(e.rf(eax + 0x4u)));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(edi + 0x1f4u));
    s0 = xsub<PC>(s0, ld(e.rf(eax + 0x8u)));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(edi + 0x1f8u));
    e.swf(esp + 0x18u, st32(s0));
    { e.retslot(esp - 4, 0xb6ef82u); CallRet r = e.call(0x419440u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xb6ef82u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector3f_Length
    edx = e.r32(esi);
    e.sw64f(esp + 0x8u, s0);
    eax = e.r32(edx + 0x48u);
    ecx = esi;
    { e.retslot(esp - 4, 0xb6ef8fu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb6ef8fu, 0); eax = r.eax; edx = r.edx; }   // 
    s0 = ld(e.rf(eax + 0xcu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s1 = e.sr64f(esp + 0x8u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_b6f07f;
    goto L_b6f062;
L_b6efb1:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.r32(esi);
    ebx = (u32)(ebx + 0xcu);
    { e.retslot(esp - 4, 0xb6efbcu); CallRet r = e.call(0xb74310u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb6efbcu, 0); edx = r.edx; eax = r.eax; }   // BSP_GeneratedModel_GetCurrentType
    edx = e.r32(ebx);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6efc3u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb6efc3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b6eff1;
    ebx = e.r32(esi);
    ebx = (u32)(ebx + 0xcu);
    { e.retslot(esp - 4, 0xb6efd1u); CallRet r = e.call(0xb8f920u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb6efd1u, 0); edx = r.edx; eax = r.eax; }   // BSP_SkinModel_GetCurrentType
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(ebx);
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6efd8u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xb6efd8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b6eff1;
    ebx = e.r32(esi);
    ebx = (u32)(ebx + 0xcu);
    { e.retslot(esp - 4, 0xb6efe6u); CallRet r = e.call(0xb8f9c0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb6efe6u, 0); edx = r.edx; eax = r.eax; }   // 
    edx = e.r32(ebx);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6efedu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb6efedu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b6f061;
L_b6eff1:;
    eax = e.r32(esi);
    edx = e.r32(eax + 0x48u);
    ecx = esi;
    { e.retslot(esp - 4, 0xb6effau); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb6effau, 0); eax = r.eax; edx = r.edx; }   // 
    s0 = ld(e.rf(edi + 0x1ecu));
    s0 = xsub<PC>(s0, ld(e.rf(eax)));
    ecx = esp + 0xcu;
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(edi + 0x1f0u));
    s0 = xsub<PC>(s0, ld(e.rf(eax + 0x4u)));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(edi + 0x1f4u));
    s0 = xsub<PC>(s0, ld(e.rf(eax + 0x8u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(edi + 0x1f8u));
    e.swf(esp + 0x1cu, st32(s0));
    { e.retslot(esp - 4, 0xb6f033u); CallRet r = e.call(0x419440u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xb6f033u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector3f_Length
    eax = e.r32(esi);
    e.sw64f(esp + 0xcu, s0);
    edx = e.r32(eax + 0x48u);
    ecx = esi;
    { e.retslot(esp - 4, 0xb6f040u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb6f040u, 0); eax = r.eax; edx = r.edx; }   // 
    s0 = ld(e.rf(eax + 0xcu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = e.sr64f(esp + 0xcu);
    s1 = ld(e.srf(esp + 0x1cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_b6f061;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6f061u); CallRet r = e.call(0xb6eed0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb6f061u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Node_AppendRawPointLight
L_b6f061:;
    ebx = e.sr32(esp); esp += 4;
L_b6f062:;
    esi = e.r32(esi + 0x34u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b6f07f;
L_b6f070:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6f078u); CallRet r = e.call(0xb6ef20u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb6f078u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Node_PopulateIntersectingPointLight
    esi = e.r32(esi + 0x3cu);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b6f070; }
L_b6f07f:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb4bf30 BSP_D3D9LogicalIndexStream_Construct: 208 lenh exe, ret 0xc
template <int PC, class E> CallRet l_b4bf30(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbf9d0u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x18u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebp = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = 0x1u;
    e.w32(ebp, 0xceb130u);
    e.sw32(esp + 0x1cu, ebp);
    e.w32(ebp + 0x4u, edi);
    ebx = 0u;
    e.w32(ebp, 0xd61de0u);
    e.w32(ebp + 0x8u, ebx);
    e.w32(ebp + 0x1cu, ebx);
    e.w32(ebp + 0x20u, ebx);
    { u8 A = e.r8(0x108d6dcu), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x30u, ebx);
    if (zf) goto L_b4bf92;
    ecx = e.r32(0xf8d394u);
    e.sw32(esp + 0x24u, ecx);
    { e.retslot(esp - 4, 0xb4bf8eu); CallRet r = e.call(0xb33ad0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4bf8eu, 0); eax = r.eax; edx = r.edx; }   // BSP_Renderer_EnterOptionalGuard
    e.sw8(esp + 0x20u, (u8)eax);
L_b4bf92:;
    ecx = e.sr32(esp + 0x40u);
    eax = ecx;
    eax = (u32)(eax & 0xfu);
    { u32 A = eax, B = (u32)(0x3u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw8(esp + 0x30u, 0x1u);
    e.sw32(esp + 0x10u, ebx);
    if (!(cf||zf)) goto L_b4bfd4;
    switch (e.r32(eax * 4 + 0xb4c1d8u)) { case 0xb4bfb0u: goto L_b4bfb0; case 0xb4bfbcu: goto L_b4bfbc; case 0xb4bfc2u: goto L_b4bfc2; case 0xb4bfccu: goto L_b4bfcc; default: return e.trap(0xb4bfa9u); }
L_b4bfb0:;
    e.sw32(esp + 0x14u, ebx);
    ecx = (u32)(ecx | 0x10000u);
    goto L_b4bfd4;
L_b4bfbc:;
    e.sw32(esp + 0x14u, edi);
    goto L_b4bfd4;
L_b4bfc2:;
    e.sw32(esp + 0x14u, 0x2u);
    goto L_b4bfd4;
L_b4bfcc:;
    e.sw32(esp + 0x14u, 0x3u);
L_b4bfd4:;
    { u8 A = (u8)ecx, B = (u8)(0x10u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b4bfdd;
    e.sw32(esp + 0x10u, edi);
L_b4bfdd:;
    eax = ecx;
    eax = (u32)(eax & 0xf00u);
    { u32 A = eax, B = (u32)(0x300u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) goto L_b4c013;
    if (zf) goto L_b4c00c;
    { u32 A = eax, B = (u32)(0x100u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4c005;
    { u32 A = eax, B = (u32)(0x200u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b4c033;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x4000u));
    goto L_b4c033;
L_b4c005:;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x2u));
    goto L_b4c033;
L_b4c00c:;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x40u));
    goto L_b4c033;
L_b4c013:;
    { u32 A = eax, B = (u32)(0x400u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4c02b;
    { u32 A = eax, B = (u32)(0x500u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b4c033;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x80u));
    goto L_b4c033;
L_b4c02b:;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x100u));
L_b4c033:;
    eax = ecx;
    eax = (u32)(eax & 0xf000u);
    { u32 A = eax, B = (u32)(0x1000u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b4c049;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x200u));
L_b4c049:;
    ecx = (u32)(ecx & 0xf0000u);
    { u32 A = ecx, B = (u32)(0x10000u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b4c05c;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x8u));
L_b4c05c:;
    ecx = e.r32(0xf8d394u);
    e.sw32(esp + 0x18u, ebx);
    { e.retslot(esp - 4, 0xb4c06bu); CallRet r = e.call(0xb1fef0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4c06bu, 0); edx = r.edx; eax = r.eax; }   // BSP_D3D9Renderer_GetDevice
    esi = e.sr32(esp + 0x3cu);
    ecx = esi;
    { u32 A = ecx, B = (u32)(0x65u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (zf) goto L_b4c085;
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (zf) goto L_b4c07e;
    ecx = 0u;
    goto L_b4c08a;
L_b4c07e:;
    ecx = 0x4u;
    goto L_b4c08a;
L_b4c085:;
    ecx = 0x2u;
L_b4c08a:;
    edx = e.r32(eax);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edi = esp + 0x1cu;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = e.sr32(esp + 0x1cu); esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x1cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x4cu);
    ecx = ecx * edi;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x6cu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0xb4c0aau); CallRet r = e.call(eax, ecx, A, 7, RET_EAX, edx); e.popchk(0xb4c0aau, 7); eax = r.eax; edx = r.edx; esp += 28; }   // 
    { u32 A = e.sr32(esp + 0x18u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b4c113;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4c113;
    { u32 A = eax, B = (u32)(0x8876017cu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4c113;
    { u32 A = eax, B = (u32)(0x8007000eu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4c113;
    ecx = e.r32(0xf8d394u);
    { e.retslot(esp - 4, 0xb4c0cdu); CallRet r = e.call(0xb29670u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4c0cdu, 0); eax = r.eax; edx = r.edx; }   // BSP_D3D9Renderer_RecreateDevice
    ecx = e.r32(0xf8d394u);
    { e.retslot(esp - 4, 0xb4c0d8u); CallRet r = e.call(0xb1fef0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4c0d8u, 0); edx = r.edx; eax = r.eax; }   // BSP_D3D9Renderer_GetDevice
    ecx = esi;
    { u32 A = ecx, B = (u32)(0x65u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (zf) goto L_b4c0ef;
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (zf) goto L_b4c0e8;
    ecx = 0u;
    goto L_b4c0f4;
L_b4c0e8:;
    ecx = 0x4u;
    goto L_b4c0f4;
L_b4c0ef:;
    ecx = 0x2u;
L_b4c0f4:;
    edx = e.r32(eax);
    ecx = ecx * edi;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = esp + 0x1cu;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0x1cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0x1cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x6cu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0xb4c111u); CallRet r = e.call(eax, ecx, A, 7, RET_EAX, edx); e.popchk(0xb4c111u, 7); eax = r.eax; edx = r.edx; esp += 28; }   // 
    ebx = 0u;
L_b4c113:;
    { u32 V = 0x2cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4c11au); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4c11au, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4c151;
    e.w32(eax, 0xceb130u);
    e.w32(eax + 0x4u, 0x1u);
    e.w32(eax + 0x8u, ebx);
    e.w32(eax + 0xcu, ebx);
    e.w32(eax + 0x10u, ebx);
    e.w32(eax, 0xd61e10u);
    e.w32(eax + 0x14u, ebx);
    e.w32(eax + 0x18u, ebx);
    e.w32(eax + 0x1cu, ebx);
    e.w32(eax + 0x20u, ebx);
    e.w32(eax + 0x28u, ebx);
    e.w32(eax + 0x24u, ebx);
    goto L_b4c153;
L_b4c151:;
    eax = 0u;
L_b4c153:;
    ecx = esi;
    { u32 A = ecx, B = (u32)(0x65u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    e.w32(ebp + 0x8u, eax);
    if (zf) goto L_b4c16d;
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (zf) goto L_b4c166;
    edx = 0u;
    goto L_b4c172;
L_b4c166:;
    edx = 0x4u;
    goto L_b4c172;
L_b4c16d:;
    edx = 0x2u;
L_b4c172:;
    edx = edx * edi;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(esp + 0x44u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(esp + 0x20u);
    ecx = eax;
    eax = e.r32(eax);
    eax = e.r32(eax + 0x14u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4c189u); CallRet r = e.call(eax, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4c189u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    eax = e.sr32(esp + 0x18u);
    ecx = e.r32(eax);
    edx = e.r32(ecx + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4c195u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4c195u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.sr32(esp + 0x40u);
    e.w32(ebp + 0xcu, ebx);
    e.w32(ebp + 0x10u, eax);
    e.w32(ebp + 0x14u, edi);
    e.w32(ebp + 0x18u, esi);
    { u8 A = e.r8(0x108d6dcu), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x30u, (u8)ebx);
    if (zf) goto L_b4c1bf;
    ecx = e.sr32(esp + 0x20u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x28u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4c1bfu); CallRet r = e.call(0xb33b00u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4c1bfu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Renderer_LeaveOptionalGuard
L_b4c1bf:;
    ecx = e.sr32(esp + 0x28u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    eax = ebp;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x24u);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0xb5eff0 BSP_MaterialPass_RemoveSamplerSlot: 58 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b5eff0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0xcu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
    ebx = ebx;
L_b5f000:;
    esi = e.r32(ebx + 0x20u);
    ecx = e.r32(esi + 0xcu);
    eax = 0u;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5f01e;
    edx = e.r32(esi + 0x8u);
L_b5f010:;
    { u32 A = e.r32(edx), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b5f025;
    eax = (u32)(eax + 0x1u);
    edx = (u32)(edx + 0xcu);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b5f010; }
L_b5f01e:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_b5f025:;
    ecx = (u32)(ecx + 0xffffffffu);
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b5f054;
    ecx = esi;
    edx = e.r32(ecx + 0xcu);
    ecx = e.r32(ecx + 0x8u);
    edx = edx + edx * 2;
    ecx = ecx + edx * 4 - 0xcu;
    edx = eax + eax * 2;
    eax = e.r32(esi + 0x8u);
    eax = eax + edx * 4;
    edx = e.r32(ecx);
    e.w32(eax, edx);
    edx = e.r32(ecx + 0x4u);
    e.w32(eax + 0x4u, edx);
    ecx = e.r32(ecx + 0x8u);
    e.w32(eax + 0x8u, ecx);
L_b5f054:;
    eax = e.r32(ebx + 0x20u);
    edi = e.r32(eax + 0xcu);
    edi = (u32)(edi - 0x1u);
    { u32 A = edi, B = (u32)(e.r32(eax + 0x10u)); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    esi = eax + 0x8u;
    if ((zf||sf!=of)) goto L_b5f06d;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb5f06du); CallRet r = e.call(0xb40be0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb5f06du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_MaterialSamplerStates_Reserve
L_b5f06d:;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_b5f07b;
L_b5f072:;
    e.w32(esi + 0x4u, (u32)(e.r32(esi + 0x4u) + 0xffffffffu));
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b5f072; }
L_b5f07b:;
    e.w32(esi + 0x4u, edi);
    e.tick(); goto L_b5f000;
}

// 0xb60f60 BSP_VertexShader_CompileWithDiagnostics: 215 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b60f60(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc1398u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x38u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebp = ecx;
    ecx = e.r32(0xf8d394u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = edx;
    { e.retslot(esp - 4, 0xb60f8bu); CallRet r = e.call(0xb1fef0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb60f8bu, 0); eax = r.eax; edx = r.edx; }   // BSP_D3D9Renderer_GetDevice
    edx = e.sr32(esp + 0x58u);
    e.sw32(esp + 0x1cu, eax);
    ebx = 0u;
    eax = edx;
    e.sw32(esp + 0x10u, ebx);
    e.sw32(esp + 0x18u, ebx);
    edi = eax + 0x1u;
L_b60fa2:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b60fa2; }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1200u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd582a0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax - edi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28), e.sr32(esp + 32), e.sr32(esp + 36)}; e.retslot(esp - 4, 0xb60fccu); CallRet r = e.call(0xc2e00au, ecx, A, 10, RET_EAX, edx); e.popchk(0xb60fccu, 10); eax = r.eax; edx = r.edx; esp += 40; }   // 
    ecx = e.sr32(esp + 0x10u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b611a7;
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x1cu, ebx);
    eax = e.r32(ecx);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(eax + 0xcu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb60febu); CallRet r = e.call(ecx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb60febu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb60ff1u); CallRet r = e.call(0xc2e004u, ecx, A, 4, RET_EAX, edx); e.popchk(0xb60ff1u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    esi = e.r32(0x109ceecu);
    { u32 V = 0xd62b10u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb61005u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb61005u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    edi = eax;
    { u32 V = 0xd62b00u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.sw32(esp + 0x54u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6101du); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb6101du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x2cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x58u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6102fu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb6102fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x3u);
    ecx = eax;
    e.sw8(esp + 0x58u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb61042u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb61042u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = e.r32(esi);
    { u32 V = 0x35u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x4u);
    ecx = esi;
    e.sw8(esp + 0x58u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb61053u); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); e.popchk(0xb61053u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    esi = eax;
    eax = e.sr32(esp + 0x24u);
    e.sw8(esp + 0x50u, (u8)ebx);
    ebx = 0u;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6107a;
    ecx = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb61073u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb61073u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6107au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb6107au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6107a:;
    ecx = e.sr32(esp + 0x2cu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x50u, 0x2u);
    if (zf) goto L_b6109e;
    eax = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb61097u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb61097u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6109eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb6109eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6109e:;
    ecx = e.sr32(esp + 0x34u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x50u, 0x1u);
    if (zf) goto L_b610c2;
    eax = e.sr32(esp + 0x30u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb610bbu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb610bbu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb610c2u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb610c2u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b610c2:;
    ecx = e.sr32(esp + 0x3cu);
    edi = (u32)(edi | 0xffffffffu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x50u, edi);
    if (zf) goto L_b610e8;
    eax = e.sr32(esp + 0x38u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb610e1u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb610e1u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb610e8u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb610e8u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b610e8:;
    eax = e.sr32(esp + 0x14u);
    ecx = e.r32(eax);
    edx = e.r32(ecx + 0xcu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb610f4u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb610f4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x44u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb610feu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb610feu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    edx = e.r32(esi);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x5cu);
    ecx = esi;
    e.sw32(esp + 0x58u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb61111u); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); e.popchk(0xb61111u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    eax = e.sr32(esp + 0x44u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x50u, edi);
    if (zf) goto L_b61134;
    ecx = e.sr32(esp + 0x40u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6112du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb6112du, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb61134u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb61134u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b61134:;
    ecx = esi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6113eu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb6113eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b6114a;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0xb6114au); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb6114au, 0); eax = r.eax; edx = r.edx; }   // 
L_b6114a:;
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6115e;
    ecx = e.r32(eax);
    edx = e.r32(ecx + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6115au); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb6115au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.sw32(esp + 0x14u, ebx);
L_b6115e:;
    eax = e.sr32(esp + 0x5cu);
    edi = e.sr32(esp + 0x1cu);
    esi = e.r32(edi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.sr32(esp + 0x14u);
    ecx = e.r32(eax);
    edx = e.r32(ecx + 0xcu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb61175u); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); e.popchk(0xb61175u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(esi + 0x16cu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6117fu); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); e.popchk(0xb6117fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    esi = eax;
    eax = e.sr32(esp + 0x10u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b61195;
    ecx = e.r32(eax);
    edx = e.r32(ecx + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb61191u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb61191u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.sw32(esp + 0x10u, ebx);
L_b61195:;
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b611a5;
    ecx = e.r32(eax);
    edx = e.r32(ecx + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb611a5u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb611a5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b611a5:;
    eax = esi;
L_b611a7:;
    ecx = e.sr32(esp + 0x48u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x44u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb3df40 BSP_CubeTexture_ReloadFromFile: 110 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b3df40(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x20u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    ecx = e.r32(0x109ceecu);
    eax = e.r32(ecx);
    eax = e.r32(eax + 0x4u);
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    edx = edi + 0x8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb3df5au); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); e.popchk(0xb3df5au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    esi = eax;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x18u);
    ecx = esi;
    { e.retslot(esp - 4, 0xb3df65u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb3df65u, 0); eax = r.eax; edx = r.edx; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esi;
    if (!zf) goto L_b3df7a;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3df74u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3df74u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x20u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_b3df7a:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xb3df80u); CallRet r = e.call(0xbef750u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb3df80u, 0); eax = r.eax; edx = r.edx; }   // BSP_Stream_ConvertToMemory
    ecx = esi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ebx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3df8cu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb3df8cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b3df98;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0xb3df98u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb3df98u, 0); eax = r.eax; edx = r.edx; }   // 
L_b3df98:;
    esi = e.r32(0xf8d394u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.r32(esi);
    ecx = edi;
    { e.retslot(esp - 4, 0xb3dfa8u); CallRet r = e.call(0xb33e40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb3dfa8u, 0); eax = r.eax; edx = r.edx; }   // BSP_LogicalTextureBase_GetNameAddress
    edx = e.r32(ebp + 0x6cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3dfb0u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3dfb0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.r32(edi + 0x10u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    esi = edi + 0x10u;
    if (zf) goto L_b3dfc8;
    ecx = e.r32(eax);
    edx = e.r32(ecx + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3dfc2u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3dfc2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi, 0x0u);
L_b3dfc8:;
    ecx = e.r32(0xf8d394u);
    { e.retslot(esp - 4, 0xb3dfd3u); CallRet r = e.call(0xb1fef0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb3dfd3u, 0); eax = r.eax; edx = r.edx; }   // BSP_D3D9Renderer_GetDevice
    ebp = eax;
    eax = e.r32(ebx);
    edx = e.r32(eax + 0x30u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { e.retslot(esp - 4, 0xb3dfdfu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb3dfdfu, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb3dfe7u); CallRet r = e.call(0xbef610u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb3dfe7u, 0); eax = r.eax; edx = r.edx; }   // BSP_MemoryStream_GetData
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb3dfeeu); CallRet r = e.call(0xc2dfe0u, ecx, A, 4, RET_EAX, edx); e.popchk(0xb3dfeeu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    eax = e.r32(esi);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp); esp += 4;
    if (zf) goto L_b3e01f;
    ecx = e.r32(eax);
    edx = esp + 0xcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(ecx + 0x44u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb3e004u); CallRet r = e.call(eax, ecx, A, 3, RET_EAX, edx); e.popchk(0xb3e004u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    ecx = e.sr32(esp + 0x24u);
    esi = e.r32(esi);
    e.w32(edi + 0x24u, ecx);
    edx = e.r32(esi);
    eax = e.r32(edx + 0x34u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3e015u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3e015u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.sr32(esp + 0xcu);
    e.w32(edi + 0x14u, eax);
    e.w32(edi + 0x18u, ecx);
L_b3e01f:;
    edx = ebx + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3e029u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb3e029u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b3e03b;
    eax = e.r32(ebx);
    edx = e.r32(eax);
    ecx = ebx;
    ebx = e.sr32(esp); esp += 4;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x20u);
    { e.ret_esp(esp + 4u); return e.call(edx, ecx, nullptr, 0, RET_EAX, edx); }   // jmp 
L_b3e03b:;
    ebx = e.sr32(esp); esp += 4;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x20u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb3cfa0 BSP_VolumeTexture_ConstructNamed: 49 lenh exe, ret 0xc
template <int PC, class E> CallRet l_b3cfa0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbed48u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x20u);
    eax = e.sr32(esp + 0x38u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x3cu);
    esi = ecx;
    ecx = e.sr32(esp + 0x38u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb3cfd6u); CallRet r = e.call(0xb342d0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb3cfd6u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_LogicalTextureBase_ConstructNamed_D5F2C0
    eax = 0u;
    ecx = esp + 0xcu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.w32(esi, 0xd618b0u);
    e.w32(esi + 0x30u, eax);
    edx = e.r32(edi);
    edx = e.r32(edx + 0x44u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x3cu, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb3cff3u); CallRet r = e.call(edx, ecx, A, 3, RET_EAX, edx); e.popchk(0xb3cff3u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    eax = e.sr32(esp + 0x1cu);
    ecx = e.sr32(esp + 0x20u);
    edx = e.sr32(esp + 0x24u);
    e.w32(esi + 0x28u, ecx);
    e.w32(esi + 0x24u, eax);
    e.w32(esi + 0x2cu, edx);
    eax = e.r32(edi);
    ecx = e.r32(eax + 0x34u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3d010u); CallRet r = e.call(ecx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3d010u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = e.sr32(esp + 0xcu);
    ecx = e.sr32(esp + 0x28u);
    e.w32(esi + 0x14u, eax);
    e.w32(esi + 0x18u, edx);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x2cu);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0xb4b850 BSP_D3D9IndexBuffer_Lock: 58 lenh exe, ret 0x14
template <int PC, class E> CallRet l_b4b850(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0xcu);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0x1cu);
    eax = (u32)(eax + ebx);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x18u)); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b4b868;
    { e.retslot(esp - 4, 0xb4b868u); CallRet r = e.call(0x4c14c0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4b868u, 0); eax = r.eax; edx = r.edx; }   // BSP_DiagnosticSink_GetOrCreate
L_b4b868:;
    { u8 A = e.sr8(esp + 0x20u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x18u, 0x0u);
    edi = 0x800u;
    if (zf) goto L_b4b882;
    edi = 0x810u;
L_b4b882:;
    { u32 A = e.r32(esi + 0x14u), B = (u32)(0x1000u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b4b8a8;
    { u32 A = e.r32(esi + 0x1cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = 0x1000u;
    if (!zf) goto L_b4b89b;
    edi = 0x2000u;
L_b4b89b:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b4b8a4;
    { e.retslot(esp - 4, 0xb4b8a4u); CallRet r = e.call(0x4c14c0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4b8a4u, 0); eax = r.eax; edx = r.edx; }   // BSP_DiagnosticSink_GetOrCreate
L_b4b8a4:;
    e.w32(esi + 0x24u, (u32)(e.r32(esi + 0x24u) + 0x1u));
L_b4b8a8:;
    eax = e.r32(esi + 0x28u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x14u);
    if (zf) goto L_b4b8ce;
    ecx = e.r32(eax);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.r32(esi + 0x1cu);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + ebx);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(ecx + 0x2cu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0xb4b8c8u); CallRet r = e.call(eax, ecx, A, 5, RET_EAX, edx); e.popchk(0xb4b8c8u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // 
    eax = e.sr32(esp + 0x18u);
    goto L_b4b8da;
L_b4b8ce:;
    eax = 0xf8d4b8u;
    e.w32(esi + 0x1cu, 0x0u);
L_b4b8da:;
    ecx = e.r32(esi + 0x1cu);
    edx = e.sr32(esp + 0x20u);
    e.w32(edx, ecx);
    { u32 A = e.r32(esi + 0x14u), B = (u32)(0x1000u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(esp); esp += 4;
    if (zf) goto L_b4b8f2;
    ebp = (u32)(ebp + ebx);
    e.w32(esi + 0x1cu, (u32)(e.r32(esi + 0x1cu) + ebp));
L_b4b8f2:;
    e.w32(esi + 0x20u, (u32)(e.r32(esi + 0x20u) + 0x1u));
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
}

// 0xb555e0 BSP_RenderBatchPool_AppendDeadSlot: 48 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b555e0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc0318u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { e.retslot(esp - 4, 0xb55601u); CallRet r = e.call(0xb1cd90u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb55601u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderBatchLock_GetSingleton
    edi = e.r32(eax + 0x4u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x8u, 0xce37fcu);
    e.sw32(esp + 0xcu, edi);
    if (zf) goto L_b5561f;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb5561bu); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb5561bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(edi + 0x18u, (u32)(e.r32(edi + 0x18u) + 0x1u));
L_b5561f:;
    eax = e.r32(esi + 0x8u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, 0x0u);
    if (!zf) goto L_b55643;
    eax = (u32)(eax + eax);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_b5563b;
    eax = 0x1u;
L_b5563b:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb55643u); CallRet r = e.call(0xb1c830u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb55643u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RenderBatchPool_ReserveSlots
L_b55643:;
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(esi);
    eax = ecx + eax * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b55655;
    edx = e.sr32(esp + 0x20u);
    e.w32(eax, edx);
L_b55655:;
    e.w32(esi + 0x4u, (u32)(e.r32(esi + 0x4u) + 0x1u));
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b55668;
    e.w32(edi + 0x18u, (u32)(e.r32(edi + 0x18u) + 0xffffffffu));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb55668u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb55668u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b55668:;
    ecx = e.sr32(esp + 0x10u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb3f2e0 BSP_D3D9Texture_Destroy: 104 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b3f2e0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbeea3u; esp -= 4; e.sw32(esp, V); }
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
    e.w32(esi, 0xd61948u);
    edi = e.r32(esi + 0x4cu);
    ebp = 0u;
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1cu, 0x1u);
    if (zf) goto L_b3f330;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3f321u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb3f321u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b3f32d;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb3f32du); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb3f32du, 0); eax = r.eax; edx = r.edx; }   // 
L_b3f32d:;
    e.w32(esi + 0x4cu, ebp);
L_b3f330:;
    ebx = e.r32(0xf8d394u);
    edi = e.r32(ebx);
    ecx = esi;
    edi = (u32)(edi + 0x6cu);
    { e.retslot(esp - 4, 0xb3f342u); CallRet r = e.call(0xb33e40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb3f342u, 0); edx = r.edx; eax = r.eax; }   // BSP_LogicalTextureBase_GetNameAddress
    edx = e.r32(edi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3f349u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3f349u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.r32(0xf8d394u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3f355u); CallRet r = e.call(0xb27d40u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3f355u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Renderer_UnregisterTexture
    edi = e.r32(esi + 0x10u);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b3f36c;
    eax = e.r32(edi);
    ecx = e.r32(eax + 0x4u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3f364u); CallRet r = e.call(ecx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3f364u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = e.r32(edi);
    eax = e.r32(edx + 0x8u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3f36cu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3f36cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b3f36c:;
    { e.retslot(esp - 4, 0xb3f371u); CallRet r = e.call(0xb3e730u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb3f371u, 0); eax = r.eax; edx = r.edx; }   // bsp_resource_support_get_singleton
    eax = e.r32(esi + 0x10u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b3f383;
    ecx = e.r32(eax);
    edx = e.r32(ecx + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3f380u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3f380u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0x10u, ebp);
L_b3f383:;
    { u32 A = e.r32(esi + 0x44u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b3f3c3;
    goto L_b3f390;
L_b3f390:;
    eax = e.r32(esi + 0x40u);
    edi = e.r32(eax + ebp * 8 + 0x4u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = eax + ebp * 8 + 0x4u;
    if (zf) goto L_b3f3bb;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3f3a9u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb3f3a9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b3f3b5;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb3f3b5u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb3f3b5u, 0); eax = r.eax; edx = r.edx; }   // 
L_b3f3b5:;
    e.w32(ebx, 0x0u);
L_b3f3bb:;
    ebp = (u32)(ebp + 0x1u);
    { u32 A = ebp, B = (u32)(e.r32(esi + 0x44u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b3f390; }
L_b3f3c3:;
    { u8 A = e.r8(esi + 0x1cu), B = (u8)(0x10u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b3f3d0;
    e.w32(0x108daf8u, (u32)(e.r32(0x108daf8u) - 0x1u));
L_b3f3d0:;
    edi = esi + 0x40u;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x20u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3f3e1u); CallRet r = e.call(0xb3da20u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3f3e1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TextureSurfaceCache_Resize
    edi = e.r32(edi);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3f3e9u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3f3e9u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    ecx = esi;
    e.sw32(esp + 0x1cu, 0xffffffffu);
    { e.retslot(esp - 4, 0xb3f3fbu); CallRet r = e.call(0xb33f50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb3f3fbu, 0); eax = r.eax; edx = r.edx; }   // BSP_LogicalTextureBase_DestroyNamed
    ecx = e.sr32(esp + 0x14u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb3f590 BSP_D3D9Texture2D_Delete: 11 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b3f590(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { e.retslot(esp - 4, 0xb3f598u); CallRet r = e.call(0xb3f2e0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb3f598u, 0); eax = r.eax; edx = r.edx; }   // BSP_D3D9Texture_Destroy
    { u8 A = e.sr8(esp + 0x8u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b3f5aa;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = 0x108db38u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3f5aau); CallRet r = e.call(0xb3d8d0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3f5aau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_D3D9Texture2DPool_ReturnRawSlot
L_b3f5aa:;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb4b820 BSP_D3D9IndexBuffer_Unlock: 12 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b4b820(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0x28u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b4b836;
    ecx = e.r32(eax);
    edx = e.r32(ecx + 0x30u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4b832u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4b832u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0x20u, (u32)(e.r32(esi + 0x20u) + 0xffffffffu));
L_b4b836:;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb4c370 BSP_D3D9VertexBuffer_Attach: 98 lenh exe, ret 0xc
template <int PC, class E> CallRet l_b4c370(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = 0xcbfa10u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.sr32(esp + 0x14u);
    ;
    esp = (u32)(esp - 0x14u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ecx = e.sr32(esp + 0x38u);
    e.w32(esi + 0x14u, eax);
    eax = e.sr32(esp + 0x30u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x18u, ecx);
    edi = e.r32(esi + 0x28u);
    ebx = 0u;
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4c3c4;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(esi + 0x28u, eax);
    if (zf) goto L_b4c3b8;
    edx = e.r32(eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x4u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4c3b8u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4c3b8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b4c3b8:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4c3c4;
    ecx = e.r32(edi);
    edx = e.r32(ecx + 0x8u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4c3c4u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4c3c4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b4c3c4:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x16u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4c3d9u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4c3d9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x14u);
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x10u);
    if (zf) goto L_b4c3f7;
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd61ea0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4c3f4u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4c3f4u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b4c3f7:;
    ecx = e.r32(esi + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x1cu, ecx);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw32(esp + 0x34u, ebx);
    e.sw32(esp + 0x24u, ebx);
    e.sw32(esp + 0x28u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4c416u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4c416u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = e.sr32(esp + 0x20u);
    if (zf) goto L_b4c42d;
    edx = e.sr32(esp + 0x1cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4c42au); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4c42au, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b4c42d:;
    e.sw8(esp + 0x2cu, 0x1u);
    { e.retslot(esp - 4, 0xb4c437u); CallRet r = e.call(0xb3e730u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4c437u, 0); eax = r.eax; edx = r.edx; }   // bsp_resource_support_get_singleton
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, (u8)ebx);
    if (zf) goto L_b4c456;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4c44fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4c44fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4c456u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4c456u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b4c456:;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, 0xffffffffu);
    if (zf) goto L_b4c475;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = (u32)(edi + 0x1u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4c46eu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4c46eu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4c475u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4c475u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b4c475:;
    ecx = e.sr32(esp + 0x24u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x20u);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0xb3d700 BSP_CubeTexture_UnlockFace_Unreferenced: 10 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b3d700(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    edx = e.sr32(esp + 0x8u);
    eax = e.r32(ecx + 0x10u);
    ecx = e.r32(eax);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(esp + 0x8u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(ecx + 0x50u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb3d715u); CallRet r = e.call(eax, ecx, A, 3, RET_EAX, edx); e.popchk(0xb3d715u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb3d800 BSP_VolumeTexture_ReleaseRetainedDeviceResource: 25 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b3d800(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(esi + 0x10u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b3d81b;
    eax = e.r32(edi);
    ecx = e.r32(eax + 0x4u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3d813u); CallRet r = e.call(ecx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3d813u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = e.r32(edi);
    eax = e.r32(edx + 0x8u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3d81bu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3d81bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b3d81b:;
    eax = e.r32(esi + 0x10u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b3d831;
    ecx = e.r32(eax);
    edx = e.r32(ecx + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3d82au); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3d82au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0x10u, 0x0u);
L_b3d831:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb3ee80 BSP_D3D9Texture2DPool_Construct: 68 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b3ee80(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbee4eu; esp -= 4; e.sw32(esp, V); }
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
    if (zf) goto L_b3eebe;
    e.w32(eax + 0x4u, esi);
L_b3eebe:;
    e.w32(0xe188b4u, esi);
    edi = esi + 0xcu;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x1cu, ebx);
    e.w32(esi, 0xd61940u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3eed8u); CallRet r = e.call(e.r32(0xce220cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xb3eed8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(edi + 0x18u, ebx);
    e.w32(esi + 0x28u, ebx);
    e.w32(esi + 0x2cu, ebx);
    e.w32(esi + 0x30u, ebx);
    eax = 0x20u;
    e.w32(esi + 0x34u, 0xffffffffu);
    { u32 A = e.r32(esi + 0x30u), B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.sw8(esp + 0x18u, 0x2u);
    if (!cf) goto L_b3ef3f;
    { u32 V = 0x80u; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x30u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3ef07u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3ef07u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    esp = (u32)(esp + 0x4u);
    eax = 0u;
    { u32 A = e.r32(esi + 0x2cu), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_b3ef2c;
    ecx = edi;
L_b3ef15:;
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b3ef21;
    edx = e.r32(esi + 0x28u);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_b3ef21:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b3ef15; }
L_b3ef2c:;
    eax = e.r32(esi + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b3ef3c;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3ef39u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3ef39u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_b3ef3c:;
    e.w32(esi + 0x28u, edi);
L_b3ef3f:;
    ecx = e.sr32(esp + 0x10u);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb3f430 BSP_VolumeTexture_DeleteScalar: 11 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b3f430(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { e.retslot(esp - 4, 0xb3f438u); CallRet r = e.call(0xb3eb70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb3f438u, 0); eax = r.eax; edx = r.edx; }   // BSP_VolumeTexture_Destroy
    { u8 A = e.sr8(esp + 0x8u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b3f44a;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = 0x108dba8u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3f44au); CallRet r = e.call(0xb3d860u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3f44au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // D3D9SurfacePool_ReturnRawSlot
L_b3f44a:;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb3fd80 BSP_D3D9Texture2D_GetRetainedLevelSurface: 97 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b3fd80(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbefa8u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0x18u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.r32(0xce221cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ecx = e.r32(esi + 0x44u);
    eax = 0u;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    if ((zf||sf!=of)) goto L_b3fdd6;
    edi = e.r32(esi + 0x40u);
    edx = edi;
L_b3fdb4:;
    { u32 A = e.r32(edx), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b3fdc4;
    eax = (u32)(eax + 0x1u);
    edx = (u32)(edx + 0x8u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b3fdb4; }
    goto L_b3fdd6;
L_b3fdc4:;
    edi = e.r32(edi + eax * 8 + 0x4u);
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3fdceu); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3fdceu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b3fe71;
L_b3fdd6:;
    eax = e.r32(esi + 0x10u);
    ecx = e.r32(eax);
    edx = esp + 0x24u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(ecx + 0x48u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb3fde7u); CallRet r = e.call(eax, ecx, A, 3, RET_EAX, edx); e.popchk(0xb3fde7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    ecx = 0x108db00u;
    { e.retslot(esp - 4, 0xb3fdf1u); CallRet r = e.call(0xb3ed40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb3fdf1u, 0); eax = r.eax; edx = r.edx; }   // D3D9SurfacePool_AllocateRawSlot
    e.sw32(esp + 0x10u, eax);
    edi = 0u;
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1cu, edi);
    if (zf) goto L_b3fe1d;
    edx = e.r32(esi + 0x1cu);
    ecx = edx;
    { u32 A = ecx; u32 R = A >> 8; ecx = R; }
    ecx = (u32)(ecx & 0xffffff01u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(esp + 0x2cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb3fe1bu); CallRet r = e.call(0xb3f630u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb3fe1bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_D3D9Surface_Construct
    edi = eax;
L_b3fe1d:;
    eax = e.sr32(esp + 0x24u);
    ecx = e.r32(eax);
    edx = e.r32(ecx + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x20u, 0xffffffffu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3fe31u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3fe31u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = e.r8(esi + 0x1cu), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b3fe71;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3fe3du); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3fe3du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.r32(esi + 0x48u);
    esi = (u32)(esi + 0x40u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b3fe5c;
    eax = (u32)(eax + eax);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_b3fe54;
    eax = 0x1u;
L_b3fe54:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3fe5cu); CallRet r = e.call(0xb3d9b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3fe5cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TextureSurfaceCache_Reserve
L_b3fe5c:;
    ecx = e.r32(esi + 0x4u);
    edx = e.r32(esi);
    eax = edx + ecx * 8;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b3fe6d;
    e.w32(eax, ebx);
    e.w32(eax + 0x4u, edi);
L_b3fe6d:;
    e.w32(esi + 0x4u, (u32)(e.r32(esi + 0x4u) + 0x1u));
L_b3fe71:;
    ecx = e.sr32(esp + 0x14u);
    eax = edi;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb42250 BSP_MaterialPassBinding_Destroy: 42 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b42250(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbf11bu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x8u, esi);
    edi = e.r32(esi + 0x4u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14u, 0x0u);
    if (zf) goto L_b4229a;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb42287u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb42287u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b42293;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb42293u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb42293u, 0); eax = r.eax; edx = r.edx; }   // 
L_b42293:;
    e.w32(esi + 0x4u, 0x0u);
L_b4229a:;
    ecx = e.r32(esi + 0xcu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14u, 0xffffffffu);
    if (zf) goto L_b422bf;
    eax = e.r32(esi + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb422b8u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb422b8u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb422bfu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb422bfu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b422bf:;
    ecx = e.sr32(esp + 0xcu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb437f0 BSP_ShaderDescriptor_ReadCombinerEntry: 145 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b437f0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbf190u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x48u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { e.retslot(esp - 4, 0xb4381au); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4381au, 0); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    esi = 0u;
    ecx = esp + 0x28u;
    e.sw32(esp + 0x5cu, esi);
    { e.retslot(esp - 4, 0xb43829u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb43829u, 0); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    edi = 0u;
    e.sw32(esp + 0x10u, esi);
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0x1cu, esi);
    ebx = e.sr32(ebp + 0xcu);
    eax = esp + 0x28u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x64u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb43850u); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb43850u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    edx = esp + 0x28u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4385cu); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4385cu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b4392a;
L_b43864:;
    ecx = esp + 0x3cu;
    { e.retslot(esp - 4, 0xb4386du); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4386du, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b438fa;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b4388a;
    { u32 V = 0xdu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb43884u); CallRet r = e.call(0xb66380u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb43884u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaReference_GetIntegerOrDefault
    e.sw32(esp + 0x14u, eax);
    goto L_b438fa;
L_b4388a:;
    { u32 A = esi, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b438fa;
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb438a2u); CallRet r = e.call(0xb685c0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb438a2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ConstructStringOrDefault
    esi = eax;
    ecx = esp + 0x18u;
    { u32 A = ecx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x5cu, 0x3u);
    if (zf) goto L_b438d6;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb438bbu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb438bbu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x18u);
    if (zf) goto L_b438d6;
    edx = e.r32(esi + 0x4u);
    eax = e.sr32(esp + 0x1cu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb438d3u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb438d3u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b438d6:;
    ecx = e.sr32(esp + 0x24u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x5cu, 0x2u);
    if (zf) goto L_b438fa;
    eax = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb438f3u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb438f3u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb438fau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb438fau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b438fa:;
    esi = e.sr32(esp + 0x10u);
    ecx = esp + 0x28u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x40u;
    esi = (u32)(esi + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw32(esp + 0x18u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb43916u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb43916u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    eax = esp + 0x28u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb43922u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb43922u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_b43864; }
L_b4392a:;
    ecx = e.sr32(ebp + 0x8u);
    edx = e.sr32(esp + 0x14u);
    esi = ecx + edx * 8;
    eax = esp + 0x18u;
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4395e;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb43946u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb43946u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b4395e;
    eax = e.r32(esi);
    ecx = e.sr32(esp + 0x1cu);
    edx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4395bu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4395bu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b4395e:;
    ecx = e.sr32(esp + 0x1cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x5cu, 0x1u);
    if (zf) goto L_b4397e;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb43977u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb43977u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4397eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4397eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b4397e:;
    ecx = esp + 0x28u;
    e.sw8(esp + 0x5cu, 0x0u);
    { e.retslot(esp - 4, 0xb4398cu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4398cu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x3cu;
    e.sw32(esp + 0x5cu, 0xffffffffu);
    { e.retslot(esp - 4, 0xb4399du); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4399du, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x54u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb4c250 BSP_D3D9IndexBuffer_Attach: 98 lenh exe, ret 0xc
template <int PC, class E> CallRet l_b4c250(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = 0xcbf9f0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.sr32(esp + 0x14u);
    ;
    esp = (u32)(esp - 0x14u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ecx = e.sr32(esp + 0x38u);
    e.w32(esi + 0x14u, eax);
    eax = e.sr32(esp + 0x30u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x18u, ecx);
    edi = e.r32(esi + 0x28u);
    ebx = 0u;
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4c2a4;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(esi + 0x28u, eax);
    if (zf) goto L_b4c298;
    edx = e.r32(eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x4u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4c298u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4c298u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b4c298:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4c2a4;
    ecx = e.r32(edi);
    edx = e.r32(ecx + 0x8u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4c2a4u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4c2a4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b4c2a4:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x16u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4c2b9u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4c2b9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x14u);
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x10u);
    if (zf) goto L_b4c2d7;
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd61ea0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4c2d4u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4c2d4u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b4c2d7:;
    ecx = e.r32(esi + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x1cu, ecx);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw32(esp + 0x34u, ebx);
    e.sw32(esp + 0x24u, ebx);
    e.sw32(esp + 0x28u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4c2f6u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4c2f6u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = e.sr32(esp + 0x20u);
    if (zf) goto L_b4c30d;
    edx = e.sr32(esp + 0x1cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4c30au); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4c30au, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b4c30d:;
    e.sw8(esp + 0x2cu, 0x1u);
    { e.retslot(esp - 4, 0xb4c317u); CallRet r = e.call(0xb3e730u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4c317u, 0); eax = r.eax; edx = r.edx; }   // bsp_resource_support_get_singleton
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, (u8)ebx);
    if (zf) goto L_b4c336;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4c32fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4c32fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4c336u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4c336u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b4c336:;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, 0xffffffffu);
    if (zf) goto L_b4c355;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = (u32)(edi + 0x1u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4c34eu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4c34eu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4c355u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4c355u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b4c355:;
    ecx = e.sr32(esp + 0x24u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x20u);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0xb4c700 BSP_D3D9Renderer_CreateGeneratedModel: 169 lenh exe, ret 0x14
template <int PC, class E> CallRet l_b4c700(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbfa70u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = 0x184u;
    ebp = edx;
    { e.retslot(esp - 4, 0xb4c72au); CallRet r = e.call(0xb74eb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4c72au, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeModelPool_AllocateCanonicalSlot
    e.sw32(esp + 0x10u, eax);
    ebx = 0u;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, ebx);
    if (zf) goto L_b4c746;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4c740u); CallRet r = e.call(0xb75030u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4c740u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GeneratedModel_Construct
    e.sw32(esp + 0x10u, eax);
    goto L_b4c74a;
L_b4c746:;
    e.sw32(esp + 0x10u, ebx);
L_b4c74a:;
    esi = (u32)(esi | 0xffffffffu);
    ecx = 0xbcu;
    e.sw32(esp + 0x20u, esi);
    { e.retslot(esp - 4, 0xb4c75bu); CallRet r = e.call(0xb73b60u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4c75bu, 0); eax = r.eax; edx = r.edx; }   // BSP_MeshObject_AllocationContextEntry
    e.sw32(esp + 0x14u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0x1u);
    if (zf) goto L_b4c776;
    ecx = eax;
    { e.retslot(esp - 4, 0xb4c772u); CallRet r = e.call(0xb73d70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4c772u, 0); edx = r.edx; eax = r.eax; }   // BSP_MeshObject_Construct
    edi = eax;
    goto L_b4c778;
L_b4c776:;
    edi = 0u;
L_b4c778:;
    s0 = ld(e.rf(0xd7a260u));
    ecx = e.sr32(esp + 0x10u);
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    e.sw32(esp + 0x28u, esi);
    e.swf(esp, st32(s0));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb4c797u); CallRet r = e.call(0xb75170u, ecx, A, 4, RET_EAX, edx); e.popchk(0xb4c797u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_GeneratedModel_SetGeometry
    ecx = e.r32(0xf8d394u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x38u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4c7a5u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4c7a5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.r32(0xf8d394u);
    ebp = e.sr32(esp + 0x30u);
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = eax;
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x5cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    if (!zf) goto L_b4c7c3;
    { u32 V = 0x1000u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    goto L_b4c7c6;
L_b4c7c3:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
L_b4c7c6:;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4c7c8u); CallRet r = e.call(edx, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4c7c8u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    ebx = eax;
    eax = esi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4c7d4u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb4c7d4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b4c7e0;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0xb4c7e0u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4c7e0u, 0); eax = r.eax; edx = r.edx; }   // 
L_b4c7e0:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4c7eau); CallRet r = e.call(0xb73bb0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4c7eau, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Geometry_SetVertexStream
    ecx = ebx + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4c7f4u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb4c7f4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b4c800;
    edx = e.r32(ebx);
    eax = e.r32(edx);
    ecx = ebx;
    { e.retslot(esp - 4, 0xb4c800u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4c800u, 0); eax = r.eax; edx = r.edx; }   // 
L_b4c800:;
    ecx = e.sr32(esp + 0x28u);
    { e.retslot(esp - 4, 0xb4c809u); CallRet r = e.call(0x535320u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4c809u, 0); eax = r.eax; edx = r.edx; }   // BSP_Material_CreateForEffectName
    ebx = eax;
    eax = e.sr32(esp + 0x38u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b4c839;
    { u32 A = ebp, B = (u32)(0xffffu); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    ecx = e.r32(0xf8d394u);
    edx = e.r32(ecx);
    if ((cf||zf)) goto L_b4c827;
    { u32 V = 0x66u; esp -= 4; e.sw32(esp, V); }
    goto L_b4c829;
L_b4c827:;
    { u32 V = 0x65u; esp -= 4; e.sw32(esp, V); }
L_b4c829:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x60u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4c831u); CallRet r = e.call(eax, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4c831u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4c839u); CallRet r = e.call(0xb73b70u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4c839u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Geometry_SetIndexStream
L_b4c839:;
    { e.retslot(esp - 4, 0xb4c83eu); CallRet r = e.call(0x533fa0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4c83eu, 0); eax = r.eax; edx = r.edx; }   // BSP_DrawSection_Create
    ecx = e.sr32(esp + 0x2cu);
    edx = e.sr32(esp + 0x34u);
    esi = eax;
    eax = 0u;
    e.w32(esi + 0x8u, ecx);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(esi + 0xcu, eax);
    e.w32(esi + 0x10u, ebp);
    e.w32(esi + 0x14u, eax);
    e.w32(esi + 0x18u, edx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4c861u); CallRet r = e.call(0xb865a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4c861u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_DrawSection_RebuildVertexLayout
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4c869u); CallRet r = e.call(0xb864c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4c869u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_DrawSection_SetMaterial
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4c871u); CallRet r = e.call(0xb73c60u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4c871u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Geometry_AppendDrawSection
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebp = e.r32(0xce2220u);
    if (zf) goto L_b4c88d;
    eax = ebx + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4c881u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4c881u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b4c88d;
    edx = e.r32(ebx);
    eax = e.r32(edx);
    ecx = ebx;
    { e.retslot(esp - 4, 0xb4c88du); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4c88du, 0); eax = r.eax; edx = r.edx; }   // 
L_b4c88d:;
    ecx = esi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4c893u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4c893u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b4c89f;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0xb4c89fu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4c89fu, 0); eax = r.eax; edx = r.edx; }   // 
L_b4c89f:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b4c8b5;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4c8a9u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4c8a9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b4c8b5;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb4c8b5u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4c8b5u, 0); eax = r.eax; edx = r.edx; }   // 
L_b4c8b5:;
    ecx = e.sr32(esp + 0x18u);
    eax = e.sr32(esp + 0x10u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
}

// 0xb57800 BSP_ShaderStateDefinitionArray_Reserve: 104 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b57800(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc0547u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0xcu);
    eax = 0x1u;
    { u32 A = e.sr32(esp + 0x1cu), B = (u32)(eax); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
    if ((sf==of)) goto L_b5782a;
    e.sw32(esp + 0x20u, eax);
L_b5782a:;
    eax = e.sr32(esp + 0x20u);
    { u32 A = e.r32(ebx + 0x8u), B = (u32)(eax); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_b57913;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 A = eax; u32 R = A << 4; eax = R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb57843u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb57843u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    ebp = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(ebx + 0x4u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    edi = eax;
    e.sw32(esp + 0x10u, edi);
    e.sw32(esp + 0x14u, ebp);
    if ((zf||sf!=of)) goto L_b578c2;
L_b57857:;
    eax = ebp;
    { u32 A = eax; u32 R = A << 4; eax = R; }
    esi = eax + edi;
    e.sw32(esp + 0x18u, esi);
    ecx = 0u;
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, ecx);
    if (zf) goto L_b578ae;
    edi = e.r32(ebx);
    edi = (u32)(edi + eax);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(esi, ecx);
    e.w32(esi + 0x4u, ecx);
    if (zf) goto L_b5789e;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb57886u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb57886u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b5789e;
    eax = e.r32(esi);
    ecx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5789bu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5789bu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b5789e:;
    edx = e.r32(edi + 0x8u);
    e.w32(esi + 0x8u, edx);
    eax = e.r32(edi + 0xcu);
    edi = e.sr32(esp + 0x10u);
    e.w32(esi + 0xcu, eax);
L_b578ae:;
    ebp = (u32)(ebp + 0x1u);
    { u32 A = ebp, B = (u32)(e.r32(ebx + 0x4u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x24u, 0xffffffffu);
    e.sw32(esp + 0x14u, ebp);
    if ((sf!=of)) { e.tick(); goto L_b57857; }
L_b578c2:;
    ebp = 0u;
    { u32 A = e.r32(ebx + 0x4u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b578fc;
    esi = 0u;
    goto L_b578d0;
L_b578d0:;
    eax = e.r32(ebx);
    ecx = e.r32(eax + esi + 0x4u);
    eax = (u32)(eax + esi);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b578f1;
    eax = e.r32(eax);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb578eau); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb578eau, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb578f1u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb578f1u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b578f1:;
    ebp = (u32)(ebp + 0x1u);
    esi = (u32)(esi + 0x10u);
    { u32 A = ebp, B = (u32)(e.r32(ebx + 0x4u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b578d0; }
L_b578fc:;
    ecx = e.r32(ebx);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb57904u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb57904u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    edx = e.sr32(esp + 0x30u);
    esp = (u32)(esp + 0x4u);
    e.w32(ebx, edi);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.w32(ebx + 0x8u, edx);
    ebp = e.sr32(esp); esp += 4;
L_b57913:;
    ecx = e.sr32(esp + 0x10u);
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb57b50 BSP_ShaderStateDefinitions_ReadSampler: 337 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b57b50(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc0608u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x34u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x2cu; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x14u, ecx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb57b77u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb57b77u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    ebx = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b57ba5;
    e.w32(eax, 0xd621f4u);
    e.w32(eax + 0x4u, ebx);
    e.w32(eax + 0x8u, ebx);
    e.w8(eax + 0xcu, (u8)ebx);
    e.w32(eax + 0x14u, ebx);
    e.w32(eax + 0x18u, ebx);
    e.w32(eax + 0x1cu, ebx);
    e.w32(eax + 0x20u, ebx);
    e.w32(eax + 0x24u, ebx);
    e.w32(eax + 0x28u, ebx);
    edi = eax;
    goto L_b57ba7;
L_b57ba5:;
    edi = 0u;
L_b57ba7:;
    esi = e.sr32(esp + 0x54u);
    { u32 V = 0xce8ed0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb57bbcu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb57bbcu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x4cu, ebx);
    { e.retslot(esp - 4, 0xb57bc7u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb57bc7u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb57bd1u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb57bd1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ebp = edi + 0x4u;
    ecx = esp + 0x14u;
    { u32 A = ebp, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x4cu, 0x1u);
    if (zf) goto L_b57c0a;
    edx = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb57befu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb57befu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.sr32(esp + 0x14u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b57c0a;
    eax = e.r32(ebp);
    ecx = e.r32(ebp + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.sr32(esp + 0x1cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb57c07u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb57c07u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b57c0a:;
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x4cu, 0x0u);
    if (zf) goto L_b57c2e;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb57c27u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb57c27u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb57c2eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb57c2eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b57c2e:;
    ebx = (u32)(ebx | 0xffffffffu);
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x4cu, ebx);
    { e.retslot(esp - 4, 0xb57c3eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb57c3eu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xce4780u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb57c4fu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb57c4fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x4cu, 0x2u);
    { e.retslot(esp - 4, 0xb57c5eu); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb57c5eu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x1cu;
    e.w32(edi + 0x10u, eax);
    e.sw32(esp + 0x4cu, ebx);
    { e.retslot(esp - 4, 0xb57c6eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb57c6eu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd62250u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb57c7fu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb57c7fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x4cu, 0x3u);
    { e.retslot(esp - 4, 0xb57c8eu); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb57c8eu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x54u, (u8)eax);
    e.sw32(esp + 0x4cu, ebx);
    { e.retslot(esp - 4, 0xb57c9fu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb57c9fu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = e.sr8(esp + 0x54u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b57d7f;
    { u32 V = 0xd62250u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb57cbbu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb57cbbu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x4cu, 0x4u);
    { e.retslot(esp - 4, 0xb57ccau); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb57ccau, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x1cu;
    ebp = eax;
    e.sw32(esp + 0x4cu, ebx);
    { e.retslot(esp - 4, 0xb57cd9u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb57cd9u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 A = ebp, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(edi + 0x14u, ebp);
    if (zf) goto L_b57cea;
    { u32 A = ebp, B = (u32)(0x3u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b57d7f;
L_b57cea:;
    { u32 V = 0xd6223cu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb57cfbu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb57cfbu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x4cu, 0x5u);
    { e.retslot(esp - 4, 0xb57d0au); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb57d0au, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb57d14u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb57d14u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ebp = edi + 0x18u;
    eax = esp + 0x14u;
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x4cu, 0x6u);
    if (zf) goto L_b57d4e;
    ecx = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb57d32u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb57d32u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.sr32(esp + 0x14u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b57d4e;
    eax = e.r32(ebp);
    edx = e.sr32(esp + 0x18u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(ebp + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb57d4bu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb57d4bu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b57d4e:;
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x4cu, 0x5u);
    if (zf) goto L_b57d72;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb57d6bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb57d6bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb57d72u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb57d72u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b57d72:;
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x4cu, ebx);
    { e.retslot(esp - 4, 0xb57d7fu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb57d7fu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_b57d7f:;
    { u32 V = 0xce55b4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb57d90u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb57d90u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x4cu, 0x7u);
    { e.retslot(esp - 4, 0xb57d9fu); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb57d9fu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x54u, (u8)eax);
    e.sw32(esp + 0x4cu, ebx);
    { e.retslot(esp - 4, 0xb57db0u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb57db0u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = e.sr8(esp + 0x54u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b57de7;
    { u32 V = 0xce55b4u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb57dc8u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb57dc8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x4cu, 0x8u);
    { e.retslot(esp - 4, 0xb57dd7u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb57dd7u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x1cu;
    e.w32(edi + 0x20u, eax);
    e.sw32(esp + 0x4cu, ebx);
    { e.retslot(esp - 4, 0xb57de7u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb57de7u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_b57de7:;
    { u32 V = 0xd6222cu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb57df8u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb57df8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x4cu, 0x9u);
    { e.retslot(esp - 4, 0xb57e07u); CallRet r = e.call(0xb66000u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb57e07u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsBoolean
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x54u, (u8)eax);
    e.sw32(esp + 0x4cu, ebx);
    { e.retslot(esp - 4, 0xb57e18u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb57e18u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = e.sr8(esp + 0x54u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b57e54;
    { u32 V = 0xd6222cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb57e30u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb57e30u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ebp = 0u;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw32(esp + 0x50u, 0xau);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb57e42u); CallRet r = e.call(0xb662f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb57e42u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaReference_GetBooleanOrDefault
    ecx = esp + 0x1cu;
    e.w8(edi + 0xcu, (u8)eax);
    e.sw32(esp + 0x4cu, ebx);
    { e.retslot(esp - 4, 0xb57e52u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb57e52u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    goto L_b57e56;
L_b57e54:;
    ebp = 0u;
L_b57e56:;
    { u32 V = 0xd6221cu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb57e67u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb57e67u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x4cu, 0xbu);
    { e.retslot(esp - 4, 0xb57e76u); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb57e76u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x54u, (u8)eax);
    e.sw32(esp + 0x4cu, ebx);
    { e.retslot(esp - 4, 0xb57e87u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb57e87u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = 0xcu;
    { e.retslot(esp - 4, 0xb57e91u); CallRet r = e.call(0xb62760u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb57e91u, 0); eax = r.eax; edx = r.edx; }   // BSP_ShaderStateListPool_AllocateGlobalSlot
    { u8 A = e.sr8(esp + 0x54u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b57ef7;
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b57eaa;
    e.w32(eax, ebp);
    e.w32(eax + 0x4u, ebp);
    e.w32(eax + 0x8u, ebp);
    e.sw32(esp + 0x54u, eax);
    goto L_b57eae;
L_b57eaa:;
    e.sw32(esp + 0x54u, ebp);
L_b57eae:;
    eax = e.sr32(esp + 0x54u);
    { u32 V = 0xd6221cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x1cu, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb57ec7u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb57ec7u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ebp = e.sr32(esp + 0x10u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.sr32(esp + 0x58u);
    edx = ebp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.sw32(esp + 0x58u, 0xcu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb57ee4u); CallRet r = e.call(0xb579b0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb57ee4u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderDescriptor_ReadRenderStates
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x4cu, ebx);
    { e.retslot(esp - 4, 0xb57ef1u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb57ef1u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = e.sr32(esp + 0x14u);
    goto L_b57f0b;
L_b57ef7:;
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b57f05;
    e.w32(eax, ebp);
    e.w32(eax + 0x4u, ebp);
    e.w32(eax + 0x8u, ebp);
    goto L_b57f07;
L_b57f05:;
    eax = 0u;
L_b57f07:;
    ebp = e.sr32(esp + 0x10u);
L_b57f0b:;
    { u32 V = 0xd62208u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(edi + 0x24u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb57f1fu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb57f1fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x4cu, 0xdu);
    { e.retslot(esp - 4, 0xb57f2eu); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb57f2eu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x54u, (u8)eax);
    e.sw32(esp + 0x4cu, ebx);
    { e.retslot(esp - 4, 0xb57f3fu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb57f3fu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = 0xcu;
    { e.retslot(esp - 4, 0xb57f49u); CallRet r = e.call(0xb62760u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb57f49u, 0); eax = r.eax; edx = r.edx; }   // BSP_ShaderStateListPool_AllocateGlobalSlot
    ecx = 0u;
    { u8 A = e.sr8(esp + 0x54u), B = (u8)((u8)ecx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b57fa3;
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b57f63;
    e.w32(eax, ecx);
    e.w32(eax + 0x4u, ecx);
    e.w32(eax + 0x8u, ecx);
    e.sw32(esp + 0x54u, eax);
    goto L_b57f67;
L_b57f63:;
    e.sw32(esp + 0x54u, ecx);
L_b57f67:;
    { u32 V = 0xd62208u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x34u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb57f78u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb57f78u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    esi = e.sr32(esp + 0x54u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.sw32(esp + 0x58u, 0xeu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb57f91u); CallRet r = e.call(0xb579b0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb57f91u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderDescriptor_ReadRenderStates
    ecx = esp + 0x30u;
    e.sw32(esp + 0x4cu, ebx);
    { e.retslot(esp - 4, 0xb57f9eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb57f9eu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    e.w32(edi + 0x28u, esi);
    goto L_b57fb6;
L_b57fa3:;
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b57fb1;
    e.w32(eax, ecx);
    e.w32(eax + 0x4u, ecx);
    e.w32(eax + 0x8u, ecx);
    goto L_b57fb3;
L_b57fb1:;
    eax = 0u;
L_b57fb3:;
    e.w32(edi + 0x28u, eax);
L_b57fb6:;
    ecx = e.sr32(esp + 0x44u);
    eax = edi;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x40u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb60020 BSP_HardwareVertexLayoutPool_FreeTableUnwind: 7 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b60020(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(ecx);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b6002d;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6002cu); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb6002cu, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    ecx = e.sr32(esp); esp += 4;
L_b6002d:;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb458a0 BSP_ShaderDescriptor_Destroy: 398 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b458a0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbf567u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0xcu, esi);
    e.w32(esi, 0xd61a44u);
    eax = e.r32(esi + 0xc8u);
    ebp = 0u;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    e.sw32(esp + 0x18u, 0xcu);
    if ((cf||zf)) goto L_b45909;
L_b458e0:;
    eax = e.r32(esi + 0xc4u);
    ecx = e.r32(eax + ebp * 4);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = eax + ebp * 4;
    if (zf) goto L_b458fe;
    edx = e.r32(ecx);
    eax = e.r32(edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb458f8u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xb458f8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(edi, 0x0u);
L_b458fe:;
    ebp = (u32)(ebp + 0x1u);
    { u32 A = ebp, B = (u32)(e.r32(esi + 0xc8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b458e0; }
L_b45909:;
    ebp = 0u;
    { u32 A = e.r32(esi + 0xd4u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    if ((cf||zf)) goto L_b4595a;
L_b45914:;
    ecx = e.r32(esi + 0xd0u);
    edi = e.r32(ecx + ebp * 4);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = ecx + ebp * 4;
    if (zf) goto L_b4594f;
    eax = e.r32(edi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b45940;
    ecx = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb45939u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb45939u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb45940u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb45940u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b45940:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb45946u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb45946u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    e.w32(ebx, 0x0u);
L_b4594f:;
    ebp = (u32)(ebp + 0x1u);
    { u32 A = ebp, B = (u32)(e.r32(esi + 0xd4u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b45914; }
L_b4595a:;
    ebp = 0u;
    { u32 A = e.r32(esi + 0xe0u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_b459aa;
L_b45964:;
    edx = e.r32(esi + 0xdcu);
    edi = e.r32(edx + ebp * 4);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = edx + ebp * 4;
    if (zf) goto L_b4599f;
    eax = e.r32(edi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b45990;
    ecx = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb45989u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb45989u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb45990u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb45990u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b45990:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb45996u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb45996u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    e.w32(ebx, 0x0u);
L_b4599f:;
    ebp = (u32)(ebp + 0x1u);
    { u32 A = ebp, B = (u32)(e.r32(esi + 0xe0u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b45964; }
L_b459aa:;
    eax = e.r32(esi + 0x104u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1cu, 0xbu);
    if (zf) goto L_b459d2;
    ecx = e.r32(esi + 0x100u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb459cbu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb459cbu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb459d2u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb459d2u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b459d2:;
    eax = e.r32(esi + 0xfcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1cu, 0xau);
    if (zf) goto L_b459fa;
    ecx = e.r32(esi + 0xf8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb459f3u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb459f3u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb459fau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb459fau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b459fa:;
    eax = e.r32(esi + 0xf4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1cu, 0x9u);
    if (zf) goto L_b45a22;
    ecx = e.r32(esi + 0xf0u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb45a1bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb45a1bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb45a22u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb45a22u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b45a22:;
    eax = e.r32(esi + 0xecu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1cu, 0x8u);
    if (zf) goto L_b45a4a;
    ecx = e.r32(esi + 0xe8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb45a43u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb45a43u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb45a4au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb45a4au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b45a4a:;
    eax = e.r32(esi + 0xe4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw8(esp + 0x1cu, 0x7u);
    if ((sf==of)) goto L_b45ab2;
    { u32 A = eax, B = (u32)(0xau); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_b45ab2;
    { u32 V = 0x28u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb45a65u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb45a65u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0xe0u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b45a93;
    ecx = edi;
L_b45a76:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b45a85;
    edx = e.r32(esi + 0xdcu);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_b45a85:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0xe0u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b45a76; }
L_b45a93:;
    eax = e.r32(esi + 0xdcu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb45a9fu); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb45a9fu, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    e.w32(esi + 0xdcu, edi);
    e.w32(esi + 0xe4u, 0xau);
L_b45ab2:;
    eax = e.r32(esi + 0xe0u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf==of)) goto L_b45ad8;
    ecx = eax * 4;
L_b45ac3:;
    eax = e.r32(esi + 0xdcu);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A + B); zf = R == 0; eax = R; (void)R; }
    if (zf) goto L_b45ad3;
    e.w32(eax, 0x0u);
L_b45ad3:;
    { u32 A = ecx, B = (u32)(0x4u); u32 R = (u32)(A + B); sf = ((R >> 31) & 1) != 0; ecx = R; (void)R; }
    if (sf) { e.tick(); goto L_b45ac3; }
L_b45ad8:;
    eax = (u32)(eax | 0xffffffffu);
    { u32 A = e.r32(esi + 0xe0u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b45aff;
    goto L_b45af0;
L_b45af0:;
    e.w32(esi + 0xe0u, (u32)(e.r32(esi + 0xe0u) + eax));
    { u32 A = e.r32(esi + 0xe0u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) { e.tick(); goto L_b45af0; }
L_b45aff:;
    eax = e.r32(esi + 0xdcu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0xe0u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb45b15u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb45b15u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    eax = e.r32(esi + 0xd8u);
    ebp = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    ebx = 0x6u;
    e.sw8(esp + 0x1cu, (u8)ebx);
    if ((sf==of)) goto L_b45b8c;
    { u32 A = eax, B = (u32)(0xau); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_b45b8c;
    { u32 V = 0x28u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb45b39u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb45b39u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    esp = (u32)(esp + 0x4u);
    eax = 0u;
    { u32 A = e.r32(esi + 0xd4u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b45b6d;
    ecx = edi;
    ebx = ebx;
L_b45b50:;
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b45b5f;
    edx = e.r32(esi + 0xd0u);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_b45b5f:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0xd4u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b45b50; }
L_b45b6d:;
    eax = e.r32(esi + 0xd0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb45b79u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb45b79u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    e.w32(esi + 0xd0u, edi);
    e.w32(esi + 0xd8u, 0xau);
L_b45b8c:;
    eax = e.r32(esi + 0xd4u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_b45bb1;
    ecx = eax * 4;
    ecx = ecx;
L_b45ba0:;
    eax = e.r32(esi + 0xd0u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A + B); zf = R == 0; eax = R; (void)R; }
    if (zf) goto L_b45bac;
    e.w32(eax, ebp);
L_b45bac:;
    { u32 A = ecx, B = (u32)(0x4u); u32 R = (u32)(A + B); sf = ((R >> 31) & 1) != 0; ecx = R; (void)R; }
    if (sf) { e.tick(); goto L_b45ba0; }
L_b45bb1:;
    edi = (u32)(edi | 0xffffffffu);
    { u32 A = e.r32(esi + 0xd4u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b45bce;
L_b45bc0:;
    e.w32(esi + 0xd4u, (u32)(e.r32(esi + 0xd4u) + edi));
    { u32 A = e.r32(esi + 0xd4u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) { e.tick(); goto L_b45bc0; }
L_b45bce:;
    eax = e.r32(esi + 0xd0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0xd4u, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb45be0u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb45be0u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    eax = e.r32(esi + 0xccu);
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw8(esp + 0x1cu, 0x5u);
    if ((sf==of)) goto L_b45c4b;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_b45c4b;
    { u32 V = 0x18u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb45bfdu); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb45bfdu, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    esp = (u32)(esp + 0x4u);
    eax = 0u;
    { u32 A = e.r32(esi + 0xc8u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b45c2d;
    ecx = edi;
    edi = edi;
L_b45c10:;
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b45c1f;
    edx = e.r32(esi + 0xc4u);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_b45c1f:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0xc8u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b45c10; }
L_b45c2d:;
    eax = e.r32(esi + 0xc4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb45c39u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb45c39u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    e.w32(esi + 0xc4u, edi);
    e.w32(esi + 0xccu, ebx);
    edi = (u32)(edi | 0xffffffffu);
L_b45c4b:;
    eax = e.r32(esi + 0xc8u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_b45c71;
    ecx = eax * 4;
L_b45c60:;
    eax = e.r32(esi + 0xc4u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A + B); zf = R == 0; eax = R; (void)R; }
    if (zf) goto L_b45c6c;
    e.w32(eax, ebp);
L_b45c6c:;
    { u32 A = ecx, B = (u32)(0x4u); u32 R = (u32)(A + B); sf = ((R >> 31) & 1) != 0; ecx = R; (void)R; }
    if (sf) { e.tick(); goto L_b45c60; }
L_b45c71:;
    { u32 A = e.r32(esi + 0xc8u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b45c8e;
L_b45c80:;
    e.w32(esi + 0xc8u, (u32)(e.r32(esi + 0xc8u) + edi));
    { u32 A = e.r32(esi + 0xc8u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) { e.tick(); goto L_b45c80; }
L_b45c8e:;
    eax = e.r32(esi + 0xc4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0xc8u, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb45ca0u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb45ca0u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    eax = e.r32(esi + 0xc0u);
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw8(esp + 0x1cu, 0x4u);
    if ((sf==of)) goto L_b45d16;
    { u32 A = eax, B = (u32)(0xau); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_b45d16;
    { u32 V = 0x50u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb45cbeu); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb45cbeu, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    esp = (u32)(esp + 0x4u);
    eax = 0u;
    { u32 A = e.r32(esi + 0xbcu), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b45cf4;
    ecx = edi;
L_b45cd0:;
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b45ce6;
    edx = e.r32(esi + 0xb8u);
    ebx = e.r32(edx + eax * 8);
    e.w32(ecx, ebx);
    edx = e.r32(edx + eax * 8 + 0x4u);
    e.w32(ecx + 0x4u, edx);
L_b45ce6:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x8u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0xbcu)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b45cd0; }
L_b45cf4:;
    eax = e.r32(esi + 0xb8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb45d00u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb45d00u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    e.w32(esi + 0xb8u, edi);
    e.w32(esi + 0xc0u, 0xau);
    edi = (u32)(edi | 0xffffffffu);
L_b45d16:;
    { u32 A = e.r32(esi + 0xbcu), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    ebx = e.sr32(esp); esp += 4;
    if ((zf||sf!=of)) goto L_b45d2e;
L_b45d20:;
    e.w32(esi + 0xbcu, (u32)(e.r32(esi + 0xbcu) + edi));
    { u32 A = e.r32(esi + 0xbcu), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) { e.tick(); goto L_b45d20; }
L_b45d2e:;
    eax = e.r32(esi + 0xb8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0xbcu, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb45d40u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb45d40u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    { u32 V = 0x41dd20u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    eax = esi + 0x48u;
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x28u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb45d5au); CallRet r = e.call(0xbf7c6eu, ecx, A, 4, RET_EAX, edx); e.popchk(0xb45d5au, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    eax = e.r32(esi + 0x40u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x18u, 0x2u);
    if (zf) goto L_b45d7c;
    ecx = e.r32(esi + 0x3cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb45d75u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb45d75u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb45d7cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb45d7cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b45d7c:;
    eax = e.r32(esi + 0x38u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x18u, 0x1u);
    if (zf) goto L_b45d9e;
    ecx = e.r32(esi + 0x34u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb45d97u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb45d97u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb45d9eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb45d9eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b45d9e:;
    eax = e.r32(esi + 0x2cu);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x18u, 0x0u);
    if (zf) goto L_b45dc0;
    ecx = e.r32(esi + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb45db9u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb45db9u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb45dc0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb45dc0u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b45dc0:;
    eax = e.r32(esi + 0x10u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, edi);
    if (zf) goto L_b45de1;
    esi = e.r32(esi + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb45ddau); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb45ddau, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb45de1u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb45de1u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b45de1:;
    ecx = e.sr32(esp + 0x10u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb3f410 BSP_CubeTexture_DeleteScalar: 11 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b3f410(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { e.retslot(esp - 4, 0xb3f418u); CallRet r = e.call(0xb3ead0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb3f418u, 0); eax = r.eax; edx = r.edx; }   // BSP_CubeTexture_Destroy
    { u8 A = e.sr8(esp + 0x8u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b3f42a;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = 0x108db70u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3f42au); CallRet r = e.call(0xb3d940u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3f42au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_CubeTexturePool_ReturnSlot
L_b3f42a:;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb58400 BSP_ShaderConstantList_Construct: 23 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b58400(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc06f8u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.sw32(esp + 0x4u, esi);
    e.w32(esi, eax);
    e.w32(esi + 0x4u, eax);
    e.w32(esi + 0x8u, eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x14u, eax);
    e.w32(esi + 0xcu, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb58434u); CallRet r = e.call(0xb580c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb58434u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ShaderConstantRows_Resize
    ecx = e.sr32(esp + 0x8u);
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

}  // namespace rr
