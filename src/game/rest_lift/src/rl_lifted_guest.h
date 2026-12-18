#pragma once
// SINH TU DONG boi tools\fxlift.py - khong sua tay
#include "../../render_rest/src/rr_lift.h"
namespace rl {
using namespace rr;

// 0x41bc20 BSP_AvoidZoneLayer_SampleBilinear: 79 lenh exe, ret 0x8 -> st0
template <int PC, class E> CallRet l_41bc20(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x18u);
    s0 = ld(e.srf(esp + 0x20u));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    eax = esp + 0x28u;
    s0 = ld(e.srf(esp + 0x34u));
    esi = ecx;
    e.swf(esp, st32(s0));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x41bc45u); CallRet r = e.call(0x417fa0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x41bc45u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_AvoidZoneLayer_WorldToCell
    s0 = ld(e.srf(esp + 0x20u));
    edi = (u32)ftol_sse(ld(fbits(e.sr32(esp + 0x20u))));
    ebx = (u32)ftol_sse(ld(fbits(e.sr32(esp + 0x24u))));
    e.sw32(esp + 0x30u, edi);
    s0 = xsub<PC>(s0, (double)(i32)e.sr32(esp + 0x30u));
    ebp = ebx + 0x1u;
    eax = edi + 0x1u;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x24u, ebx);
    e.swf(esp + 0x18u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x41bc72u); CallRet r = e.call(0x41bae0u, ecx, A, 2, RET_ST0, edx); e.popchk(0x41bc72u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_AvoidZoneLayer_CellHeight
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x18u, st32(s0));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x41bc7fu); CallRet r = e.call(0x41bae0u, ecx, A, 2, RET_ST0, edx); e.popchk(0x41bc7fu, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_AvoidZoneLayer_CellHeight
    e.swf(esp + 0x18u, st32(s0));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x41bc8fu); CallRet r = e.call(0x41bae0u, ecx, A, 2, RET_ST0, edx); e.popchk(0x41bc8fu, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_AvoidZoneLayer_CellHeight
    e.swf(esp + 0x30u, st32(s0));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x41bc9cu); CallRet r = e.call(0x41bae0u, ecx, A, 2, RET_ST0, edx); e.popchk(0x41bc9cu, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_AvoidZoneLayer_CellHeight
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    edi = e.sr32(esp); esp += 4;
    s1 = ld(e.srf(esp + 0x28u));
    esi = e.sr32(esp); esp += 4;
    s2 = s1;
    ebp = e.sr32(esp); esp += 4;
    s0 = xsub<PC>(s0, s2);
    ebx = e.sr32(esp); esp += 4;
    s2 = ld(e.srf(esp));
    s3 = s2;
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s0; s0 = T; }
    s1 = xadd<PC>(s1, s2);
    e.swf(esp + 0x1cu, st32(s1));
    s1 = ld(e.srf(esp + 0x4u));
    s2 = ld(e.srf(esp + 0x8u));
    s3 = s2;
    s1 = xsub<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s1 = ld(e.srf(esp + 0x1cu));
    s2 = s1;
    s0 = xsub<PC>(s0, s2);
    s2 = ld(e.srf(esp + 0x14u));
    s2 = xsub<PC>(s2, (double)(i32)e.sr32(esp + 0xcu));
    e.swf(esp + 0x20u, st32(s2));
    s2 = ld(e.srf(esp + 0x20u));
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 12u); return CallRet{eax, s0, edx};
}

// 0x61b0f0 BSP_HudPowerupManagerScreen_RebuildLists: 576 lenh exe, ret 0x0
template <int PC, class E> CallRet l_61b0f0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc77f58u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x7cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebp = ecx;
    e.sw32(esp + 0x10u, ebp);
    edi = 0u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebp + 0x174u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = ebp + 0x164u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp + 0x154u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(0xf88c30u);
    esi = ebp + 0x144u;
    eax = ebp + 0x184u;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0x61b14au); CallRet r = e.call(0x8e9af0u, ecx, A, 7, RET_EAX, edx); e.popchk(0x61b14au, 7); eax = r.eax; edx = r.edx; esp += 28; }   // BSP_PowerUpManager_CollectActive
    eax = e.r32(0xe188a8u);
    edx = e.r32(eax + 0x18ecu);
    eax = e.r32(eax + edx * 4 + 0x18ccu);
    eax = e.r32(eax + 0x28u);
    ecx = 0u;
    ebx = 0u;
    edx = 0u;
    e.sw32(esp + 0x14u, eax);
    e.sw32(esp + 0x6cu, ecx);
    e.sw32(esp + 0x70u, ebx);
    e.sw32(esp + 0x74u, edx);
    e.sw32(esp + 0x94u, edi);
    e.sw32(esp + 0x5cu, edi);
    e.sw32(esp + 0x60u, edi);
    e.sw32(esp + 0x64u, edi);
    e.sw8(esp + 0x94u, 0x1u);
L_61b190:;
    { u32 A = e.r32(esi + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_61b5a9;
    eax = e.r32(esi + 0x8u);
    eax = (u32)(eax - e.r32(esi + 0x4u));
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_61b5a5;
    ebp = e.r32(esi + 0x4u);
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_61b1be;
    eax = e.r32(esi + 0x8u);
    eax = (u32)(eax - ebp);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_61b1cf;
L_61b1be:;
    { e.retslot(esp - 4, 0x61b1c3u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x61b1c3u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    edx = e.sr32(esp + 0x74u);
    ebx = e.sr32(esp + 0x70u);
    ecx = e.sr32(esp + 0x6cu);
L_61b1cf:;
    eax = e.sr32(esp + 0x14u);
    ebp = eax * 8;
    ebp = (u32)(ebp - eax);
    eax = e.r32(esi + 0x4u);
    eax = e.r32(eax + edi * 4);
    eax = e.r32(eax + 0x4u);
    ebp = (u32)(ebp + ebp);
    ebp = (u32)(ebp + ebp);
    ebp = (u32)(ebp + ebp);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = eax + ebp + 0x1cu;
    e.sw32(esp + 0x18u, eax);
    if (zf) goto L_61b21a;
    eax = ebx;
    eax = (u32)(eax - ecx);
    edx = (u32)(edx - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edx; u32 R = (u32)((i32)A >> 2); edx = R; }
    { u32 A = eax, B = (u32)(edx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_61b21a;
    ecx = e.sr32(esp + 0x18u);
    edx = e.r32(ecx);
    eax = ebx;
    eax = (u32)(eax + 0x4u);
    e.w32(ebx, edx);
    e.sw32(esp + 0x70u, eax);
    goto L_61b23a;
L_61b21a:;
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_61b223;
    { e.retslot(esp - 4, 0x61b223u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x61b223u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_61b223:;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x6cu;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x4cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x61b23au); CallRet r = e.call(0x441f30u, ecx, A, 4, RET_EAX, edx); e.popchk(0x61b23au, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
L_61b23a:;
    ecx = e.r32(esi + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_61b24d;
    eax = e.r32(esi + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_61b252;
L_61b24d:;
    { e.retslot(esp - 4, 0x61b252u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x61b252u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_61b252:;
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(eax + edi * 4);
    edx = e.r32(ecx + 0x4u);
    ebx = edx + ebp + 0x20u;
    edx = e.sr32(esp + 0x5cu);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x60u);
    if (zf) goto L_61b28f;
    ecx = e.sr32(esp + 0x64u);
    eax = ebp;
    eax = (u32)(eax - edx);
    ecx = (u32)(ecx - edx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); ecx = R; }
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_61b28f;
    ecx = e.r32(ebx);
    eax = ebp;
    eax = (u32)(eax + 0x4u);
    e.sw32(ebp, ecx);
    e.sw32(esp + 0x60u, eax);
    goto L_61b2ab;
L_61b28f:;
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_61b298;
    { e.retslot(esp - 4, 0x61b298u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x61b298u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_61b298:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x5cu;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x54u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x61b2abu); CallRet r = e.call(0x441f30u, ecx, A, 4, RET_EAX, edx); e.popchk(0x61b2abu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
L_61b2ab:;
    eax = e.r32(0xe198c4u);
    ebp = e.r32(eax + 0xc0u);
    ecx = e.sr32(ebp + 0x148u);
    ebp = (u32)(ebp + 0x144u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_61b2d2;
    eax = e.sr32(ebp + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_61b2d7;
L_61b2d2:;
    { e.retslot(esp - 4, 0x61b2d7u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x61b2d7u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_61b2d7:;
    eax = e.r32(0xe188a8u);
    ecx = e.r32(eax + 0x18ecu);
    edx = e.r32(eax + ecx * 4 + 0x18ccu);
    eax = e.r32(edx + 0x28u);
    edx = e.sr32(ebp + 0x4u);
    ecx = eax * 8;
    ecx = (u32)(ecx - eax);
    eax = e.r32(edx + edi * 4);
    edx = e.r32(eax + 0x4u);
    eax = e.r32(edx + ecx * 8 + 0x2cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = edx + ecx * 8 + 0xcu;
    if (zf) goto L_61b3c9;
    ecx = e.r32(0xe198c4u);
    ebp = e.r32(ecx + 0xbcu);
    edx = e.sr32(ebp + 0x430u);
    eax = (u32)(eax + 0x70u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ebp = (u32)(ebp + 0x42cu);
    eax = esp + 0x54u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.sw32(esp + 0x3cu, edx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x61b33au); CallRet r = e.call(0x614060u, ecx, A, 2, RET_EAX, edx); e.popchk(0x61b33au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // STL_IntMap_Find
    e.sw32(esp + 0x18u, eax);
    eax = e.r32(eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_61b348;
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_61b34d;
L_61b348:;
    { e.retslot(esp - 4, 0x61b34du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x61b34du, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_61b34d:;
    ecx = e.sr32(esp + 0x34u);
    edx = e.sr32(esp + 0x18u);
    { u32 A = e.r32(edx + 0x4u), B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_61b3c9;
    x0 = X{{0u, 0u, 0u, 0u}};
    ecx = e.r32(ebx + 0x20u);
    e.sw32(esp + 0x78u, x0.u[0]);
    e.sw32(esp + 0x7cu, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    eax = esp + 0x78u;
    e.sw32(esp + 0x80u, x0.u[0]);
    e.sw32(esp + 0x84u, x0.u[0]);
    edx = e.r32(ecx + 0xd4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(0xe198c4u);
    ecx = e.r32(eax + 0xbcu);
    ecx = e.r32(ecx + 0x1ccu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x61b3a8u); CallRet r = e.call(0xab64c0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x61b3a8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiIcon_AddState
    edx = e.r32(ebx + 0x20u);
    ebp = eax;
    eax = e.r32(0xe198c4u);
    ecx = e.r32(eax + 0xbcu);
    edx = (u32)(edx + 0x70u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x42cu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x61b3c7u); CallRet r = e.call(0x6171b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x61b3c7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // STL_Map_Subscript_006171B0
    e.w32(eax, ebp);
L_61b3c9:;
    ebp = e.sr32(esp + 0x10u);
    ecx = e.sr32(ebp + 0x1b8u);
    ebp = (u32)(ebp + 0x1b4u);
    e.sw32(esp + 0x3cu, ecx);
    ecx = e.r32(esi + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_61b3f0;
    eax = e.r32(esi + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_61b3f5;
L_61b3f0:;
    { e.retslot(esp - 4, 0x61b3f5u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x61b3f5u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_61b3f5:;
    edx = e.r32(esi + 0x4u);
    eax = e.r32(edx + edi * 4);
    eax = e.r32(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.sw32(esp + 0x1cu, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x61b40au); CallRet r = e.call(0x613900u, ecx, A, 1, RET_EAX, edx); e.popchk(0x61b40au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // STL_StringMapCI_LowerBound
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = eax;
    e.sw32(esp + 0x24u, ebx);
    if (!zf) goto L_61b419;
    { e.retslot(esp - 4, 0x61b419u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x61b419u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_61b419:;
    { u32 A = ebx, B = (u32)(e.sr32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, ebp);
    if (zf) goto L_61b458;
    ecx = e.sr32(esp + 0x18u);
    { u32 A = e.r32(ecx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_61b434;
    eax = e.r32(ebx + 0xcu);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    goto L_61b44e;
L_61b434:;
    { u32 A = e.r32(ebx + 0xcu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_61b452;
    edx = e.r32(ebx + 0x10u);
    eax = e.sr32(esp + 0x18u);
    ecx = e.r32(eax + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x61b44bu); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0x61b44bu, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
L_61b44e:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf!=of)) goto L_61b458;
L_61b452:;
    eax = esp + 0x20u;
    goto L_61b467;
L_61b458:;
    edx = e.sr32(ebp + 0x4u);
    e.sw32(esp + 0x2cu, edx);
    e.sw32(esp + 0x28u, ebp);
    eax = esp + 0x28u;
L_61b467:;
    ecx = e.r32(eax);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = e.r32(eax + 0x4u);
    if (zf) goto L_61b474;
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_61b479;
L_61b474:;
    { e.retslot(esp - 4, 0x61b479u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x61b479u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_61b479:;
    { u32 A = ebx, B = (u32)(e.sr32(esp + 0x3cu)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_61b58d;
    ecx = e.r32(esi + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_61b496;
    eax = e.r32(esi + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_61b49b;
L_61b496:;
    { e.retslot(esp - 4, 0x61b49bu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x61b49bu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_61b49b:;
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(eax + edi * 4);
    edx = e.r32(ecx + 0x4u);
    { u32 A = e.r32(edx + 0xd0u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_61b58d;
    ebp = e.sr32(esp + 0x10u);
    ebp = (u32)(ebp + 0x48u);
    e.sw32(esp + 0x18u, 0x4u);
L_61b4c0:;
    ecx = e.r32(esi + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_61b4d3;
    eax = e.r32(esi + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_61b4d8;
L_61b4d3:;
    { e.retslot(esp - 4, 0x61b4d8u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x61b4d8u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_61b4d8:;
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(eax + edi * 4);
    ebx = e.r32(ecx + 0x4u);
    ecx = eax;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_61b4f3;
    eax = e.r32(esi + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_61b4f8;
L_61b4f3:;
    { e.retslot(esp - 4, 0x61b4f8u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x61b4f8u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_61b4f8:;
    edx = e.r32(esi + 0x4u);
    eax = e.r32(edx + edi * 4);
    eax = e.r32(eax + 0x4u);
    ecx = e.r32(eax + 0xd0u);
    ebx = (u32)(ebx + 0xd4u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x61b517u); CallRet r = e.call(0xab64c0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x61b517u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiIcon_AddState
    ebx = eax;
    ebp = (u32)(ebp + 0x4u);
    { u32 A = e.sr32(esp + 0x18u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; e.sw32(esp + 0x18u, R); (void)R; }
    e.sw32(esp + 0x1cu, ebx);
    if (!zf) { e.tick(); goto L_61b4c0; }
    ecx = e.r32(esi + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_61b53a;
    eax = e.r32(esi + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_61b53f;
L_61b53a:;
    { e.retslot(esp - 4, 0x61b53fu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x61b53fu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_61b53f:;
    edx = e.r32(esi + 0x4u);
    eax = e.r32(edx + edi * 4);
    eax = e.r32(eax + 0x4u);
    ebp = e.sr32(esp + 0x10u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp + 0x1b4u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x61b558u); CallRet r = e.call(0x617870u, ecx, A, 1, RET_EAX, edx); e.popchk(0x61b558u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // STL_StringMapCI_Subscript
    e.w32(eax, ebx);
    ecx = e.r32(esi + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_61b56d;
    eax = e.r32(esi + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_61b572;
L_61b56d:;
    { e.retslot(esp - 4, 0x61b572u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x61b572u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_61b572:;
    ecx = e.r32(esi + 0x4u);
    edx = e.r32(ecx + edi * 4);
    ebx = e.r32(edx + 0x4u);
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp + 0x1c0u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x61b58bu); CallRet r = e.call(0x6170f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x61b58bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // STL_Map_Subscript_006170F0
    e.w32(eax, ebx);
L_61b58d:;
    edx = e.sr32(esp + 0x74u);
    ebx = e.sr32(esp + 0x70u);
    ecx = e.sr32(esp + 0x6cu);
    ebp = e.sr32(esp + 0x10u);
    edi = (u32)(edi + 0x1u);
    e.tick(); goto L_61b190;
L_61b5a5:;
    ebp = e.sr32(esp + 0x10u);
L_61b5a9:;
    esi = 0u;
    goto L_61b5b0;
L_61b5b0:;
    ecx = e.sr32(ebp + 0x188u);
    ebx = ebp + 0x184u;
    edi = 0u;
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, ebx);
    if (zf) goto L_61b7b2;
    eax = e.r32(ebx + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_61b7b2;
    ecx = e.sr32(ebp + 0x1d0u);
    ebp = (u32)(ebp + 0x1ccu);
    e.sw32(esp + 0x3cu, ecx);
    ecx = e.r32(ebx + 0x4u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14u, ebp);
    if (zf) goto L_61b601;
    eax = e.r32(ebx + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_61b606;
L_61b601:;
    { e.retslot(esp - 4, 0x61b606u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x61b606u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_61b606:;
    edx = e.r32(ebx + 0x4u);
    eax = e.r32(edx + esi * 4);
    ebp = e.r32(eax + 0x4u);
    ecx = e.sr32(esp + 0x14u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x61b619u); CallRet r = e.call(0x613900u, ecx, A, 1, RET_EAX, edx); e.popchk(0x61b619u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // STL_StringMapCI_LowerBound
    { u32 A = e.sr32(esp + 0x14u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = eax;
    e.sw32(esp + 0x2cu, edi);
    if (!zf) goto L_61b62b;
    { e.retslot(esp - 4, 0x61b62bu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x61b62bu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_61b62b:;
    edx = e.sr32(esp + 0x14u);
    { u32 A = edi, B = (u32)(e.r32(edx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x28u, edx);
    if (zf) goto L_61b66b;
    { u32 A = e.sr32(ebp), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_61b647;
    eax = e.r32(edi + 0xcu);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    goto L_61b661;
L_61b647:;
    { u32 A = e.r32(edi + 0xcu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_61b665;
    ecx = e.r32(edi + 0x10u);
    edx = e.sr32(ebp + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x61b65au); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0x61b65au, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    edx = e.sr32(esp + 0x1cu);
    esp = (u32)(esp + 0x8u);
L_61b661:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf!=of)) goto L_61b66b;
L_61b665:;
    eax = esp + 0x28u;
    goto L_61b67a;
L_61b66b:;
    eax = e.r32(edx + 0x4u);
    e.sw32(esp + 0x24u, eax);
    e.sw32(esp + 0x20u, edx);
    eax = esp + 0x20u;
L_61b67a:;
    ecx = e.r32(eax);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.r32(eax + 0x4u);
    if (zf) goto L_61b687;
    { u32 A = ecx, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_61b68c;
L_61b687:;
    { e.retslot(esp - 4, 0x61b68cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x61b68cu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_61b68c:;
    { u32 A = edi, B = (u32)(e.sr32(esp + 0x3cu)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_61b7a6;
    ecx = e.r32(ebx + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_61b6a9;
    eax = e.r32(ebx + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_61b6ae;
L_61b6a9:;
    { e.retslot(esp - 4, 0x61b6aeu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x61b6aeu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_61b6ae:;
    ecx = e.r32(ebx + 0x4u);
    edx = e.r32(ecx + esi * 4);
    eax = e.r32(edx + 0x4u);
    { u32 A = e.r32(eax + 0xd0u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_61b7a6;
    edi = e.sr32(esp + 0x10u);
    edi = (u32)(edi + 0x68u);
    ebx = 0x4u;
L_61b6d0:;
    eax = e.sr32(esp + 0x18u);
    ecx = e.r32(eax + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_61b6e7;
    eax = e.r32(eax + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_61b6ec;
L_61b6e7:;
    { e.retslot(esp - 4, 0x61b6ecu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x61b6ecu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_61b6ec:;
    eax = e.sr32(esp + 0x18u);
    ecx = e.r32(eax + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edx = e.r32(ecx + esi * 4);
    ebp = e.r32(edx + 0x4u);
    if (zf) goto L_61b709;
    eax = e.r32(eax + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_61b70e;
L_61b709:;
    { e.retslot(esp - 4, 0x61b70eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x61b70eu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_61b70e:;
    eax = e.sr32(esp + 0x18u);
    ecx = e.r32(eax + 0x4u);
    edx = e.r32(ecx + esi * 4);
    eax = e.r32(edx + 0x4u);
    eax = e.r32(eax + 0xd0u);
    ecx = e.r32(edi);
    ebp = (u32)(ebp + 0xd4u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x61b730u); CallRet r = e.call(0xab64c0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x61b730u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiIcon_AddState
    ebp = eax;
    edi = (u32)(edi + 0x4u);
    { u32 A = ebx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ebx = R; (void)R; }
    e.sw32(esp + 0x1cu, ebp);
    if (!zf) { e.tick(); goto L_61b6d0; }
    edi = e.sr32(esp + 0x18u);
    ecx = e.r32(edi + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_61b755;
    eax = e.r32(edi + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_61b75a;
L_61b755:;
    { e.retslot(esp - 4, 0x61b75au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x61b75au, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_61b75a:;
    ecx = e.r32(edi + 0x4u);
    edx = e.r32(ecx + esi * 4);
    eax = e.r32(edx + 0x4u);
    ecx = e.sr32(esp + 0x14u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x61b76du); CallRet r = e.call(0x617870u, ecx, A, 1, RET_EAX, edx); e.popchk(0x61b76du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // STL_StringMapCI_Subscript
    e.w32(eax, ebp);
    ecx = e.r32(edi + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_61b782;
    eax = e.r32(edi + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_61b787;
L_61b782:;
    { e.retslot(esp - 4, 0x61b787u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x61b787u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_61b787:;
    eax = e.r32(edi + 0x4u);
    ecx = e.r32(eax + esi * 4);
    edi = e.r32(ecx + 0x4u);
    ecx = e.sr32(esp + 0x10u);
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1d8u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x61b7a4u); CallRet r = e.call(0x6170f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x61b7a4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // STL_Map_Subscript_006170F0
    e.w32(eax, edi);
L_61b7a6:;
    ebp = e.sr32(esp + 0x10u);
    esi = (u32)(esi + 0x1u);
    e.tick(); goto L_61b5b0;
L_61b7b2:;
    esp = (u32)(esp - 0x10u);
    eax = esp + 0x68u;
    ecx = esp;
    e.sw32(esp + 0x2cu, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x61b7c5u); CallRet r = e.call(0x4f6210u, ecx, A, 1, RET_EAX, edx); e.popchk(0x61b7c5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedDwordVector_CopyConstruct_004F6210
    esp = (u32)(esp - 0x10u);
    edx = esp + 0x88u;
    ecx = esp;
    e.sw32(esp + 0x38u, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0xb8u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x61b7e3u); CallRet r = e.call(0x4f6210u, ecx, A, 1, RET_EAX, edx); e.popchk(0x61b7e3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedDwordVector_CopyConstruct_004F6210
    ecx = ebp + 0x100u;
    e.sw8(esp + 0xb4u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x61b7f6u); CallRet r = e.call(0x61a400u, ecx, A, 8, RET_EAX, edx); e.popchk(0x61b7f6u, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_HudPowerupManagerScreen_AssignLists
    eax = e.sr32(esp + 0x5cu);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_61b807;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x61b804u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0x61b804u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_61b807:;
    eax = e.sr32(esp + 0x6cu);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x5cu, edi);
    e.sw32(esp + 0x60u, edi);
    e.sw32(esp + 0x64u, edi);
    if (zf) goto L_61b824;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x61b821u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0x61b821u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_61b824:;
    ecx = e.sr32(esp + 0x8cu);
    edi = e.sr32(esp); esp += 4;
    ;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x66df30 BSP_SupportSites_BuildWithIcons: 261 lenh exe, ret 0x0
template <int PC, class E> CallRet l_66df30(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc7bce0u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x50u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0x4u);
    ebx = edx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(eax);
    e.sw32(esp + 0x14u, ebx);
L_66df60:;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_66df83;
    ecx = e.r32(edi + 0x18u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_66df75;
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x66df75u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x66df75u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_66df75:;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_66df7f;
    { e.retslot(esp - 4, 0x66df7fu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x66df7fu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_66df7f:;
    edi = e.r32(edi);
    e.tick(); goto L_66df60;
L_66df83:;
    ecx = esi;
    { e.retslot(esp - 4, 0x66df8au); CallRet r = e.call(0x665210u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x66df8au, 0); eax = r.eax; edx = r.edx; }   // STL_List_ClearNested_00665210
    x0 = X{{e.r32(0xce781cu), 0u, 0u, 0u}};
    e.w32(ebx, x0.u[0]);
    eax = e.r32(0xe188a8u);
    ecx = e.r32(eax + 0x19ccu);
    eax = e.r32(ecx + 0x16cu);
    ebp = 0u;
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, eax);
    if (zf) goto L_66e110;
    goto L_66dfc4;
L_66dfc0:;
    eax = e.sr32(esp + 0x10u);
L_66dfc4:;
    ecx = e.r32(eax + 0x8u);
    { u32 A = e.r32(ecx + 0x78cu), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, ecx);
    if (zf) goto L_66e101;
    ecx = esp + 0x50u;
    { e.retslot(esp - 4, 0x66dfe0u); CallRet r = e.call(0x59fd60u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x66dfe0u, 0); eax = r.eax; edx = r.edx; }   // 
    e.sw32(esp + 0x54u, eax);
    e.sw32(esp + 0x58u, ebp);
    edi = e.r32(esi + 0x4u);
    eax = e.r32(edi + 0x4u);
    edx = esp + 0x4cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x74u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x66e000u); CallRet r = e.call(0x66afa0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x66e000u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    ebx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x66e00bu); CallRet r = e.call(0x663190u, ecx, A, 1, RET_EAX, edx); e.popchk(0x66e00bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(edi + 0x4u, ebx);
    eax = e.r32(ebx + 0x4u);
    e.w32(eax, ebx);
    ecx = e.sr32(esp + 0x54u);
    eax = e.r32(ecx);
    e.w32(ecx, ecx);
    ecx = e.sr32(esp + 0x54u);
    e.w32(ecx + 0x4u, ecx);
    ecx = e.sr32(esp + 0x54u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x68u, 0xffffffffu);
    e.sw32(esp + 0x58u, ebp);
    if (zf) goto L_66e04b;
L_66e036:;
    edi = e.r32(eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x66e03eu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0x66e03eu, 0); eax = r.eax; edx = r.edx; }   // _free
    ecx = e.sr32(esp + 0x58u);
    esp = (u32)(esp + 0x4u);
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = edi;
    if (!zf) { e.tick(); goto L_66e036; }
L_66e04b:;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x66e051u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0x66e051u, 0); eax = r.eax; edx = r.edx; }   // _free
    eax = e.r32(esi + 0x4u);
    edi = e.r32(eax + 0x4u);
    esp = (u32)(esp + 0x4u);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_66e063;
    { e.retslot(esp - 4, 0x66e063u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x66e063u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_66e063:;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_66e06d;
    { e.retslot(esp - 4, 0x66e06du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x66e06du, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_66e06d:;
    eax = e.sr32(esp + 0x18u);
    e.w32(edi + 0x8u, eax);
    eax = (u32)(eax + 0x784u);
    ecx = edi + 0xcu;
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_66e094;
    { u32 V = e.sr32(esp + 0x18u); esp -= 4; e.sw32(esp, V); }
    edx = e.r32(eax + 0x4u);
    ebx = e.r32(edx);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x66e092u); CallRet r = e.call(0x665d20u, ecx, A, 5, RET_EAX, edx); e.popchk(0x66e092u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // 
    ebp = 0u;
L_66e094:;
    ecx = e.r32(0xe198c4u);
    edx = e.r32(ecx + 0xbcu);
    ecx = e.r32(edx + 0x1d8u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x66e0acu); CallRet r = e.call(0xaab4c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x66e0acu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_CloneSubtree
    ebx = eax;
    eax = esp + 0x34u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x66e0bau); CallRet r = e.call(0xaa6750u, ecx, A, 1, RET_EAX, edx); e.popchk(0x66e0bau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_GetResolvedPosition
    ecx = e.sr32(esp + 0x14u);
    x1 = X{{e.sr32(esp + 0x34u), 0u, 0u, 0u}};
    x0 = X{{e.r32(ecx), 0u, 0u, 0u}};
    edx = esp + 0x1cu;
    e.sw32(esp + 0x1cu, x1.u[0]);
    x1 = X{{e.sr32(esp + 0x38u), 0u, 0u, 0u}};
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw32(esp + 0x24u, x1.u[0]);
    e.sw32(esp + 0x28u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x66e0ecu); CallRet r = e.call(0xaa8240u, ecx, A, 1, RET_EAX, edx); e.popchk(0x66e0ecu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_SetResolvedPosition
    eax = e.sr32(esp + 0x14u);
    s0 = ld(e.rf(eax));
    e.w32(edi + 0x18u, ebx);
    s0 = xsub<PC>(s0, e.r64f(0xd7a210u));
    e.wf(eax, st32(s0));
    eax = e.sr32(esp + 0x10u);
L_66e101:;
    eax = e.r32(eax + 0x4u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, eax);
    if (!zf) { e.tick(); goto L_66dfc0; }
L_66e110:;
    eax = e.r32(0xe188a8u);
    ecx = e.r32(eax + 0x19ccu);
    eax = e.r32(ecx + 0x3b8u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, eax);
    if (zf) goto L_66e298;
    goto L_66e134;
L_66e130:;
    eax = e.sr32(esp + 0x10u);
L_66e134:;
    ecx = e.r32(eax + 0x8u);
    { u32 A = e.r32(ecx + 0x344u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, ecx);
    if (!zf) goto L_66e289;
    ecx = esp + 0x50u;
    { e.retslot(esp - 4, 0x66e150u); CallRet r = e.call(0x59fd60u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x66e150u, 0); eax = r.eax; edx = r.edx; }   // 
    e.sw32(esp + 0x54u, eax);
    e.sw32(esp + 0x58u, ebp);
    edi = e.r32(esi + 0x4u);
    eax = e.r32(edi + 0x4u);
    edx = esp + 0x4cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x74u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x66e174u); CallRet r = e.call(0x66afa0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x66e174u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    ebx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x66e17fu); CallRet r = e.call(0x663190u, ecx, A, 1, RET_EAX, edx); e.popchk(0x66e17fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(edi + 0x4u, ebx);
    eax = e.r32(ebx + 0x4u);
    e.w32(eax, ebx);
    ecx = e.sr32(esp + 0x54u);
    eax = e.r32(ecx);
    e.w32(ecx, ecx);
    ecx = e.sr32(esp + 0x54u);
    e.w32(ecx + 0x4u, ecx);
    ecx = e.sr32(esp + 0x54u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x68u, 0xffffffffu);
    e.sw32(esp + 0x58u, ebp);
    if (zf) goto L_66e1c5;
    ebx = ebx;
L_66e1b0:;
    edi = e.r32(eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x66e1b8u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0x66e1b8u, 0); eax = r.eax; edx = r.edx; }   // _free
    ecx = e.sr32(esp + 0x58u);
    esp = (u32)(esp + 0x4u);
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = edi;
    if (!zf) { e.tick(); goto L_66e1b0; }
L_66e1c5:;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x66e1cbu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0x66e1cbu, 0); eax = r.eax; edx = r.edx; }   // _free
    eax = e.r32(esi + 0x4u);
    edi = e.r32(eax + 0x4u);
    esp = (u32)(esp + 0x4u);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_66e1dd;
    { e.retslot(esp - 4, 0x66e1ddu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x66e1ddu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_66e1dd:;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_66e1e7;
    { e.retslot(esp - 4, 0x66e1e7u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x66e1e7u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_66e1e7:;
    e.w32(edi + 0x8u, ebp);
    ebp = e.r32(edi + 0x10u);
    edx = e.r32(ebp + 0x4u);
    ebx = edi + 0xcu;
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x66e201u); CallRet r = e.call(0x5a0650u, ecx, A, 3, RET_EAX, edx); e.popchk(0x66e201u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw32(esp + 0x1cu, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x66e20eu); CallRet r = e.call(0x5a5880u, ecx, A, 1, RET_EAX, edx); e.popchk(0x66e20eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.sr32(esp + 0x18u);
    e.w32(ebp + 0x4u, eax);
    ecx = e.r32(eax + 0x4u);
    e.w32(ecx, eax);
    edx = e.r32(0xe198c4u);
    eax = e.r32(edx + 0xbcu);
    ecx = e.r32(eax + 0x1d8u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x66e233u); CallRet r = e.call(0xaab4c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x66e233u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_CloneSubtree
    ecx = esp + 0x40u;
    ebx = eax;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x66e241u); CallRet r = e.call(0xaa6750u, ecx, A, 1, RET_EAX, edx); e.popchk(0x66e241u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_GetResolvedPosition
    x0 = X{{e.sr32(esp + 0x40u), 0u, 0u, 0u}};
    ebp = e.sr32(esp + 0x14u);
    e.sw32(esp + 0x28u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x44u), 0u, 0u, 0u}};
    edx = esp + 0x28u;
    e.sw32(esp + 0x2cu, x0.u[0]);
    x0 = X{{e.r32(ebp), 0u, 0u, 0u}};
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw32(esp + 0x34u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x66e274u); CallRet r = e.call(0xaa8240u, ecx, A, 1, RET_EAX, edx); e.popchk(0x66e274u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_SetResolvedPosition
    s0 = ld(e.rf(ebp));
    s0 = xsub<PC>(s0, e.r64f(0xd7a210u));
    eax = e.sr32(esp + 0x10u);
    e.w32(edi + 0x18u, ebx);
    e.wf(ebp, st32(s0));
    ebp = 0u;
L_66e289:;
    eax = e.r32(eax + 0x4u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, eax);
    if (!zf) { e.tick(); goto L_66e130; }
L_66e298:;
    ecx = e.sr32(esp + 0x60u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x5cu);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x6c5050 BSP_AirOps_BuildLaunchSquadron: 215 lenh exe, ret 0x1c
template <int PC, class E> CallRet l_6c5050(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc81264u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x160u);
    { u8 A = e.sr8(esp + 0x170u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = ecx;
    if (!zf) goto L_6c5098;
    { u32 A = e.r32(ebp + 0x38u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6c5098;
    eax = 0u;
    ebp = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp + 0x160u);
    ;
    esp = (u32)(esp + 0x16cu);
    e.ret_esp(esp + 32u); return CallRet{eax, 0.0, edx};
L_6c5098:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0x180u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { e.retslot(esp - 4, 0x6c50a9u); CallRet r = e.call(0x7b8a80u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6c50a9u, 0); eax = r.eax; edx = r.edx; }   // BSP_VehicleClass_GetOrCreateThunk_007b8a80
    esi = eax;
    eax = e.r32(esi + 0x13cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, eax);
    if (!zf) goto L_6c50c1;
    e.sw32(esp + 0x10u, 0xe19940u);
L_6c50c1:;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6c50ccu); CallRet r = e.call(0x8f41a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x6c50ccu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Construct
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce4780u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw32(esp + 0x180u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6c50e6u); CallRet r = e.call(0x8f3710u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6c50e6u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ScenePropertyBag_AddIntProperty
    eax = e.sr32(esp + 0x18cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf8840u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6c50fcu); CallRet r = e.call(0x8f3710u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6c50fcu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ScenePropertyBag_AddIntProperty
    ecx = e.r32(ebp + 0x7cu);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x12cu);
    { e.retslot(esp - 4, 0x6c5109u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6c5109u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf8838u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6c5118u); CallRet r = e.call(0x8f3710u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6c5118u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ScenePropertyBag_AddIntProperty
    eax = e.r32(ebp + 0x7cu);
    ecx = e.r32(eax + 0x58u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce8ee0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6c512du); CallRet r = e.call(0x8f3710u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6c512du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ScenePropertyBag_AddIntProperty
    eax = e.r32(ebp + 0x7cu);
    edx = e.r32(eax + 0x54u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce5804u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6c5142u); CallRet r = e.call(0x8f3710u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6c5142u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ScenePropertyBag_AddIntProperty
    eax = e.sr32(esp + 0x198u);
    { u32 A = eax, B = (u32)(0x9u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6c5157;
    eax = e.r32(ebp + 0x7cu);
    eax = e.r32(eax + 0x188u);
L_6c5157:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf882cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6c5166u); CallRet r = e.call(0x8f3710u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6c5166u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ScenePropertyBag_AddIntProperty
    edx = e.r32(ebp + 0x7cu);
    ecx = esp + 0x14u;
    { e.retslot(esp - 4, 0x6c5172u); CallRet r = e.call(0x926420u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6c5172u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityFullPathName
    eax = e.r32(eax + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ecx = e.r32(ebp + 0x7cu);
    e.sw8(esp + 0x178u, 0x1u);
    if (!zf) goto L_6c5189;
    eax = 0xe19940u;
L_6c5189:;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf8820u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x6c519bu); CallRet r = e.call(0x8f3ac0u, ecx, A, 4, RET_EAX, edx); e.popchk(0x6c519bu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_ScenePropertyBag_AddReferenceProperty
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x178u, 0x0u);
    if (zf) goto L_6c51c2;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6c51bbu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x6c51bbu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6c51c2u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x6c51c2u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6c51c2:;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.sr8(esp + 0x180u));
    { u8 A = (u8)eax; u8 R = (u8)(0u - A); cf = A != 0; eax = (eax & 0xFFFFFF00u) | (u8)(R); }
    ecx = esp + 0x1cu;
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    eax = (u32)(eax & 0x6u);
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf8818u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6c51e2u); CallRet r = e.call(0x8f3710u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6c51e2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ScenePropertyBag_AddIntProperty
    { u8 A = e.sr8(esp + 0x180u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6c51f6;
    x0 = X{{e.r32(esi + 0x18cu), 0u, 0u, 0u}};
    goto L_6c51f9;
L_6c51f6:;
    x0 = X{{0u, 0u, 0u, 0u}};
L_6c51f9:;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x18u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x18u));
    e.swf(esp, st32(s0));
    { u32 V = 0xcf880cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6c5215u); CallRet r = e.call(0x8f3770u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6c5215u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ScenePropertyBag_AddFloatProperty
    s0 = 0.0;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { u32 V = 0xcf8800u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6c5229u); CallRet r = e.call(0x8f3770u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6c5229u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ScenePropertyBag_AddFloatProperty
    eax = e.sr32(esp + 0x190u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((zf||sf!=of)) goto L_6c5243;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf69acu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6c5243u); CallRet r = e.call(0x8f3710u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6c5243u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ScenePropertyBag_AddIntProperty
L_6c5243:;
    eax = e.sr32(esp + 0x194u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6c5267;
    eax = (u32)e.r16(eax + 0x174u);
    ecx = (u32)(u16)eax;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf87ecu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6c5267u); CallRet r = e.call(0x8f3710u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6c5267u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ScenePropertyBag_AddIntProperty
L_6c5267:;
    esi = e.r32(ebp + 0x7cu);
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6c527a;
    ecx = esi;
    { e.retslot(esp - 4, 0x6c527au); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6c527au, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_6c527a:;
    esi = (u32)(esi + 0xccu);
    { u8 A = e.sr8(esp + 0x180u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    ecx = 0x10u;
    edi = esp + 0x130u;
    for (; ecx; --ecx, esi += 4, edi += 4) e.w32(edi, e.r32(esi));
    if (zf) goto L_6c52cc;
    { e.retslot(esp - 4, 0x6c529du); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6c529du, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    s0 = ld(e.rf(0xce3ae8u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = 0x1u;
    s0 = ld(e.rf(0xce3d08u));
    esi = eax;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6c52bfu); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x6c52bfu, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x210u)));
    e.swf(esp + 0x164u, st32(s0));
L_6c52cc:;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(esp + 0x18u);
    eax = esp + 0x138u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x6c52e8u); CallRet r = e.call(0x4f0ad0u, ecx, A, 4, RET_EAX, edx); e.popchk(0x6c52e8u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_SceneUnit_CreatePlaneSquadronGen
    { u32 V = 0xcu; esp -= 4; e.sw32(esp, V); }
    esi = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6c52f1u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x6c52f1u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x178u, 0x2u);
    if (zf) goto L_6c5312;
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6c5310u); CallRet r = e.call(0x922e20u, ecx, A, 1, RET_EAX, edx); e.popchk(0x6c5310u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBagRef_Construct
    goto L_6c5314;
L_6c5312:;
    eax = 0u;
L_6c5314:;
    { u8 A = e.sr8(esp + 0x180u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x178u, 0x0u);
    e.w32(esi + 0xc0u, eax);
    if (!zf) goto L_6c534d;
    ecx = e.r32(ebp + 0x38u);
    { u32 A = ecx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = ebp + 0x24u;
    if (zf) goto L_6c534d;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6c5341;
    edx = edi;
    { e.retslot(esp - 4, 0x6c5341u); CallRet r = e.call(0x6952a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6c5341u, 0); eax = r.eax; edx = r.edx; }   // BSP_Observer_UnregisterPair
L_6c5341:;
    edx = edi;
    ecx = esi;
    e.w32(edi + 0x14u, esi);
    { e.retslot(esp - 4, 0x6c534du); CallRet r = e.call(0x694a60u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6c534du, 0); eax = r.eax; edx = r.edx; }   // BSP_Observer_RegisterPair
L_6c534d:;
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x178u, 0xffffffffu);
    { e.retslot(esp - 4, 0x6c5361u); CallRet r = e.call(0x8f5410u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6c5361u, 0); eax = r.eax; edx = r.edx; }   // BSP_ScenePropertyBag_DestroyOwnedRecords
    ecx = e.sr32(esp + 0x170u);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x16cu);
    e.ret_esp(esp + 32u); return CallRet{eax, 0.0, edx};
}

// 0x6e1b90 BSP_AttackerHandle_Repoint: 31 lenh exe, ret 0x4
template <int PC, class E> CallRet l_6e1b90(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ecx = e.r32(esi + 0x14u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0xcu);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6e1bba;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6e1baa;
    edx = esi;
    { e.retslot(esp - 4, 0x6e1baau); CallRet r = e.call(0x6952a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6e1baau, 0); eax = r.eax; edx = r.edx; }   // BSP_Observer_UnregisterPair
L_6e1baa:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x14u, edi);
    if (zf) goto L_6e1bd0;
    edx = esi;
    ecx = edi;
    { e.retslot(esp - 4, 0x6e1bbau); CallRet r = e.call(0x694a60u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6e1bbau, 0); eax = r.eax; edx = r.edx; }   // BSP_Observer_RegisterPair
L_6e1bba:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6e1bd0;
    eax = (u32)e.r16(edi + 0x174u);
    e.w16(esi + 0x18u, (u16)eax);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_6e1bd0:;
    eax = 0u;
    e.w16(esi + 0x18u, (u16)eax);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x737a50 BSP_Application_RunFrame: 102 lenh exe, ret 0x0
template <int PC, class E> CallRet l_737a50(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc86228u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    { u8 A = e.r8(0xe1ae98u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    if (!zf) goto L_737a98;
    e.w32(0xe1ae98u, (u32)(e.r32(0xe1ae98u) | 0x1u));
    e.w8(0xe1ae96u, (u8)ebx);
    e.w8(0xe1ae95u, (u8)ebx);
    e.w8(0xe1ae94u, (u8)ebx);
    e.w8(0xe1ae97u, 0xffu);
L_737a98:;
    edi = e.r32(0x109d014u);
    { e.retslot(esp - 4, 0x737aa3u); CallRet r = e.call(0x4c1dd0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x737aa3u, 0); eax = r.eax; edx = r.edx; }   // BSP_Profiler_GetInstance
    eax = e.r32(eax + 0x24u);
    ecx = e.r32(0xe1ae94u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.w32(eax + edi * 4, ecx);
    e.sw32(esp + 0x14u, edi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x737ab9u); CallRet r = e.call(0x4c1dd0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x737ab9u, 0); eax = r.eax; edx = r.edx; }   // BSP_Profiler_GetInstance
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x737ac0u); CallRet r = e.call(0xbe3640u, ecx, A, 1, RET_EAX, edx); e.popchk(0x737ac0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Profiler_BeginCounter
    { u8 A = e.r8(esi + 0x19u), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1cu, ebx);
    if (zf) goto L_737acc;
    e.w8(esi + 0x19u, (u8)ebx);
L_737acc:;
    ecx = e.r32(0xe188a8u);
    eax = e.r32(ecx + 0x5d4u);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_737af6;
    { u32 A = eax, B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_737af6;
    { u32 A = eax, B = (u32)(0x4u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_737af6;
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x737aeeu); CallRet r = e.call(0x4c43c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x737aeeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_InputAction_WasPressedThisFrame
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_737af6;
    e.w8(esi + 0x19u, 0x1u);
L_737af6:;
    ecx = e.r32(0x1090ab0u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x8u);
    { e.retslot(esp - 4, 0x737b03u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x737b03u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(0x1090ab0u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x1cu);
    { e.retslot(esp - 4, 0x737b10u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x737b10u, 0); eax = r.eax; edx = r.edx; }   // 
    s0 = (double)(i64)e.r64(eax);
    s1 = (double)(i64)e.r64(eax + 0x8u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x14u);
    s0 = xdiv<PC>(s0, s1);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x737b2bu); CallRet r = e.call(0x4e4a40u, ecx, A, 1, RET_EAX, edx); e.popchk(0x737b2bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Game_OnMove
    { u8 A = e.r8(esi + 0x18u), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_737b33;
    e.w8(esi + 0x18u, (u8)ebx);
L_737b33:;
    ecx = e.r32(0xe188a8u);
    eax = e.r32(ecx + 0x5d4u);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_737b65;
    { u32 A = eax, B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_737b65;
    { u32 A = eax, B = (u32)(0x4u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_737b65;
    { u8 A = e.r8(0xe1ae75u), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_737b79;
    edx = e.r32(0x109cf04u);
    e.w8(edx + 0x181u, 0x1u);
    goto L_737b79;
L_737b65:;
    { u8 A = e.r8(0xe1ae75u), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_737b79;
    eax = e.r32(0x109cf04u);
    e.w8(eax + 0x181u, 0x1u);
L_737b79:;
    ecx = e.r32(0x109ceecu);
    { e.retslot(esp - 4, 0x737b84u); CallRet r = e.call(0xbdb0b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x737b84u, 0); eax = r.eax; edx = r.edx; }   // BSP_VFS_TickProviders
    { e.retslot(esp - 4, 0x737b89u); CallRet r = e.call(0x4fde20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x737b89u, 0); eax = r.eax; edx = r.edx; }   // BSP_LoadingQueue_GetInstance
    ecx = eax;
    { e.retslot(esp - 4, 0x737b90u); CallRet r = e.call(0x509190u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x737b90u, 0); eax = r.eax; edx = r.edx; }   // BSP_LoadingQueue_Update
    e.sw32(esp + 0x1cu, 0xffffffffu);
    { e.retslot(esp - 4, 0x737b9du); CallRet r = e.call(0x4c1dd0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x737b9du, 0); eax = r.eax; edx = r.edx; }   // BSP_Profiler_GetInstance
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x737ba5u); CallRet r = e.call(0xbe3660u, ecx, A, 1, RET_EAX, edx); e.popchk(0x737ba5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Profiler_EndCounter
    { e.retslot(esp - 4, 0x737baau); CallRet r = e.call(0x4c1dd0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x737baau, 0); eax = r.eax; edx = r.edx; }   // BSP_Profiler_GetInstance
    ecx = eax;
    { e.retslot(esp - 4, 0x737bb1u); CallRet r = e.call(0xbe34d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x737bb1u, 0); eax = r.eax; edx = r.edx; }   // BSP_Profiler_EndFrame
    ecx = e.sr32(esp + 0x14u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x7b7e70 BSP_BotTask_BuildDebugString: 55 lenh exe, ret 0x0
template <int PC, class E> CallRet l_7b7e70(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc8c428u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x20u);
    eax = e.sr32(esp + 0x34u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x14u, ebx);
    e.sw32(esp + 0x30u, 0xfu);
    e.sw32(esp + 0x2cu, ebx);
    e.sw8(esp + 0x1cu, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x7b7eb1u); CallRet r = e.call(0x408120u, ecx, A, 3, RET_EAX, edx); e.popchk(0x7b7eb1u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_LegacySboString_AssignSubstring
    edx = e.sr32(esp + 0x40u);
    eax = edx;
    e.sw32(esp + 0x30u, ebx);
    esi = eax + 0x1u;
    edi = edi;
L_7b7ec0:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_7b7ec0; }
    eax = (u32)(eax - esi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7b7ed6u); CallRet r = e.call(0x7b7cc0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x7b7ed6u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // STL_String_AppendPtrCount_007b7cc0
    esi = e.sr32(esp + 0x38u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x18u, 0xfu);
    e.w32(esi + 0x14u, ebx);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w8(esi + 0x4u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x7b7ef2u); CallRet r = e.call(0x408120u, ecx, A, 3, RET_EAX, edx); e.popchk(0x7b7ef2u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_LegacySboString_AssignSubstring
    { u32 A = e.sr32(esp + 0x24u), B = (u32)(0x10u); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_7b7f06;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7b7f03u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0x7b7f03u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_7b7f06:;
    ecx = e.sr32(esp + 0x28u);
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x2cu);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x85e4d0 BSP_Matrix_RotateByAngularVelocity: 233 lenh exe, ret 0x10
template <int PC, class E> CallRet l_85e4d0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{}, x3{}, x4{}, x5{}, x6{}, x7{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x1ccu);
    s0 = ld(e.srf(esp + 0x1d0u));
    x0 = X{{0u, 0u, 0u, 0u}};
    s1 = ld(e.srf(esp + 0x1d4u));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    s2 = ld(e.srf(esp + 0x1dcu));
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    s3 = s1;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    s1 = xmul<PC>(s1, s3);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebp = edx;
    ebx = ecx;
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
    if ((cf||zf)) goto L_85e530;
    s0 = std::sqrt(s0);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    x0 = X{{0u, 0u, 0u, 0u}};
    e.swf(esp + 0x18u, st32(s0));
    goto L_85e538;
L_85e530:;
    e.sw32(esp + 0x18u, x0.u[0]);
L_85e538:;
    s0 = ld(e.srf(esp + 0x18u));
    s1 = e.r64f(0xd7a350u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_85e871;
    s1 = ld(e.srf(esp + 0x1e0u));
    x1 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    s1 = xdiv<PC>(s1, s0);
    x6 = x0;
    x5 = x0;
    e.swf(esp + 0x1e0u, st32(s1));
    s1 = ld(e.srf(esp + 0x1e4u));
    s1 = xdiv<PC>(s1, s0);
    x3 = X{{e.sr32(esp + 0x1e0u), 0u, 0u, 0u}};
    e.swf(esp + 0x1e4u, st32(s1));
    s0 = xdiv<PC>(ld(e.srf(esp + 0x1e8u)), s0);
    e.swf(esp + 0x1e8u, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x1e0u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_85e5a6;
    e.sw32(esp + 0x14u, x3.u[0]);
    goto L_85e5b3;
L_85e5a6:;
    x2 = x1;
    x2.u[0] = bitsf(fbits(x2.u[0]) - fbits(x3.u[0]));
    e.sw32(esp + 0x14u, x2.u[0]);
L_85e5b3:;
    x2 = X{{e.sr32(esp + 0x1e4u), 0u, 0u, 0u}};
    { float A = fbits(x2.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_85e5c9;
    e.sw32(esp + 0x10u, x2.u[0]);
    goto L_85e5d6;
L_85e5c9:;
    x4 = x1;
    x4.u[0] = bitsf(fbits(x4.u[0]) - fbits(x2.u[0]));
    e.sw32(esp + 0x10u, x4.u[0]);
L_85e5d6:;
    s0 = ld(e.srf(esp + 0x10u));
    x4 = X{{e.sr32(esp + 0x1e8u), 0u, 0u, 0u}};
    s1 = ld(e.srf(esp + 0x14u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_85e63c;
    { float A = fbits(x3.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_85e5fa;
    e.sw32(esp + 0x10u, x3.u[0]);
    goto L_85e607;
L_85e5fa:;
    x7 = x1;
    x7.u[0] = bitsf(fbits(x7.u[0]) - fbits(x3.u[0]));
    e.sw32(esp + 0x10u, x7.u[0]);
L_85e607:;
    { float A = fbits(x4.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_85e614;
    e.sw32(esp + 0x14u, x4.u[0]);
    goto L_85e621;
L_85e614:;
    x7 = x1;
    x7.u[0] = bitsf(fbits(x7.u[0]) - fbits(x4.u[0]));
    e.sw32(esp + 0x14u, x7.u[0]);
L_85e621:;
    s0 = ld(e.srf(esp + 0x14u));
    s1 = ld(e.srf(esp + 0x10u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_85e63c;
    x6 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    goto L_85e6cf;
L_85e63c:;
    { float A = fbits(x2.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_85e649;
    e.sw32(esp + 0x10u, x2.u[0]);
    goto L_85e656;
L_85e649:;
    x7 = x1;
    x7.u[0] = bitsf(fbits(x7.u[0]) - fbits(x2.u[0]));
    e.sw32(esp + 0x10u, x7.u[0]);
L_85e656:;
    { float A = fbits(x3.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_85e663;
    e.sw32(esp + 0x14u, x3.u[0]);
    goto L_85e670;
L_85e663:;
    x7 = x1;
    x7.u[0] = bitsf(fbits(x7.u[0]) - fbits(x3.u[0]));
    e.sw32(esp + 0x14u, x7.u[0]);
L_85e670:;
    s0 = ld(e.srf(esp + 0x14u));
    s1 = ld(e.srf(esp + 0x10u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_85e6c7;
    { float A = fbits(x2.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_85e68b;
    e.sw32(esp + 0x10u, x2.u[0]);
    goto L_85e698;
L_85e68b:;
    x3 = x1;
    x3.u[0] = bitsf(fbits(x3.u[0]) - fbits(x2.u[0]));
    e.sw32(esp + 0x10u, x3.u[0]);
L_85e698:;
    { float A = fbits(x4.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_85e6a5;
    e.sw32(esp + 0x14u, x4.u[0]);
    goto L_85e6af;
L_85e6a5:;
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(x4.u[0]));
    e.sw32(esp + 0x14u, x1.u[0]);
L_85e6af:;
    s0 = ld(e.srf(esp + 0x14u));
    s1 = ld(e.srf(esp + 0x10u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_85e6c7;
    x5 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    goto L_85e6cf;
L_85e6c7:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
L_85e6cf:;
    esp = (u32)(esp - 0xcu);
    eax = esp;
    e.w32(eax, x0.u[0]);
    e.w32(eax + 0x4u, x6.u[0]);
    e.w32(eax + 0x8u, x5.u[0]);
    eax = esp + 0x1ecu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = 0xf87574u;
    ecx = esp + 0xecu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x85e6fbu); CallRet r = e.call(0xb63f10u, ecx, A, 4, RET_EAX, edx); e.popchk(0x85e6fbu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Matrix_BuildLookAt
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa0u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x85e708u); CallRet r = e.call(0x4134f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x85e708u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Matrix_Copy4x4X87
    ecx = esp + 0x9cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x85e719u); CallRet r = e.call(0x4134f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x85e719u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Matrix_Copy4x4X87
    s0 = ld(e.srf(esp + 0x18u));
    x0 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x1ecu)));
    x1 = X{{e.sr32(esp + 0x2cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x20u, x1.u[0]);
    x1 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.sw32(esp + 0x2cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x24u), 0u, 0u, 0u}};
    s0 = -s0;
    e.sw32(esp + 0x24u, x1.u[0]);
    e.swf(esp + 0x10u, st32(s0));
    x1 = X{{e.sr32(esp + 0x4cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x3cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
    e.sw32(esp + 0x28u, x1.u[0]);
    x1 = X{{e.sr32(esp + 0x40u), 0u, 0u, 0u}};
    e.sw32(esp + 0x4cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x34u), 0u, 0u, 0u}};
    e.sw32(esp + 0x34u, x1.u[0]);
    x1 = X{{e.sr32(esp + 0x50u), 0u, 0u, 0u}};
    e.sw32(esp + 0x40u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x38u), 0u, 0u, 0u}};
    e.sw32(esp + 0x38u, x1.u[0]);
    x1 = X{{e.sr32(esp + 0x54u), 0u, 0u, 0u}};
    e.sw32(esp + 0x50u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x48u), 0u, 0u, 0u}};
    edx = esp + 0x10u;
    ecx = esp + 0x5cu;
    e.sw32(esp + 0x48u, x1.u[0]);
    e.sw32(esp + 0x54u, x0.u[0]);
    { e.retslot(esp - 4, 0x85e7cfu); CallRet r = e.call(0xb64780u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x85e7cfu, 0); eax = r.eax; edx = r.edx; }   // BSP_Matrix_BuildRotationZ
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xe0u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x85e7dcu); CallRet r = e.call(0x4134f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x85e7dcu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Matrix_Copy4x4X87
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = 0x10u;
    esi = ebp;
    edi = esp + 0x60u;
    for (; ecx; --ecx, esi += 4, edi += 4) e.w32(edi, e.r32(esi));
    eax = esp + 0x120u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xe4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x168u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xacu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1b0u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x85e81du); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0x85e81du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x85e824u); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0x85e824u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x85e82bu); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0x85e82bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x85e833u); CallRet r = e.call(0x4134f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x85e833u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Matrix_Copy4x4X87
    x0 = X{{e.sr32(esp + 0x8cu), 0u, 0u, 0u}};
    e.w32(ebx + 0x30u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x90u), 0u, 0u, 0u}};
    e.w32(ebx + 0x34u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x94u), 0u, 0u, 0u}};
    ecx = ebx;
    e.w32(ebx + 0x38u, x0.u[0]);
    { e.retslot(esp - 4, 0x85e864u); CallRet r = e.call(0x85d3d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x85e864u, 0); eax = r.eax; edx = r.edx; }   // BSP_Matrix_OrthonormalizeFromRowX
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x1ccu);
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
L_85e871:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x1ccu);
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0x8d9150 BSP_UnitConversionTable_AppendDefaults: 356 lenh exe, ret 0x0
template <int PC, class E> CallRet l_8d9150(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{};
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x10u);
    ecx = e.r32(0xf88bc0u);
    x0 = X{{e.r32(0xd15fe0u), 0u, 0u, 0u}};
    { u32 A = ecx; u32 R = A << 4; ecx = R; }
    ecx = (u32)(ecx + 0xf88a50u);
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = 0xd15fd8u;
    e.w32(ecx, edx);
    e.sw32(esp + 0xcu, x0.u[0]);
    edx = e.sr32(esp + 0xcu);
    x0 = X{{e.r32(0xd15fd4u), 0u, 0u, 0u}};
    e.sw8(esp + 0x10u, (u8)eax);
    esi = 0xd15fd0u;
    e.w32(ecx + 0x4u, esi);
    e.w32(ecx + 0x8u, edx);
    edx = e.sr32(esp + 0x10u);
    e.w32(ecx + 0xcu, edx);
    ecx = e.r32(0xf88bc0u);
    ecx = (u32)(ecx + 0x1u);
    e.w32(0xf88bc0u, ecx);
    { u32 A = ecx; u32 R = A << 4; ecx = R; }
    ecx = (u32)(ecx + 0xf88a50u);
    edx = 0xd15fd8u;
    e.w32(ecx, edx);
    esi = 0xd15fccu;
    e.w32(ecx + 0x4u, esi);
    e.sw32(esp + 0xcu, x0.u[0]);
    edx = e.sr32(esp + 0xcu);
    e.w32(ecx + 0x8u, edx);
    x0 = X{{e.r32(0xd7a23cu), 0u, 0u, 0u}};
    e.sw8(esp + 0x10u, (u8)eax);
    edx = e.sr32(esp + 0x10u);
    e.w32(ecx + 0xcu, edx);
    ecx = e.r32(0xf88bc0u);
    ecx = (u32)(ecx + 0x1u);
    e.w32(0xf88bc0u, ecx);
    x1 = X{{e.r32(0xce3804u), 0u, 0u, 0u}};
    { u32 A = ecx; u32 R = A << 4; ecx = R; }
    ecx = (u32)(ecx + 0xf88a50u);
    edx = 0xd15fd0u;
    e.w32(ecx, edx);
    e.w32(ecx + 0x4u, esi);
    e.sw32(esp + 0xcu, x0.u[0]);
    edx = e.sr32(esp + 0xcu);
    e.w32(ecx + 0x8u, edx);
    x2 = X{{e.r32(0xd15fc8u), 0u, 0u, 0u}};
    e.sw8(esp + 0x10u, (u8)eax);
    edx = e.sr32(esp + 0x10u);
    e.w32(ecx + 0xcu, edx);
    ecx = e.r32(0xf88bc0u);
    ecx = (u32)(ecx + 0x1u);
    e.w32(0xf88bc0u, ecx);
    { u32 A = ecx; u32 R = A << 4; ecx = R; }
    ecx = (u32)(ecx + 0xf88a50u);
    edx = 0xd15fc4u;
    e.w32(ecx, edx);
    e.w32(ecx + 0x4u, esi);
    e.sw32(esp + 0xcu, x1.u[0]);
    edx = e.sr32(esp + 0xcu);
    e.w32(ecx + 0x8u, edx);
    e.sw8(esp + 0x10u, (u8)eax);
    edx = e.sr32(esp + 0x10u);
    e.w32(ecx + 0xcu, edx);
    ecx = e.r32(0xf88bc0u);
    ecx = (u32)(ecx + 0x1u);
    e.w32(0xf88bc0u, ecx);
    { u32 A = ecx; u32 R = A << 4; ecx = R; }
    ecx = (u32)(ecx + 0xf88a50u);
    edx = 0xd15fc0u;
    e.w32(ecx, edx);
    esi = 0xd15fbcu;
    e.w32(ecx + 0x4u, esi);
    e.sw32(esp + 0xcu, x2.u[0]);
    edx = e.sr32(esp + 0xcu);
    e.w32(ecx + 0x8u, edx);
    e.sw8(esp + 0x10u, (u8)eax);
    edx = e.sr32(esp + 0x10u);
    e.w32(ecx + 0xcu, edx);
    ecx = e.r32(0xf88bc0u);
    ecx = (u32)(ecx + 0x1u);
    e.w32(0xf88bc0u, ecx);
    { u32 A = ecx; u32 R = A << 4; ecx = R; }
    ecx = (u32)(ecx + 0xf88a50u);
    e.sw32(esp + 0xcu, x2.u[0]);
    x2 = X{{e.r32(0xd15fb8u), 0u, 0u, 0u}};
    edx = 0xd15fc0u;
    e.w32(ecx, edx);
    edx = e.sr32(esp + 0xcu);
    e.sw8(esp + 0x10u, (u8)eax);
    esi = 0xd15fb0u;
    e.w32(ecx + 0x4u, esi);
    e.w32(ecx + 0x8u, edx);
    edx = e.sr32(esp + 0x10u);
    e.w32(ecx + 0xcu, edx);
    ecx = e.r32(0xf88bc0u);
    ecx = (u32)(ecx + 0x1u);
    e.w32(0xf88bc0u, ecx);
    { u32 A = ecx; u32 R = A << 4; ecx = R; }
    ecx = (u32)(ecx + 0xf88a50u);
    e.sw32(esp + 0xcu, x2.u[0]);
    x2 = X{{e.r32(0xd15facu), 0u, 0u, 0u}};
    edx = 0xd15fa8u;
    e.w32(ecx, edx);
    edx = e.sr32(esp + 0xcu);
    esi = 0xd15fc0u;
    e.w32(ecx + 0x4u, esi);
    e.w32(ecx + 0x8u, edx);
    e.sw8(esp + 0x10u, (u8)eax);
    edx = e.sr32(esp + 0x10u);
    e.w32(ecx + 0xcu, edx);
    ecx = e.r32(0xf88bc0u);
    ecx = (u32)(ecx + 0x1u);
    e.w32(0xf88bc0u, ecx);
    { u32 A = ecx; u32 R = A << 4; ecx = R; }
    ecx = (u32)(ecx + 0xf88a50u);
    edx = 0xd15fa0u;
    e.w32(ecx, edx);
    e.w32(ecx + 0x4u, esi);
    e.sw32(esp + 0xcu, x2.u[0]);
    edx = e.sr32(esp + 0xcu);
    e.w32(ecx + 0x8u, edx);
    e.sw8(esp + 0x10u, (u8)eax);
    edx = e.sr32(esp + 0x10u);
    e.w32(ecx + 0xcu, edx);
    ecx = e.r32(0xf88bc0u);
    ecx = (u32)(ecx + 0x1u);
    e.w32(0xf88bc0u, ecx);
    { u32 A = ecx; u32 R = A << 4; ecx = R; }
    ecx = (u32)(ecx + 0xf88a50u);
    edx = 0xd15f9cu;
    e.w32(ecx, edx);
    e.w32(ecx + 0x4u, esi);
    e.sw32(esp + 0xcu, x2.u[0]);
    edx = e.sr32(esp + 0xcu);
    x2 = X{{e.r32(0xd15f98u), 0u, 0u, 0u}};
    e.w32(ecx + 0x8u, edx);
    e.sw8(esp + 0x10u, (u8)eax);
    edx = e.sr32(esp + 0x10u);
    e.w32(ecx + 0xcu, edx);
    ecx = e.r32(0xf88bc0u);
    ecx = (u32)(ecx + 0x1u);
    e.w32(0xf88bc0u, ecx);
    { u32 A = ecx; u32 R = A << 4; ecx = R; }
    ecx = (u32)(ecx + 0xf88a50u);
    edx = 0xd15f90u;
    e.w32(ecx, edx);
    e.sw32(esp + 0xcu, x2.u[0]);
    edx = e.sr32(esp + 0xcu);
    x2 = X{{e.r32(0xd15f8cu), 0u, 0u, 0u}};
    esi = 0xd15f88u;
    e.w32(ecx + 0x4u, esi);
    e.w32(ecx + 0x8u, edx);
    e.sw8(esp + 0x10u, (u8)eax);
    edx = e.sr32(esp + 0x10u);
    e.w32(ecx + 0xcu, edx);
    ecx = e.r32(0xf88bc0u);
    ecx = (u32)(ecx + 0x1u);
    e.w32(0xf88bc0u, ecx);
    edx = 0xd15f80u;
    e.sw32(esp + 0xcu, x2.u[0]);
    e.sw8(esp + 0x10u, (u8)eax);
    { u32 A = ecx; u32 R = A << 4; ecx = R; }
    ecx = (u32)(ecx + 0xf88a50u);
    e.w32(ecx, edx);
    e.w32(ecx + 0x4u, esi);
    edx = e.sr32(esp + 0xcu);
    e.w32(ecx + 0x8u, edx);
    edx = e.sr32(esp + 0x10u);
    e.w32(ecx + 0xcu, edx);
    ecx = e.r32(0xf88bc0u);
    x2 = X{{e.r32(0xd15f7cu), 0u, 0u, 0u}};
    ecx = (u32)(ecx + 0x1u);
    e.w32(0xf88bc0u, ecx);
    { u32 A = ecx; u32 R = A << 4; ecx = R; }
    ecx = (u32)(ecx + 0xf88a50u);
    edx = 0xd15f74u;
    e.w32(ecx, edx);
    e.w32(ecx + 0x4u, esi);
    e.sw8(esp + 0x10u, (u8)eax);
    e.sw32(esp + 0xcu, x2.u[0]);
    edx = e.sr32(esp + 0xcu);
    e.w32(ecx + 0x8u, edx);
    edx = e.sr32(esp + 0x10u);
    e.w32(ecx + 0xcu, edx);
    ecx = e.r32(0xf88bc0u);
    ecx = (u32)(ecx + 0x1u);
    e.w32(0xf88bc0u, ecx);
    { u32 A = ecx; u32 R = A << 4; ecx = R; }
    ecx = (u32)(ecx + 0xf88a50u);
    edx = 0xd15f70u;
    e.w32(ecx, edx);
    e.w32(ecx + 0x4u, esi);
    e.sw32(esp + 0xcu, x0.u[0]);
    edx = e.sr32(esp + 0xcu);
    e.w32(ecx + 0x8u, edx);
    e.sw8(esp + 0x10u, (u8)eax);
    edx = e.sr32(esp + 0x10u);
    e.w32(ecx + 0xcu, edx);
    ecx = e.r32(0xf88bc0u);
    ecx = (u32)(ecx + 0x1u);
    e.w32(0xf88bc0u, ecx);
    { u32 A = ecx; u32 R = A << 4; ecx = R; }
    ecx = (u32)(ecx + 0xf88a50u);
    edx = esi;
    e.w32(ecx, edx);
    e.sw32(esp + 0xcu, x0.u[0]);
    edx = e.sr32(esp + 0xcu);
    x0 = X{{e.r32(0xceb4b0u), 0u, 0u, 0u}};
    esi = 0xd15f6cu;
    e.w32(ecx + 0x4u, esi);
    e.w32(ecx + 0x8u, edx);
    e.sw8(esp + 0x10u, (u8)eax);
    edx = e.sr32(esp + 0x10u);
    e.w32(ecx + 0xcu, edx);
    ecx = e.r32(0xf88bc0u);
    ecx = (u32)(ecx + 0x1u);
    e.w32(0xf88bc0u, ecx);
    { u32 A = ecx; u32 R = A << 4; ecx = R; }
    ecx = (u32)(ecx + 0xf88a50u);
    edx = 0xd08688u;
    e.w32(ecx, edx);
    esi = 0xd15f64u;
    e.w32(ecx + 0x4u, esi);
    e.sw32(esp + 0xcu, x0.u[0]);
    edx = e.sr32(esp + 0xcu);
    e.w32(ecx + 0x8u, edx);
    e.sw8(esp + 0x10u, 0x1u);
    edx = e.sr32(esp + 0x10u);
    e.w32(ecx + 0xcu, edx);
    ecx = e.r32(0xf88bc0u);
    ecx = (u32)(ecx + 0x1u);
    e.w32(0xf88bc0u, ecx);
    { u32 A = ecx; u32 R = A << 4; ecx = R; }
    ecx = (u32)(ecx + 0xf88a50u);
    edx = 0xd15f60u;
    e.w32(ecx, edx);
    esi = 0xd15f5cu;
    e.sw32(esp + 0xcu, x1.u[0]);
    edx = e.sr32(esp + 0xcu);
    e.w32(ecx + 0x4u, esi);
    e.sw8(esp + 0x10u, (u8)eax);
    e.w32(ecx + 0x8u, edx);
    edx = e.sr32(esp + 0x10u);
    e.w32(ecx + 0xcu, edx);
    ecx = e.r32(0xf88bc0u);
    x1 = X{{e.r32(0xd15f58u), 0u, 0u, 0u}};
    ecx = (u32)(ecx + 0x1u);
    e.w32(0xf88bc0u, ecx);
    { u32 A = ecx; u32 R = A << 4; ecx = R; }
    ecx = (u32)(ecx + 0xf88a50u);
    edx = 0xd15f54u;
    e.w32(ecx, edx);
    e.w32(ecx + 0x4u, esi);
    e.sw32(esp + 0xcu, x1.u[0]);
    edx = e.sr32(esp + 0xcu);
    e.w32(ecx + 0x8u, edx);
    x1 = X{{e.r32(0xce3984u), 0u, 0u, 0u}};
    e.sw8(esp + 0x10u, (u8)eax);
    edx = e.sr32(esp + 0x10u);
    e.w32(ecx + 0xcu, edx);
    ecx = e.r32(0xf88bc0u);
    ecx = (u32)(ecx + 0x1u);
    e.w32(0xf88bc0u, ecx);
    { u32 A = ecx; u32 R = A << 4; ecx = R; }
    ecx = (u32)(ecx + 0xf88a50u);
    edx = 0xd15f50u;
    e.w32(ecx, edx);
    esi = 0xd15f4cu;
    e.w32(ecx + 0x4u, esi);
    e.sw32(esp + 0xcu, x1.u[0]);
    edx = e.sr32(esp + 0xcu);
    e.w32(ecx + 0x8u, edx);
    e.sw8(esp + 0x10u, (u8)eax);
    edx = e.sr32(esp + 0x10u);
    e.w32(ecx + 0xcu, edx);
    ecx = e.r32(0xf88bc0u);
    ecx = (u32)(ecx + 0x1u);
    e.w32(0xf88bc0u, ecx);
    { u32 A = ecx; u32 R = A << 4; ecx = R; }
    ecx = (u32)(ecx + 0xf88a50u);
    edx = 0xd15f48u;
    e.w32(ecx, edx);
    esi = 0xd15f44u;
    e.w32(ecx + 0x4u, esi);
    e.sw32(esp + 0xcu, x0.u[0]);
    edx = e.sr32(esp + 0xcu);
    e.w32(ecx + 0x8u, edx);
    e.sw8(esp + 0x10u, (u8)eax);
    edx = e.sr32(esp + 0x10u);
    e.w32(ecx + 0xcu, edx);
    ecx = e.r32(0xf88bc0u);
    ecx = (u32)(ecx + 0x1u);
    e.w32(0xf88bc0u, ecx);
    { u32 A = ecx; u32 R = A << 4; ecx = R; }
    ecx = (u32)(ecx + 0xf88a50u);
    edx = 0xd15f48u;
    e.w32(ecx, edx);
    esi = 0xd15f40u;
    e.w32(ecx + 0x4u, esi);
    e.sw32(esp + 0xcu, x0.u[0]);
    edx = e.sr32(esp + 0xcu);
    e.w32(ecx + 0x8u, edx);
    e.sw8(esp + 0x10u, (u8)eax);
    edx = e.sr32(esp + 0x10u);
    e.w32(ecx + 0xcu, edx);
    ecx = e.r32(0xf88bc0u);
    ecx = (u32)(ecx + 0x1u);
    e.w32(0xf88bc0u, ecx);
    { u32 A = ecx; u32 R = A << 4; ecx = R; }
    ecx = (u32)(ecx + 0xf88a50u);
    edx = 0xd15f3cu;
    e.w32(ecx, edx);
    esi = 0xd15f48u;
    e.w32(ecx + 0x4u, esi);
    e.sw32(esp + 0xcu, x0.u[0]);
    edx = e.sr32(esp + 0xcu);
    e.w32(ecx + 0x8u, edx);
    e.sw8(esp + 0x10u, (u8)eax);
    edx = e.sr32(esp + 0x10u);
    e.w32(ecx + 0xcu, edx);
    ecx = e.r32(0xf88bc0u);
    ecx = (u32)(ecx + 0x1u);
    e.w32(0xf88bc0u, ecx);
    edx = 0xd15f3cu;
    x0 = X{{e.r32(0xcfdeb0u), 0u, 0u, 0u}};
    { u32 A = ecx; u32 R = A << 4; ecx = R; }
    ecx = (u32)(ecx + 0xf88a50u);
    e.w32(ecx, edx);
    esi = 0xd15f44u;
    e.w32(ecx + 0x4u, esi);
    e.sw32(esp + 0xcu, x0.u[0]);
    edx = e.sr32(esp + 0xcu);
    e.w32(ecx + 0x8u, edx);
    e.sw8(esp + 0x10u, (u8)eax);
    edx = e.sr32(esp + 0x10u);
    e.w32(ecx + 0xcu, edx);
    ecx = e.r32(0xf88bc0u);
    ecx = (u32)(ecx + 0x1u);
    e.w32(0xf88bc0u, ecx);
    { u32 A = ecx; u32 R = A << 4; ecx = R; }
    ecx = (u32)(ecx + 0xf88a50u);
    edx = 0xd15f3cu;
    e.w32(ecx, edx);
    esi = 0xd15f40u;
    e.sw8(esp + 0x10u, (u8)eax);
    edx = e.sr32(esp + 0x10u);
    e.w32(ecx + 0x4u, esi);
    e.sw32(esp + 0xcu, x0.u[0]);
    eax = e.sr32(esp + 0xcu);
    e.w32(ecx + 0x8u, eax);
    e.w32(ecx + 0xcu, edx);
    e.w32(0xf88bc0u, (u32)(e.r32(0xf88bc0u) + 0x1u));
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x901610 load_robot_config_00901610: 293 lenh exe, ret 0x0
template <int PC, class E> CallRet l_901610(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca5487u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x500u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x44u;
    { e.retslot(esp - 4, 0x901637u); CallRet r = e.call(0xb66bd0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x901637u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Construct
    edi = 0u;
    { u32 V = 0x41u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    e.sw32(esp + 0x518u, edi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x90164bu); CallRet r = e.call(0xb6a020u, ecx, A, 1, RET_EAX, edx); e.popchk(0x90164bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_Open
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1du; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    e.sw32(esp + 0x14u, edi);
    e.sw32(esp + 0x18u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x901660u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x901660u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x10u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90167e;
    ecx = e.sr32(esp + 0xcu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce7cbcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x90167bu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x90167bu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_90167e:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    e.sw8(esp + 0x51cu, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x901695u); CallRet r = e.call(0xb69d40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x901695u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaStateOwner_RunScriptWithOverrides
    ecx = e.sr32(esp + 0x10u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x514u, 0x0u);
    if (zf) goto L_9016bc;
    eax = e.sr32(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9016b5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x9016b5u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9016bcu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x9016bcu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_9016bc:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1du; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x1cu, edi);
    e.sw32(esp + 0x20u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9016d1u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9016d1u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9016ef;
    ecx = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd183f8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9016ecu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x9016ecu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_9016ef:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    e.sw8(esp + 0x51cu, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x901706u); CallRet r = e.call(0xb69d40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x901706u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaStateOwner_RunScriptWithOverrides
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x514u, 0x0u);
    if (zf) goto L_90172d;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x901726u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x901726u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x90172du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x90172du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_90172d:;
    eax = esp + 0x30u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x90173bu); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); e.popchk(0x90173bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xd183f0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    e.sw8(esp + 0x51cu, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x901756u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x901756u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x4u);
    { u32 V = 0xccu; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x518u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x901769u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x901769u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, esi);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x514u, 0x5u);
    if (zf) goto L_90179b;
    ecx = 0xd17d50u;
    e.w32(esi, 0xd17dc0u);
    { e.retslot(esp - 4, 0x90178eu); CallRet r = e.call(0x438e40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x90178eu, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeString_Duplicate
    e.w32(esi + 0x8u, eax);
    e.w32(esi, 0xd17decu);
    ecx = esi;
    goto L_90179d;
L_90179b:;
    ecx = 0u;
L_90179d:;
    edx = esp + 0x1cu;
    e.sw8(esp + 0x514u, (u8)ebx);
    { e.retslot(esp - 4, 0x9017adu); CallRet r = e.call(0x9013d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9017adu, 0); eax = r.eax; edx = r.edx; }   // register_robot_config_009013d0
    { u32 V = 0xe4u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9017b7u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x9017b7u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, esi);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x514u, 0x6u);
    if (zf) goto L_9017e9;
    ecx = 0xd17d5cu;
    e.w32(esi, 0xd17dc0u);
    { e.retslot(esp - 4, 0x9017dcu); CallRet r = e.call(0x438e40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9017dcu, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeString_Duplicate
    e.w32(esi + 0x8u, eax);
    e.w32(esi, 0xd17e50u);
    ecx = esi;
    goto L_9017eb;
L_9017e9:;
    ecx = 0u;
L_9017eb:;
    edx = esp + 0x1cu;
    e.sw8(esp + 0x514u, (u8)ebx);
    { e.retslot(esp - 4, 0x9017fbu); CallRet r = e.call(0x9013d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9017fbu, 0); eax = r.eax; edx = r.edx; }   // register_robot_config_009013d0
    { u32 V = 0x6cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x901802u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x901802u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, esi);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x514u, 0x7u);
    if (zf) goto L_901834;
    ecx = 0xd17d6cu;
    e.w32(esi, 0xd17dc0u);
    { e.retslot(esp - 4, 0x901827u); CallRet r = e.call(0x438e40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x901827u, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeString_Duplicate
    e.w32(esi + 0x8u, eax);
    e.w32(esi, 0xd17edcu);
    ecx = esi;
    goto L_901836;
L_901834:;
    ecx = 0u;
L_901836:;
    edx = esp + 0x1cu;
    e.sw8(esp + 0x514u, (u8)ebx);
    { e.retslot(esp - 4, 0x901846u); CallRet r = e.call(0x9013d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x901846u, 0); eax = r.eax; edx = r.edx; }   // register_robot_config_009013d0
    { u32 V = 0xdbcu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x901850u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x901850u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, esi);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x514u, 0x8u);
    if (zf) goto L_901882;
    ecx = 0xd17d44u;
    e.w32(esi, 0xd17dc0u);
    { e.retslot(esp - 4, 0x901875u); CallRet r = e.call(0x438e40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x901875u, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeString_Duplicate
    e.w32(esi + 0x8u, eax);
    e.w32(esi, 0xd17de0u);
    ecx = esi;
    goto L_901884;
L_901882:;
    ecx = 0u;
L_901884:;
    edx = esp + 0x1cu;
    e.sw8(esp + 0x514u, (u8)ebx);
    { e.retslot(esp - 4, 0x901894u); CallRet r = e.call(0x9013d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x901894u, 0); eax = r.eax; edx = r.edx; }   // register_robot_config_009013d0
    { u32 V = 0xfcu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x90189eu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x90189eu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, esi);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x514u, 0x9u);
    if (zf) goto L_9018d0;
    ecx = 0xd17d78u;
    e.w32(esi, 0xd17dc0u);
    { e.retslot(esp - 4, 0x9018c3u); CallRet r = e.call(0x438e40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9018c3u, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeString_Duplicate
    e.w32(esi + 0x8u, eax);
    e.w32(esi, 0xd17f20u);
    ecx = esi;
    goto L_9018d2;
L_9018d0:;
    ecx = 0u;
L_9018d2:;
    edx = esp + 0x1cu;
    e.sw8(esp + 0x514u, (u8)ebx);
    { e.retslot(esp - 4, 0x9018e2u); CallRet r = e.call(0x9013d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9018e2u, 0); eax = r.eax; edx = r.edx; }   // register_robot_config_009013d0
    { u32 V = 0xb4u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9018ecu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x9018ecu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, esi);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x514u, 0xau);
    if (zf) goto L_90191e;
    ecx = 0xd17d90u;
    e.w32(esi, 0xd17dc0u);
    { e.retslot(esp - 4, 0x901911u); CallRet r = e.call(0x438e40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x901911u, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeString_Duplicate
    e.w32(esi + 0x8u, eax);
    e.w32(esi, 0xd17fc4u);
    ecx = esi;
    goto L_901920;
L_90191e:;
    ecx = 0u;
L_901920:;
    edx = esp + 0x1cu;
    e.sw8(esp + 0x514u, (u8)ebx);
    { e.retslot(esp - 4, 0x901930u); CallRet r = e.call(0x9013d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x901930u, 0); eax = r.eax; edx = r.edx; }   // register_robot_config_009013d0
    { u32 V = 0x84u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x90193au); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x90193au, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, esi);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x514u, 0xbu);
    if (zf) goto L_90196c;
    ecx = 0xd17da4u;
    e.w32(esi, 0xd17dc0u);
    { e.retslot(esp - 4, 0x90195fu); CallRet r = e.call(0x438e40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x90195fu, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeString_Duplicate
    e.w32(esi + 0x8u, eax);
    e.w32(esi, 0xd17ff8u);
    ecx = esi;
    goto L_90196e;
L_90196c:;
    ecx = 0u;
L_90196e:;
    edx = esp + 0x1cu;
    e.sw8(esp + 0x514u, (u8)ebx);
    { e.retslot(esp - 4, 0x90197eu); CallRet r = e.call(0x9013d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x90197eu, 0); eax = r.eax; edx = r.edx; }   // register_robot_config_009013d0
    { u32 V = 0x84u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x901988u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x901988u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, esi);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x514u, 0xcu);
    if (zf) goto L_9019ba;
    ecx = 0xd17db0u;
    e.w32(esi, 0xd17dc0u);
    { e.retslot(esp - 4, 0x9019adu); CallRet r = e.call(0x438e40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9019adu, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeString_Duplicate
    e.w32(esi + 0x8u, eax);
    e.w32(esi, 0xd18038u);
    ecx = esi;
    goto L_9019bc;
L_9019ba:;
    ecx = 0u;
L_9019bc:;
    edx = esp + 0x1cu;
    e.sw8(esp + 0x514u, (u8)ebx);
    { e.retslot(esp - 4, 0x9019ccu); CallRet r = e.call(0x9013d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9019ccu, 0); eax = r.eax; edx = r.edx; }   // register_robot_config_009013d0
    { e.retslot(esp - 4, 0x9019d1u); CallRet r = e.call(0x9dbfe0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9019d1u, 0); eax = r.eax; edx = r.edx; }   // create_navigator_robot_config_009dbfe0
    edx = esp + 0x1cu;
    ecx = eax;
    { e.retslot(esp - 4, 0x9019dcu); CallRet r = e.call(0x9013d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9019dcu, 0); eax = r.eax; edx = r.edx; }   // register_robot_config_009013d0
    ecx = 0xd17d44u;
    { e.retslot(esp - 4, 0x9019e6u); CallRet r = e.call(0x900af0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9019e6u, 0); eax = r.eax; edx = r.edx; }   // find_robot_config_00900af0
    ecx = 0xd17d5cu;
    e.w32(0xf8a30cu, eax);
    { e.retslot(esp - 4, 0x9019f5u); CallRet r = e.call(0x900af0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9019f5u, 0); eax = r.eax; edx = r.edx; }   // find_robot_config_00900af0
    ecx = 0xd17d50u;
    e.w32(0xe199a0u, eax);
    { e.retslot(esp - 4, 0x901a04u); CallRet r = e.call(0x900af0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x901a04u, 0); eax = r.eax; edx = r.edx; }   // find_robot_config_00900af0
    ecx = 0xd17d6cu;
    e.w32(0xe1999cu, eax);
    { e.retslot(esp - 4, 0x901a13u); CallRet r = e.call(0x900af0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x901a13u, 0); eax = r.eax; edx = r.edx; }   // find_robot_config_00900af0
    ecx = 0xd17d78u;
    e.w32(0xe19998u, eax);
    { e.retslot(esp - 4, 0x901a22u); CallRet r = e.call(0x900af0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x901a22u, 0); eax = r.eax; edx = r.edx; }   // find_robot_config_00900af0
    ecx = 0xd17d90u;
    e.w32(0xe19994u, eax);
    { e.retslot(esp - 4, 0x901a31u); CallRet r = e.call(0x900af0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x901a31u, 0); eax = r.eax; edx = r.edx; }   // find_robot_config_00900af0
    ecx = 0xd17da4u;
    e.w32(0xe19990u, eax);
    { e.retslot(esp - 4, 0x901a40u); CallRet r = e.call(0x900af0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x901a40u, 0); eax = r.eax; edx = r.edx; }   // find_robot_config_00900af0
    ecx = 0xd17db0u;
    e.w32(0xe1998cu, eax);
    { e.retslot(esp - 4, 0x901a4fu); CallRet r = e.call(0x900af0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x901a4fu, 0); eax = r.eax; edx = r.edx; }   // find_robot_config_00900af0
    ecx = esp + 0x1cu;
    e.w32(0xe19988u, eax);
    e.sw8(esp + 0x514u, 0x3u);
    { e.retslot(esp - 4, 0x901a65u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x901a65u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x30u;
    e.sw8(esp + 0x514u, 0x0u);
    { e.retslot(esp - 4, 0x901a76u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x901a76u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x44u;
    e.sw32(esp + 0x514u, 0xffffffffu);
    { e.retslot(esp - 4, 0x901a8au); CallRet r = e.call(0xb669a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x901a8au, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Close_00b669a0
    ecx = e.sr32(esp + 0x50cu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x50cu);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x939f90 BSP_RepairTask_SetFireSeconds: 3 lenh exe, ret 0x4
template <int PC, class E> CallRet l_939f90(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    x0 = X{{e.sr32(esp + 0x4u), 0u, 0u, 0u}};
    e.w32(ecx + 0x38u, x0.u[0]);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x93a4f0 BSP_RepairTask_AddWaterSeconds: 36 lenh exe, ret 0x4
template <int PC, class E> CallRet l_93a4f0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    x0 = X{{e.sr32(esp + 0x4u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    if ((cf||zf)) goto L_93a518;
    s0 = ld(e.srf(esp + 0x8u));
    eax = e.r32(esi);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(0xf8a0c4u);
    e.swf(esp, st32(s0));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x93a518u); CallRet r = e.call(0x9832f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x93a518u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_WarningManager_DispatchLeakChannel
L_93a518:;
    s0 = ld(e.rf(esi + 0x34u));
    ecx = e.r32(esi);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x8u)));
    e.w8(esi + 0x44u, 0x0u);
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    e.wf(esi + 0x34u, st32(s0));
    e.wf(esi + 0x40u, st32(s0));
    s1 = ld(e.rf(ecx + 0x370u));
    s2 = ld(e.rf(esi + 0x38u));
    s2 = xmul<PC>(s2, ld(e.rf(esi + 0x30u)));
    s3 = ld(e.rf(esi + 0x2cu));
    esi = e.sr32(esp); esp += 4;
    s0 = xmul<PC>(s0, s3);
    s0 = xadd<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_93a564;
    e.sw32(esp + 0x4u, ecx);
    ecx = e.r32(0xe188a8u);
    ecx = e.r32(ecx + 0x21a0u);
    { const u32 A[] = {e.sr32(esp + 4)}; e.ret_esp(esp + 8u); return e.call(0x90e6c0u, ecx, A, 1, RET_EAX, edx); }   // jmp 
L_93a564:;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x9fb200 BSP_BotApproachTargetRef_Construct: 123 lenh exe, ret 0x4
template <int PC, class E> CallRet l_9fb200(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb0f98u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.w32(esi + 0x4u, ebx);
    e.w32(esi + 0x8u, ebx);
    e.w32(esi + 0xcu, ebx);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0xcu, esi);
    e.w8(esi + 0x10u, (u8)ebx);
    edi = e.sr32(esp + 0x20u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, ebx);
    e.w32(esi, 0xd21cb4u);
    if (zf) goto L_9fb252;
    eax = e.r32(edi);
    edx = e.r32(eax + 0x5cu);
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9fb24au); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x9fb24au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9fb252;
    eax = edi;
    goto L_9fb254;
L_9fb252:;
    eax = 0u;
L_9fb254:;
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xce3800u), 0u, 0u, 0u}};
    e.w32(esi + 0x44u, x0.u[0]);
    x0 = X{{e.r32(0xce3860u), 0u, 0u, 0u}};
    e.w32(esi + 0x14u, eax);
    e.w32(esi + 0x18u, ebx);
    e.w8(esi + 0x41u, 0x1u);
    e.w32(esi + 0x48u, x0.u[0]);
    e.w32(esi + 0x4cu, x1.u[0]);
    e.w32(esi + 0x50u, x0.u[0]);
    x0 = X{{e.r32(0xf87574u), 0u, 0u, 0u}};
    e.w32(esi + 0x28u, x0.u[0]);
    s0 = ld(e.rf(esi + 0x28u));
    x0 = X{{e.r32(0xf87578u), 0u, 0u, 0u}};
    e.w32(esi + 0x2cu, x0.u[0]);
    x0 = X{{e.r32(0xf8757cu), 0u, 0u, 0u}};
    e.w32(esi + 0x30u, x0.u[0]);
    e.wf(esi + 0x34u, st32(s0));
    s0 = ld(e.rf(esi + 0x2cu));
    esp = (u32)(esp - 0x8u);
    e.wf(esi + 0x38u, st32(s0));
    ecx = 0x1u;
    s0 = ld(e.rf(esi + 0x30u));
    e.wf(esi + 0x3cu, st32(s0));
    s0 = ld(e.rf(esi + 0x34u));
    e.wf(esi + 0x54u, st32(s0));
    s0 = ld(e.rf(esi + 0x38u));
    e.wf(esi + 0x58u, st32(s0));
    s0 = ld(e.rf(esi + 0x3cu));
    e.wf(esi + 0x5cu, st32(s0));
    s0 = ld(e.rf(0xce3958u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = 0.0;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9fb2ecu); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9fb2ecu, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.wf(esi + 0x60u, st32(s0));
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    x0 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    e.w32(esi + 0x64u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(esi + 0x68u, x0.u[0]);
    e.w32(esi + 0x6cu, x0.u[0]);
    e.w32(esi + 0x70u, x0.u[0]);
    if (zf) goto L_9fb36b;
    e.w8(esi + 0x40u, 0x1u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9fb32a;
    ecx = edi;
    { e.retslot(esp - 4, 0x9fb32au); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9fb32au, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9fb32a:;
    s0 = ld(e.rf(edi + 0xfcu));
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    e.wf(esi + 0x1cu, st32(s0));
    ecx = edi;
    s0 = ld(e.rf(edi + 0x100u));
    e.wf(esi + 0x20u, st32(s0));
    s0 = ld(e.rf(edi + 0x104u));
    e.wf(esi + 0x24u, st32(s0));
    eax = e.r32(edi);
    edx = e.r32(eax + 0x5cu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9fb350u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x9fb350u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9fb3a7;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9fb35cu); CallRet r = e.call(0x9fb190u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9fb35cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_BotApproachTargetRef_BindTarget
    s0 = 0.0;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9fb369u); CallRet r = e.call(0x9fada0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9fb369u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_BotApproachTargetRef_Update
    goto L_9fb3a7;
L_9fb36b:;
    x0 = X{{e.r32(0xf87574u), 0u, 0u, 0u}};
    e.w32(esi + 0x28u, x0.u[0]);
    s0 = ld(e.rf(esi + 0x28u));
    x0 = X{{e.r32(0xf87578u), 0u, 0u, 0u}};
    e.w32(esi + 0x2cu, x0.u[0]);
    x0 = X{{e.r32(0xf8757cu), 0u, 0u, 0u}};
    e.w32(esi + 0x30u, x0.u[0]);
    e.wf(esi + 0x1cu, st32(s0));
    s0 = ld(e.rf(esi + 0x2cu));
    e.wf(esi + 0x20u, st32(s0));
    s0 = ld(e.rf(esi + 0x30u));
    e.wf(esi + 0x24u, st32(s0));
    e.w8(esi + 0x40u, (u8)ebx);
L_9fb3a7:;
    ecx = e.sr32(esp + 0x10u);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xad5700 BSP_Foliage_GetScalar08: 2 lenh exe, ret 0x0 -> st0
template <int PC, class E> CallRet l_ad5700(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    s0 = ld(e.rf(ecx + 0x8u));
    e.ret_esp(esp + 4u); return CallRet{eax, s0, edx};
}

// 0xb1f730 BSP_Viewport_GetOrigin: 2 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b1f730(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = ecx + 0x8u;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb70660 BSP_Camera_RefreshWorldDirectionAndTarget: 40 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b70660(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x18u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u8 A = e.r8(esi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b70671;
    { e.retslot(esp - 4, 0xb70671u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb70671u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_b70671:;
    s0 = ld(e.rf(esi + 0x110u));
    e.wf(esi + 0x1acu, st32(s0));
    s0 = ld(e.rf(esi + 0x114u));
    e.wf(esi + 0x1b0u, st32(s0));
    s0 = ld(e.rf(esi + 0x118u));
    e.wf(esi + 0x1b4u, st32(s0));
    { u8 A = e.r8(esi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b706a2;
    ecx = esi;
    { e.retslot(esp - 4, 0xb706a2u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb706a2u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_b706a2:;
    s0 = ld(e.rf(esi + 0x120u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(esi + 0x124u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(esi + 0x128u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0x4u));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x1acu)));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(esi + 0x1b0u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x8u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(esi + 0x1b4u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0xcu)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.wf(esi + 0x1a0u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.wf(esi + 0x1a4u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.wf(esi + 0x1a8u, st32(s0));
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xc32000 BSP_Object_FieldAt8Accessor: 2 lenh exe, ret 0x0
template <int PC, class E> CallRet l_c32000(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = ecx + 0x8u;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

}  // namespace rl
