#pragma once
// SINH TU DONG boi tools\fxlift.py - khong sua tay
#include "ac_lift.h"
namespace ac {

// 0x925f20 BSP_SEntity_InitAll: 338 lenh exe, ret 0x0
template <int PC, class E> CallRet l_925f20(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca6cdeu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x114u);
    eax = e.r32(0xf899d4u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8u, (u8)ecx);
    if (zf) goto L_926375;
    { u8 A = e.r8(0xf899f8u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_925fa9;
    e.w32(0xf899f8u, (u32)(e.r32(0xf899f8u) | 0x1u));
    { u32 V = 0xd19244u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    e.sw32(esp + 0x124u, edi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x925f74u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x925f74u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(0xf899f4u, edi);
    if (zf) goto L_925f99;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x925f92u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x925f92u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x925f99u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x925f99u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_925f99:;
    eax = e.r32(0xf899d4u);
    e.sw32(esp + 0x120u, 0xffffffffu);
L_925fa9:;
    ecx = e.r32(0xf899d0u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(ecx);
    eax = eax + eax * 2;
    e.sw32(esp + 0xcu, edi);
    e.sw32(esp + 0x14u, eax);
    ebp = 0xf899ccu;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
L_925fc4:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = e.r32(0xf899d0u);
    if (zf) goto L_925fd6;
    { u32 A = ebp, B = (u32)(0xf899ccu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_925fdb;
L_925fd6:;
    { e.retslot(esp - 4, 0x925fdbu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x925fdbu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_925fdb:;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_926067;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_925fec;
    { e.retslot(esp - 4, 0x925fecu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x925fecu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_925fec:;
    { u32 A = esi, B = (u32)(e.r32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_925ff6;
    { e.retslot(esp - 4, 0x925ff6u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x925ff6u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_925ff6:;
    ecx = e.r32(esi + 0x8u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x10u);
    { e.retslot(esp - 4, 0x926000u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x926000u, 0); eax = r.eax; edx = r.edx; }   // 
    s0 = (double)(i32)e.sr32(esp + 0x10u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = 0x3u;
    s0 = xdiv<PC>(s0, (double)(i32)e.sr32(esp + 0x1cu));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x92601eu); CallRet r = e.call(0x57c1a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x92601eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LoadingProgress_ReportPhase
    eax = 0x55555556u;
    { i64 P = (i64)(i32)eax * (i32)(e.sr32(esp + 0x18u)); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    edi = (u32)(edi + 0x1u);
    eax = (u32)(eax + edx);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x10u, edi);
    if ((sf!=of)) goto L_92603f;
    edi = eax;
    e.sw32(esp + 0x10u, eax);
L_92603f:;
    { u32 A = esi, B = (u32)(e.r32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_926049;
    { e.retslot(esp - 4, 0x926049u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x926049u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_926049:;
    ecx = e.r32(esi + 0x8u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x9cu);
    { e.retslot(esp - 4, 0x926056u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x926056u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 A = esi, B = (u32)(e.r32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_926060;
    { e.retslot(esp - 4, 0x926060u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x926060u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_926060:;
    esi = e.r32(esi);
    e.tick(); goto L_925fc4;
L_926067:;
    eax = e.r32(0xf899d4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x28u;
    ecx = eax + eax * 2;
    { u32 V = 0xd19234u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x1cu, eax);
    e.sw32(esp + 0x24u, ecx);
    e.w8(0xf899a5u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x92608eu); CallRet r = e.call(0x4b8490u, ecx, A, 3, RET_EAX, edx); e.popchk(0x92608eu, 0); eax = r.eax; edx = r.edx; }   // BSP_FormatString256
    eax = e.r32(0xf899d0u);
    esi = e.r32(eax);
    esp = (u32)(esp + 0xcu);
    edi = 0xf899ccu;
    ecx = ecx;
L_9260a0:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = e.r32(0xf899d0u);
    if (zf) goto L_9260b2;
    { u32 A = edi, B = (u32)(0xf899ccu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9260b7;
L_9260b2:;
    { e.retslot(esp - 4, 0x9260b7u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9260b7u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_9260b7:;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_926120;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9260c4;
    { e.retslot(esp - 4, 0x9260c4u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9260c4u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_9260c4:;
    { u32 A = esi, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9260ce;
    { e.retslot(esp - 4, 0x9260ceu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9260ceu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_9260ce:;
    ecx = e.r32(esi + 0x8u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x10u);
    { e.retslot(esp - 4, 0x9260d8u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9260d8u, 0); eax = r.eax; edx = r.edx; }   // 
    s0 = (double)(i32)e.sr32(esp + 0x10u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = 0x3u;
    s0 = xdiv<PC>(s0, (double)(i32)e.sr32(esp + 0x1cu));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9260f6u); CallRet r = e.call(0x57c1a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9260f6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LoadingProgress_ReportPhase
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) + 0x1u));
    { u32 A = esi, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_926105;
    { e.retslot(esp - 4, 0x926105u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x926105u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_926105:;
    ecx = e.r32(esi + 0x8u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0xa0u);
    { e.retslot(esp - 4, 0x926112u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x926112u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 A = esi, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_92611c;
    { e.retslot(esp - 4, 0x92611cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x92611cu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_92611c:;
    esi = e.r32(esi);
    e.tick(); goto L_9260a0;
L_926120:;
    ecx = e.r32(0xf899d0u);
    eax = e.r32(ecx);
    ecx = 0xf899ccu;
    ebx = ecx;
    edi = eax;
    ebp = 0x2u;
L_926136:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    esi = e.r32(0xf899d0u);
    if (zf) goto L_926148;
    { u32 A = ebx, B = (u32)(0xf899ccu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_92614d;
L_926148:;
    { e.retslot(esp - 4, 0x92614du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x92614du, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_92614d:;
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_926235;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_92615e;
    { e.retslot(esp - 4, 0x92615eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x92615eu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_92615e:;
    { u32 A = edi, B = (u32)(e.r32(ebx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_926168;
    { e.retslot(esp - 4, 0x926168u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x926168u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_926168:;
    esi = e.r32(edi + 0x8u);
    edx = e.r32(esi);
    eax = e.r32(edx + 0x10u);
    ecx = esi;
    { e.retslot(esp - 4, 0x926174u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x926174u, 0); eax = r.eax; edx = r.edx; }   // 
    s0 = (double)(i32)e.sr32(esp + 0x10u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = 0x3u;
    s0 = xdiv<PC>(s0, (double)(i32)e.sr32(esp + 0x1cu));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x926192u); CallRet r = e.call(0x57c1a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x926192u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LoadingProgress_ReportPhase
    edx = e.r32(esi);
    eax = e.r32(edx + 0xa4u);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) + 0x1u));
    ecx = esi;
    { e.retslot(esp - 4, 0x9261a3u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9261a3u, 0); eax = r.eax; edx = r.edx; }   // 
    eax = e.r32(esi + 0xc0u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_926224;
    { u32 A = e.r32(eax + 0x4u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_926224;
    ecx = e.r32(eax + 0x8u);
    { u8 A = e.r8(ecx + 0x3cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9261f2;
    { u8 A = e.r8(esi + 0x5eu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_926224;
    { u8 A = e.r8(esi + 0x5cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_926224;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x68u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w8(esi + 0x5cu, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9261d6u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x9261d6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    esi = e.r32(esi + 0x48u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_926224;
    ecx = ecx;
L_9261e0:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9261e9u); CallRet r = e.call(0x922f30u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9261e9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SceneNode_Enable
    esi = e.r32(esi + 0x44u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_9261e0; }
    goto L_926224;
L_9261f2:;
    { u8 A = e.r8(esi + 0x5eu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_926224;
    { u8 A = e.r8(esi + 0x5cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_926224;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x6cu);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w8(esi + 0x5cu, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x92620du); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x92620du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    esi = e.r32(esi + 0x48u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_926224;
L_926214:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x92621du); CallRet r = e.call(0x922f80u, ecx, A, 1, RET_EAX, edx); e.popchk(0x92621du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SceneNode_Disable
    esi = e.r32(esi + 0x44u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_926214; }
L_926224:;
    { u32 A = edi, B = (u32)(e.r32(ebx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_92622e;
    { e.retslot(esp - 4, 0x92622eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x92622eu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_92622e:;
    edi = e.r32(edi);
    e.tick(); goto L_926136;
L_926235:;
    ecx = e.r32(0xf899d0u);
    e.w8(0xf899a5u, 0x0u);
    esi = e.r32(ecx);
    edi = 0xf899ccu;
L_926250:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = e.r32(0xf899d0u);
    if (zf) goto L_926262;
    { u32 A = edi, B = (u32)(0xf899ccu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_926267;
L_926262:;
    { e.retslot(esp - 4, 0x926267u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x926267u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_926267:;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9262c1;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_926274;
    { e.retslot(esp - 4, 0x926274u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x926274u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_926274:;
    { u32 A = esi, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_92627e;
    { e.retslot(esp - 4, 0x92627eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x92627eu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_92627e:;
    ecx = e.r32(esi + 0x8u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x5cu);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x926289u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x926289u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9262b3;
    { u32 A = esi, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_926297;
    { e.retslot(esp - 4, 0x926297u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x926297u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_926297:;
    ecx = e.r32(esi + 0x8u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x10u);
    { e.retslot(esp - 4, 0x9262a1u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9262a1u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 A = esi, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9262ab;
    { e.retslot(esp - 4, 0x9262abu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9262abu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_9262ab:;
    ecx = e.r32(esi + 0x8u);
    { e.retslot(esp - 4, 0x9262b3u); CallRet r = e.call(0x77f090u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9262b3u, 0); eax = r.eax; edx = r.edx; }   // BSP_Replication_FlagRemotePlayers
L_9262b3:;
    { u32 A = esi, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9262bd;
    { e.retslot(esp - 4, 0x9262bdu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9262bdu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_9262bd:;
    esi = e.r32(esi);
    e.tick(); goto L_926250;
L_9262c1:;
    ecx = e.r32(0xf899d0u);
    edi = e.r32(ecx);
    ebp = 0xf899ccu;
    ebx = e.sr32(esp); esp += 4;
L_9262d0:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    esi = e.r32(0xf899d0u);
    if (zf) goto L_9262e2;
    { u32 A = ebp, B = (u32)(0xf899ccu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9262e7;
L_9262e2:;
    { e.retslot(esp - 4, 0x9262e7u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9262e7u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_9262e7:;
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_92632d;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9262f4;
    { e.retslot(esp - 4, 0x9262f4u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9262f4u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_9262f4:;
    { u32 A = edi, B = (u32)(e.r32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9262fe;
    { e.retslot(esp - 4, 0x9262feu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9262feu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_9262fe:;
    esi = e.r32(edi + 0x8u);
    ecx = e.r32(esi + 0xc0u);
    esi = (u32)(esi + 0xc0u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_92631f;
    edx = e.r32(ecx);
    eax = e.r32(edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x926319u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x926319u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi, 0x0u);
L_92631f:;
    { u32 A = edi, B = (u32)(e.r32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_926329;
    { e.retslot(esp - 4, 0x926329u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x926329u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_926329:;
    edi = e.r32(edi);
    e.tick(); goto L_9262d0;
L_92632d:;
    ecx = e.r32(0xf899d0u);
    eax = e.r32(ecx);
    e.w32(ecx, ecx);
    ecx = e.r32(0xf899d0u);
    e.w32(ecx + 0x4u, ecx);
    { u32 A = eax, B = (u32)(e.r32(0xf899d0u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(0xf899d4u, 0x0u);
    if (zf) goto L_926367;
L_926352:;
    esi = e.r32(eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x92635au); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0x92635au, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    { u32 A = esi, B = (u32)(e.r32(0xf899d0u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = esi;
    if (!zf) { e.tick(); goto L_926352; }
L_926367:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    if (zf) goto L_926375;
    { e.retslot(esp - 4, 0x926375u); CallRet r = e.call(0x807a50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x926375u, 0); eax = r.eax; edx = r.edx; }   // BSP_Recon_ForceRefreshNow
L_926375:;
    ecx = e.sr32(esp + 0x118u);
    edi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x120u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xaf0990 BSP_GraphicsSingleton_00f8c278_Get: 54 lenh exe, ret 0x0
template <int PC, class E> CallRet l_af0990(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcba8f8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    eax = e.r32(0xf8c278u);
    esp = (u32)(esp - 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_af0a4f;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xaf09bbu); CallRet r = e.call(0x415350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xaf09bbu, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonLifetime_GetManager
    esi = e.r32(eax + 0x10u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x4u, 0xce37fcu);
    e.sw32(esp + 0x8u, esi);
    if (zf) goto L_af09d9;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaf09d5u); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0xaf09d5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0x1u));
L_af09d9:;
    e.sw32(esp + 0x14u, 0x0u);
    { u32 A = e.r32(0xf8c278u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_af0a3a;
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaf09f1u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xaf09f1u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_af0a13;
    e.w32(eax + 0x4u, 0xd5d7e8u);
    e.w32(eax, 0xd5d7f4u);
    e.w32(eax + 0x4u, 0xd5d7f0u);
    e.w32(0xf8c278u, eax);
    goto L_af0a1d;
L_af0a13:;
    e.w32(0xf8c278u, 0x0u);
L_af0a1d:;
    eax = e.r32(0xf8c278u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_af0a2b;
    eax = (u32)(eax + 0x4u);
    goto L_af0a2d;
L_af0a2b:;
    eax = 0u;
L_af0a2d:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaf0a33u); CallRet r = e.call(0x415350u, ecx, A, 1, RET_EAX, edx); e.popchk(0xaf0a33u, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonLifetime_GetManager
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaf0a3au); CallRet r = e.call(0xbd0c30u, ecx, A, 1, RET_EAX, edx); e.popchk(0xaf0a3au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SingletonLifetime_Register
L_af0a3a:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_af0a49;
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0xffffffffu));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaf0a49u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0xaf0a49u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_af0a49:;
    eax = e.r32(0xf8c278u);
    esi = e.sr32(esp); esp += 4;
L_af0a4f:;
    ecx = e.sr32(esp + 0x8u);
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x822c20 BSP_UnitInstance_SEntityInit: 2069 lenh exe, ret 0x0
template <int PC, class E> CallRet l_822c20(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false, sf = false, of = false, pf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc917f1u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x11cu);
    x0 = X{{0u, 0u, 0u, 0u}};
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0x538u);
    s0 = ld(e.rf(eax + 0x500u));
    e.w32(esi + 0xbc4u, x0.u[0]);
    x0 = X{{e.r32(0xce3800u), 0u, 0u, 0u}};
    e.wf(esi + 0x9c0u, st32(s0));
    e.sw32(esp + 0x78u, x0.u[0]);
    eax = e.sr32(esp + 0x78u);
    e.sw32(esp + 0x7cu, x0.u[0]);
    ecx = e.sr32(esp + 0x7cu);
    e.sw32(esp + 0x80u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    edx = e.sr32(esp + 0x80u);
    e.w32(esi + 0x1160u, eax);
    e.w32(esi + 0x1164u, ecx);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x88u, x0.u[0]);
    eax = e.sr32(esp + 0x88u);
    e.w32(esi + 0x1168u, edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w8(esi + 0x9c4u, 0x1u);
    e.w32(esi + 0x116cu, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x822cd0u); CallRet r = e.call(0x822b70u, ecx, A, 1, RET_EAX, edx); e.popchk(0x822cd0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_UnitInstance_ResetNavigatorParams
    edx = e.r32(esi);
    eax = e.r32(edx + 0x10u);
    ecx = esi;
    { e.retslot(esp - 4, 0x822cd9u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x822cd9u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = esi;
    { e.retslot(esp - 4, 0x822ce0u); CallRet r = e.call(0x955420u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x822ce0u, 0); eax = r.eax; edx = r.edx; }   // BSP_UnitInstance_InitializeSceneBindings
    eax = e.r32(esi + 0x538u);
    ecx = e.r32(eax + 0xe8u);
    ebp = e.r32(0xce2220u);
    { u32 A = ecx; u32 R = (u32)(0u - A); cf = A != 0; ecx = R; }
    ecx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    ebx = 0u;
    { u32 A = ecx, B = (u32)(0xe17bf8u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_822ee2;
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    edi = e.r32(esi + 0x4a4u);
    e.sw32(esp + 0x68u, x0.u[0]);
    e.sw32(esp + 0x6cu, x0.u[0]);
    e.sw32(esp + 0x70u, x0.u[0]);
    e.sw32(esp + 0x38u, x1.u[0]);
    e.sw32(esp + 0x3cu, x0.u[0]);
    e.sw32(esp + 0x40u, x0.u[0]);
    e.sw32(esp + 0x44u, x0.u[0]);
    e.sw32(esp + 0x48u, x0.u[0]);
    e.sw32(esp + 0x4cu, x1.u[0]);
    e.sw32(esp + 0x50u, x0.u[0]);
    e.sw32(esp + 0x54u, x0.u[0]);
    e.sw32(esp + 0x58u, x0.u[0]);
    e.sw32(esp + 0x5cu, x0.u[0]);
    e.sw32(esp + 0x60u, x1.u[0]);
    e.sw32(esp + 0x64u, x0.u[0]);
    e.sw32(esp + 0x74u, x1.u[0]);
    s0 = ld(e.rf(eax + 0xa0u));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    s0 = -s0;
    s0 = xmul<PC>(s0, e.r64f(0xd7a280u));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x44u;
    e.swf(esp + 0x20u, st32(s0));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + 0x24u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x84u, st32(s0));
    e.sw32(esp + 0x7cu, x0.u[0]);
    e.sw32(esp + 0x80u, x0.u[0]);
    ecx = esp;
    e.w32(ecx, ebx);
    eax = e.r32(eax + 0xe8u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, esp);
    if (zf) goto L_822dc9;
    e.w32(ecx, eax);
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x822dc9u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0x822dc9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_822dc9:;
    edx = edi;
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x822dd4u); CallRet r = e.call(0x8687c0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x822dd4u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_PointEffect_CreateWithParentMatrix
    eax = e.r32(eax);
    edi = e.r32(esi + 0xbacu);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x134u, ebx);
    if (zf) goto L_822e11;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(esi + 0xbacu, eax);
    if (zf) goto L_822dfb;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x822dfbu); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0x822dfbu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_822dfb:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_822e11;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x822e05u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0x822e05u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_822e11;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x822e11u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x822e11u, 0); eax = r.eax; edx = r.edx; }   // 
L_822e11:;
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x134u, 0xffffffffu);
    if (zf) goto L_822e38;
    edi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x822e2cu); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0x822e2cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_822e38;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x822e38u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x822e38u, 0); eax = r.eax; edx = r.edx; }   // 
L_822e38:;
    ecx = e.r32(esi + 0xbacu);
    { u32 A = ecx; u32 R = (u32)(0u - A); cf = A != 0; ecx = R; }
    ecx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = ecx, B = (u32)(0xe186ecu); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_822ee2;
    { u32 V = 0xcea3fcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x822e5cu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x822e5cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0xbacu);
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x13cu, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x822e7cu); CallRet r = e.call(0x866cd0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x822e7cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_PointEffect_FindOrCreateNamedChild
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0xbbcu;
    e.sw8(esp + 0x138u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x822e90u); CallRet r = e.call(0x6fbeb0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x822e90u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RetainedReference_AssignFromSlot
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x134u, 0x1u);
    if (zf) goto L_822eb8;
    edi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x822ea8u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0x822ea8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_822eb4;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x822eb4u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x822eb4u, 0); eax = r.eax; edx = r.edx; }   // 
L_822eb4:;
    e.sw32(esp + 0x14u, ebx);
L_822eb8:;
    ecx = e.sr32(esp + 0x24u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x134u, 0xffffffffu);
    if (zf) goto L_822ee2;
    eax = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x822edbu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x822edbu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x822ee2u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x822ee2u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_822ee2:;
    eax = e.r32(esi + 0x538u);
    ecx = e.r32(eax + 0x108u);
    { u32 A = ecx; u32 R = (u32)(0u - A); cf = A != 0; ecx = R; }
    ecx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = ecx, B = (u32)(0xe17bf8u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8230bd;
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    edi = e.r32(esi + 0x4a4u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x44u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x4cu, x1.u[0]);
    e.sw32(esp + 0x50u, x0.u[0]);
    e.sw32(esp + 0x54u, x0.u[0]);
    e.sw32(esp + 0x58u, x0.u[0]);
    e.sw32(esp + 0x5cu, x0.u[0]);
    e.sw32(esp + 0x60u, x1.u[0]);
    e.sw32(esp + 0x64u, x0.u[0]);
    e.sw32(esp + 0x68u, x0.u[0]);
    e.sw32(esp + 0x6cu, x0.u[0]);
    e.sw32(esp + 0x70u, x0.u[0]);
    e.sw32(esp + 0x74u, x1.u[0]);
    e.sw32(esp + 0x78u, x0.u[0]);
    e.sw32(esp + 0x7cu, x0.u[0]);
    e.sw32(esp + 0x80u, x0.u[0]);
    e.sw32(esp + 0x84u, x0.u[0]);
    e.sw32(esp + 0x88u, x1.u[0]);
    ecx = esp;
    e.w32(ecx, ebx);
    eax = e.r32(eax + 0x108u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, esp);
    if (zf) goto L_822fa0;
    e.w32(ecx, eax);
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x822fa0u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0x822fa0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_822fa0:;
    edx = edi;
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x822fabu); CallRet r = e.call(0x8687c0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x822fabu, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_PointEffect_CreateWithParentMatrix
    eax = e.r32(eax);
    edi = e.r32(esi + 0xbb0u);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x134u, 0x3u);
    if (zf) goto L_822fec;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(esi + 0xbb0u, eax);
    if (zf) goto L_822fd6;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x822fd6u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0x822fd6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_822fd6:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_822fec;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x822fe0u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0x822fe0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_822fec;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x822fecu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x822fecu, 0); eax = r.eax; edx = r.edx; }   // 
L_822fec:;
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x134u, 0xffffffffu);
    if (zf) goto L_823013;
    edi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x823007u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0x823007u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_823013;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x823013u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x823013u, 0); eax = r.eax; edx = r.edx; }   // 
L_823013:;
    ecx = e.r32(esi + 0xbb0u);
    { u32 A = ecx; u32 R = (u32)(0u - A); cf = A != 0; ecx = R; }
    ecx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = ecx, B = (u32)(0xe186ecu); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8230bd;
    { u32 V = 0xcea3fcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x823037u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x823037u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0xbb0u);
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x13cu, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x823057u); CallRet r = e.call(0x866cd0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x823057u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_PointEffect_FindOrCreateNamedChild
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0xbc0u;
    e.sw8(esp + 0x138u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x82306bu); CallRet r = e.call(0x6fbeb0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x82306bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RetainedReference_AssignFromSlot
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x134u, 0x4u);
    if (zf) goto L_823093;
    edi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x823083u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0x823083u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_82308f;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x82308fu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x82308fu, 0); eax = r.eax; edx = r.edx; }   // 
L_82308f:;
    e.sw32(esp + 0x14u, ebx);
L_823093:;
    ecx = e.sr32(esp + 0x24u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x134u, 0xffffffffu);
    if (zf) goto L_8230bd;
    eax = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8230b6u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x8230b6u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8230bdu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x8230bdu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8230bd:;
    eax = e.r32(esi + 0x538u);
    ecx = e.r32(eax + 0x100u);
    { u32 A = ecx; u32 R = (u32)(0u - A); cf = A != 0; ecx = R; }
    ecx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = ecx, B = (u32)(0xe17bf8u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8232bd;
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    edi = e.r32(esi + 0x4a4u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x6cu, x0.u[0]);
    e.sw32(esp + 0x70u, x0.u[0]);
    e.sw32(esp + 0x74u, x0.u[0]);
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
    e.sw32(esp + 0x68u, x0.u[0]);
    e.sw32(esp + 0x78u, x1.u[0]);
    s0 = ld(e.rf(eax + 0xa0u));
    s0 = xmul<PC>(s0, e.r64f(0xd7a280u));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x44u;
    e.swf(esp + 0x20u, st32(s0));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + 0x24u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x84u, st32(s0));
    e.sw32(esp + 0x7cu, x0.u[0]);
    e.sw32(esp + 0x80u, x0.u[0]);
    ecx = esp;
    e.w32(ecx, ebx);
    eax = e.r32(eax + 0x100u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, esp);
    if (zf) goto L_82319c;
    e.w32(ecx, eax);
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x82319cu); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0x82319cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_82319c:;
    edx = edi;
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x8231a7u); CallRet r = e.call(0x8687c0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x8231a7u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_PointEffect_CreateWithParentMatrix
    eax = e.r32(eax);
    edi = e.r32(esi + 0xba4u);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x134u, 0x6u);
    if (zf) goto L_8231e8;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(esi + 0xba4u, eax);
    if (zf) goto L_8231d2;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8231d2u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0x8231d2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_8231d2:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8231e8;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8231dcu); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0x8231dcu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_8231e8;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x8231e8u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8231e8u, 0); eax = r.eax; edx = r.edx; }   // 
L_8231e8:;
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x134u, 0xffffffffu);
    if (zf) goto L_82320f;
    edi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x823203u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0x823203u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_82320f;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x82320fu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x82320fu, 0); eax = r.eax; edx = r.edx; }   // 
L_82320f:;
    ecx = e.r32(esi + 0xba4u);
    { u32 A = ecx; u32 R = (u32)(0u - A); cf = A != 0; ecx = R; }
    ecx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = ecx, B = (u32)(0xe186ecu); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8232bd;
    { u32 V = 0xcea3fcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x823233u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x823233u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0xba4u);
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18u;
    ebx = 0x7u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x13cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x823254u); CallRet r = e.call(0x866cd0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x823254u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_PointEffect_FindOrCreateNamedChild
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0xbb4u;
    e.sw8(esp + 0x138u, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x823268u); CallRet r = e.call(0x6fbeb0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x823268u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RetainedReference_AssignFromSlot
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x134u, (u8)ebx);
    if (zf) goto L_823293;
    edi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x82327fu); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0x82327fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_82328b;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x82328bu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x82328bu, 0); eax = r.eax; edx = r.edx; }   // 
L_82328b:;
    e.sw32(esp + 0x14u, 0x0u);
L_823293:;
    ecx = e.sr32(esp + 0x24u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x134u, 0xffffffffu);
    if (zf) goto L_8232bd;
    eax = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8232b6u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x8232b6u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8232bdu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x8232bdu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8232bd:;
    eax = e.r32(esi + 0x538u);
    ecx = e.r32(eax + 0xfcu);
    { u32 A = ecx; u32 R = (u32)(0u - A); cf = A != 0; ecx = R; }
    ecx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = ecx, B = (u32)(0xe17bf8u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8234c5;
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    edi = e.r32(esi + 0x4a4u);
    e.sw32(esp + 0x68u, x0.u[0]);
    e.sw32(esp + 0x6cu, x0.u[0]);
    e.sw32(esp + 0x70u, x0.u[0]);
    e.sw32(esp + 0x38u, x1.u[0]);
    e.sw32(esp + 0x3cu, x0.u[0]);
    e.sw32(esp + 0x40u, x0.u[0]);
    e.sw32(esp + 0x44u, x0.u[0]);
    e.sw32(esp + 0x48u, x0.u[0]);
    e.sw32(esp + 0x4cu, x1.u[0]);
    e.sw32(esp + 0x50u, x0.u[0]);
    e.sw32(esp + 0x54u, x0.u[0]);
    e.sw32(esp + 0x58u, x0.u[0]);
    e.sw32(esp + 0x5cu, x0.u[0]);
    e.sw32(esp + 0x60u, x1.u[0]);
    e.sw32(esp + 0x64u, x0.u[0]);
    e.sw32(esp + 0x74u, x1.u[0]);
    s0 = ld(e.rf(eax + 0xa0u));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    s0 = -s0;
    s0 = xmul<PC>(s0, e.r64f(0xd7a280u));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x44u;
    e.swf(esp + 0x20u, st32(s0));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + 0x24u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x84u, st32(s0));
    e.sw32(esp + 0x7cu, x0.u[0]);
    e.sw32(esp + 0x80u, x0.u[0]);
    ecx = esp;
    e.w32(ecx, 0x0u);
    eax = e.r32(eax + 0xfcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, esp);
    if (zf) goto L_8233a4;
    e.w32(ecx, eax);
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8233a4u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0x8233a4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_8233a4:;
    edx = edi;
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x8233afu); CallRet r = e.call(0x8687c0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x8233afu, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_PointEffect_CreateWithParentMatrix
    eax = e.r32(eax);
    edi = e.r32(esi + 0xba8u);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x134u, 0x9u);
    if (zf) goto L_8233f0;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0xba8u, eax);
    if (zf) goto L_8233da;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8233dau); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0x8233dau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_8233da:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8233f0;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8233e4u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0x8233e4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_8233f0;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x8233f0u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8233f0u, 0); eax = r.eax; edx = r.edx; }   // 
L_8233f0:;
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x134u, 0xffffffffu);
    if (zf) goto L_823417;
    edi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x82340bu); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0x82340bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_823417;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x823417u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x823417u, 0); eax = r.eax; edx = r.edx; }   // 
L_823417:;
    ecx = e.r32(esi + 0xba8u);
    { u32 A = ecx; u32 R = (u32)(0u - A); cf = A != 0; ecx = R; }
    ecx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = ecx, B = (u32)(0xe186ecu); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8234c5;
    { u32 V = 0xcea3fcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x82343bu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x82343bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(esi + 0xba8u);
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18u;
    ebx = 0xau;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x13cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x82345cu); CallRet r = e.call(0x866cd0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x82345cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_PointEffect_FindOrCreateNamedChild
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0xbb8u;
    e.sw8(esp + 0x138u, 0xbu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x823470u); CallRet r = e.call(0x6fbeb0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x823470u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RetainedReference_AssignFromSlot
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x134u, (u8)ebx);
    if (zf) goto L_82349b;
    edi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x823487u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0x823487u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_823493;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x823493u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x823493u, 0); eax = r.eax; edx = r.edx; }   // 
L_823493:;
    e.sw32(esp + 0x14u, 0x0u);
L_82349b:;
    ecx = e.sr32(esp + 0x24u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x134u, 0xffffffffu);
    if (zf) goto L_8234c5;
    eax = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8234beu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x8234beu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8234c5u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x8234c5u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8234c5:;
    eax = e.r32(esi + 0x354u);
    edx = e.r32(eax + 0x1cu);
    eax = (u32)(eax + 0x18u);
    edi = 0u;
    { u32 A = edx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_8234db;
    eax = 0u;
    goto L_8234f1;
L_8234db:;
    ecx = e.r32(eax + 0x8u);
    ecx = (u32)(ecx - edx);
    eax = 0x2aaaaaabu;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 3); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
L_8234f1:;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp;
    e.sw32(esp + 0x24u, esp);
    e.w32(ecx, edi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x1114u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x823506u); CallRet r = e.call(0x822460u, ecx, A, 2, RET_EAX, edx); e.popchk(0x823506u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = esi;
    { e.retslot(esp - 4, 0x82350du); CallRet r = e.call(0x818ea0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x82350du, 0); eax = r.eax; edx = r.edx; }   // BSP_UnitInstance_ResetPoseDependentState
    edx = e.r32(esi);
    eax = e.r32(edx + 0x230u);
    ecx = esi;
    e.w32(esi + 0x104cu, 0xffffffffu);
    e.w32(esi + 0x1130u, edi);
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0u);
    { e.retslot(esp - 4, 0x82352bu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x82352bu, 0); eax = r.eax; edx = r.edx; }   // 
    eax = e.r32(esi + 0xc0u);
    e.w8(esi + 0x1174u, (u8)ebx);
    ecx = e.r32(eax + 0x4u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (zf) goto L_82356c;
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) goto L_823704;
    eax = e.r32(eax + 0x8u);
    ecx = (u32)e.r8(eax + 0xc4u);
    e.w32(esi + 0x58u, ecx);
    ebx = (ebx & 0xFFFFFF00u) | (u8)(e.r8(eax + 0x11cu));
    eax = e.r32(eax + 0x128u);
    e.w32(esi + 0x115cu, eax);
    goto L_823704;
L_82356c:;
    eax = e.r32(eax + 0x8u);
    { u32 V = 0xd0659cu; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x82357bu); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x82357bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_823582;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(e.r8(eax + 0xcu));
L_823582:;
    edx = e.r32(esi + 0xc0u);
    ecx = e.r32(edx + 0x8u);
    { u32 V = 0xcfccfcu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x823595u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x823595u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8235fc;
    { u32 A = e.r32(eax + 0x4u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_8235a5;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_8235aa;
L_8235a5:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_8235aa:;
    e.sw32(esp + 0x14u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x14u));
    ecx = esi;
    e.sw64f(esp + 0x20u, s0);
    { e.retslot(esp - 4, 0x8235bfu); CallRet r = e.call(0x80fc30u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x8235bfu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_UnitInstance_GetReferenceSpeed
    s0 = xdiv<PC>(e.sr64f(esp + 0x20u), s0);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x838u;
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8235dau); CallRet r = e.call(0x80d9b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8235dau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_UnitOrderRing_SetThrottleImmediate
    ecx = esi;
    { e.retslot(esp - 4, 0x8235e1u); CallRet r = e.call(0x80fc30u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x8235e1u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_UnitInstance_GetReferenceSpeed
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x14u)));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x1018u);
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8235fcu); CallRet r = e.call(0x92d770u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8235fcu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_UnitController_SetAxialSpeed
L_8235fc:;
    eax = e.r32(esi + 0xc0u);
    ecx = e.r32(eax + 0x8u);
    { u32 V = 0xd09980u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x82360fu); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x82360fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_82361e;
    eax = e.r32(eax + 0xcu);
    e.w32(esi + 0x115cu, eax);
    goto L_823624;
L_82361e:;
    e.w32(esi + 0x115cu, edi);
L_823624:;
    ecx = e.r32(esi + 0xc0u);
    ecx = e.r32(ecx + 0x8u);
    { u32 V = 0xd09970u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x823637u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x823637u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8236d4;
    edi = e.r32(eax + 0xcu);
    { u32 V = 0xce60ecu; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x82364eu); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x82364eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_82365b;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_823660;
L_82365b:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_823660:;
    { u32 V = 0xce60e8u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.w32(esi + 0x1160u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x823674u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x823674u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_823681;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_823686;
L_823681:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_823686:;
    { u32 V = 0xce60e4u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.w32(esi + 0x1164u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x82369au); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x82369au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_8236a7;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_8236ac;
L_8236a7:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_8236ac:;
    { u32 V = 0xce608cu; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.w32(esi + 0x1168u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8236c0u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8236c0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_8236cd;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_8236fc;
L_8236cd:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
    goto L_8236fc;
L_8236d4:;
    x0 = X{{e.r32(0xce3800u), 0u, 0u, 0u}};
    e.w32(esi + 0x1160u, x0.u[0]);
    e.w32(esi + 0x1164u, x0.u[0]);
    e.w32(esi + 0x1168u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
L_8236fc:;
    e.w32(esi + 0x116cu, x0.u[0]);
L_823704:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    eax = e.r32(esi + 0x538u);
    { u8 A = (u8)ebx; u8 R = (u8)(0u - A); cf = A != 0; ebx = (ebx & 0xFFFFFF00u) | (u8)(R); }
    e.w32(esi + 0x9d8u, x0.u[0]);
    e.w32(esi + 0x9dcu, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w8(esi + 0x9e5u, 0x0u);
    e.w8(esi + 0x9e4u, 0x0u);
    e.w32(esi + 0x9e0u, x0.u[0]);
    ebx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    ebx = (u32)(ebx & 0x5u);
    e.w32(esi + 0x1130u, ebx);
    ecx = e.r32(eax + 0x660u);
    eax = (u32)(eax + 0x664u);
    e.w32(esi + 0x10ccu, ecx);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x10b8u;
    e.w32(esi + 0x10c8u, esi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x82376bu); CallRet r = e.call(0x81e350u, ecx, A, 1, RET_EAX, edx); e.popchk(0x82376bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // STL_RefPtrVector_Assign_0081e350
    { e.retslot(esp - 4, 0x823770u); CallRet r = e.call(0x424c40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x823770u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameSettings_GetSingleton
    edx = (u32)ftol_sse(ld(fbits(e.r32(eax + 0x408u))));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x10d4u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x823785u); CallRet r = e.call(0x74f490u, ecx, A, 2, RET_EAX, edx); e.popchk(0x823785u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LeakManager_Init
    { u32 A = e.r32(esi + 0xc0u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_823b6d;
    eax = e.r32(esi + 0x360u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_82386b;
    eax = e.r32(eax + 0x160u);
    ebx = e.r32(eax + 0x80u);
    eax = (u32)(eax + 0x7cu);
    { u32 A = ebx, B = (u32)(e.r32(eax + 0x8u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x18u, eax);
    if ((cf||zf)) goto L_8237c0;
    { e.retslot(esp - 4, 0x8237bdu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8237bdu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    ecx = ecx;
L_8237c0:;
    eax = e.r32(esi + 0x360u);
    eax = e.r32(eax + 0x160u);
    ebp = e.r32(eax + 0x84u);
    { u32 A = e.r32(eax + 0x80u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    edi = eax + 0x7cu;
    if ((cf||zf)) goto L_8237e2;
    { e.retslot(esp - 4, 0x8237e2u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8237e2u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_8237e2:;
    { u32 A = e.sr32(esp + 0x18u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8237ed;
    { e.retslot(esp - 4, 0x8237edu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8237edu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_8237ed:;
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_82386b;
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ebx, B = (u32)(e.r32(ecx + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_8237ff;
    { e.retslot(esp - 4, 0x8237ffu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8237ffu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_8237ff:;
    ecx = e.r32(ebx);
    edx = esp + 0x7cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x82380bu); CallRet r = e.call(0x711c30u, ecx, A, 1, RET_EAX, edx); e.popchk(0x82380bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PartNamedRecord_CopyLegacyName
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd09964u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x88u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x823820u); CallRet r = e.call(0x814870u, ecx, A, 3, RET_EAX, edx); e.popchk(0x823820u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // STL_String_Find_00814870
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_82383b;
    eax = e.sr32(esp + 0x18u);
    { u32 A = ebx, B = (u32)(e.r32(eax + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_823832;
    { e.retslot(esp - 4, 0x823832u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x823832u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_823832:;
    ecx = e.r32(ebx + 0x4u);
    e.w32(esi + 0x1170u, ecx);
L_82383b:;
    { u32 A = e.sr32(esp + 0x94u), B = (u32)(0x10u); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_823855;
    edx = e.sr32(esp + 0x80u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x823852u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0x823852u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_823855:;
    eax = e.sr32(esp + 0x18u);
    { u32 A = ebx, B = (u32)(e.r32(eax + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_823863;
    { e.retslot(esp - 4, 0x823863u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x823863u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_823863:;
    ebx = (u32)(ebx + 0x8u);
    e.tick(); goto L_8237c0;
L_82386b:;
    eax = e.r32(esi + 0xc0u);
    ecx = e.r32(eax + 0x4u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (zf) goto L_8238b1;
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) goto L_823b6d;
    edi = e.r32(eax + 0x8u);
    eax = e.r32(edi + 0xb8u);
    edx = e.r32(esi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x128u);
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x823898u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x823898u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.r32(esi + 0x738u);
    edi = e.r32(edi + 0x110u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x3cu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8238acu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x8238acu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    goto L_823b6d;
L_8238b1:;
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_8238cd;
    edi = e.r32(esi);
    ecx = esi;
    edi = (u32)(edi + 0x128u);
    { e.retslot(esp - 4, 0x8238c6u); CallRet r = e.call(0x927a80u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8238c6u, 0); eax = r.eax; edx = r.edx; }   // BSP_PropertyBag_GetSkill
    edx = e.r32(edi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8238cdu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x8238cdu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_8238cd:;
    { u32 A = e.r32(esi + 0x740u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8238fd;
    eax = e.r32(esi + 0xc0u);
    ecx = e.r32(eax + 0x8u);
    { u32 V = 0xd09958u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8238e9u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8238e9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8238fd;
    { u8 A = e.r8(eax + 0xcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_8238fd;
    ecx = e.r32(esi + 0x740u);
    e.w8(ecx + 0x11u, 0x0u);
L_8238fd:;
    edx = e.r32(esi + 0xc0u);
    ecx = e.r32(edx + 0x8u);
    { u32 V = 0xd09944u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x823910u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x823910u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_82391f;
    { u8 A = e.r8(eax + 0xcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x34u, 0x0u);
    if (zf) goto L_823924;
L_82391f:;
    e.sw8(esp + 0x34u, 0x1u);
L_823924:;
    eax = e.r32(esi + 0xc0u);
    ecx = e.r32(eax + 0x8u);
    { u32 V = 0xd09934u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x823937u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x823937u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_823955;
    { u8 A = e.r8(eax + 0xcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_823955;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x5cu);
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x82394cu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x82394cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x36u, 0x0u);
    if (zf) goto L_82395a;
L_823955:;
    e.sw8(esp + 0x36u, 0x1u);
L_82395a:;
    ecx = e.r32(esi + 0xc0u);
    ecx = e.r32(ecx + 0x8u);
    { u32 V = 0xd09928u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x82396du); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x82396du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_82397c;
    { u8 A = e.r8(eax + 0xcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x35u, 0x0u);
    if (zf) goto L_823981;
L_82397c:;
    e.sw8(esp + 0x35u, 0x1u);
L_823981:;
    edx = e.r32(esi + 0xc0u);
    ecx = e.r32(edx + 0x8u);
    { u32 V = 0xd0991cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x823994u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x823994u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8239a3;
    { u8 A = e.r8(eax + 0xcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x37u, 0x0u);
    if (zf) goto L_8239a8;
L_8239a3:;
    e.sw8(esp + 0x37u, 0x1u);
L_8239a8:;
    eax = e.r32(esi + 0xc0u);
    ecx = e.r32(eax + 0x8u);
    { u32 V = 0xcfc850u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8239bbu); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8239bbu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8239c8;
    eax = e.r32(eax + 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    edi = eax;
    if ((sf==of)) goto L_8239cd;
L_8239c8:;
    edi = 0x1u;
L_8239cd:;
    ecx = e.r32(esi + 0xc0u);
    ecx = e.r32(ecx + 0x8u);
    { u32 V = 0xd08af8u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8239e0u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8239e0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8239ee;
    { u8 A = e.r8(eax + 0xcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_8239ee;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0u);
    goto L_8239f0;
L_8239ee:;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
L_8239f0:;
    edx = e.r32(esi + 0xc0u);
    ecx = e.r32(edx + 0x8u);
    { u32 V = 0xd0990cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x823a03u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x823a03u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_823a12;
    { u8 A = e.r8(eax + 0xcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x32u, 0x0u);
    if (zf) goto L_823a17;
L_823a12:;
    e.sw8(esp + 0x32u, 0x1u);
L_823a17:;
    eax = e.r32(esi + 0xc0u);
    ecx = e.r32(eax + 0x8u);
    { u32 V = 0xd098fcu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x823a2au); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x823a2au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_823a39;
    { u8 A = e.r8(eax + 0xcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x33u, 0x0u);
    if (zf) goto L_823a3e;
L_823a39:;
    e.sw8(esp + 0x33u, 0x1u);
L_823a3e:;
    ecx = e.r32(esi + 0xc0u);
    ecx = e.r32(ecx + 0x8u);
    { u32 V = 0xd098ecu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x823a51u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x823a51u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_823a60;
    { u8 A = e.r8(eax + 0xcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1fu, 0x0u);
    if (zf) goto L_823a65;
L_823a60:;
    e.sw8(esp + 0x1fu, 0x1u);
L_823a65:;
    edx = e.r32(esi + 0xc0u);
    ecx = e.r32(edx + 0x8u);
    { u32 V = 0xd098d4u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x823a78u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x823a78u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_823a86;
    { u8 A = e.r8(eax + 0xcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_823a86;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    goto L_823a88;
L_823a86:;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
L_823a88:;
    ecx = e.r32(esi + 0x73cu);
    e.w8(ecx + 0x20u, (u8)eax);
    edx = e.r32(esi + 0x738u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xdcu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x823aa4u); CallRet r = e.call(0x7214c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x823aa4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_WeaponDirectorStateMessage_BuildEnables
    ecx = e.r32(esi + 0x738u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x24u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x823ab2u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x823ab2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.r32(esi + 0x738u);
    e.sw8(esp + 0xdcu, (u8)eax);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x28u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x823ac7u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x823ac7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = (u32)e.sr8(esp + 0x35u);
    edx = (u32)e.sr8(esp + 0x36u);
    x0 = X{{e.r32(esi + 0x980u), 0u, 0u, 0u}};
    x1 = X{{0u, 0u, 0u, 0u}};
    e.sw8(esp + 0xddu, (u8)eax);
    eax = (u32)e.sr8(esp + 0x34u);
    { u8 A = (u8)ebx; u8 R = (u8)(0u - A); cf = A != 0; ebx = (ebx & 0xFFFFFF00u) | (u8)(R); }
    e.sw8(esp + 0x118u, (u8)eax);
    eax = (u32)e.sr8(esp + 0x37u);
    e.sw8(esp + 0x119u, (u8)ecx);
    ecx = (u32)e.sr8(esp + 0x32u);
    e.sw8(esp + 0x11au, (u8)edx);
    edx = (u32)e.sr8(esp + 0x33u);
    e.sw8(esp + 0x11bu, (u8)eax);
    eax = (u32)e.sr8(esp + 0x1fu);
    ebx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    e.sw8(esp + 0x11cu, (u8)ecx);
    ecx = e.r32(esi + 0x738u);
    ebx = (u32)(ebx & 0x1ffu);
    e.sw8(esp + 0x11du, (u8)edx);
    e.sw8(esp + 0x11eu, (u8)eax);
    e.sw32(esp + 0xe0u, ebx);
    e.sw8(esp + 0x11fu, 0x0u);
    e.sw32(esp + 0x120u, x1.u[0]);
    e.sw32(esp + 0x124u, x0.u[0]);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x3cu);
    eax = esp + 0xd8u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x823b6du); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x823b6du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_823b6d:;
    eax = e.r32(esi + 0x30u);
    { u8 A = e.r8(eax + 0x4a4u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    ecx = esi;
    if (zf) goto L_823be7;
    eax = e.r32(esi + 0x538u);
    s0 = ld(e.rf(eax + 0x594u));
    e.wf(esi + 0x1054u, st32(s0));
    s0 = ld(e.rf(eax + 0x598u));
    e.wf(esi + 0x1058u, st32(s0));
    s0 = ld(e.rf(eax + 0x59cu));
    e.wf(esi + 0x105cu, st32(s0));
    eax = e.r32(esi + 0x538u);
    s0 = ld(e.rf(eax + 0x5a0u));
    e.wf(esi + 0x1060u, st32(s0));
    s0 = ld(e.rf(eax + 0x5a4u));
    e.wf(esi + 0x1064u, st32(s0));
    s0 = ld(e.rf(eax + 0x5a8u));
    e.wf(esi + 0x1068u, st32(s0));
    { e.retslot(esp - 4, 0x823bd4u); CallRet r = e.call(0x8346e0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x823bd4u, 0); eax = r.eax; edx = r.edx; }   // BSP_ShipUnit_BindScrewAndRudderNodes
    edx = e.r32(esi + 0x310u);
    eax = e.r32(edx + 0xcu);
    ecx = esi + 0x310u;
    { e.retslot(esp - 4, 0x823be5u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x823be5u, 0); eax = r.eax; edx = r.edx; }   // 
    goto L_823bec;
L_823be7:;
    { e.retslot(esp - 4, 0x823becu); CallRet r = e.call(0x834690u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x823becu, 0); edx = r.edx; }   // 
L_823bec:;
    eax = 0u;
    e.w32(esi + 0x1134u, eax);
    e.w32(esi + 0x1138u, eax);
    e.w32(esi + 0x113cu, eax);
    e.w32(esi + 0x1140u, eax);
    e.w32(esi + 0x1144u, eax);
    e.w32(esi + 0x1148u, eax);
    { e.retslot(esp - 4, 0x823c17u); CallRet r = e.call(0x424c40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x823c17u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameSettings_GetSingleton
    ecx = (u32)ftol_sse(ld(fbits(e.r32(eax + 0x46cu))));
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(esi + 0x1134u, ecx);
    e.w32(esi + 0x114cu, x0.u[0]);
    e.w32(esi + 0x1158u, x0.u[0]);
    e.sw32(esp + 0x2cu, 0x0u);
L_823c40:;
    eax = e.r32(esi + 0x538u);
    ecx = e.r32(eax + 0x6d0u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_823e9f;
    eax = e.r32(eax + 0x6d4u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 4); eax = R; }
    { u32 A = e.sr32(esp + 0x2cu), B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_823e9f;
    { u32 V = 0x19cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x823c73u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0x823c73u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    { u32 V = 0x19cu; esp -= 4; e.sw32(esp, V); }
    edi = eax;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x823c82u); CallRet r = e.call(0xbf79f0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x823c82u, 0); eax = r.eax; edx = r.edx; }   // _memset
    esp = (u32)(esp + 0x10u);
    e.sw32(esp + 0x20u, edi);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x134u, 0xcu);
    if (zf) goto L_823ca5;
    ecx = edi;
    { e.retslot(esp - 4, 0x823c9fu); CallRet r = e.call(0x80d690u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x823c9fu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPath_Construct
    e.sw32(esp + 0x18u, eax);
    goto L_823cad;
L_823ca5:;
    e.sw32(esp + 0x18u, 0x0u);
L_823cad:;
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    ecx = e.sr32(esp + 0x18u);
    eax = esp + 0x38u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(esi + 0x30u);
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
    e.sw32(esp + 0x68u, x0.u[0]);
    e.sw32(esp + 0x6cu, x0.u[0]);
    e.sw32(esp + 0x70u, x0.u[0]);
    e.sw32(esp + 0x74u, x0.u[0]);
    e.sw32(esp + 0x78u, x1.u[0]);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x98u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x140u, 0xffffffffu);
    e.sw32(esp + 0x34u, ecx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x823d3fu); CallRet r = e.call(edx, ecx, A, 3, RET_EAX, edx); e.popchk(0x823d3fu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    ebp = e.sr32(esp + 0x2cu);
    ebx = 0u;
    { u32 A = ebp; u32 R = A << 4; ebp = R; }
    e.sw32(esp + 0x14u, ebx);
L_823d50:;
    edi = e.r32(esi + 0x538u);
    ecx = e.r32(edi + 0x6d0u);
    edi = (u32)(edi + 0x6ccu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_823d74;
    eax = e.r32(edi + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 4); eax = R; }
    { u32 A = e.sr32(esp + 0x2cu), B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_823d79;
L_823d74:;
    { e.retslot(esp - 4, 0x823d79u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x823d79u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_823d79:;
    edi = e.r32(edi + 0x4u);
    eax = e.r32(edi + ebp + 0x4u);
    edi = (u32)(edi + ebp);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_823e25;
    ecx = e.r32(edi + 0x8u);
    ecx = (u32)(ecx - eax);
    eax = 0x2aaaaaabu;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 1); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_823e25;
    edi = e.r32(esi + 0x538u);
    ecx = e.r32(edi + 0x6d0u);
    edi = (u32)(edi + 0x6ccu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_823dcb;
    eax = e.r32(edi + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 4); eax = R; }
    { u32 A = e.sr32(esp + 0x2cu), B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_823dd0;
L_823dcb:;
    { e.retslot(esp - 4, 0x823dd0u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x823dd0u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_823dd0:;
    edi = e.r32(edi + 0x4u);
    eax = e.r32(edi + ebp + 0x4u);
    edi = (u32)(edi + ebp);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_823df6;
    ecx = e.r32(edi + 0x8u);
    ecx = (u32)(ecx - eax);
    eax = 0x2aaaaaabu;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 1); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_823dfb;
L_823df6:;
    { e.retslot(esp - 4, 0x823dfbu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x823dfbu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_823dfb:;
    ecx = e.sr32(esp + 0x18u);
    edx = e.r32(edi + 0x4u);
    edx = (u32)(edx + e.sr32(esp + 0x14u));
    eax = e.r32(ecx + 0x170u);
    eax = e.r32(eax + 0x8u);
    ecx = (u32)(ecx + 0x170u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x823e18u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x823e18u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ebx = (u32)(ebx + 0x1u);
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) + 0xcu));
    e.tick(); goto L_823d50;
L_823e25:;
    ecx = e.r32(esi + 0x117cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = esi + 0x1178u;
    if (!zf) goto L_823e39;
    edx = 0u;
    goto L_823e41;
L_823e39:;
    edx = e.r32(edi + 0x8u);
    edx = (u32)(edx - ecx);
    { u32 A = edx; u32 R = (u32)((i32)A >> 2); edx = R; }
L_823e41:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_823e62;
    eax = e.r32(edi + 0xcu);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_823e62;
    eax = e.r32(edi + 0x8u);
    ecx = e.sr32(esp + 0x18u);
    e.w32(eax, ecx);
    eax = (u32)(eax + 0x4u);
    e.w32(edi + 0x8u, eax);
    goto L_823e88;
L_823e62:;
    ebx = e.r32(edi + 0x8u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_823e6e;
    { e.retslot(esp - 4, 0x823e6eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x823e6eu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_823e6e:;
    ecx = esp + 0x28u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x88u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x823e84u); CallRet r = e.call(0x81da30u, ecx, A, 4, RET_EAX, edx); e.popchk(0x823e84u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    ecx = e.sr32(esp + 0x18u);
L_823e88:;
    eax = e.r32(ecx);
    edx = e.r32(eax + 0xa0u);
    { e.retslot(esp - 4, 0x823e92u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x823e92u, 0); eax = r.eax; edx = r.edx; }   // 
    e.sw32(esp + 0x2cu, (u32)(e.sr32(esp + 0x2cu) + 0x1u));
    x0 = X{{0u, 0u, 0u, 0u}};
    e.tick(); goto L_823c40;
L_823e9f:;
    { u8 A = e.r8(esi + 0x5du), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_823f0c;
    ecx = e.r32(esi + 0x538u);
    eax = e.r32(ecx + 0x6e0u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_823ed0;
    edx = e.r32(ecx + 0x6e4u);
    edx = (u32)(edx - eax);
    eax = 0x66666667u;
    { i64 P = (i64)(i32)eax * (i32)(edx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 5); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    { u32 A = eax, B = (u32)(edx); u32 R = (u32)(A + B); zf = R == 0; eax = R; (void)R; }
    if (!zf) goto L_823ef7;
L_823ed0:;
    eax = e.r32(ecx + 0x700u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_823f0c;
    ecx = e.r32(ecx + 0x704u);
    ecx = (u32)(ecx - eax);
    eax = 0x92492493u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    edx = (u32)(edx + ecx);
    { u32 A = edx; u32 R = (u32)((i32)A >> 4); edx = R; }
    ecx = edx;
    { u32 A = ecx; u32 R = A >> 31; ecx = R; }
    { u32 A = ecx, B = (u32)(edx); u32 R = (u32)(A + B); zf = R == 0; ecx = R; (void)R; }
    if (zf) goto L_823f0c;
L_823ef7:;
    edx = e.r32(0xe188a8u);
    ecx = e.r32(edx + 0x21d0u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x823f09u); CallRet r = e.call(0x4a6830u, ecx, A, 1, RET_EAX, edx); e.popchk(0x823f09u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_UnitTraffic_Create
    x0 = X{{0u, 0u, 0u, 0u}};
L_823f0c:;
    ecx = e.r32(esi + 0x538u);
    eax = e.r32(ecx + 0x5acu);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = eax, B = (u32)(0xe17bf8u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8240bf;
    x1 = X{{e.r32(ecx + 0x5e0u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (pf) goto L_823f5e;
    x1 = X{{e.r32(ecx + 0x5e4u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (pf) goto L_823f5e;
    x1 = X{{e.r32(ecx + 0x5e8u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (!pf) goto L_8240bf;
L_823f5e:;
    edi = e.r32(esi + 0x4a4u);
    ebx = e.r32(0xce221cu);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = ecx + 0x5b0u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = esp;
    e.w32(eax, 0x0u);
    ecx = e.r32(ecx + 0x5acu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, esp);
    if (zf) goto L_823f96;
    e.w32(eax, ecx);
    ecx = (u32)(ecx + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x823f96u); CallRet r = e.call(ebx, ecx, A, 1, RET_EAX, edx); e.popchk(0x823f96u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_823f96:;
    edx = edi;
    ecx = esp + 0x3cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x823fa1u); CallRet r = e.call(0x8687c0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x823fa1u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_PointEffect_CreateWithParentMatrix
    eax = e.r32(eax);
    edi = e.r32(esi + 0x9f0u);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x134u, 0xdu);
    if (zf) goto L_823fe6;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x9f0u, eax);
    if (zf) goto L_823fc8;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x823fc8u); CallRet r = e.call(ebx, ecx, A, 1, RET_EAX, edx); e.popchk(0x823fc8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_823fc8:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_823fe6;
    ebp = e.r32(0xce2220u);
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x823fd8u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0x823fd8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_823fec;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x823fe4u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x823fe4u, 0); eax = r.eax; edx = r.edx; }   // 
    goto L_823fec;
L_823fe6:;
    ebp = e.r32(0xce2220u);
L_823fec:;
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x134u, 0xffffffffu);
    if (zf) goto L_824013;
    edi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x824007u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0x824007u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_824013;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x824013u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x824013u, 0); eax = r.eax; edx = r.edx; }   // 
L_824013:;
    eax = e.r32(esi + 0x538u);
    edi = e.r32(esi + 0x4a4u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = eax + 0x5f0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp;
    e.w32(ecx, 0x0u);
    eax = e.r32(eax + 0x5acu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, esp);
    if (zf) goto L_82404b;
    e.w32(ecx, eax);
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x82404bu); CallRet r = e.call(ebx, ecx, A, 1, RET_EAX, edx); e.popchk(0x82404bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_82404b:;
    edx = edi;
    ecx = esp + 0x3cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x824056u); CallRet r = e.call(0x8687c0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x824056u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_PointEffect_CreateWithParentMatrix
    eax = e.r32(eax);
    edi = e.r32(esi + 0x9f4u);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x134u, 0xeu);
    if (zf) goto L_824093;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x9f4u, eax);
    if (zf) goto L_82407d;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x82407du); CallRet r = e.call(ebx, ecx, A, 1, RET_EAX, edx); e.popchk(0x82407du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_82407d:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_824093;
    edx = edi + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x824087u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0x824087u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_824093;
    eax = e.r32(edi);
    edx = e.r32(eax);
    ecx = edi;
    { e.retslot(esp - 4, 0x824093u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x824093u, 0); eax = r.eax; edx = r.edx; }   // 
L_824093:;
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x134u, 0xffffffffu);
    if (zf) goto L_8240ba;
    edi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8240aeu); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0x8240aeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_8240ba;
    eax = e.r32(edi);
    edx = e.r32(eax);
    ecx = edi;
    { e.retslot(esp - 4, 0x8240bau); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8240bau, 0); eax = r.eax; edx = r.edx; }   // 
L_8240ba:;
    x0 = X{{0u, 0u, 0u, 0u}};
    goto L_8240cb;
L_8240bf:;
    ebp = e.r32(0xce2220u);
    ebx = e.r32(0xce221cu);
L_8240cb:;
    eax = e.r32(esi + 0x538u);
    ecx = e.r32(eax + 0x630u);
    { u32 A = ecx; u32 R = (u32)(0u - A); cf = A != 0; ecx = R; }
    ecx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = ecx, B = (u32)(0xe17bf8u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8245f4;
    ecx = e.r32(0xe188a8u);
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x40u;
    e.sw32(esp + 0x40u, x1.u[0]);
    e.sw32(esp + 0x44u, x0.u[0]);
    e.sw32(esp + 0x48u, x0.u[0]);
    e.sw32(esp + 0x4cu, x0.u[0]);
    e.sw32(esp + 0x50u, x0.u[0]);
    e.sw32(esp + 0x54u, x1.u[0]);
    e.sw32(esp + 0x58u, x0.u[0]);
    e.sw32(esp + 0x5cu, x0.u[0]);
    e.sw32(esp + 0x60u, x0.u[0]);
    e.sw32(esp + 0x64u, x0.u[0]);
    e.sw32(esp + 0x68u, x1.u[0]);
    e.sw32(esp + 0x6cu, x0.u[0]);
    e.sw32(esp + 0x70u, x0.u[0]);
    e.sw32(esp + 0x74u, x0.u[0]);
    e.sw32(esp + 0x78u, x0.u[0]);
    e.sw32(esp + 0x7cu, x1.u[0]);
    edi = e.r32(ecx + 0x19ecu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp;
    e.w32(ecx, 0x0u);
    eax = e.r32(eax + 0x630u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x30u, esp);
    if (zf) goto L_824183;
    e.w32(ecx, eax);
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x824183u); CallRet r = e.call(ebx, ecx, A, 1, RET_EAX, edx); e.popchk(0x824183u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_824183:;
    edx = edi;
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x82418eu); CallRet r = e.call(0x868420u, ecx, A, 4, RET_EAX, edx); e.popchk(0x82418eu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_PointEffect_CreateFromMatrix
    eax = e.r32(eax);
    edi = e.r32(esi + 0x9e8u);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x134u, 0xfu);
    if (zf) goto L_8241cb;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x9e8u, eax);
    if (zf) goto L_8241b5;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8241b5u); CallRet r = e.call(ebx, ecx, A, 1, RET_EAX, edx); e.popchk(0x8241b5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_8241b5:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8241cb;
    edx = edi + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8241bfu); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0x8241bfu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_8241cb;
    eax = e.r32(edi);
    edx = e.r32(eax);
    ecx = edi;
    { e.retslot(esp - 4, 0x8241cbu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8241cbu, 0); eax = r.eax; edx = r.edx; }   // 
L_8241cb:;
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x134u, 0xffffffffu);
    if (zf) goto L_8241f2;
    edi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8241e6u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0x8241e6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_8241f2;
    eax = e.r32(edi);
    edx = e.r32(eax);
    ecx = edi;
    { e.retslot(esp - 4, 0x8241f2u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8241f2u, 0); eax = r.eax; edx = r.edx; }   // 
L_8241f2:;
    eax = e.r32(esi + 0x9e8u);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = eax, B = (u32)(0xe186ecu); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8245f1;
    ecx = e.r32(esi + 0x1018u);
    { e.retslot(esp - 4, 0x824212u); CallRet r = e.call(0x92d730u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x824212u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_UnitController_GetBodyAxisSpeed
    e.swf(esp + 0x18u, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x18u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_8245f1;
    eax = e.r32(esi + 0x9e8u);
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    e.w32(eax + 0x54u, x0.u[0]);
    { u8 A = e.r8(0xe0c978u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_82425d;
    ecx = e.r32(0xf88c30u);
    { u32 A = e.r32(ecx + 0xb8u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_82425d;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x824257u); CallRet r = e.call(0x8e6430u, ecx, A, 2, RET_ST0, edx); e.popchk(0x824257u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_GameplayModifiers_ProductForUnit
    e.swf(esp + 0x14u, st32(s0));
    goto L_82426b;
L_82425d:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x0.u[0]);
L_82426b:;
    s0 = ld(e.srf(esp + 0x14u));
    eax = e.r32(esi + 0x9e8u);
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x9c0u)));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s1 = 1.0;
    s0 = xdiv<PC>(s1, s0);
    e.wf(eax + 0x50u, st32(s0));
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_82429b;
    edi = esi + 0xccu;
    goto L_8242e2;
L_82429b:;
    ecx = e.r32(esi + 0x3cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8242a7;
    { e.retslot(esp - 4, 0x8242a7u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8242a7u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_8242a7:;
    eax = e.r32(esi + 0x3cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8242c3;
    eax = (u32)(eax + 0xccu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8242c1u); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8242c1u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    goto L_8242c6;
L_8242c3:;
    eax = esi + 0x74u;
L_8242c6:;
    edi = esi + 0xccu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8242d4u); CallRet r = e.call(0x4134f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8242d4u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Matrix_Copy4x4X87
    e.w8(esi + 0xc8u, 0x1u);
    e.w8(esi + 0x10cu, 0x0u);
L_8242e2:;
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    s0 = ld(e.srf(esp + 0x18u));
    s0 = xmul<PC>(s0, e.r64f(0xce3dc0u));
    eax = edi;
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.rf(eax + 0x20u)));
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.rf(eax + 0x24u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x14u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(eax + 0x28u)));
    e.swf(esp + 0x2cu, st32(s0));
    if (!zf) goto L_82435c;
    ecx = e.r32(esi + 0x3cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_824324;
    { e.retslot(esp - 4, 0x824324u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x824324u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_824324:;
    eax = e.r32(esi + 0x3cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_824343;
    eax = (u32)(eax + 0xccu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xdcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x824341u); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0x824341u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    goto L_824346;
L_824343:;
    eax = esi + 0x74u;
L_824346:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x82434eu); CallRet r = e.call(0x4134f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x82434eu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Matrix_Copy4x4X87
    e.w8(esi + 0xc8u, 0x1u);
    e.w8(esi + 0x10cu, 0x0u);
L_82435c:;
    s0 = ld(e.rf(esi + 0xfcu));
    ebx = esi + 0xfcu;
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x28u)));
    ecx = e.r32(esi + 0x9e8u);
    eax = esp + 0x7cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.rf(ebx + 0x4u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(ebx + 0x8u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    e.swf(esp + 0x80u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.swf(esp + 0x84u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp + 0x88u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8243b7u); CallRet r = e.call(0x4842c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8243b7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PointEffect_SetWorldPoint
    edx = e.r32(0xe188a8u);
    s0 = ld(e.rf(0xd7a2f0u));
    eax = e.r32(edx + 0x19fcu);
    ecx = e.r32(esi + 0x9e8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8243d9u); CallRet r = e.call(0x867790u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8243d9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Effect_UpdateChildren
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_824426;
    ecx = e.r32(esi + 0x3cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8243ee;
    { e.retslot(esp - 4, 0x8243eeu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8243eeu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_8243ee:;
    eax = e.r32(esi + 0x3cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_82440d;
    eax = (u32)(eax + 0xccu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xdcu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x82440bu); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0x82440bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    goto L_824410;
L_82440d:;
    eax = esi + 0x74u;
L_824410:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x824418u); CallRet r = e.call(0x4134f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x824418u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Matrix_Copy4x4X87
    e.w8(esi + 0xc8u, 0x1u);
    e.w8(esi + 0x10cu, 0x0u);
L_824426:;
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    s0 = ld(e.srf(esp + 0x18u));
    s0 = xmul<PC>(s0, e.r64f(0xcf0ab8u));
    eax = edi;
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.rf(eax + 0x20u)));
    e.swf(esp + 0x20u, st32(s1));
    s1 = ld(e.rf(eax + 0x24u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x28u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(eax + 0x28u)));
    e.swf(esp + 0x14u, st32(s0));
    if (!zf) goto L_82449d;
    ecx = e.r32(esi + 0x3cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_824468;
    { e.retslot(esp - 4, 0x824468u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x824468u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_824468:;
    eax = e.r32(esi + 0x3cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_824484;
    eax = (u32)(eax + 0xccu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x3cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x824482u); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0x824482u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    goto L_824487;
L_824484:;
    eax = esi + 0x74u;
L_824487:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x82448fu); CallRet r = e.call(0x4134f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x82448fu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Matrix_Copy4x4X87
    e.w8(esi + 0xc8u, 0x1u);
    e.w8(esi + 0x10cu, 0x0u);
L_82449d:;
    s0 = ld(e.rf(ebx));
    ecx = e.r32(esi + 0x9e8u);
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x20u)));
    eax = esp + 0x7cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.rf(ebx + 0x4u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x2cu)));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.rf(ebx + 0x8u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp + 0x80u, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    e.swf(esp + 0x84u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.swf(esp + 0x88u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8244eeu); CallRet r = e.call(0x4842c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8244eeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PointEffect_SetWorldPoint
    edx = e.r32(0xe188a8u);
    s0 = 1.0;
    eax = e.r32(edx + 0x19fcu);
    ecx = e.r32(esi + 0x9e8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x82450cu); CallRet r = e.call(0x867790u, ecx, A, 2, RET_EAX, edx); e.popchk(0x82450cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Effect_UpdateChildren
    eax = e.r32(esi + 0x9e8u);
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    e.w32(eax + 0x54u, x0.u[0]);
    { u8 A = e.r8(0xe0c978u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_824543;
    ecx = e.r32(0xf88c30u);
    { u32 A = e.r32(ecx + 0xb8u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_824543;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x82453du); CallRet r = e.call(0x8e6430u, ecx, A, 2, RET_ST0, edx); e.popchk(0x82453du, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_GameplayModifiers_ProductForUnit
    e.swf(esp + 0x14u, st32(s0));
    goto L_824551;
L_824543:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x0.u[0]);
L_824551:;
    s0 = ld(e.srf(esp + 0x14u));
    eax = e.r32(esi + 0x9e8u);
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x9c0u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s1 = 1.0;
    s0 = xdiv<PC>(s1, s0);
    e.wf(eax + 0x50u, st32(s0));
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_8245bd;
    ecx = e.r32(esi + 0x3cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_824585;
    { e.retslot(esp - 4, 0x824585u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x824585u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_824585:;
    eax = e.r32(esi + 0x3cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8245a4;
    eax = (u32)(eax + 0xccu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xdcu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8245a2u); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8245a2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    goto L_8245a7;
L_8245a4:;
    eax = esi + 0x74u;
L_8245a7:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8245afu); CallRet r = e.call(0x4134f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8245afu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Matrix_Copy4x4X87
    e.w8(esi + 0xc8u, 0x1u);
    e.w8(esi + 0x10cu, 0x0u);
L_8245bd:;
    ecx = e.r32(esi + 0x9e8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8245c9u); CallRet r = e.call(0x4842c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8245c9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PointEffect_SetWorldPoint
    s0 = ld(e.rf(0xce3914u));
    edx = e.r32(0xe188a8u);
    eax = e.r32(edx + 0x19fcu);
    ecx = e.r32(esi + 0x9e8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8245ebu); CallRet r = e.call(0x867790u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8245ebu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Effect_UpdateChildren
    ebx = e.r32(0xce221cu);
L_8245f1:;
    x0 = X{{0u, 0u, 0u, 0u}};
L_8245f4:;
    eax = e.r32(esi + 0x538u);
    ecx = e.r32(eax + 0x634u);
    { u32 A = ecx; u32 R = (u32)(0u - A); cf = A != 0; ecx = R; }
    ecx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = ecx, B = (u32)(0xe17bf8u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8247b5;
    ecx = e.r32(0xe188a8u);
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x40u;
    e.sw32(esp + 0x40u, x1.u[0]);
    e.sw32(esp + 0x44u, x0.u[0]);
    e.sw32(esp + 0x48u, x0.u[0]);
    e.sw32(esp + 0x4cu, x0.u[0]);
    e.sw32(esp + 0x50u, x0.u[0]);
    e.sw32(esp + 0x54u, x1.u[0]);
    e.sw32(esp + 0x58u, x0.u[0]);
    e.sw32(esp + 0x5cu, x0.u[0]);
    e.sw32(esp + 0x60u, x0.u[0]);
    e.sw32(esp + 0x64u, x0.u[0]);
    e.sw32(esp + 0x68u, x1.u[0]);
    e.sw32(esp + 0x6cu, x0.u[0]);
    e.sw32(esp + 0x70u, x0.u[0]);
    e.sw32(esp + 0x74u, x0.u[0]);
    e.sw32(esp + 0x78u, x0.u[0]);
    e.sw32(esp + 0x7cu, x1.u[0]);
    edi = e.r32(ecx + 0x19ecu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x30u, esp);
    ecx = esp;
    e.w32(ecx, 0x0u);
    eax = e.r32(eax + 0x634u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8246ac;
    e.w32(ecx, eax);
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8246acu); CallRet r = e.call(ebx, ecx, A, 1, RET_EAX, edx); e.popchk(0x8246acu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_8246ac:;
    edx = edi;
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x8246b7u); CallRet r = e.call(0x868420u, ecx, A, 4, RET_EAX, edx); e.popchk(0x8246b7u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_PointEffect_CreateFromMatrix
    eax = e.r32(eax);
    edi = e.r32(esi + 0x9ecu);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x134u, 0x10u);
    if (zf) goto L_8246f4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x9ecu, eax);
    if (zf) goto L_8246de;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8246deu); CallRet r = e.call(ebx, ecx, A, 1, RET_EAX, edx); e.popchk(0x8246deu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_8246de:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8246f4;
    edx = edi + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8246e8u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0x8246e8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_8246f4;
    eax = e.r32(edi);
    edx = e.r32(eax);
    ecx = edi;
    { e.retslot(esp - 4, 0x8246f4u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8246f4u, 0); eax = r.eax; edx = r.edx; }   // 
L_8246f4:;
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x134u, 0xffffffffu);
    if (zf) goto L_82471b;
    edi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x82470fu); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0x82470fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_82471b;
    eax = e.r32(edi);
    edx = e.r32(eax);
    ecx = edi;
    { e.retslot(esp - 4, 0x82471bu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x82471bu, 0); eax = r.eax; edx = r.edx; }   // 
L_82471b:;
    { u8 A = e.r8(0xe0c978u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_824741;
    ecx = e.r32(0xf88c30u);
    { u32 A = e.r32(ecx + 0xb8u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_824741;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x82473bu); CallRet r = e.call(0x8e6430u, ecx, A, 2, RET_ST0, edx); e.popchk(0x82473bu, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_GameplayModifiers_ProductForUnit
    e.swf(esp + 0x14u, st32(s0));
    goto L_82474f;
L_824741:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x0.u[0]);
L_82474f:;
    s0 = ld(e.srf(esp + 0x14u));
    eax = e.r32(esi + 0x9ecu);
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x9c0u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s1 = 1.0;
    s0 = xdiv<PC>(s1, s0);
    e.wf(eax + 0x50u, st32(s0));
    ecx = e.r32(esi + 0x1018u);
    { e.retslot(esp - 4, 0x824779u); CallRet r = e.call(0x92d730u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x824779u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_UnitController_GetBodyAxisSpeed
    s1 = 0.0;
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_8247b2;
    ecx = e.r32(esi + 0x9ecu);
    eax = ecx;
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = eax, B = (u32)(0xe186ecu); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8247b2;
    edx = e.r32(0xe188a8u);
    s0 = ld(e.rf(0xce38b8u));
    eax = e.r32(edx + 0x19fcu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8247b2u); CallRet r = e.call(0x867790u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8247b2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Effect_UpdateChildren
L_8247b2:;
    x0 = X{{0u, 0u, 0u, 0u}};
L_8247b5:;
    eax = e.r32(esi + 0x538u);
    ecx = e.r32(eax + 0x65cu);
    { u32 A = ecx; u32 R = (u32)(0u - A); cf = A != 0; ecx = R; }
    ecx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = ecx, B = (u32)(0xe17bf8u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_82490b;
    ebx = esi + 0xa00u;
    e.sw32(esp + 0x18u, 0x4u);
    ebp = 0u;
L_8247e1:;
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    eax = e.r32(0xe188a8u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x40u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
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
    e.sw32(esp + 0x70u, x0.u[0]);
    e.sw32(esp + 0x74u, x0.u[0]);
    e.sw32(esp + 0x78u, x0.u[0]);
    e.sw32(esp + 0x7cu, x0.u[0]);
    e.sw32(esp + 0x80u, x1.u[0]);
    edi = e.r32(eax + 0x19ecu);
    eax = e.r32(esi + 0x538u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp;
    e.w32(ecx, ebp);
    eax = e.r32(eax + 0x65cu);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x30u, esp);
    if (zf) goto L_824883;
    e.w32(ecx, eax);
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x824883u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0x824883u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_824883:;
    edx = edi;
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x82488eu); CallRet r = e.call(0x868420u, ecx, A, 4, RET_EAX, edx); e.popchk(0x82488eu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_PointEffect_CreateFromMatrix
    eax = e.r32(eax);
    edi = e.r32(ebx);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x134u, 0x11u);
    if (zf) goto L_8248cb;
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(ebx, eax);
    if (zf) goto L_8248b1;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8248b1u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0x8248b1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_8248b1:;
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8248cb;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8248bfu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0x8248bfu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_8248cb;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x8248cbu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8248cbu, 0); eax = r.eax; edx = r.edx; }   // 
L_8248cb:;
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x134u, 0xffffffffu);
    if (zf) goto L_8248fa;
    edi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8248eau); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0x8248eau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_8248f6;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x8248f6u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8248f6u, 0); eax = r.eax; edx = r.edx; }   // 
L_8248f6:;
    e.sw32(esp + 0x14u, ebp);
L_8248fa:;
    x0 = X{{0u, 0u, 0u, 0u}};
    ebx = (u32)(ebx + 0x4u);
    { u32 A = e.sr32(esp + 0x18u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; e.sw32(esp + 0x18u, R); (void)R; }
    if (!zf) { e.tick(); goto L_8247e1; }
L_82490b:;
    eax = e.r32(esi + 0x538u);
    ecx = e.r32(eax + 0x674u);
    { u32 A = ecx; u32 R = (u32)(0u - A); cf = A != 0; ecx = R; }
    ecx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = ecx, B = (u32)(0xe17bf8u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_824b42;
    edx = e.r32(eax + 0x678u);
    ecx = e.r32(eax + 0x67cu);
    { u32 A = ecx; u32 R = A << 4; ecx = R; }
    ecx = (u32)(ecx + edx);
    { u32 A = edx, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, edx);
    e.sw32(esp + 0x28u, ecx);
    if (zf) goto L_824b42;
    ebp = edx;
    goto L_824953;
L_824950:;
    x0 = X{{0u, 0u, 0u, 0u}};
L_824953:;
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    eax = e.r32(esi + 0x538u);
    edi = e.r32(esi + 0x4a4u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0xa4u, x0.u[0]);
    e.sw32(esp + 0xa8u, x0.u[0]);
    e.sw32(esp + 0xacu, x0.u[0]);
    e.sw32(esp + 0xb0u, x0.u[0]);
    e.sw32(esp + 0xb8u, x0.u[0]);
    e.sw32(esp + 0xbcu, x0.u[0]);
    e.sw32(esp + 0xc0u, x0.u[0]);
    e.sw32(esp + 0xc4u, x0.u[0]);
    e.sw32(esp + 0xccu, x0.u[0]);
    x0 = X{{e.sr32(ebp), 0u, 0u, 0u}};
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0xd4u, x0.u[0]);
    x0 = X{{e.sr32(ebp + 0x4u), 0u, 0u, 0u}};
    edx = esp + 0xa4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0xdcu, x0.u[0]);
    x0 = X{{e.sr32(ebp + 0x8u), 0u, 0u, 0u}};
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0xacu, x1.u[0]);
    e.sw32(esp + 0xc0u, x1.u[0]);
    e.sw32(esp + 0xd4u, x1.u[0]);
    e.sw32(esp + 0xe8u, x1.u[0]);
    e.sw32(esp + 0xe4u, x0.u[0]);
    ecx = esp;
    e.w32(ecx, 0x0u);
    eax = e.r32(eax + 0x674u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, esp);
    if (zf) goto L_824a37;
    e.w32(ecx, eax);
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x824a37u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0x824a37u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_824a37:;
    edx = edi;
    ecx = esp + 0x40u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x824a42u); CallRet r = e.call(0x8687c0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x824a42u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_PointEffect_CreateWithParentMatrix
    eax = e.sr32(esp + 0x2cu);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = eax, B = (u32)(0xe186ecu); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x134u, 0x12u);
    if (zf) goto L_824a6c;
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0xa14u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x824a6cu); CallRet r = e.call(0x74d780u, ecx, A, 1, RET_EAX, edx); e.popchk(0x824a6cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LiveEffectReferences_Append
L_824a6c:;
    eax = e.r32(esi + 0x1018u);
    edi = e.r32(esi + 0x538u);
    e.sw8(esp + 0x1fu, 0x0u);
    e.sw32(esp + 0x14u, 0x0u);
    ebx = eax + 0x9cu;
    edi = (u32)(edi + 0x148u);
L_824a91:;
    { u8 A = e.sr8(esp + 0x1fu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_824afe;
    ebp = 0u;
    ebx = ebx;
L_824aa0:;
    ecx = e.r32(edi + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_824ae4;
    eax = e.r32(edi + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_824ae4;
    edx = ecx;
    eax = e.r32(edx + ebp * 4);
    ecx = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(e.r32(ecx + 0xcu)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_824ac6;
    ebp = (u32)(ebp + 0x1u);
    e.tick(); goto L_824aa0;
L_824ac6:;
    eax = e.r32(esi + 0xa18u);
    edx = esp + 0x20u;
    eax = (u32)(eax + 0xffffffffu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw32(esp + 0x24u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x824adfu); CallRet r = e.call(0x442190u, ecx, A, 1, RET_EAX, edx); e.popchk(0x824adfu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.sw8(esp + 0x1fu, 0x1u);
L_824ae4:;
    eax = e.sr32(esp + 0x14u);
    ebp = e.sr32(esp + 0x18u);
    eax = (u32)(eax + 0x1u);
    edi = (u32)(edi + 0x30u);
    ebx = (u32)(ebx + 0x20u);
    { u32 A = eax, B = (u32)(0x14u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x14u, eax);
    if ((sf!=of)) { e.tick(); goto L_824a91; }
L_824afe:;
    eax = e.sr32(esp + 0x2cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x134u, 0xffffffffu);
    if (zf) goto L_824b31;
    edi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x824b1du); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0x824b1du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_824b29;
    eax = e.r32(edi);
    edx = e.r32(eax);
    ecx = edi;
    { e.retslot(esp - 4, 0x824b29u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x824b29u, 0); eax = r.eax; edx = r.edx; }   // 
L_824b29:;
    e.sw32(esp + 0x2cu, 0x0u);
L_824b31:;
    ebp = (u32)(ebp + 0x10u);
    { u32 A = ebp, B = (u32)(e.sr32(esp + 0x28u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, ebp);
    if (!zf) { e.tick(); goto L_824950; }
L_824b42:;
    ecx = e.sr32(esp + 0x12cu);
    edi = e.sr32(esp); esp += 4;
    ;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xcd3a70 BSP_EntityRegistry_InitializeIdPair: 20 lenh exe, ret 0x0
template <int PC, class E> CallRet l_cd3a70(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca725au; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = 0x1000u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = 0xf89a08u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xcd3a96u); CallRet r = e.call(0x951660u, ecx, A, 2, RET_EAX, edx); e.popchk(0xcd3a96u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_EntityIdTable_Construct
    { u32 V = 0x1000u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1000u; esp -= 4; e.sw32(esp, V); }
    ecx = 0xf89a5cu;
    e.sw32(esp + 0x10u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xcd3ab2u); CallRet r = e.call(0x951660u, ecx, A, 2, RET_EAX, edx); e.popchk(0xcd3ab2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_EntityIdTable_Construct
    { u32 V = 0xcdf500u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xcd3abcu); CallRet r = e.call(0xbf6ff5u, ecx, A, 1, RET_EAX, edx); e.popchk(0xcd3abcu, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.sr32(esp + 0x4u);
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x87bcc0 BSP_UnitInstance_InitHealthAndParts: 232 lenh exe, ret 0x0
template <int PC, class E> CallRet l_87bcc0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc967e6u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { e.retslot(esp - 4, 0x87bce1u); CallRet r = e.call(0x77f0e0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x87bce1u, 0); eax = r.eax; edx = r.edx; }   // BSP_UnitOwnerEntity_ActivateAndRegister
    eax = e.r32(esi + 0x354u);
    x0 = X{{e.r32(eax + 0x4cu), 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(esi + 0x368u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x48u), 0u, 0u, 0u}};
    e.w32(esi + 0x36cu, x0.u[0]);
    e.w32(esi + 0x164u, x1.u[0]);
    e.w32(esi + 0x370u, x0.u[0]);
    e.w8(esi + 0x378u, 0x1u);
    edx = e.r32(eax + 0x1cu);
    ebx = 0u;
    { u32 A = edx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_87bd2d;
    eax = 0u;
    goto L_87bd43;
L_87bd2d:;
    ecx = e.r32(eax + 0x20u);
    ecx = (u32)(ecx - edx);
    eax = 0x2aaaaaabu;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 3); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
L_87bd43:;
    ecx = 0u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ebp = esi + 0x344u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x87bd54u); CallRet r = e.call(0x87b460u, ecx, A, 2, RET_EAX, edx); e.popchk(0x87bd54u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // STL_UnitPartPointerVector_Resize
    e.sw32(esp + 0x10u, ebx);
L_87bd58:;
    ecx = e.r32(ebp + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_87bdc9;
    eax = e.r32(ebp + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_87bdc9;
    edi = e.r32(esi + 0x354u);
    eax = e.r32(edi + 0x1cu);
    edi = (u32)(edi + 0x18u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_87bd95;
    ecx = e.r32(edi + 0x8u);
    ecx = (u32)(ecx - eax);
    eax = 0x2aaaaaabu;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 3); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_87bd9a;
L_87bd95:;
    { e.retslot(esp - 4, 0x87bd9au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x87bd9au, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_87bd9a:;
    edi = e.r32(edi + 0x4u);
    ecx = e.r32(ebp + 0x4u);
    edi = (u32)(edi + e.sr32(esp + 0x10u));
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_87bdb4;
    eax = e.r32(ebp + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_87bdb9;
L_87bdb4:;
    { e.retslot(esp - 4, 0x87bdb9u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x87bdb9u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_87bdb9:;
    eax = e.r32(ebp + 0x4u);
    e.w32(eax + ebx * 4, edi);
    ebx = (u32)(ebx + 0x1u);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) + 0x30u));
    e.tick(); goto L_87bd58;
L_87bdc9:;
    edi = e.r32(esi + 0x3cu);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_87bdf5;
L_87bdd0:;
    edx = e.r32(edi);
    eax = e.r32(edx + 0xb0u);
    ecx = edi;
    { e.retslot(esp - 4, 0x87bddcu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x87bddcu, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_87bde9;
    edi = e.r32(edi + 0x3cu);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_87bdd0; }
    goto L_87bdf5;
L_87bde9:;
    edx = e.r32(edi);
    eax = e.r32(edx + 0xb0u);
    ecx = edi;
    { e.retslot(esp - 4, 0x87bdf5u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x87bdf5u, 0); eax = r.eax; edx = r.edx; }   // 
L_87bdf5:;
    eax = e.r32(esi + 0x354u);
    edi = e.r32(eax + 0x50u);
    ebx = 0u;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_87bf5b;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x5cu);
    { u32 V = 0x1bu; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x87be13u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x87be13u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    { u32 V = 0x1acu; esp -= 4; e.sw32(esp, V); }
    if (zf) goto L_87be5f;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x87be21u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x87be21u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    ebp = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, ebp);
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1cu, ebx);
    if (zf) goto L_87bea2;
    edx = e.r32(esi);
    s0 = ld(e.rf(0xced9e0u));
    ebx = e.r32(edi);
    eax = e.r32(edx + 0x190u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.swf(esp, st32(s0));
    ebx = (u32)(ebx + 0x8u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x87be4du); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x87be4du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = e.r32(ebx);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x87be54u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x87be54u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x87be5du); CallRet r = e.call(0x7135c0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x87be5du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_UnitPartInstance_Construct
    goto L_87bea4;
L_87be5f:;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x87be64u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x87be64u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    ebp = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, ebp);
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1cu, 0x1u);
    if (zf) goto L_87bea2;
    eax = e.r32(esi);
    s0 = 1.0;
    ebx = e.r32(edi);
    edx = e.r32(eax + 0x190u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.swf(esp, st32(s0));
    ebx = (u32)(ebx + 0x8u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x87be90u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x87be90u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(ebx);
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x87be97u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x87be97u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x87bea0u); CallRet r = e.call(0x7135c0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x87bea0u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_UnitPartInstance_Construct
    goto L_87bea4;
L_87bea2:;
    eax = 0u;
L_87bea4:;
    e.w32(esi + 0x360u, eax);
    eax = e.r32(esi + 0xc0u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1cu, 0xffffffffu);
    if (zf) goto L_87bed5;
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_87bed5;
    edi = e.r32(eax + 0x8u);
    ecx = e.r32(edi + 0x58u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x87bed0u); CallRet r = e.call(0x876ec0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x87bed0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_UnitInstance_SetModelGroupState
    edi = e.r32(edi + 0x5cu);
    goto L_87bf07;
L_87bed5:;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x87bedeu); CallRet r = e.call(0x876ec0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x87bedeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_UnitInstance_SetModelGroupState
    eax = e.r32(esi + 0xc0u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = 0x1u;
    if (zf) goto L_87bf07;
    eax = e.r32(eax + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_87bf07;
    { u32 V = 0xd0e130u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x87bf00u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x87bf00u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_87bf07;
    edi = e.r32(eax + 0xcu);
L_87bf07:;
    { u32 A = e.r32(esi + 0x35cu), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_87bf61;
    { u32 A = e.r32(esi + 0x360u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(esi + 0x35cu, edi);
    if (zf) goto L_87bf61;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x5cu);
    { u32 V = 0x6u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x87bf29u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x87bf29u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_87bf3c;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x5cu);
    { u32 V = 0x1bu; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x87bf38u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x87bf38u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_87bf61;
L_87bf3c:;
    ecx = e.r32(esi + 0x360u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x87bf48u); CallRet r = e.call(0x711be0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x87bf48u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ModelInstance_SetNumbering
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp + 0x4u);
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_87bf5b:;
    e.w32(esi + 0x360u, ebx);
L_87bf61:;
    ecx = e.sr32(esp + 0x14u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x8509f0 BSP_Stationary_SEntityInit: 523 lenh exe, ret 0x0
template <int PC, class E> CallRet l_8509f0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc944c4u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0xfcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x30u, ebx);
    { e.retslot(esp - 4, 0x850a1au); CallRet r = e.call(0x923840u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x850a1au, 0); edx = r.edx; eax = r.eax; }   // BSP_Entity_InheritRaceAndActivate_00923840
    x0 = X{{0u, 0u, 0u, 0u}};
    { u32 V = 0x1acu; esp -= 4; e.sw32(esp, V); }
    e.w32(ebx + 0x1a0u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x850a2fu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x850a2fu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x20u, esi);
    edi = 0u;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x114u, edi);
    if (zf) goto L_850a69;
    ecx = e.r32(ebx + 0x178u);
    s0 = ld(e.rf(0xced9e0u));
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x8u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { u32 V = 0x6u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x850a5eu); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); e.popchk(0x850a5eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x850a67u); CallRet r = e.call(0x7135c0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x850a67u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_UnitPartInstance_Construct
    goto L_850a6b;
L_850a69:;
    eax = 0u;
L_850a6b:;
    ebp = e.r32(ebx + 0x3cu);
    e.w32(ebx + 0x19cu, eax);
    eax = e.r32(ebx + 0xc0u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x114u, 0xffffffffu);
    if (zf) goto L_850b03;
    ecx = e.r32(eax + 0x4u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) goto L_850b03;
    esi = e.r32(eax + 0x8u);
    { u32 V = 0xcff648u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x850aa0u); CallRet r = e.call(0x48e9f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x850aa0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Contains
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_850ac2;
    { u32 V = 0xcff648u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x850ab0u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x850ab0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    edi = e.r32(eax + 0xcu);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((zf||sf!=of)) goto L_850ac2;
    eax = e.r32(ebx);
    edx = e.r32(eax + 0x70u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x850ac2u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x850ac2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_850ac2:;
    ecx = e.r32(ebx + 0x19cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_850ad2;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x850ad2u); CallRet r = e.call(0x710bb0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x850ad2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ModelGroups_SelectVisibleGroup
L_850ad2:;
    esi = e.r32(ebx + 0x48u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_850b03;
L_850ae0:;
    eax = e.r32(esi);
    edx = e.r32(eax + 0x5cu);
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x850aebu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x850aebu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_850afc;
    eax = e.r32(esi);
    edx = e.r32(eax + 0x1b4u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x850afcu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x850afcu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_850afc:;
    esi = e.r32(esi + 0x44u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_850ae0; }
L_850b03:;
    eax = e.r32(ebx + 0x19cu);
    eax = e.r32(eax + 0x160u);
    ecx = e.r32(eax + 0xcu);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x38u);
    eax = ebx + 0x74u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x850b1du); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x850b1du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.r32(ebx + 0x19cu);
    ecx = e.r32(0xe188a8u);
    eax = e.r32(eax + 0x160u);
    edx = e.r32(ecx + 0x19ecu);
    eax = e.r32(eax + 0xcu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x850b40u); CallRet r = e.call(0xb6d890u, ecx, A, 1, RET_EAX, edx); e.popchk(0x850b40u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Node_PropagateRootRegistration
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_850b68;
    eax = e.r32(ebx + 0x19cu);
    ecx = e.r32(ebp + 0x3d0u);
    eax = e.r32(eax + 0x160u);
    edx = e.r32(ecx);
    esi = e.r32(eax + 0xcu);
    eax = e.r32(edx + 0x40u);
    { e.retslot(esp - 4, 0x850b60u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x850b60u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x850b68u); CallRet r = e.call(0xb6e680u, ecx, A, 1, RET_EAX, edx); e.popchk(0x850b68u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Node_SetParent
L_850b68:;
    ecx = e.r32(ebx + 0x19cu);
    eax = e.r32(ecx + 0x160u);
    eax = e.r32(eax + 0xcu);
    esi = e.r32(eax + 0x34u);
    e.w32(eax + 0x48u, (u32)(e.r32(eax + 0x48u) | 0x40000000u));
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_850ba3;
    goto L_850b90;
L_850b90:;
    { u32 V = 0x40000000u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x850b9cu); CallRet r = e.call(0x475e60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x850b9cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Node_OrFlagsRecursive
    esi = e.r32(esi + 0x3cu);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_850b90; }
L_850ba3:;
    ebp = e.sr32(esp + 0x30u);
    eax = e.r32(ebp + 0xc0u);
    edi = 0u;
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = 0x2u;
    if (zf) goto L_850c8b;
    eax = e.r32(eax + 0x8u);
    { u32 V = 0xd0be60u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x850bcbu); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x850bcbu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_850c2f;
    edx = e.r32(ebp + 0xc0u);
    ecx = e.r32(edx + 0x8u);
    { u32 V = 0xd0be60u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x850be2u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x850be2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u8 A = e.r8(eax + 0xcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_850c01;
    eax = e.r32(ebp + 0x19cu);
    eax = e.r32(eax + 0x160u);
    eax = e.r32(eax + 0xcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x850bffu); CallRet r = e.call(0x728340u, ecx, A, 1, RET_EAX, edx); e.popchk(0x850bffu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SceneNode_ClearFlagsRecursive
    goto L_850c2f;
L_850c01:;
    ecx = e.r32(ebp + 0x19cu);
    eax = e.r32(ecx + 0x160u);
    eax = e.r32(eax + 0xcu);
    esi = e.r32(eax + 0x34u);
    e.w32(eax + 0x48u, (u32)(e.r32(eax + 0x48u) | ebx));
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_850c2f;
    ebx = ebx;
L_850c20:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x850c28u); CallRet r = e.call(0x475e60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x850c28u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Node_OrFlagsRecursive
    esi = e.r32(esi + 0x3cu);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_850c20; }
L_850c2f:;
    edx = e.r32(ebp + 0xc0u);
    ecx = e.r32(edx + 0x8u);
    { u32 V = 0xd0be4cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x850c42u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x850c42u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_850c8b;
    eax = e.r32(ebp + 0xc0u);
    ecx = e.r32(eax + 0x8u);
    { u32 V = 0xd0be4cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x850c59u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x850c59u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_850c66;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
    goto L_850c6b;
L_850c66:;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
L_850c6b:;
    ecx = e.r32(ebp + 0x19cu);
    edx = ebp + 0x170u;
    e.w32(edx, x0.u[0]);
    eax = e.r32(ecx + 0x160u);
    eax = e.r32(eax + 0xcu);
    ecx = eax;
    { e.retslot(esp - 4, 0x850c8bu); CallRet r = e.call(0x747560u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x850c8bu, 0); eax = r.eax; edx = r.edx; }   // BSP_GeneratedModel_RegisterShadowFactor
L_850c8b:;
    ecx = e.r32(0xe1aea0u);
    { e.retslot(esp - 4, 0x850c96u); CallRet r = e.call(0x740fe0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x850c96u, 0); eax = r.eax; edx = r.edx; }   // BSP_DecalList_RegisterOwner
    e.w32(ebp + 0x168u, eax);
    e.sw32(esp + 0x14u, edi);
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0x1cu, edi);
    { u32 V = 0x1eu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    e.sw32(esp + 0x118u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x850cbeu); CallRet r = e.call(0x747cc0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x850cbeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x44u, x0.u[0]);
    e.sw32(esp + 0x48u, x0.u[0]);
    e.sw32(esp + 0x4cu, x0.u[0]);
    e.sw32(esp + 0x50u, x0.u[0]);
    e.sw32(esp + 0x74u, x0.u[0]);
    e.sw32(esp + 0x64u, x0.u[0]);
    e.sw32(esp + 0x54u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x70u, x0.u[0]);
    e.sw32(esp + 0x6cu, x0.u[0]);
    e.sw32(esp + 0x68u, x0.u[0]);
    e.sw32(esp + 0x60u, x0.u[0]);
    e.sw32(esp + 0x5cu, x0.u[0]);
    e.sw32(esp + 0x58u, x0.u[0]);
    e.sw32(esp + 0x80u, x0.u[0]);
    e.sw32(esp + 0x7cu, x0.u[0]);
    e.sw32(esp + 0x78u, x0.u[0]);
    e.sw32(esp + 0x8cu, x0.u[0]);
    e.sw32(esp + 0x88u, x0.u[0]);
    e.sw32(esp + 0x84u, x0.u[0]);
    e.sw32(esp + 0x98u, x0.u[0]);
    e.sw32(esp + 0x94u, x0.u[0]);
    e.sw32(esp + 0x90u, x0.u[0]);
    e.sw32(esp + 0xa0u, x0.u[0]);
    e.sw32(esp + 0xa4u, x0.u[0]);
    x0 = X{{e.r32(0xce3804u), 0u, 0u, 0u}};
    e.sw32(esp + 0xb8u, edi);
    e.sw32(esp + 0xbcu, edi);
    e.sw32(esp + 0xc0u, edi);
    e.sw8(esp + 0x40u, 0x0u);
    e.sw32(esp + 0x9cu, edi);
    e.sw32(esp + 0xa8u, x0.u[0]);
    e.sw32(esp + 0xacu, x0.u[0]);
    e.sw32(esp + 0xb4u, edi);
    e.sw32(esp + 0xb0u, edi);
    eax = e.r32(ebp + 0x19cu);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x114u, (u8)ebx);
    if (zf) goto L_8511e6;
    eax = e.r32(eax + 0x160u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8511e6;
    edi = e.r32(eax + 0x50u);
    { u32 A = edi, B = (u32)(e.r32(eax + 0x54u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    esi = eax + 0x4cu;
    if ((cf||zf)) goto L_850df0;
    { e.retslot(esp - 4, 0x850df0u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x850df0u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_850df0:;
    ebx = esi;
    e.sw32(esp + 0x20u, ebx);
    e.sw32(esp + 0x24u, edi);
    ebx = ebx;
L_850e00:;
    ecx = ebp;
    { e.retslot(esp - 4, 0x850e07u); CallRet r = e.call(0x84efe0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x850e07u, 0); edx = r.edx; eax = r.eax; }   // BSP_Stationary_GetPartScene_0084efe0
    esi = eax;
    edi = e.r32(esi + 0x54u);
    esi = (u32)(esi + 0x4cu);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_850e19;
    { e.retslot(esp - 4, 0x850e19u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x850e19u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_850e19:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    x0 = X{{0u, 0u, 0u, 0u}};
    if (zf) goto L_850e24;
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_850e2c;
L_850e24:;
    { e.retslot(esp - 4, 0x850e29u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x850e29u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    x0 = X{{0u, 0u, 0u, 0u}};
L_850e2c:;
    esi = e.sr32(esp + 0x24u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_851192;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_850e44;
    { e.retslot(esp - 4, 0x850e41u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x850e41u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    x0 = X{{0u, 0u, 0u, 0u}};
L_850e44:;
    { u32 A = esi, B = (u32)(e.r32(ebx + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_850e51;
    { e.retslot(esp - 4, 0x850e4eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x850e4eu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    x0 = X{{0u, 0u, 0u, 0u}};
L_850e51:;
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    edx = e.sr32(esp + 0x24u);
    ebp = e.r32(edx);
    ebx = 0u;
    eax = esp + 0xc4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    e.sw32(esp + 0xd8u, 0x4u);
    e.sw32(esp + 0xc8u, x0.u[0]);
    e.sw32(esp + 0xccu, x0.u[0]);
    e.sw32(esp + 0xd0u, ebx);
    e.sw32(esp + 0xd4u, ebx);
    e.sw32(esp + 0xdcu, ebx);
    e.sw32(esp + 0x100u, x1.u[0]);
    e.sw32(esp + 0xf0u, x1.u[0]);
    e.sw32(esp + 0xe0u, x1.u[0]);
    e.sw32(esp + 0xfcu, x0.u[0]);
    e.sw32(esp + 0xf8u, x0.u[0]);
    e.sw32(esp + 0xf4u, x0.u[0]);
    e.sw32(esp + 0xecu, x0.u[0]);
    e.sw32(esp + 0xe8u, x0.u[0]);
    e.sw32(esp + 0xe4u, x0.u[0]);
    e.sw32(esp + 0x10cu, x0.u[0]);
    e.sw32(esp + 0x108u, x0.u[0]);
    e.sw32(esp + 0x104u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x850f10u); CallRet r = e.call(0x748150u, ecx, A, 1, RET_EAX, edx); e.popchk(0x850f10u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_DynShapeDescVector48_PushBack
    eax = e.sr32(esp + 0x18u);
    { u32 A = e.sr32(esp + 0x14u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    esi = eax;
    if ((cf||zf)) goto L_850f25;
    { e.retslot(esp - 4, 0x850f21u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x850f21u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x18u);
L_850f25:;
    ecx = esp + 0x10u;
    edi = ecx;
    ecx = esi - 0x48u;
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x2cu, esi);
    if (!(cf||zf)) goto L_850f3c;
    { u32 A = ecx, B = (u32)(e.sr32(esp + 0x14u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_850f41;
L_850f3c:;
    { e.retslot(esp - 4, 0x850f41u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x850f41u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_850f41:;
    esi = (u32)(esi + 0xffffffb8u);
    { u32 A = esi, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_850f4e;
    { e.retslot(esp - 4, 0x850f4eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x850f4eu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_850f4e:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(esi + 0x4u, x0.u[0]);
    eax = e.sr32(esp + 0x18u);
    { u32 A = e.sr32(esp + 0x14u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    esi = eax;
    if ((cf||zf)) goto L_850f70;
    { e.retslot(esp - 4, 0x850f6cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x850f6cu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x18u);
L_850f70:;
    ecx = esp + 0x10u;
    edi = ecx;
    ecx = esi - 0x48u;
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x2cu, esi);
    if (!(cf||zf)) goto L_850f87;
    { u32 A = ecx, B = (u32)(e.sr32(esp + 0x14u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_850f8c;
L_850f87:;
    { e.retslot(esp - 4, 0x850f8cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x850f8cu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_850f8c:;
    esi = (u32)(esi + 0xffffffb8u);
    { u32 A = esi, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_850f99;
    { e.retslot(esp - 4, 0x850f99u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x850f99u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_850f99:;
    ecx = ebp + 0xcu;
    e.w32(esi + 0x14u, ecx);
    eax = e.sr32(esp + 0x18u);
    { u32 A = e.sr32(esp + 0x14u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    esi = eax;
    if ((cf||zf)) goto L_850fb4;
    { e.retslot(esp - 4, 0x850fb0u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x850fb0u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x18u);
L_850fb4:;
    ecx = esp + 0x10u;
    edi = ecx;
    ecx = esi - 0x48u;
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x2cu, esi);
    if (!(cf||zf)) goto L_850fcb;
    { u32 A = ecx, B = (u32)(e.sr32(esp + 0x14u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_850fd0;
L_850fcb:;
    { e.retslot(esp - 4, 0x850fd0u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x850fd0u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_850fd0:;
    esi = (u32)(esi + 0xffffffb8u);
    { u32 A = esi, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_850fdd;
    { e.retslot(esp - 4, 0x850fddu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x850fddu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_850fdd:;
    e.w32(esi + 0x8u, 0x1u);
    eax = e.sr32(esp + 0x18u);
    { u32 A = e.sr32(esp + 0x14u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    esi = eax;
    if ((cf||zf)) goto L_850ff9;
    { e.retslot(esp - 4, 0x850ff5u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x850ff5u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x18u);
L_850ff9:;
    ecx = esp + 0x10u;
    edi = ecx;
    ecx = esi - 0x48u;
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x2cu, esi);
    if (!(cf||zf)) goto L_851010;
    { u32 A = ecx, B = (u32)(e.sr32(esp + 0x14u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_851015;
L_851010:;
    { e.retslot(esp - 4, 0x851015u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x851015u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_851015:;
    esi = (u32)(esi + 0xffffffb8u);
    { u32 A = esi, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_851022;
    { e.retslot(esp - 4, 0x851022u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x851022u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_851022:;
    e.w32(esi + 0xcu, 0xdu);
    x0 = X{{e.r32(ebp + 0x14u), 0u, 0u, 0u}};
    eax = e.sr32(esp + 0x18u);
    { u32 A = e.sr32(esp + 0x14u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x34u, x0.u[0]);
    x0 = X{{e.r32(ebp + 0x18u), 0u, 0u, 0u}};
    e.sw32(esp + 0x38u, x0.u[0]);
    x0 = X{{e.r32(ebp + 0x1cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x3cu, x0.u[0]);
    esi = eax;
    if ((cf||zf)) goto L_85105f;
    { e.retslot(esp - 4, 0x85105bu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x85105bu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x18u);
L_85105f:;
    ecx = esp + 0x10u;
    edi = ecx;
    ecx = esi - 0x48u;
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x2cu, esi);
    if (!(cf||zf)) goto L_851076;
    { u32 A = ecx, B = (u32)(e.sr32(esp + 0x14u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_85107b;
L_851076:;
    { e.retslot(esp - 4, 0x85107bu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x85107bu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_85107b:;
    esi = (u32)(esi + 0xffffffb8u);
    { u32 A = esi, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_851088;
    { e.retslot(esp - 4, 0x851088u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x851088u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_851088:;
    edx = e.sr32(esp + 0x34u);
    eax = e.sr32(esp + 0x38u);
    ecx = e.sr32(esp + 0x3cu);
    e.w32(esi + 0x3cu, edx);
    e.w32(esi + 0x40u, eax);
    e.w32(esi + 0x44u, ecx);
    eax = e.sr32(esp + 0x18u);
    { u32 A = e.sr32(esp + 0x14u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    esi = eax;
    if ((cf||zf)) goto L_8510b2;
    { e.retslot(esp - 4, 0x8510aeu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8510aeu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x18u);
L_8510b2:;
    ecx = esp + 0x10u;
    edi = ecx;
    ecx = esi - 0x48u;
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x2cu, esi);
    if (!(cf||zf)) goto L_8510c9;
    { u32 A = ecx, B = (u32)(e.sr32(esp + 0x14u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_8510ce;
L_8510c9:;
    { e.retslot(esp - 4, 0x8510ceu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8510ceu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_8510ce:;
    ebp = esi - 0x48u;
    { u32 A = ebp, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_8510db;
    { e.retslot(esp - 4, 0x8510dbu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8510dbu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_8510db:;
    eax = e.sr32(esp + 0xc0u);
    { u32 A = e.sr32(esp + 0xbcu), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_85114f;
    eax = eax + eax + 0x2u;
    edx = eax * 4;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0xc4u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x851103u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0x851103u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    esi = eax;
    esp = (u32)(esp + 0x4u);
    eax = 0u;
    { u32 A = e.sr32(esp + 0xbcu), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_851134;
    ecx = esi;
L_851115:;
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_851125;
    edx = e.sr32(esp + 0xb8u);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_851125:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.sr32(esp + 0xbcu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_851115; }
L_851134:;
    eax = e.sr32(esp + 0xb8u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_851148;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x851145u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x851145u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_851148:;
    e.sw32(esp + 0xb8u, esi);
L_85114f:;
    eax = e.sr32(esp + 0xb8u);
    ecx = e.sr32(esp + 0xbcu);
    eax = eax + ecx * 4;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_851166;
    e.w32(eax, ebp);
L_851166:;
    edx = e.sr32(esp + 0x20u);
    eax = e.sr32(esp + 0x24u);
    e.sw32(esp + 0xbcu, (u32)(e.sr32(esp + 0xbcu) + 0x1u));
    { u32 A = eax, B = (u32)(e.r32(edx + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_851180;
    { e.retslot(esp - 4, 0x851180u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x851180u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_851180:;
    e.sw32(esp + 0x24u, (u32)(e.sr32(esp + 0x24u) + 0x8u));
    ebp = e.sr32(esp + 0x30u);
    ebx = e.sr32(esp + 0x20u);
    e.tick(); goto L_850e00;
L_851192:;
    { u32 A = e.sr32(esp + 0xbcu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8511e6;
    { u8 A = e.r8(ebp + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_8511ac;
    ecx = ebp;
    { e.retslot(esp - 4, 0x8511acu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8511acu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_8511ac:;
    eax = ebp + 0xccu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8511bcu); CallRet r = e.call(0xc336c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8511bcu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // 
    ecx = e.r32(0xe188a8u);
    e.sw32(esp + 0x9cu, (u32)(e.sr32(esp + 0x9cu) | 0x1u));
    edx = esp + 0x40u;
    e.sw32(esp + 0xb4u, ebp);
    ecx = e.r32(ecx + 0x18u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8511deu); CallRet r = e.call(0xc5d580u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8511deu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // Dyn_World_CreateBody
    e.w32(ebp + 0x1a8u, eax);
    goto L_8511f0;
L_8511e6:;
    e.w32(ebp + 0x1a8u, 0x0u);
L_8511f0:;
    eax = e.sr32(esp + 0xb8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    if (zf) goto L_851208;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x851205u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x851205u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_851208:;
    eax = e.sr32(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_851219;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x851216u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0x851216u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_851219:;
    ecx = e.sr32(esp + 0xfcu);
    ;
    esp = (u32)(esp + 0x108u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x82cf10 STL_UninitializedCopyVector_0082CF10: 66 lenh exe, ret 0x10
template <int PC, class E> CallRet l_82cf10(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc91c59u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x24u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(ebp + 0x8u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    ecx = 0u;
    e.sw32(ebp - 0x10u, esp);
    e.sw32(ebp - 0x14u, edx);
    e.sw32(ebp - 0x18u, esi);
    e.sw32(ebp - 0x2cu, ecx);
    e.sw32(ebp - 0x28u, ecx);
    e.sw32(ebp - 0x24u, ecx);
    e.sw32(ebp - 0x4u, ecx);
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
L_82cf4c:;
    { u32 A = edi, B = (u32)(e.sr32(ebp - 0x14u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(ebp - 0x4u, (u8)ebx);
    if (zf) goto L_82cfc8;
    e.sw32(ebp - 0x1cu, esi);
    e.sw32(ebp - 0x20u, esi);
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(ebp - 0x4u, 0x2u);
    if (zf) goto L_82cf6f;
    eax = ebp - 0x30u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x82cf6du); CallRet r = e.call(0x7b23c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x82cf6du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = 0u;
L_82cf6f:;
    edx = e.r32(edi + 0x4u);
    eax = e.r32(esi + 0x4u);
    e.w32(esi + 0x4u, edx);
    e.w32(edi + 0x4u, eax);
    edx = e.r32(edi + 0x8u);
    eax = e.r32(esi + 0x8u);
    e.w32(esi + 0x8u, edx);
    e.w32(edi + 0x8u, eax);
    edx = e.r32(edi + 0xcu);
    eax = e.r32(esi + 0xcu);
    e.w32(esi + 0xcu, edx);
    esi = (u32)(esi + 0x10u);
    e.w32(edi + 0xcu, eax);
    e.sw32(ebp + 0x8u, esi);
    edi = (u32)(edi + 0x10u);
    e.tick(); goto L_82cf4c;
L_82cfc8:;
    eax = e.sr32(ebp - 0x2cu);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_82cfd8;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x82cfd5u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0x82cfd5u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_82cfd8:;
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

// 0x931de0 uninit_swap_move_vectors_00931de0: 66 lenh exe, ret 0x10
template <int PC, class E> CallRet l_931de0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca75f9u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x24u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(ebp + 0x8u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    ecx = 0u;
    e.sw32(ebp - 0x10u, esp);
    e.sw32(ebp - 0x14u, edx);
    e.sw32(ebp - 0x18u, esi);
    e.sw32(ebp - 0x2cu, ecx);
    e.sw32(ebp - 0x28u, ecx);
    e.sw32(ebp - 0x24u, ecx);
    e.sw32(ebp - 0x4u, ecx);
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
L_931e1c:;
    { u32 A = edi, B = (u32)(e.sr32(ebp - 0x14u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(ebp - 0x4u, (u8)ebx);
    if (zf) goto L_931e98;
    e.sw32(ebp - 0x1cu, esi);
    e.sw32(ebp - 0x20u, esi);
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(ebp - 0x4u, 0x2u);
    if (zf) goto L_931e3f;
    eax = ebp - 0x30u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x931e3du); CallRet r = e.call(0x930dd0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x931e3du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = 0u;
L_931e3f:;
    edx = e.r32(edi + 0x4u);
    eax = e.r32(esi + 0x4u);
    e.w32(esi + 0x4u, edx);
    e.w32(edi + 0x4u, eax);
    edx = e.r32(edi + 0x8u);
    eax = e.r32(esi + 0x8u);
    e.w32(esi + 0x8u, edx);
    e.w32(edi + 0x8u, eax);
    edx = e.r32(edi + 0xcu);
    eax = e.r32(esi + 0xcu);
    e.w32(esi + 0xcu, edx);
    esi = (u32)(esi + 0x10u);
    e.w32(edi + 0xcu, eax);
    e.sw32(ebp + 0x8u, esi);
    edi = (u32)(edi + 0x10u);
    e.tick(); goto L_931e1c;
L_931e98:;
    eax = e.sr32(ebp - 0x2cu);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_931ea8;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x931ea5u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0x931ea5u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_931ea8:;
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

// 0x7ddfb0 BSP_SingletonF87440_DestructUnwind: 3 lenh exe, ret 0x0
template <int PC, class E> CallRet l_7ddfb0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    e.w32(0xf87440u, 0x0u);
    e.w32(ecx, 0xce3818u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x82ef40 STL_UninitializedFillNIdleRecords_0082EF40: 48 lenh exe, ret 0x10
template <int PC, class E> CallRet l_82ef40(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc91e89u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x10u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(ebp + 0x8u);
    esi = ecx;
    e.sw32(ebp - 0x10u, esp);
    ebx = edx;
    e.sw32(ebp - 0x14u, ecx);
    e.sw32(ebp - 0x18u, esi);
    e.sw32(ebp - 0x4u, 0x0u);
L_82ef75:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    if ((cf||zf)) goto L_82efd7;
    e.sw32(ebp + 0x8u, esi);
    e.sw32(ebp - 0x1cu, esi);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(ebp - 0x4u, 0x1u);
    if (zf) goto L_82efa5;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x82ef8fu); CallRet r = e.call(0x4990b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x82ef8fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // STL_Tree_CopyConstruct_004990B0
    eax = edi + 0xcu;
    ecx = esi + 0xcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(ebp - 0x4u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x82ef9fu); CallRet r = e.call(0x49dec0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x82ef9fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // STL_Tree_CopyConstruct_0049DEC0
    ecx = e.r32(edi + 0x18u);
    e.w32(esi + 0x18u, ecx);
L_82efa5:;
    ebx = (u32)(ebx - 0x1u);
    esi = (u32)(esi + 0x1cu);
    e.sw8(ebp - 0x4u, 0x0u);
    e.sw32(ebp - 0x14u, esi);
    e.tick(); goto L_82ef75;
L_82efd7:;
    ecx = e.sr32(ebp - 0xcu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0xb54f90 BSP_BloomOwner_Initialize_D62150: 455 lenh exe, ret 0x14
template <int PC, class E> CallRet l_b54f90(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc0303u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x14u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0xcu, 0x0u);
    x0 = X{{e.sr32(esp + 0x40u), 0u, 0u, 0u}};
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x34u);
    esi = ecx;
    ecx = edi;
    e.w32(esi + 0x438u, x0.u[0]);
    { e.retslot(esp - 4, 0xb54fcfu); CallRet r = e.call(0xb4cb10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb54fcfu, 0); edx = r.edx; eax = r.eax; }   // BSP_ShadowTextureHolder_GetTexture
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x3cu);
    { e.retslot(esp - 4, 0xb54fd8u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb54fd8u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = edi;
    e.w32(esi + 0x10u, eax);
    { e.retslot(esp - 4, 0xb54fe2u); CallRet r = e.call(0xb4cb10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb54fe2u, 0); edx = r.edx; eax = r.eax; }   // BSP_ShadowTextureHolder_GetTexture
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x40u);
    { e.retslot(esp - 4, 0xb54febu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb54febu, 0); eax = r.eax; edx = r.edx; }   // 
    ebp = esi + 0x18u;
    e.w32(esi + 0x14u, eax);
    edi = ebp;
    ebx = 0x3u;
L_b54ff8:;
    { u32 V = 0x18u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb54fffu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb54fffu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x44u, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, 0x0u);
    if (zf) goto L_b55030;
    ecx = e.sr32(esp + 0x40u);
    edx = e.sr32(esp + 0x3cu);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x48u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xb5502eu); CallRet r = e.call(0xb4e020u, ecx, A, 6, RET_EAX, edx); e.popchk(0xb5502eu, 6); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_RenderTextureSurfaceOwner_Construct_D61EB8
    goto L_b55032;
L_b55030:;
    eax = 0u;
L_b55032:;
    e.w32(edi, eax);
    edi = (u32)(edi + 0x4u);
    { u32 A = ebx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ebx = R; (void)R; }
    e.sw32(esp + 0x2cu, 0xffffffffu);
    if (!zf) { e.tick(); goto L_b54ff8; }
    ecx = e.r32(ebp);
    { e.retslot(esp - 4, 0xb5504cu); CallRet r = e.call(0xb4cb10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb5504cu, 0); edx = r.edx; eax = r.eax; }   // BSP_ShadowTextureHolder_GetTexture
    ecx = e.r32(ebp);
    edi = eax;
    { e.retslot(esp - 4, 0xb55056u); CallRet r = e.call(0xb4cb10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb55056u, 0); edx = r.edx; eax = r.eax; }   // BSP_ShadowTextureHolder_GetTexture
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x3cu);
    { e.retslot(esp - 4, 0xb5505fu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb5505fu, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x44u, eax);
    s0 = (double)(i32)e.sr32(esp + 0x44u);
    if ((sf==of)) goto L_b55071;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_b55071:;
    s0 = xdiv<PC>(e.r64f(0xd7a280u), s0);
    edx = e.r32(edi);
    eax = e.r32(edx + 0x40u);
    ecx = edi;
    e.swf(esp + 0x44u, st32(s0));
    { e.retslot(esp - 4, 0xb55084u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb55084u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x40u, eax);
    s0 = (double)(i32)e.sr32(esp + 0x40u);
    if ((sf==of)) goto L_b55096;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_b55096:;
    s1 = e.r64f(0xd7a280u);
    s2 = s1;
    s0 = xdiv<PC>(s2, s0);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x40u, st32(s1));
    s1 = ld(e.srf(esp + 0x44u));
    e.wf(esi + 0x428u, st32(s1));
    s1 = ld(e.srf(esp + 0x40u));
    e.wf(esi + 0x42cu, st32(s1));
    s1 = (double)(i32)e.r32(esi + 0x10u);
    ecx = e.r32(esi + 0x10u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf==of)) goto L_b550ca;
    s1 = xadd<PC>(s1, ld(e.rf(0xce3978u)));
L_b550ca:;
    s1 = xdiv<PC>(s0, s1);
    edx = e.r32(esi + 0x14u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.swf(esp + 0x44u, st32(s1));
    s1 = (double)(i32)e.r32(esi + 0x14u);
    if ((sf==of)) goto L_b550e0;
    s1 = xadd<PC>(s1, ld(e.rf(0xce3978u)));
L_b550e0:;
    s0 = xdiv<PC>(s0, s1);
    ebx = esi + 0x430u;
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x48u));
    e.wf(ebx, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    e.wf(ebx + 0x4u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb55100u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb55100u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x44u, edi);
    ebp = 0u;
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, 0x1u);
    if (zf) goto L_b55168;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x1cu, ebp);
    e.sw32(esp + 0x20u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5512cu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb5512cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b5514a;
    ecx = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62180u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb55147u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb55147u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b5514a:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0x2u);
    e.sw32(esp + 0x1cu, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb55166u); CallRet r = e.call(0xb4e470u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb55166u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_PostEffect20h_Construct
    goto L_b5516a;
L_b55168:;
    eax = 0u;
L_b5516a:;
    edi = (u32)(edi | 0xffffffffu);
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x24u, eax);
    e.sw32(esp + 0x2cu, edi);
    if (zf) goto L_b5519f;
    ecx = e.sr32(esp + 0x18u);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffffeu));
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b5519f;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb55198u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb55198u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5519fu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5519fu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b5519f:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x1cu, ebp);
    e.sw32(esp + 0x20u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb551b4u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb551b4u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b551d2;
    ecx = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5e40cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb551cfu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb551cfu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b551d2:;
    ecx = e.r32(esi + 0x24u);
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    edx = esi + 0x228u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x38u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb551f0u); CallRet r = e.call(0xb4cba0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb551f0u, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb551f7u); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb551f7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, edi);
    if (zf) goto L_b5521a;
    ecx = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb55213u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb55213u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5521au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5521au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b5521a:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x1cu, ebp);
    e.sw32(esp + 0x20u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5522fu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb5522fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b5524d;
    ecx = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd61facu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5524au); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5524au, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b5524d:;
    ecx = e.r32(esi + 0x24u);
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    edx = esi + 0x328u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x38u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5526bu); CallRet r = e.call(0xb4cba0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5526bu, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb55272u); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb55272u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, edi);
    if (zf) goto L_b55295;
    ecx = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5528eu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5528eu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb55295u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb55295u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b55295:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x1cu, ebp);
    e.sw32(esp + 0x20u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb552aau); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb552aau, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b552c8;
    ecx = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62170u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb552c5u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb552c5u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b552c8:;
    ecx = e.r32(esi + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x38u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb552e0u); CallRet r = e.call(0xb4cba0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb552e0u, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb552e7u); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb552e7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, edi);
    if (zf) goto L_b5530a;
    ecx = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb55303u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb55303u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5530au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5530au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b5530a:;
    ecx = e.sr32(esp + 0x34u);
    { e.retslot(esp - 4, 0xb55313u); CallRet r = e.call(0xb4cb10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb55313u, 0); edx = r.edx; eax = r.eax; }   // BSP_ShadowTextureHolder_GetTexture
    ecx = e.r32(esi + 0x24u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5531du); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb5531du, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb55324u); CallRet r = e.call(0xb189f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb55324u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_SetTextureSlot
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb5532bu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb5532bu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x34u, edi);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, 0x7u);
    if (zf) goto L_b5538e;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x1cu, ebp);
    e.sw32(esp + 0x20u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb55355u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb55355u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b55373;
    ecx = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62164u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb55370u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb55370u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b55373:;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x2u));
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5538cu); CallRet r = e.call(0xb4e470u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5538cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_PostEffect20h_Construct
    goto L_b55390;
L_b5538e:;
    eax = 0u;
L_b55390:;
    edi = (u32)(edi | 0xffffffffu);
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x8u, eax);
    e.sw32(esp + 0x2cu, edi);
    if (zf) goto L_b553c0;
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b553c0;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb553b9u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb553b9u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb553c0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb553c0u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b553c0:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x1cu, ebp);
    e.sw32(esp + 0x20u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb553d5u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb553d5u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b553f3;
    ecx = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5e40cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb553f0u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb553f0u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b553f3:;
    ecx = e.r32(esi + 0x8u);
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    edx = esi + 0x28u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x38u, 0xau);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5540eu); CallRet r = e.call(0xb4cba0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5540eu, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb55415u); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb55415u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, edi);
    if (zf) goto L_b55438;
    ecx = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb55431u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb55431u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb55438u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb55438u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b55438:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x1cu, ebp);
    e.sw32(esp + 0x20u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5544du); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb5544du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b5546b;
    ecx = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd61facu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb55468u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb55468u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b5546b:;
    ecx = e.r32(esi + 0x8u);
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    edx = esi + 0x128u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x38u, 0xbu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb55489u); CallRet r = e.call(0xb4cba0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb55489u, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb55490u); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb55490u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, edi);
    if (zf) goto L_b554b3;
    ecx = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb554acu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb554acu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb554b3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb554b3u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b554b3:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw32(esp + 0x24u, ebp);
    e.sw32(esp + 0x28u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb554c8u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb554c8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b554e6;
    ecx = e.sr32(esp + 0x1cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62170u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb554e3u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb554e3u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b554e6:;
    ecx = e.r32(esi + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esi + 0x428u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x24u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x38u, 0xcu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb55504u); CallRet r = e.call(0xb4cba0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb55504u, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5550bu); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5550bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x20u);
    e.sw32(esp + 0x2cu, edi);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    if (zf) goto L_b55532;
    ecx = e.sr32(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5552bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5552bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb55532u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb55532u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b55532:;
    ecx = e.sr32(esp + 0x14u);
    ;
    esp = (u32)(esp + 0x20u);
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
}

// 0x87bf80 BSP_UnitTickableEntity_SEntityInitSlotA4: 213 lenh exe, ret 0x0
template <int PC, class E> CallRet l_87bf80(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = 0xc96800u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x24u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { e.retslot(esp - 4, 0x87bfa3u); CallRet r = e.call(0x77fad0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x87bfa3u, 0); eax = r.eax; edx = r.edx; }   // BSP_NetEntity_ReadReplicationState
    eax = e.r32(esi + 0xc0u);
    ebx = 0u;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_87c15a;
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x3u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_87c15a;
    esp = (u32)(esp - 0x14u);
    eax = esp;
    e.sw32(esp + 0x28u, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x87bfceu); CallRet r = e.call(0x9238a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x87bfceu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // SEntity_GetSavedEntityLuaData
    ecx = esp + 0x34u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x87bfd7u); CallRet r = e.call(0x4425c0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x87bfd7u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_LuaReader_Construct
    esp = (u32)(esp - 0x8u);
    eax = esp;
    ecx = esp + 0x28u;
    e.sw32(esp + 0x44u, ebx);
    e.sw32(esp + 0x1cu, esp);
    e.w32(eax, ebx);
    e.w32(eax + 0x4u, 0xd0def8u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x87bff6u); CallRet r = e.call(0xbd8e20u, ecx, A, 2, RET_EAX, edx); e.popchk(0x87bff6u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaReader_EnterKey
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x1u);
    e.w32(eax + 0x4u, ebx);
    e.sw32(esp + 0x1cu, esp);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.sw32(esp + 0x24u, esp);
    e.w32(eax, 0x1u);
    ecx = esp + 0x20u;
    e.w32(eax + 0x4u, ecx);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    ecx = esp + 0x38u;
    e.sw32(esp + 0x2cu, esp);
    e.w32(eax, ebx);
    e.w32(eax + 0x4u, 0xd0dee8u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x87c039u); CallRet r = e.call(0xbd68d0u, ecx, A, 6, RET_EAX, edx); e.popchk(0x87c039u, 6); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_LuaReader_ReadFieldOrDefault
    eax = e.sr32(esp + 0x10u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_87c049;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x87c049u); CallRet r = e.call(0x876ec0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x87c049u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_UnitInstance_SetModelGroupState
L_87c049:;
    esp = (u32)(esp - 0x8u);
    eax = esp;
    ecx = esp + 0x28u;
    e.sw32(esp + 0x1cu, esp);
    e.w32(eax, ebx);
    e.w32(eax + 0x4u, 0xcfd7c8u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x87c064u); CallRet r = e.call(0xbd8e20u, ecx, A, 2, RET_EAX, edx); e.popchk(0x87c064u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaReader_EnterKey
    edi = 0u;
    ebp = 0xce6798u;
    goto L_87c070;
L_87c070:;
    ecx = e.r32(esi + 0x348u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_87c127;
    eax = e.r32(esi + 0x34cu);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_87c127;
    esp = (u32)(esp - 0x8u);
    eax = esp;
    ecx = esp + 0x28u;
    e.sw32(esp + 0x1cu, esp);
    e.w32(eax, 0x1u);
    e.w32(eax + 0x4u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x87c0acu); CallRet r = e.call(0xbd5eb0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x87c0acu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaReader_HasKey
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_87c11f;
    ecx = e.r32(esi + 0x348u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_87c0c9;
    eax = e.r32(esi + 0x34cu);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_87c0ce;
L_87c0c9:;
    { e.retslot(esp - 4, 0x87c0ceu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x87c0ceu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_87c0ce:;
    esp = (u32)(esp - 0x8u);
    eax = esp;
    ecx = esp + 0x28u;
    e.sw32(esp + 0x1cu, esp);
    e.w32(eax, 0x1u);
    e.w32(eax + 0x4u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x87c0e9u); CallRet r = e.call(0xbd8e20u, ecx, A, 2, RET_EAX, edx); e.popchk(0x87c0e9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaReader_EnterKey
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.sw32(esp + 0x1cu, esp);
    e.w32(eax, 0x2u);
    edx = esp + 0x20u;
    e.w32(eax + 0x4u, edx);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    ecx = esp + 0x30u;
    e.sw32(esp + 0x24u, esp);
    e.w32(eax, ebx);
    e.w32(eax + 0x4u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x87c116u); CallRet r = e.call(0xbd6830u, ecx, A, 4, RET_EAX, edx); e.popchk(0x87c116u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_LuaReader_ReadField
    ecx = esp + 0x20u;
    { e.retslot(esp - 4, 0x87c11fu); CallRet r = e.call(0xbd7a20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x87c11fu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaReader_LeaveKeyThunk
L_87c11f:;
    edi = (u32)(edi + 0x1u);
    e.tick(); goto L_87c070;
L_87c127:;
    ecx = esp + 0x20u;
    { e.retslot(esp - 4, 0x87c130u); CallRet r = e.call(0xbd7a20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x87c130u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaReader_LeaveKeyThunk
    ecx = esp + 0x20u;
    { e.retslot(esp - 4, 0x87c139u); CallRet r = e.call(0xbd7a20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x87c139u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaReader_LeaveKeyThunk
    e.sw32(esp + 0x20u, 0xce44fcu);
    ecx = esp + 0x24u;
    e.sw32(esp + 0x3cu, 0x1u);
    { e.retslot(esp - 4, 0x87c152u); CallRet r = e.call(0x441210u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x87c152u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObjectVector_Tidy
    e.sw32(esp + 0x3cu, 0xffffffffu);
L_87c15a:;
    eax = e.r32(esi + 0x354u);
    { u32 A = e.r32(eax + 0x68u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_87c24c;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x5cu);
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x87c174u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x87c174u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_87c24c;
    { u32 A = e.r32(esi + 0x3cu), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_87c195;
    ecx = e.r32(esi + 0x3cu);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x5cu);
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x87c18du); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x87c18du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_87c24c;
L_87c195:;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x18u);
    ecx = esi;
    { e.retslot(esp - 4, 0x87c19eu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x87c19eu, 0); eax = r.eax; edx = r.edx; }   // 
    e.sw32(esp + 0x14u, eax);
    eax = e.r32(esi + 0x354u);
    ecx = e.r32(eax + 0x64u);
    ebp = e.r32(ecx);
    eax = (u32)(eax + 0x60u);
    edi = eax;
    e.sw32(esp + 0x1cu, ebp);
    e.sw32(esp + 0x18u, edi);
    ebx = ebx;
L_87c1c0:;
    eax = e.r32(esi + 0x354u);
    ebx = e.r32(eax + 0x64u);
    eax = (u32)(eax + 0x60u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_87c1d4;
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_87c1d9;
L_87c1d4:;
    { e.retslot(esp - 4, 0x87c1d9u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x87c1d9u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_87c1d9:;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_87c24c;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_87c1e6;
    { e.retslot(esp - 4, 0x87c1e6u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x87c1e6u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_87c1e6:;
    { u32 A = ebp, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_87c1f0;
    { e.retslot(esp - 4, 0x87c1f0u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x87c1f0u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_87c1f0:;
    edx = e.r32(ebp + 0x50u);
    s0 = 1.0;
    ecx = e.r32(edx + 0x10u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x8u);
    edi = ebp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x87c208u); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); e.popchk(0x87c208u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ebp = eax;
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x37cu;
    e.sw32(esp + 0x14u, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x87c21eu); CallRet r = e.call(0x87b840u, ecx, A, 1, RET_EAX, edx); e.popchk(0x87c21eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.sr32(esp + 0x14u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(ebp + 0xcu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x87c22bu); CallRet r = e.call(0xb6e680u, ecx, A, 1, RET_EAX, edx); e.popchk(0x87c22bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Node_SetParent
    ecx = e.r32(ebp + 0xcu);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x38u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x87c236u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x87c236u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = esp + 0x18u;
    { e.retslot(esp - 4, 0x87c23fu); CallRet r = e.call(0x8772b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x87c23fu, 0); eax = r.eax; edx = r.edx; }   // STL_DamageableFrameTree_Advance_008772b0
    ebp = e.sr32(esp + 0x1cu);
    edi = e.sr32(esp + 0x18u);
    e.tick(); goto L_87c1c0;
L_87c24c:;
    ecx = e.sr32(esp + 0x34u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x30u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xae5870 BSP_TreeGroup_Initialise: 359 lenh exe, ret 0x8
template <int PC, class E> CallRet l_ae5870(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0;
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcba104u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x6cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    e.sw32(esp + 0xcu, ebx);
    edi = e.sr32(esp + 0x8cu);
    esi = ecx;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xfu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    e.w8(esi + 0x38u, 0x1u);
    e.w32(esi + 0x8u, edi);
    e.sw32(esp + 0x28u, ebx);
    e.sw32(esp + 0x2cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae58b6u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae58b6u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ae58d4;
    ecx = e.sr32(esp + 0x20u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5d57cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae58d1u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae58d1u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ae58d4:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(0xf8d394u);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x38u);
    eax = esp + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x88u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xae58eeu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xae58eeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ebp = eax;
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x90u, ebp);
    e.sw32(esp + 0x84u, 0xffffffffu);
    if (zf) goto L_ae5921;
    ecx = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae591au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae591au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae5921u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae5921u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ae5921:;
    ecx = e.r32(0xf8d394u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x5cu);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae5932u); CallRet r = e.call(edx, ecx, A, 3, RET_EAX, edx); e.popchk(0xae5932u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x1cu, eax);
    edx = e.r32(eax);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae5943u); CallRet r = e.call(eax, ecx, A, 3, RET_EAX, edx); e.popchk(0xae5943u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    ecx = e.sr32(esp + 0x8cu);
    edx = e.r32(ecx);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 A = edi; u32 R = A << 5; edi = R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x24u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae5958u); CallRet r = e.call(eax, ecx, A, 3, RET_EAX, edx); e.popchk(0xae5958u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    ecx = e.r32(esi + 0x1cu);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x14u);
    { e.retslot(esp - 4, 0xae5962u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae5962u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(esi + 0x20u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x24u);
    { e.retslot(esp - 4, 0xae596cu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae596cu, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 A = e.r32(esi + 0x18u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = eax;
    if (!zf) goto L_ae5baa;
    ecx = 0x184u;
    { e.retslot(esp - 4, 0xae5982u); CallRet r = e.call(0xb74eb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae5982u, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeModelPool_AllocateCanonicalSlot
    edi = eax;
    e.sw32(esp + 0x1cu, edi);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x84u, 0x1u);
    if (zf) goto L_ae59c4;
    { u32 V = 0xcf00c0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xae59a5u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xae59a5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ebx = 0x1u;
    ecx = edi;
    e.sw8(esp + 0x88u, 0x2u);
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xae59c2u); CallRet r = e.call(0xb75030u, ecx, A, 1, RET_EAX, edx); e.popchk(0xae59c2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GeneratedModel_Construct
    goto L_ae59c6;
L_ae59c4:;
    eax = 0u;
L_ae59c6:;
    edi = (u32)(edi | 0xffffffffu);
    { u8 A = (u8)ebx, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x18u, eax);
    e.sw32(esp + 0x84u, edi);
    if (zf) goto L_ae59f7;
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ae59f7;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae59f0u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae59f0u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae59f7u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae59f7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ae59f7:;
    eax = e.r32(esi + 0x18u);
    e.w32(eax + 0x138u, (u32)(e.r32(eax + 0x138u) & 0xfffffffcu));
    ecx = e.r32(esi);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x40u);
    { e.retslot(esp - 4, 0xae5a0au); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae5a0au, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(esi + 0x18u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xae5a13u); CallRet r = e.call(0xb6e680u, ecx, A, 1, RET_EAX, edx); e.popchk(0xae5a13u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Node_SetParent
    ecx = e.r32(esi);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x40u);
    { e.retslot(esp - 4, 0xae5a1cu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae5a1cu, 0); eax = r.eax; edx = r.edx; }   // 
    eax = e.r32(eax + 0xa4u);
    ecx = e.r32(esi + 0x18u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xae5a2bu); CallRet r = e.call(0xb6d890u, ecx, A, 1, RET_EAX, edx); e.popchk(0xae5a2bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Node_PropagateRootRegistration
    ecx = 0xbcu;
    { e.retslot(esp - 4, 0xae5a35u); CallRet r = e.call(0xb73b60u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae5a35u, 0); eax = r.eax; edx = r.edx; }   // BSP_MeshObject_AllocationContextEntry
    e.sw32(esp + 0x1cu, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x84u, 0x4u);
    if (zf) goto L_ae5a51;
    ecx = eax;
    { e.retslot(esp - 4, 0xae5a4fu); CallRet r = e.call(0xb73d70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae5a4fu, 0); edx = r.edx; eax = r.eax; }   // BSP_MeshObject_Construct
    goto L_ae5a53;
L_ae5a51:;
    eax = 0u;
L_ae5a53:;
    s0 = ld(e.rf(0xd7a260u));
    ecx = e.r32(esi + 0x18u);
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    e.sw32(esp + 0x8cu, edi);
    e.swf(esp, st32(s0));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x28u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xae5a78u); CallRet r = e.call(0xb75170u, ecx, A, 4, RET_EAX, edx); e.popchk(0xae5a78u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_GeneratedModel_SetGeometry
    eax = e.r32(esi + 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ae5a9a;
    { u32 V = 0xd5d56cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xae5a8du); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xae5a8du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw32(esp + 0x84u, 0x5u);
    goto L_ae5ad8;
L_ae5a9a:;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_ae5aba;
    { u32 V = 0xd5d560u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xae5aadu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xae5aadu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw32(esp + 0x84u, 0x6u);
    goto L_ae5ad8;
L_ae5aba:;
    { u32 A = eax, B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_ae5b0a;
    { u32 V = 0xd5d550u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xae5acdu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xae5acdu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw32(esp + 0x84u, 0x7u);
L_ae5ad8:;
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xae5ae1u); CallRet r = e.call(0x535320u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae5ae1u, 0); eax = r.eax; edx = r.edx; }   // BSP_Material_CreateForEffectName
    ecx = e.sr32(esp + 0x20u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x34u, eax);
    e.sw32(esp + 0x84u, edi);
    if (zf) goto L_ae5b0a;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae5b03u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae5b03u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae5b0au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae5b0au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ae5b0a:;
    ebx = e.sr32(esp + 0x90u);
    ecx = e.r32(0xf8d394u);
    e.sw32(esp + 0x50u, ebp);
    e.sw32(esp + 0x54u, ebx);
    e.sw32(esp + 0x60u, 0x2u);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x40u);
    eax = esp + 0x50u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xae5b33u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xae5b33u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0x24u, eax);
    eax = e.r32(esi + 0x20u);
    e.w32(eax + 0x54u, 0x40000000u);
    eax = e.r32(esi + 0x1cu);
    e.w32(eax + 0x54u, 0x80000000u);
    eax = e.r32(esi + 0x20u);
    ecx = e.r32(esi + 0x28u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae5b58u); CallRet r = e.call(0xb73bb0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae5b58u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Geometry_SetVertexStream
    ecx = e.r32(esi + 0x1cu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae5b66u); CallRet r = e.call(0xb73bb0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae5b66u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Geometry_SetVertexStream
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(eax + 0x8u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xae5b73u); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0xae5b73u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    eax = e.r32(eax + 0x60u);
    ecx = e.r32(esi + 0x28u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xae5b7fu); CallRet r = e.call(0xb73b70u, ecx, A, 1, RET_EAX, edx); e.popchk(0xae5b7fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Geometry_SetIndexStream
    edx = e.r32(esi + 0x4u);
    eax = e.r32(edx + 0x40u);
    { u16 A = e.r16(eax + 0x34u), B = (u16)(0x0u); u16 R = (u16)(A - B); zf = R == 0; sf = ((R >> 15) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 15) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_ae5b9c;
    eax = e.r32(eax + 0x10u);
    ecx = e.r32(esi + 0x34u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae5b9au); CallRet r = e.call(0xb189f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae5b9au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_SetTextureSlot
    goto L_ae5bb1;
L_ae5b9c:;
    ecx = e.r32(esi + 0x34u);
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae5ba8u); CallRet r = e.call(0xb189f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae5ba8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_SetTextureSlot
    goto L_ae5bb1;
L_ae5baa:;
    ebx = e.sr32(esp + 0x90u);
L_ae5bb1:;
    ecx = e.r32(esi);
    eax = e.r32(ecx);
    eax = e.r32(eax + 0xcu);
    edx = esp + 0x64u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xae5bbfu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xae5bbfu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.r32(esi);
    edx = e.r32(ecx);
    x0 = X{{e.sr32(esp + 0x78u), 0u, 0u, 0u}};
    eax = e.r32(edx + 0x40u);
    e.sw32(esp + 0x1cu, x0.u[0]);
    { e.retslot(esp - 4, 0xae5bd4u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae5bd4u, 0); eax = r.eax; edx = r.edx; }   // 
    edi = eax;
    { u8 A = e.r8(edi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp); esp += 4;
    if (!zf) goto L_ae5be4;
    ecx = edi;
    { e.retslot(esp - 4, 0xae5be4u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae5be4u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_ae5be4:;
    ecx = e.r32(esi);
    x0 = X{{e.r32(edi + 0x128u), 0u, 0u, 0u}};
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x40u);
    e.sw32(esp + 0x54u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x6cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x10u, x0.u[0]);
    { e.retslot(esp - 4, 0xae5c07u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae5c07u, 0); eax = r.eax; edx = r.edx; }   // 
    edi = eax;
    { u8 A = e.r8(edi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ae5c16;
    ecx = edi;
    { e.retslot(esp - 4, 0xae5c16u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae5c16u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_ae5c16:;
    ecx = e.r32(esi);
    x0 = X{{e.r32(edi + 0x120u), 0u, 0u, 0u}};
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x40u);
    e.sw32(esp + 0x40u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x68u), 0u, 0u, 0u}};
    e.sw32(esp + 0xcu, x0.u[0]);
    { e.retslot(esp - 4, 0xae5c39u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae5c39u, 0); eax = r.eax; edx = r.edx; }   // 
    edi = eax;
    { u8 A = e.r8(edi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ae5c48;
    ecx = edi;
    { e.retslot(esp - 4, 0xae5c48u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae5c48u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_ae5c48:;
    ecx = e.r32(esi);
    x0 = X{{e.r32(edi + 0x128u), 0u, 0u, 0u}};
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x40u);
    e.sw32(esp + 0x3cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x60u), 0u, 0u, 0u}};
    e.sw32(esp + 0x8cu, x0.u[0]);
    { e.retslot(esp - 4, 0xae5c6eu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae5c6eu, 0); eax = r.eax; edx = r.edx; }   // 
    edi = eax;
    { u8 A = e.r8(edi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ae5c7d;
    ecx = edi;
    { e.retslot(esp - 4, 0xae5c7du); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae5c7du, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_ae5c7d:;
    s0 = ld(e.rf(edi + 0x120u));
    { u32 V = 0x58u; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x90u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x2cu)));
    e.swf(esp + 0x90u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x40u)));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x44u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x58u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x90u));
    e.swf(esp + 0x50u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp + 0x54u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp + 0x58u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.swf(esp + 0x5cu, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xae5ce7u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xae5ce7u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x8cu, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x80u, 0x8u);
    if (zf) goto L_ae5d16;
    edx = e.sr32(esp + 0x88u);
    ecx = esp + 0x4cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae5d14u); CallRet r = e.call(0xae5550u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae5d14u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_FoliageQuadNode_Read
    goto L_ae5d18;
L_ae5d16:;
    eax = 0u;
L_ae5d18:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x80u, 0xffffffffu);
    e.w32(esi + 0x10u, eax);
    if (zf) goto L_ae5d40;
    eax = ebx + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xae5d34u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xae5d34u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ae5d40;
    edx = e.r32(ebx);
    eax = e.r32(edx);
    ecx = ebx;
    { e.retslot(esp - 4, 0xae5d40u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae5d40u, 0); eax = r.eax; edx = r.edx; }   // 
L_ae5d40:;
    ecx = e.sr32(esp + 0x78u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x78u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x74f490 BSP_LeakManager_Init: 340 lenh exe, ret 0x8
template <int PC, class E> CallRet l_74f490(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x14u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { e.retslot(esp - 4, 0x74f49bu); CallRet r = e.call(0x424c40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x74f49bu, 0); eax = r.eax; edx = r.edx; }   // BSP_GameSettings_GetSingleton
    s0 = ld(e.rf(eax + 0x40cu));
    s0 = std::sqrt(s0);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s0 = e.x87crt(0xbfa910u, s0);   // _CIlog: ST0 -> ST0 (L 12/12)
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = e.r64f(0xd7a308u);
    s0 = e.x87crt(0xbfa910u, s0);   // _CIlog: ST0 -> ST0 (L 12/12)
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    ecx = e.sr32(esp + 0x1cu);
    s0 = xdiv<PC>(ld(e.srf(esp + 0x10u)), s0);
    e.w32(esi + 0x10u, ecx);
    e.w32(esi + 0x14u, 0x6u);
    eax = e.r32(ecx + 0x538u);
    e.wf(0xe1aeccu, st32(s0));
    s0 = ld(e.rf(eax + 0xa0u));
    s0 = xdiv<PC>(s0, e.r64f(0xd7a2b0u));
    e.wf(esi + 0x4u, st32(s0));
    { e.retslot(esp - 4, 0x74f504u); CallRet r = e.call(0x80e490u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x74f504u, 0); edx = r.edx; eax = r.eax; }   // BSP_UnitInstance_GetPartsObject
    ecx = eax;
    { e.retslot(esp - 4, 0x74f50bu); CallRet r = e.call(0x92beb0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x74f50bu, 0); edx = r.edx; s0 = r.st0; }   // 
    s0 = xdiv<PC>(s0, e.r64f(0xce3dc0u));
    ecx = e.r32(esi + 0x10u);
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    e.wf(esi + 0xcu, st32(s0));
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x5cu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x74f520u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x74f520u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_74f55f;
    ecx = e.r32(esi + 0x10u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x5cu);
    { u32 V = 0xcu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x74f530u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x74f530u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_74f54f;
    ecx = e.r32(esi + 0x10u);
    edx = e.r32(ecx + 0x538u);
    s0 = ld(e.rf(edx + 0xb0u));
    s1 = e.r64f(0xce3840u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_74f55f;
L_74f54f:;
    { e.retslot(esp - 4, 0x74f554u); CallRet r = e.call(0x424c40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x74f554u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameSettings_GetSingleton
    s0 = ld(e.rf(eax + 0x400u));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0xcu)));
    goto L_74f573;
L_74f55f:;
    { e.retslot(esp - 4, 0x74f564u); CallRet r = e.call(0x424c40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x74f564u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameSettings_GetSingleton
    s0 = ld(e.rf(eax + 0x400u));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0xcu)));
    s0 = xmul<PC>(s0, e.r64f(0xd7a2b0u));
L_74f573:;
    eax = e.r32(esi + 0x14u);
    e.wf(esi + 0x8u, st32(s0));
    ecx = 0u;
    edx = 0x4u;
    { u64 P = (u64)eax * (u32)(edx); eax = (u32)P; edx = (u32)(P >> 32); cf = of = edx != 0; }
    ecx = (ecx & 0xFFFFFF00u) | (u8)((of) ? 1 : 0);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 A = ecx; u32 R = (u32)(0u - A); ecx = R; }
    ecx = (u32)(ecx | eax);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x74f592u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0x74f592u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    e.w32(esi + 0x1cu, eax);
    eax = e.r32(esi + 0x14u);
    ecx = 0u;
    edx = 0x4u;
    { u64 P = (u64)eax * (u32)(edx); eax = (u32)P; edx = (u32)(P >> 32); cf = of = edx != 0; }
    ecx = (ecx & 0xFFFFFF00u) | (u8)((of) ? 1 : 0);
    { u32 A = ecx; u32 R = (u32)(0u - A); ecx = R; }
    ecx = (u32)(ecx | eax);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x74f5aeu); CallRet r = e.call(0xbf55beu, ecx, A, 2, RET_EAX, edx); e.popchk(0x74f5aeu, 0); eax = r.eax; edx = r.edx; }   // operator_new
    e.w32(esi + 0x18u, eax);
    eax = e.r32(esi + 0x14u);
    ecx = 0u;
    edx = 0xcu;
    { u64 P = (u64)eax * (u32)(edx); eax = (u32)P; edx = (u32)(P >> 32); cf = of = edx != 0; }
    ecx = (ecx & 0xFFFFFF00u) | (u8)((of) ? 1 : 0);
    { u32 A = ecx; u32 R = (u32)(0u - A); ecx = R; }
    ecx = (u32)(ecx | eax);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x74f5cau); CallRet r = e.call(0xbf55beu, ecx, A, 3, RET_EAX, edx); e.popchk(0x74f5cau, 0); eax = r.eax; edx = r.edx; }   // operator_new
    ecx = e.r32(esi + 0x1cu);
    e.w32(esi + 0x20u, eax);
    eax = e.r32(esi + 0x14u);
    edi = eax;
    eax = (u32)(eax + eax);
    eax = (u32)(eax + eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 A = edi; u32 R = (u32)((i32)A >> 1); edi = R; }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x74f5e5u); CallRet r = e.call(0xbf79f0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x74f5e5u, 0); eax = r.eax; edx = r.edx; }   // _memset
    edx = e.r32(esi + 0x14u);
    eax = e.r32(esi + 0x18u);
    edx = (u32)(edx + edx);
    edx = (u32)(edx + edx);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x74f5f7u); CallRet r = e.call(0xbf79f0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x74f5f7u, 0); eax = r.eax; edx = r.edx; }   // _memset
    s0 = e.r64f(0xd7a280u);
    x0 = X{{0u, 0u, 0u, 0u}};
    esp = (u32)(esp + 0x24u);
    edx = (u32)(edx | 0xffffffffu);
    e.sw32(esp + 0x20u, edx);
L_74f60a:;
    ecx = 0u;
    { u32 A = edi, B = (u32)(0x4u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x10u, ecx);
    if ((sf!=of)) goto L_74f7f7;
    eax = edi - 0x1u;
    x1.u[0] = bitsf((float)(i32)(eax));
    eax = ebx + ebx * 2;
    eax = (u32)(eax + eax);
    e.sw32(esp + 0x14u, x1.u[0]);
    s1 = ld(e.srf(esp + 0x14u));
    x1.u[0] = bitsf((float)(i32)(edx));
    ebp = edi - 0x4u;
    eax = (u32)(eax + eax);
    e.sw32(esp + 0x18u, x1.u[0]);
    s2 = ld(e.srf(esp + 0x18u));
    edx = 0x2u;
    { u32 A = ebp; u32 R = A >> 2; ebp = R; }
    e.sw32(esp + 0x1cu, edx);
    ebx = ebx + ebp * 4 + 0x4u;
L_74f652:;
    ebp = e.r32(esi + 0x10u);
    ebp = e.r32(ebp + 0x538u);
    s3 = ld(e.rf(ebp + 0xa0u));
    ebp = e.r32(esi + 0x20u);
    e.swf(esp + 0x28u, st32(s3));
    s3 = ld(e.srf(esp + 0x28u));
    s4 = s3;
    s4 = xdiv<PC>(s4, s1);
    s4 = xmul<PC>(s4, (double)(i32)e.sr32(esp + 0x10u));
    { double T = s4; s4 = s3; s3 = T; }
    s4 = xmul<PC>(s4, s0);
    s3 = xsub<PC>(s3, s4);
    e.swf(esp + 0x28u, st32(s3));
    s3 = ld(e.srf(esp + 0x28u));
    e.wf(eax + ebp + 0x8u, st32(s3));
    ebp = e.r32(esi + 0x10u);
    ebp = e.r32(ebp + 0x538u);
    s3 = ld(e.rf(ebp + 0xa4u));
    ebp = e.r32(esi + 0x20u);
    s3 = xmul<PC>(s3, s2);
    e.swf(esp + 0x28u, st32(s3));
    s3 = ld(e.srf(esp + 0x28u));
    e.wf(eax + ebp, st32(s3));
    ebp = e.r32(esi + 0x20u);
    e.w32(eax + ebp + 0x4u, x0.u[0]);
    ebp = e.r32(esi + 0x10u);
    ebp = e.r32(ebp + 0x538u);
    s3 = ld(e.rf(ebp + 0xa0u));
    ebp = edx - 0x1u;
    e.swf(esp + 0x28u, st32(s3));
    s3 = ld(e.srf(esp + 0x28u));
    e.sw32(esp + 0x28u, ebp);
    s4 = s3;
    ebp = e.r32(esi + 0x20u);
    s4 = xdiv<PC>(s4, s1);
    s4 = xmul<PC>(s4, (double)(i32)e.sr32(esp + 0x28u));
    { double T = s4; s4 = s3; s3 = T; }
    s4 = xmul<PC>(s4, s0);
    s3 = xsub<PC>(s3, s4);
    e.swf(esp + 0x28u, st32(s3));
    s3 = ld(e.srf(esp + 0x28u));
    e.wf(eax + ebp + 0x14u, st32(s3));
    ebp = e.r32(esi + 0x10u);
    ebp = e.r32(ebp + 0x538u);
    s3 = ld(e.rf(ebp + 0xa4u));
    ebp = e.r32(esi + 0x20u);
    s3 = xmul<PC>(s3, s2);
    e.swf(esp + 0x28u, st32(s3));
    s3 = ld(e.srf(esp + 0x28u));
    e.wf(eax + ebp + 0xcu, st32(s3));
    ebp = e.r32(esi + 0x20u);
    e.w32(eax + ebp + 0x10u, x0.u[0]);
    ebp = e.r32(esi + 0x10u);
    ebp = e.r32(ebp + 0x538u);
    s3 = ld(e.rf(ebp + 0xa0u));
    ebp = e.r32(esi + 0x20u);
    e.swf(esp + 0x28u, st32(s3));
    s3 = ld(e.srf(esp + 0x28u));
    s4 = s3;
    s4 = xdiv<PC>(s4, s1);
    s4 = xmul<PC>(s4, (double)(i32)e.sr32(esp + 0x1cu));
    { double T = s4; s4 = s3; s3 = T; }
    s4 = xmul<PC>(s4, s0);
    s3 = xsub<PC>(s3, s4);
    e.swf(esp + 0x28u, st32(s3));
    s3 = ld(e.srf(esp + 0x28u));
    e.wf(eax + ebp + 0x20u, st32(s3));
    ebp = e.r32(esi + 0x10u);
    ebp = e.r32(ebp + 0x538u);
    s3 = ld(e.rf(ebp + 0xa4u));
    ebp = e.r32(esi + 0x20u);
    s3 = xmul<PC>(s3, s2);
    e.swf(esp + 0x28u, st32(s3));
    s3 = ld(e.srf(esp + 0x28u));
    e.wf(eax + ebp + 0x18u, st32(s3));
    ebp = e.r32(esi + 0x20u);
    e.w32(eax + ebp + 0x1cu, x0.u[0]);
    ebp = e.r32(esi + 0x10u);
    ebp = e.r32(ebp + 0x538u);
    s3 = ld(e.rf(ebp + 0xa0u));
    e.swf(esp + 0x28u, st32(s3));
    s3 = ld(e.srf(esp + 0x28u));
    ebp = edx + 0x1u;
    s4 = s3;
    e.sw32(esp + 0x28u, ebp);
    s4 = xdiv<PC>(s4, s1);
    ebp = e.r32(esi + 0x20u);
    ecx = (u32)(ecx + 0x4u);
    edx = (u32)(edx + 0x4u);
    eax = (u32)(eax + 0x30u);
    e.sw32(esp + 0x10u, ecx);
    e.sw32(esp + 0x1cu, edx);
    s4 = xmul<PC>(s4, (double)(i32)e.sr32(esp + 0x28u));
    { double T = s4; s4 = s3; s3 = T; }
    s4 = xmul<PC>(s4, s0);
    s3 = xsub<PC>(s3, s4);
    e.swf(esp + 0x28u, st32(s3));
    s3 = ld(e.srf(esp + 0x28u));
    e.wf(eax + ebp - 0x4u, st32(s3));
    ebp = e.r32(esi + 0x10u);
    ebp = e.r32(ebp + 0x538u);
    s3 = ld(e.rf(ebp + 0xa4u));
    ebp = e.r32(esi + 0x20u);
    s3 = xmul<PC>(s3, s2);
    e.swf(esp + 0x28u, st32(s3));
    s3 = ld(e.srf(esp + 0x28u));
    e.wf(eax + ebp - 0xcu, st32(s3));
    ebp = e.r32(esi + 0x20u);
    e.w32(eax + ebp - 0x8u, x0.u[0]);
    ebp = edi - 0x3u;
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_74f652; }
    edx = e.sr32(esp + 0x20u);
    s1 = s2;
L_74f7f7:;
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_74f89a;
    eax = edi - 0x1u;
    x1.u[0] = bitsf((float)(i32)(eax));
    eax = ebx + ebx * 2;
    e.sw32(esp + 0x14u, x1.u[0]);
    s1 = ld(e.srf(esp + 0x14u));
    eax = (u32)(eax + eax);
    ebp = edi;
    x1.u[0] = bitsf((float)(i32)(edx));
    e.sw32(esp + 0x18u, x1.u[0]);
    s2 = ld(e.srf(esp + 0x18u));
    ebp = (u32)(ebp - ecx);
    eax = (u32)(eax + eax);
    ebx = (u32)(ebx + ebp);
L_74f82b:;
    ebp = e.r32(esi + 0x10u);
    ebp = e.r32(ebp + 0x538u);
    s3 = ld(e.rf(ebp + 0xa0u));
    ebp = e.r32(esi + 0x20u);
    e.swf(esp + 0x28u, st32(s3));
    ecx = (u32)(ecx + 0x1u);
    s3 = ld(e.srf(esp + 0x28u));
    eax = (u32)(eax + 0xcu);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    s4 = s3;
    s4 = xdiv<PC>(s4, s1);
    s4 = xmul<PC>(s4, (double)(i32)e.sr32(esp + 0x10u));
    e.sw32(esp + 0x10u, ecx);
    { double T = s4; s4 = s3; s3 = T; }
    s4 = xmul<PC>(s4, s0);
    s3 = xsub<PC>(s3, s4);
    e.swf(esp + 0x28u, st32(s3));
    s3 = ld(e.srf(esp + 0x28u));
    e.wf(eax + ebp - 0x4u, st32(s3));
    ebp = e.r32(esi + 0x10u);
    ebp = e.r32(ebp + 0x538u);
    s3 = ld(e.rf(ebp + 0xa4u));
    ebp = e.r32(esi + 0x20u);
    s3 = xmul<PC>(s3, s2);
    e.swf(esp + 0x28u, st32(s3));
    s3 = ld(e.srf(esp + 0x28u));
    e.wf(eax + ebp - 0xcu, st32(s3));
    ebp = e.r32(esi + 0x20u);
    e.w32(eax + ebp - 0x8u, x0.u[0]);
    if ((sf!=of)) { e.tick(); goto L_74f82b; }
    s1 = s2;
L_74f89a:;
    edx = (u32)(edx + 0x2u);
    { u32 A = edx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x20u, edx);
    if ((zf||sf!=of)) { e.tick(); goto L_74f60a; }
    ecx = e.r32(esi + 0x10u);
    eax = e.r32(ecx + 0x538u);
    x1 = X{{e.r32(eax + 0x54cu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    edi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    if (!(cf||zf)) goto L_74f8dc;
    { float A = fbits(x0.u[0]), B = fbits(e.r32(eax + 0x550u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_74f8dc;
    e.w32(esi + 0x38u, x1.u[0]);
    s0 = ld(e.rf(eax + 0x550u));
    e.wf(esi + 0x3cu, st32(s0));
L_74f8dc:;
    { e.retslot(esp - 4, 0x74f8e1u); CallRet r = e.call(0x424c40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x74f8e1u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameSettings_GetSingleton
    s0 = ld(e.rf(eax + 0x404u));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0xcu)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    s0 = xadd<PC>(s0, s0);
    s0 = xdiv<PC>(s0, ld(e.rf(esi + 0x3cu)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.wf(esi + 0x34u, st32(s0));
    s0 = xdiv<PC>(s0, ld(e.rf(esi + 0x38u)));
    e.wf(esi + 0x30u, st32(s0));
    s0 = ld(e.rf(esi + 0x34u));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(esi + 0x8u));
    s1 = ld(e.srf(esp + 0x1cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_74f927;
    x0 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    e.w32(esi + 0x8u, x0.u[0]);
L_74f927:;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x799fd0 BSP_KeyframeEventNoEntity_Destruct: 30 lenh exe, ret 0x0
template <int PC, class E> CallRet l_799fd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc8ae78u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.sw32(esp + 0x4u, esi);
    ecx = esi + 0x10u;
    e.sw32(esp + 0x10u, 0x0u);
    { e.retslot(esp - 4, 0x799ffdu); CallRet r = e.call(0x42bca0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x799ffdu, 0); eax = r.eax; edx = r.edx; }   // BSP_TargetObserver_Destruct
    e.w32(esi, 0xd046acu);
    eax = e.r32(esi + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, 0xffffffffu);
    if (zf) goto L_79a028;
    esi = e.r32(esi + 0x4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x79a021u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x79a021u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x79a028u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x79a028u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_79a028:;
    ecx = e.sr32(esp + 0x8u);
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xc4ce60 BSP_DynSap_InitializeEndpoint_00C4CE60: 66 lenh exe, ret 0x8
template <int PC, class E> CallRet l_c4ce60(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc8245u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.sr32(esp + 0x14u);
    ;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x18u);
    e.w32(esi, ecx);
    e.w8(esi + 0x1cu, (u8)edx);
    ecx = e.r32(eax);
    e.w32(esi + 0x4u, ecx);
    edx = e.r32(eax + 0x4u);
    e.w32(esi + 0x8u, edx);
    ecx = e.r32(eax + 0x8u);
    e.w32(esi + 0xcu, ecx);
    edx = e.r32(eax + 0xcu);
    e.w32(esi + 0x10u, edx);
    ecx = e.r32(eax + 0x10u);
    e.w32(esi + 0x14u, ecx);
    edx = e.r32(eax + 0x14u);
    ebx = 0u;
    e.w32(esi + 0x18u, edx);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x30u, ebx);
    e.w32(esi + 0x34u, ebx);
    e.w32(esi + 0x38u, ebx);
    eax = 0xau;
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.sw32(esp + 0x14u, ebx);
    if (!cf) goto L_c4cf02;
    { u32 V = 0x28u; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x38u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4cecau); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xc4cecau, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    esp = (u32)(esp + 0x4u);
    eax = 0u;
    { u32 A = e.r32(esi + 0x34u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_c4ceef;
    ecx = edi;
L_c4ced8:;
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c4cee4;
    edx = e.r32(esi + 0x30u);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_c4cee4:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x34u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_c4ced8; }
L_c4ceef:;
    eax = e.r32(esi + 0x30u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c4ceff;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4cefcu); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc4cefcu, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_c4ceff:;
    e.w32(esi + 0x30u, edi);
L_c4cf02:;
    ecx = e.sr32(esp + 0xcu);
    e.w8(esi + 0x2cu, (u8)ebx);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x839fd0 STL_UninitializedFillNSettingsKeyedStrings_00839FD0: 68 lenh exe, ret 0x10
template <int PC, class E> CallRet l_839fd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc92901u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x18u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    e.sw32(ebp - 0x10u, esp);
    e.sw32(ebp - 0x14u, edx);
    e.sw32(ebp - 0x18u, ecx);
    e.sw32(ebp - 0x1cu, edi);
    e.sw32(ebp - 0x4u, 0x0u);
L_83a003:;
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    if ((cf||zf)) goto L_83a0a8;
    e.sw32(ebp - 0x20u, edi);
    e.sw32(ebp - 0x24u, edi);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(ebp - 0x4u, 0x1u);
    if (zf) goto L_83a06a;
    eax = e.sr32(ebp + 0x8u);
    ecx = e.r32(eax);
    esi = edi + 0x4u;
    ebx = eax + 0x4u;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(edi, ecx);
    e.w32(esi, 0x0u);
    e.w32(esi + 0x4u, 0x0u);
    if (zf) goto L_83a05e;
    eax = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x83a043u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x83a043u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_83a05b;
    eax = e.r32(esi);
    edx = e.r32(ebx + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(esi + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x83a058u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x83a058u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_83a05b:;
    eax = e.sr32(ebp + 0x8u);
L_83a05e:;
    s0 = ld(e.rf(eax + 0xcu));
    e.wf(edi + 0xcu, st32(s0));
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax + 0x10u));
    e.w8(edi + 0x10u, (u8)ecx);
L_83a06a:;
    edx = e.sr32(ebp - 0x14u);
    edx = (u32)(edx - 0x1u);
    edi = (u32)(edi + 0x14u);
    e.sw8(ebp - 0x4u, 0x0u);
    e.sw32(ebp - 0x14u, edx);
    e.sw32(ebp - 0x18u, edi);
    e.tick(); goto L_83a003;
L_83a0a8:;
    ecx = e.sr32(ebp - 0xcu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0xb4f560 BSP_DistortionOwner_Initialize_D61F1C: 826 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b4f560(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0;
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbfd95u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x1cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x6fu; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x8u, 0x0u);
    esi = ecx;
    ecx = e.r32(0xf8d394u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0xf8u);
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x16u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb4f59bu); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); e.popchk(0xb4f59bu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b4f5ab;
    e.w32(esi + 0x264u, 0x6fu);
    goto L_b4f5d5;
L_b4f5ab:;
    ecx = e.r32(0xf8d394u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0xf8u);
    { u32 V = 0x72u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x16u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb4f5c3u); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); e.popchk(0xb4f5c3u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b4ffb4;
    e.w32(esi + 0x264u, 0x72u);
L_b4f5d5:;
    ecx = e.r32(0xf8d394u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0xf8u);
    { u32 V = 0x70u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x16u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb4f5edu); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); e.popchk(0xb4f5edu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b4ffb4;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x268u, 0x70u);
    ecx = e.r32(0xf8d394u);
    { u32 V = 0x70u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4f60fu); CallRet r = e.call(0xb20160u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4f60fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Renderer_CheckPostBlendRenderTarget
    e.w8(esi + 0x260u, (u8)eax);
    eax = e.sr32(esp + 0x3cu);
    ecx = eax;
    ecx = (u32)(ecx & 0x7u);
    eax = (u32)(eax - ecx);
    e.sw32(esp + 0x3cu, eax);
    eax = e.sr32(esp + 0x40u);
    edx = eax;
    edx = (u32)(edx & 0x7u);
    eax = (u32)(eax - edx);
    edi = esi + 0x10u;
    e.sw32(esp + 0x40u, eax);
    ebp = edi;
    ebx = 0x2u;
    ecx = ecx;
L_b4f640:;
    { u32 V = 0x18u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4f647u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4f647u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x1cu, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, 0x0u);
    if (zf) goto L_b4f67a;
    ecx = e.r32(esi + 0x264u);
    edx = e.sr32(esp + 0x40u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x4cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xb4f678u); CallRet r = e.call(0xb4e020u, ecx, A, 6, RET_EAX, edx); e.popchk(0xb4f678u, 6); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_RenderTextureSurfaceOwner_Construct_D61EB8
    goto L_b4f67c;
L_b4f67a:;
    eax = 0u;
L_b4f67c:;
    e.w32(ebp, eax);
    ebp = (u32)(ebp + 0x4u);
    { u32 A = ebx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ebx = R; (void)R; }
    e.sw32(esp + 0x34u, 0xffffffffu);
    if (!zf) { e.tick(); goto L_b4f640; }
    { u32 V = 0x18u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4f696u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4f696u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x1cu, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, 0x1u);
    if (zf) goto L_b4f6c6;
    edx = e.r32(esi + 0x268u);
    ecx = e.sr32(esp + 0x40u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(esp + 0x4cu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xb4f6c4u); CallRet r = e.call(0xb4e020u, ecx, A, 6, RET_EAX, edx); e.popchk(0xb4f6c4u, 6); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_RenderTextureSurfaceOwner_Construct_D61EB8
    goto L_b4f6c8;
L_b4f6c6:;
    eax = 0u;
L_b4f6c8:;
    ecx = e.r32(edi);
    e.sw32(esp + 0x34u, 0xffffffffu);
    e.w32(esi + 0x18u, eax);
    { e.retslot(esp - 4, 0xb4f6dau); CallRet r = e.call(0xb4cb10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4f6dau, 0); edx = r.edx; eax = r.eax; }   // BSP_ShadowTextureHolder_GetTexture
    ecx = e.r32(edi);
    ebp = eax;
    { e.retslot(esp - 4, 0xb4f6e3u); CallRet r = e.call(0xb4cb10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4f6e3u, 0); edx = r.edx; eax = r.eax; }   // BSP_ShadowTextureHolder_GetTexture
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x3cu);
    { e.retslot(esp - 4, 0xb4f6ecu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4f6ecu, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x1cu, eax);
    s0 = (double)(i32)e.sr32(esp + 0x1cu);
    if ((sf==of)) goto L_b4f6fe;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_b4f6fe:;
    s0 = xdiv<PC>(e.r64f(0xd7a280u), s0);
    edx = e.r32(ebp);
    eax = e.r32(edx + 0x40u);
    ecx = ebp;
    e.swf(esp + 0x14u, st32(s0));
    { e.retslot(esp - 4, 0xb4f712u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4f712u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x1cu, eax);
    s0 = (double)(i32)e.sr32(esp + 0x1cu);
    if ((sf==of)) goto L_b4f724;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_b4f724:;
    s0 = xdiv<PC>(e.r64f(0xd7a280u), s0);
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.wf(esi + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.wf(esi + 0x28u, st32(s0));
    ecx = e.r32(edi);
    { e.retslot(esp - 4, 0xb4f743u); CallRet r = e.call(0xb4cb10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4f743u, 0); edx = r.edx; eax = r.eax; }   // BSP_ShadowTextureHolder_GetTexture
    ecx = e.r32(edi);
    ebp = eax;
    { e.retslot(esp - 4, 0xb4f74cu); CallRet r = e.call(0xb4cb10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4f74cu, 0); edx = r.edx; eax = r.eax; }   // BSP_ShadowTextureHolder_GetTexture
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x3cu);
    { e.retslot(esp - 4, 0xb4f755u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4f755u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x1cu, eax);
    s0 = (double)(i32)e.sr32(esp + 0x1cu);
    if ((sf==of)) goto L_b4f767;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_b4f767:;
    s1 = 1.0;
    edx = e.r32(ebp);
    s0 = xdiv<PC>(s1, s0);
    eax = e.r32(edx + 0x40u);
    ecx = ebp;
    e.swf(esp + 0x1cu, st32(s0));
    { e.retslot(esp - 4, 0xb4f779u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4f779u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x14u, eax);
    s0 = (double)(i32)e.sr32(esp + 0x14u);
    if ((sf==of)) goto L_b4f78b;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_b4f78b:;
    s1 = 1.0;
    ebp = esi + 0x2cu;
    s0 = xdiv<PC>(s1, s0);
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    e.wf(ebp, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.wf(ebp + 0x4u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4f7abu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4f7abu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x1cu, edi);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, 0x2u);
    if (zf) goto L_b4f811;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x12u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x1cu, ebx);
    e.sw32(esp + 0x20u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4f7d5u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4f7d5u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4f7f3;
    ecx = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd61fccu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4f7f0u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4f7f0u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b4f7f3:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x40u, 0x3u);
    e.sw32(esp + 0x1cu, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4f80fu); CallRet r = e.call(0xb4e470u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4f80fu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_PostEffect20h_Construct
    goto L_b4f813;
L_b4f811:;
    eax = 0u;
L_b4f813:;
    edi = (u32)(edi | 0xffffffffu);
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x1cu, eax);
    e.sw32(esp + 0x34u, edi);
    if (zf) goto L_b4f848;
    ecx = e.sr32(esp + 0x18u);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffffeu));
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4f848;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4f841u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4f841u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4f848u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4f848u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b4f848:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xdu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw32(esp + 0x24u, ebx);
    e.sw32(esp + 0x28u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4f85du); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4f85du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4f87b;
    ecx = e.sr32(esp + 0x1cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd61fbcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4f878u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4f878u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b4f87b:;
    ecx = e.r32(esi + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esi + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x24u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x40u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4f896u); CallRet r = e.call(0xb4cba0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4f896u, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4f89du); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4f89du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, edi);
    if (zf) goto L_b4f8c0;
    ecx = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4f8b9u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4f8b9u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4f8c0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4f8c0u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b4f8c0:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw32(esp + 0x24u, ebx);
    e.sw32(esp + 0x28u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4f8d5u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4f8d5u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4f8f3;
    ecx = e.sr32(esp + 0x1cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5e40cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4f8f0u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4f8f0u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b4f8f3:;
    ecx = e.r32(esi + 0x1cu);
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    edx = esi + 0x40u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x40u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4f90eu); CallRet r = e.call(0xb4cba0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4f90eu, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4f915u); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4f915u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, edi);
    if (zf) goto L_b4f938;
    ecx = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4f931u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4f931u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4f938u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4f938u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b4f938:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw32(esp + 0x24u, ebx);
    e.sw32(esp + 0x28u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4f94du); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4f94du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4f96b;
    ecx = e.sr32(esp + 0x1cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd61facu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4f968u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4f968u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b4f96b:;
    ecx = e.r32(esi + 0x1cu);
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    edx = esi + 0x140u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x40u, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4f989u); CallRet r = e.call(0xb4cba0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4f989u, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4f990u); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4f990u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, edi);
    if (zf) goto L_b4f9b3;
    ecx = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4f9acu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4f9acu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4f9b3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4f9b3u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b4f9b3:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xfu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw32(esp + 0x24u, ebx);
    e.sw32(esp + 0x28u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4f9c8u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4f9c8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4f9e6;
    ecx = e.sr32(esp + 0x1cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd61f9cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4f9e3u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4f9e3u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b4f9e6:;
    ecx = e.r32(esi + 0x1cu);
    edx = esi + 0x244u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x3cu, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4fa02u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4fa02u, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4fa09u); CallRet r = e.call(0xb18b20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4fa09u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloatParameter
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, edi);
    if (zf) goto L_b4fa2c;
    ecx = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4fa25u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4fa25u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4fa2cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4fa2cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b4fa2c:;
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4fa33u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4fa33u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x1cu, edi);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, 0x9u);
    if (zf) goto L_b4fa96;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1au; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x1cu, ebx);
    e.sw32(esp + 0x20u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4fa5du); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4fa5du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4fa7b;
    ecx = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd61f80u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4fa78u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4fa78u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b4fa7b:;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x2u));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x40u, 0xau);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4fa94u); CallRet r = e.call(0xb4e470u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4fa94u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_PostEffect20h_Construct
    goto L_b4fa98;
L_b4fa96:;
    eax = 0u;
L_b4fa98:;
    edi = (u32)(edi | 0xffffffffu);
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x20u, eax);
    e.sw32(esp + 0x34u, edi);
    if (zf) goto L_b4facd;
    ecx = e.sr32(esp + 0x18u);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffffdu));
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4facd;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4fac6u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4fac6u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4facdu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4facdu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b4facd:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xdu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw32(esp + 0x24u, ebx);
    e.sw32(esp + 0x28u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4fae2u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4fae2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4fb00;
    ecx = e.sr32(esp + 0x1cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd61fbcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4fafdu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4fafdu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b4fb00:;
    ecx = e.r32(esi + 0x20u);
    eax = esi + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x3cu, 0xcu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4fb19u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4fb19u, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4fb20u); CallRet r = e.call(0xb18b00u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4fb20u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat2Parameter
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, edi);
    if (zf) goto L_b4fb43;
    ecx = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4fb3cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4fb3cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4fb43u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4fb43u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b4fb43:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw32(esp + 0x24u, ebx);
    e.sw32(esp + 0x28u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4fb58u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4fb58u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4fb76;
    ecx = e.sr32(esp + 0x1cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd61f70u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4fb73u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4fb73u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b4fb76:;
    ecx = e.r32(esi + 0x20u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x3cu, 0xdu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4fb8cu); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4fb8cu, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4fb93u); CallRet r = e.call(0xb18b00u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4fb93u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat2Parameter
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, edi);
    if (zf) goto L_b4fbb6;
    ecx = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4fbafu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4fbafu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4fbb6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4fbb6u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b4fbb6:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xbu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw32(esp + 0x24u, ebx);
    e.sw32(esp + 0x28u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4fbcbu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4fbcbu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4fbe9;
    ecx = e.sr32(esp + 0x1cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd61f64u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4fbe6u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4fbe6u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b4fbe9:;
    ecx = e.r32(esi + 0x20u);
    edx = esi + 0x248u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x3cu, 0xeu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4fc05u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4fc05u, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4fc0cu); CallRet r = e.call(0xb18b20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4fc0cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloatParameter
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, edi);
    if (zf) goto L_b4fc2f;
    ecx = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4fc28u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4fc28u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4fc2fu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4fc2fu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b4fc2f:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw32(esp + 0x24u, ebx);
    e.sw32(esp + 0x28u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4fc44u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4fc44u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4fc62;
    ecx = e.sr32(esp + 0x1cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd61f50u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4fc5fu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4fc5fu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b4fc62:;
    ecx = e.r32(esi + 0x20u);
    edx = esi + 0x24cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x3cu, 0xfu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4fc7eu); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4fc7eu, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4fc85u); CallRet r = e.call(0xb18b20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4fc85u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloatParameter
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, edi);
    if (zf) goto L_b4fca8;
    ecx = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4fca1u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4fca1u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4fca8u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4fca8u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b4fca8:;
    ecx = e.r32(esi + 0x18u);
    { e.retslot(esp - 4, 0xb4fcb0u); CallRet r = e.call(0xb4cb20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4fcb0u, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderTextureSurfaceOwner_GetPrimarySurface
    ecx = e.r32(esi + 0x20u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4fcb9u); CallRet r = e.call(0xb4cb70u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4fcb9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PostEffect_SetColor0Surface
    { u32 V = 0x24u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4fcc0u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4fcc0u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x1cu, edi);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, 0x10u);
    if (zf) goto L_b4fd20;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x1cu, ebx);
    e.sw32(esp + 0x20u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4fceau); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4fceau, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4fd08;
    ecx = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd61f40u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4fd05u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4fd05u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b4fd08:;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x4u));
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0x11u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4fd1eu); CallRet r = e.call(0xb724e0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4fd1eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeScene_Construct
    goto L_b4fd22;
L_b4fd20:;
    eax = 0u;
L_b4fd22:;
    ebp = (u32)(ebp | 0xffffffffu);
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x4u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x3cu, eax);
    e.sw32(esp + 0x34u, ebp);
    if (zf) goto L_b4fd57;
    ecx = e.sr32(esp + 0x18u);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffffbu));
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4fd57;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4fd50u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4fd50u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4fd57u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4fd57u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b4fd57:;
    { u32 V = 0x40u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4fd5eu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4fd5eu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x1cu, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, 0x13u);
    if (zf) goto L_b4fd7a;
    ecx = eax;
    { e.retslot(esp - 4, 0xb4fd78u); CallRet r = e.call(0xb1fbb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4fd78u, 0); edx = r.edx; eax = r.eax; }   // BSP_FrameTargets_Construct
    goto L_b4fd7c;
L_b4fd7a:;
    eax = 0u;
L_b4fd7c:;
    ecx = 0x458u;
    e.sw32(esp + 0x34u, ebp);
    e.w32(esi + 0x38u, eax);
    { e.retslot(esp - 4, 0xb4fd8du); CallRet r = e.call(0xb71930u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4fd8du, 0); eax = r.eax; edx = r.edx; }   // BSP_CameraPool_AllocateStaticRawSlot
    edi = eax;
    e.sw32(esp + 0x1cu, edi);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, 0x14u);
    if (zf) goto L_b4fdea;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xdu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x1cu, ebx);
    e.sw32(esp + 0x20u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4fdb4u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4fdb4u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4fdd2;
    ecx = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd61f30u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4fdcfu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4fdcfu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b4fdd2:;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x8u));
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0x15u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4fde8u); CallRet r = e.call(0xb71a80u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4fde8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_Construct
    goto L_b4fdec;
L_b4fdea:;
    eax = 0u;
L_b4fdec:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x8u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x34u, eax);
    e.sw32(esp + 0x34u, ebp);
    if (zf) goto L_b4fe1e;
    ecx = e.sr32(esp + 0x18u);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffff7u));
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4fe1e;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4fe17u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4fe17u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4fe1eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4fe1eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b4fe1e:;
    { u32 V = 0x34u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4fe25u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4fe25u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x1cu, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, 0x17u);
    if (zf) goto L_b4fe43;
    ecx = eax;
    { e.retslot(esp - 4, 0xb4fe3fu); CallRet r = e.call(0xb1f850u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4fe3fu, 0); eax = r.eax; edx = r.edx; }   // BSP_Viewport_Construct
    edi = eax;
    goto L_b4fe45;
L_b4fe43:;
    edi = 0u;
L_b4fe45:;
    ecx = e.sr32(esp + 0x40u);
    eax = e.sr32(esp + 0x3cu);
    edx = esp + 0x1cu;
    e.sw32(esp + 0x20u, ecx);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x38u, ebp);
    e.sw32(esp + 0x20u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4fe65u); CallRet r = e.call(0xb1f940u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4fe65u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Viewport_SetDimensions
    ecx = e.r32(esi + 0x34u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4fe6eu); CallRet r = e.call(0xb71990u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4fe6eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetViewport
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4fe88;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4fe7cu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb4fe7cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b4fe88;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb4fe88u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb4fe88u, 0); eax = r.eax; edx = r.edx; }   // 
L_b4fe88:;
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb4fe8fu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb4fe8fu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x3cu, edi);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, 0x18u);
    if (zf) goto L_b4fef2;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x15u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw32(esp + 0x24u, ebx);
    e.sw32(esp + 0x28u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4feb9u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4feb9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4fed7;
    ecx = e.sr32(esp + 0x1cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5e448u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4fed4u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4fed4u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b4fed7:;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x10u));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x24u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x40u, 0x19u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4fef0u); CallRet r = e.call(0xb4e470u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4fef0u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_PostEffect20h_Construct
    goto L_b4fef4;
L_b4fef2:;
    eax = 0u;
L_b4fef4:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x10u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x240u, eax);
    e.sw32(esp + 0x34u, ebp);
    if (zf) goto L_b4ff24;
    ecx = e.sr32(esp + 0x20u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4ff24;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4ff1du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4ff1du, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4ff24u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4ff24u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b4ff24:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x17u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x2cu, ebx);
    e.sw32(esp + 0x30u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4ff39u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4ff39u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b4ff57;
    ecx = e.sr32(esp + 0x24u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5e430u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4ff54u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4ff54u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b4ff57:;
    ecx = e.r32(esi + 0x240u);
    eax = esi + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x28u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x3cu, 0x1bu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4ff73u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4ff73u, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb4ff7au); CallRet r = e.call(0xb18b00u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb4ff7au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat2Parameter
    eax = e.sr32(esp + 0x28u);
    edi = e.sr32(esp); esp += 4;
    e.sw32(esp + 0x30u, ebp);
    ebp = e.sr32(esp); esp += 4;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp); esp += 4;
    if (zf) goto L_b4ffa0;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4ff99u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4ff99u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb4ffa0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb4ffa0u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b4ffa0:;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    esi = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp + 0x1cu);
    ;
    esp = (u32)(esp + 0x28u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
L_b4ffb4:;
    ecx = e.sr32(esp + 0x20u);
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x28u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x9870a0 BSP_WarningManager_Init: 340 lenh exe, ret 0x0
template <int PC, class E> CallRet l_9870a0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcac61au; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x53cu);
    x0 = X{{0u, 0u, 0u, 0u}};
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.w32(0xf8a0c4u, esi);
    ebx = 0u;
    ecx = esp + 0x7cu;
    e.w32(esi + 0x174u, x0.u[0]);
    e.w32(esi + 0x178u, ebx);
    e.w32(esi + 0x17cu, x0.u[0]);
    e.w32(esi + 0x180u, ebx);
    { e.retslot(esp - 4, 0x9870efu); CallRet r = e.call(0xb66bd0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9870efu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Construct
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x80u;
    e.sw32(esp + 0x550u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x987104u); CallRet r = e.call(0xb6a020u, ecx, A, 1, RET_EAX, edx); e.popchk(0x987104u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_Open
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1fu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x987119u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x987119u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_987137;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd1b948u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x987134u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x987134u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_987137:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x84u;
    e.sw8(esp + 0x554u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x987151u); CallRet r = e.call(0xb69d40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x987151u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaStateOwner_RunScriptWithOverrides
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x54cu, (u8)ebx);
    if (zf) goto L_987177;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x987170u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x987170u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x987177u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x987177u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_987177:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x70u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x88u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x98718au); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); e.popchk(0x98718au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xce7848u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x55cu, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9871a3u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9871a3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x70u;
    e.sw8(esp + 0x554u, 0x4u);
    { e.retslot(esp - 4, 0x9871b4u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9871b4u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esi;
    { e.retslot(esp - 4, 0x9871bbu); CallRet r = e.call(0x973f20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9871bbu, 0); eax = r.eax; edx = r.edx; }   // BSP_WarningManager_RebuildRoster
    { u32 V = 0xd1b934u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x4cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    e.w8(esi + 0xd0u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9871d4u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9871d4u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x20u;
    e.sw8(esp + 0x554u, 0xeu);
    { e.retslot(esp - 4, 0x9871e5u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9871e5u, 0); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    { u32 V = 0xce5818u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x38u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x50u;
    e.sw8(esp + 0x55cu, 0xfu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x987200u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x987200u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw8(esp + 0x558u, 0x10u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x987212u); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); e.popchk(0x987212u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0x34u;
    e.sw8(esp + 0x554u, 0xfu);
    { e.retslot(esp - 4, 0x987223u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x987223u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esi + 0x11cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x987236u); CallRet r = e.call(0x979990u, ecx, A, 2, RET_EAX, edx); e.popchk(0x987236u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_WarningManager_LoadEscapeSection
    { u32 V = 0xd1b920u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x38u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x50u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x987249u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x987249u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw8(esp + 0x558u, 0x11u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x98725bu); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); e.popchk(0x98725bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0x34u;
    e.sw8(esp + 0x554u, 0xfu);
    { e.retslot(esp - 4, 0x98726cu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x98726cu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esi + 0x130u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x98727fu); CallRet r = e.call(0x979990u, ecx, A, 2, RET_EAX, edx); e.popchk(0x98727fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_WarningManager_LoadEscapeSection
    { u32 V = 0xd1b914u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x38u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x987292u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x987292u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw8(esp + 0x558u, 0x12u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9872a4u); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9872a4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    e.sw8(esp + 0x554u, 0xfu);
    ecx = esp + 0x34u;
    { e.retslot(esp - 4, 0x9872b5u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9872b5u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9872c9u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9872c9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x14u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x10u);
    if (zf) goto L_9872e7;
    ecx = ebp + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9872e4u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x9872e4u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_9872e7:;
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x108u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0x560u, 0x13u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x987307u); CallRet r = e.call(0x97f570u, ecx, A, 3, RET_EAX, edx); e.popchk(0x987307u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_WarningManager_LoadMessageTree
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x554u, 0xfu);
    if (zf) goto L_987326;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x98731fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x98731fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x987326u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x987326u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_987326:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x11u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x98733bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x98733bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_987359;
    edx = e.sr32(esp + 0x10u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd1b900u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x987356u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x987356u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_987359:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x558u, 0x14u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x987370u); CallRet r = e.call(0x871ba0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x987370u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_EffectHandle_AcquireByName
    eax = e.r32(eax);
    edi = e.r32(esi + 0x190u);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.r32(0xce2220u);
    e.sw8(esp + 0x554u, 0x15u);
    if (zf) goto L_9873b4;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(esi + 0x190u, eax);
    if (zf) goto L_98739e;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x98739eu); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0x98739eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_98739e:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9873b4;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9873a8u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0x9873a8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9873b4;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x9873b4u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9873b4u, 0); eax = r.eax; edx = r.edx; }   // 
L_9873b4:;
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x554u, 0x14u);
    if (zf) goto L_9873dc;
    edi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9873ccu); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0x9873ccu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9873d8;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x9873d8u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9873d8u, 0); eax = r.eax; edx = r.edx; }   // 
L_9873d8:;
    e.sw32(esp + 0x18u, ebx);
L_9873dc:;
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x554u, 0xfu);
    if (zf) goto L_987403;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9873fcu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x9873fcu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x987403u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x987403u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_987403:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x12u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x987418u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x987418u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_987436;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd1b8ecu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x987433u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x987433u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_987436:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x558u, 0x16u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x98744du); CallRet r = e.call(0x871ba0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x98744du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_EffectHandle_AcquireByName
    eax = e.r32(eax);
    edi = e.r32(esi + 0x194u);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x554u, 0x17u);
    if (zf) goto L_98748b;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(esi + 0x194u, eax);
    if (zf) goto L_987475;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x987475u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0x987475u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_987475:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_98748b;
    edx = edi + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x98747fu); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0x98747fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_98748b;
    eax = e.r32(edi);
    edx = e.r32(eax);
    ecx = edi;
    { e.retslot(esp - 4, 0x98748bu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x98748bu, 0); eax = r.eax; edx = r.edx; }   // 
L_98748b:;
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x554u, 0x16u);
    if (zf) goto L_9874b3;
    edi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9874a3u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0x9874a3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9874af;
    eax = e.r32(edi);
    edx = e.r32(eax);
    ecx = edi;
    { e.retslot(esp - 4, 0x9874afu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9874afu, 0); eax = r.eax; edx = r.edx; }   // 
L_9874af:;
    e.sw32(esp + 0x18u, ebx);
L_9874b3:;
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp); esp += 4;
    e.sw8(esp + 0x550u, 0xfu);
    ebp = e.sr32(esp); esp += 4;
    if (zf) goto L_9874dc;
    eax = e.sr32(esp + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9874d5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x9874d5u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9874dcu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x9874dcu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_9874dc:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(esi + 0x198u, x0.u[0]);
    eax = e.r32(0xf8bbccu);
    e.w32(eax + 0x230u, 0x987080u);
    e.w32(0xf8bf4cu, 0x987090u);
    ecx = esp + 0x18u;
    e.w32(esi + 0x4u, x0.u[0]);
    e.w32(esi + 0x8u, x0.u[0]);
    e.w32(esi + 0xcu, x0.u[0]);
    e.w32(esi + 0x10u, x0.u[0]);
    e.w32(esi + 0x14u, x0.u[0]);
    e.w32(esi + 0x18u, x0.u[0]);
    e.w32(esi + 0x1cu, x0.u[0]);
    e.w32(esi + 0x20u, x0.u[0]);
    e.sw8(esp + 0x54cu, 0xeu);
    { e.retslot(esp - 4, 0x987539u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x987539u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x40u;
    e.sw8(esp + 0x54cu, 0x4u);
    { e.retslot(esp - 4, 0x98754au); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x98754au, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x54u;
    e.sw8(esp + 0x54cu, (u8)ebx);
    { e.retslot(esp - 4, 0x98755au); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x98755au, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x7cu;
    e.sw32(esp + 0x54cu, 0xffffffffu);
    { e.retslot(esp - 4, 0x98756eu); CallRet r = e.call(0xb669a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x98756eu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Close_00b669a0
    ecx = e.sr32(esp + 0x544u);
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x548u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x81ca30 STL_UninitializedFillNRefPtr_0081CA30: 41 lenh exe, ret 0x10
template <int PC, class E> CallRet l_81ca30(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc910f1u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.r32(0xce221cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x28u);
    ebx = edx;
    esi = ecx;
    ebx = ebx;
L_81ca60:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    if ((cf||zf)) goto L_81ca8e;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_81ca86;
    e.w32(esi, 0x0u);
    eax = e.r32(edi);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_81ca80;
    e.w32(esi, eax);
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x81ca7cu); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0x81ca7cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_81ca80:;
    s0 = ld(e.rf(edi + 0x4u));
    e.wf(esi + 0x4u, st32(s0));
L_81ca86:;
    ebx = (u32)(ebx - 0x1u);
    esi = (u32)(esi + 0x8u);
    e.tick(); goto L_81ca60;
L_81ca8e:;
    ecx = e.sr32(esp + 0x18u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0xa4d1b0 BSP_MovieDecoder_DecodeFrame: 79 lenh exe, ret 0x0
template <int PC, class E> CallRet l_a4d1b0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb4ca8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi - 0xcu);
    ecx = e.r32(eax + 0x4u);
    edx = e.r32(ecx + esi - 0x8u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa4d1dcu); CallRet r = e.call(e.r32(0xce23a4u), ecx, A, 1, RET_EAX, edx); e.popchk(0xa4d1dcu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = e.r32(esi - 0x8u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a4d269;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x8u, 0x0u);
    e.sw32(esp + 0xcu, 0x0u);
    ecx = e.r32(esi - 0x8u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x30u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x20u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa4d20du); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); e.popchk(0xa4d20du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    edi = eax;
    eax = e.r32(edi);
    edx = e.r32(eax + 0x2cu);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa4d221u); CallRet r = e.call(edx, ecx, A, 3, RET_EAX, edx); e.popchk(0xa4d221u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    eax = e.r32(esi - 0xcu);
    ecx = e.r32(eax + 0x4u);
    eax = e.r32(ecx + esi - 0x8u);
    edx = e.r32(eax + 0x4u);
    ecx = e.sr32(esp + 0x8u);
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(esp + 0x1cu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0xa4d246u); CallRet r = e.call(e.r32(0xce23a8u), ecx, A, 7, RET_EAX, edx); e.popchk(0xa4d246u, 7); eax = r.eax; edx = r.edx; esp += 28; }   // 
    ecx = e.r32(esi - 0x8u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x38u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa4d252u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xa4d252u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa4d25cu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xa4d25cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a4d268;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xa4d268u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa4d268u, 0); eax = r.eax; edx = r.edx; }   // 
L_a4d268:;
    edi = e.sr32(esp); esp += 4;
L_a4d269:;
    ecx = e.r32(esi - 0xcu);
    edx = e.r32(ecx + 0x4u);
    eax = e.r32(edx + esi - 0x8u);
    ecx = e.r32(eax + 0xcu);
    { u32 A = ecx, B = (u32)(e.r32(eax + 0x8u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a4d28c;
    edx = e.r32(esi - 0xcu);
    eax = e.r32(edx + 0x4u);
    ecx = e.r32(eax + esi - 0x8u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa4d28cu); CallRet r = e.call(e.r32(0xce23acu), ecx, A, 1, RET_EAX, edx); e.popchk(0xa4d28cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_a4d28c:;
    ecx = e.sr32(esp + 0xcu);
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x9466a0 record_uninit_copy_009466a0: 65 lenh exe, ret 0x10
template <int PC, class E> CallRet l_9466a0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca8271u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x18u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(ebp + 0x8u);
    e.sw32(ebp - 0x10u, esp);
    e.sw32(ebp - 0x18u, edx);
    e.sw32(ebp - 0x14u, ecx);
    e.sw32(ebp - 0x1cu, edi);
    e.sw32(ebp - 0x4u, 0x0u);
L_9466d4:;
    { u32 A = ecx, B = (u32)(e.sr32(ebp - 0x18u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_94676a;
    e.sw32(ebp - 0x20u, edi);
    e.sw32(ebp - 0x24u, edi);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(ebp - 0x4u, 0x1u);
    if (zf) goto L_946733;
    eax = e.r32(ecx);
    esi = edi + 0x4u;
    ebx = ecx + 0x4u;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(edi, eax);
    e.w32(esi, 0x0u);
    e.w32(esi + 0x4u, 0x0u);
    if (zf) goto L_94672d;
    eax = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x946712u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x946712u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_94672a;
    eax = e.r32(esi);
    ecx = e.r32(ebx + 0x4u);
    edx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x946727u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x946727u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_94672a:;
    ecx = e.sr32(ebp - 0x14u);
L_94672d:;
    eax = e.r32(ecx + 0xcu);
    e.w32(edi + 0xcu, eax);
L_946733:;
    edi = (u32)(edi + 0x10u);
    ecx = (u32)(ecx + 0x10u);
    e.sw8(ebp - 0x4u, 0x0u);
    e.sw32(ebp + 0x8u, edi);
    e.sw32(ebp - 0x14u, ecx);
    e.tick(); goto L_9466d4;
L_94676a:;
    ecx = e.sr32(ebp - 0xcu);
    eax = edi;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0xaeb430 vsub_iter_init_00aeb430: 140 lenh exe, ret 0x0
template <int PC, class E> CallRet l_aeb430(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x10u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    s0 = ld(e.rf(esi + 0x8u));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    s0 = xsub<PC>(s0, ld(e.rf(esi)));
    edi = esi + 0x10u;
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(esi + 0xcu));
    s0 = xsub<PC>(s0, ld(e.rf(esi + 0x4u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.wf(edi, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.wf(edi + 0x4u, st32(s0));
    s0 = ld(e.rf(edi));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(edi + 0x4u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = ld(e.srf(esp + 0xcu));
    s1 = xmul<PC>(s1, s1);
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.srf(esp + 0x10u));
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
    ecx = edi;
    e.wf(esi + 0x30u, st32(s0));
    { e.retslot(esp - 4, 0xaeb4a6u); CallRet r = e.call(0x419260u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xaeb4a6u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector2f_ReciprocalLength
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(edi));
    s1 = ld(e.srf(esp + 0x10u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x10u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(edi + 0x4u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.wf(esi + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.wf(esi + 0x2cu, st32(s0));
    x0 = X{{e.r32(esi + 0x28u), 0u, 0u, 0u}};
    e.sw32(esp + 0x10u, x0.u[0]);
    eax = e.sr32(esp + 0x10u);
    eax = (u32)(eax & 0x7fffffffu);
    e.sw32(esp + 0x10u, eax);
    e.sw32(esp + 0x8u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a23cu)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_aeb558;
    s0 = ld(e.rf(esi + 0x2cu));
    s0 = xdiv<PC>(s0, ld(e.srf(esp + 0x8u)));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s0 = xmul<PC>(s0, s0);
    s0 = xadd<PC>(s0, e.r64f(0xd7a210u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s0 = std::sqrt(s0);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.wf(esi + 0x18u, st32(s0));
    s0 = ld(e.rf(esi));
    s1 = 1.0;
    s0 = std::fmod(s0, s1);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    x0 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.sr32(esp + 0x8u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    if (!(cf||zf)) goto L_aeb552;
    s1 = 1.0;
    s0 = xsub<PC>(s1, s0);
L_aeb552:;
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x10u)));
    goto L_aeb568;
L_aeb558:;
    s0 = ld(e.rf(esi + 0x30u));
    s0 = xadd<PC>(s0, s0);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    e.wf(esi + 0x18u, st32(s0));
L_aeb568:;
    x0 = X{{e.r32(esi + 0x2cu), 0u, 0u, 0u}};
    e.wf(esi + 0x20u, st32(s0));
    e.sw32(esp + 0xcu, x0.u[0]);
    ecx = e.sr32(esp + 0xcu);
    ecx = (u32)(ecx & 0x7fffffffu);
    e.sw32(esp + 0xcu, ecx);
    e.sw32(esp + 0x10u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a23cu)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_aeb5fe;
    s0 = ld(e.srf(esp + 0x8u));
    s0 = xdiv<PC>(s0, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s0 = xmul<PC>(s0, s0);
    s0 = xadd<PC>(s0, e.r64f(0xd7a210u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s0 = std::sqrt(s0);
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    e.wf(esi + 0x1cu, st32(s0));
    s0 = ld(e.rf(esi + 0x4u));
    s1 = 1.0;
    s0 = std::fmod(s0, s1);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    x0 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.sr32(esp + 0x10u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    if (!(cf||zf)) goto L_aeb5f1;
    s1 = 1.0;
    s0 = xsub<PC>(s1, s0);
L_aeb5f1:;
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x8u)));
    edi = e.sr32(esp); esp += 4;
    e.wf(esi + 0x24u, st32(s0));
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_aeb5fe:;
    s0 = ld(e.rf(esi + 0x30u));
    edi = e.sr32(esp); esp += 4;
    s0 = xadd<PC>(s0, s0);
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    e.wf(esi + 0x1cu, st32(s0));
    e.wf(esi + 0x24u, st32(s0));
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb7e100 BSP_GroupParamsParser_GetSingleton: 54 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b7e100(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc1f18u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    eax = e.r32(0x109033cu);
    esp = (u32)(esp - 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b7e1bf;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xb7e12bu); CallRet r = e.call(0x415350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb7e12bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonLifetime_GetManager
    esi = e.r32(eax + 0x10u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x4u, 0xce37fcu);
    e.sw32(esp + 0x8u, esi);
    if (zf) goto L_b7e149;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb7e145u); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb7e145u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0x1u));
L_b7e149:;
    e.sw32(esp + 0x14u, 0x0u);
    { u32 A = e.r32(0x109033cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b7e1aa;
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb7e161u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb7e161u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b7e183;
    e.w32(eax + 0x4u, 0xd6306cu);
    e.w32(eax, 0xd63088u);
    e.w32(eax + 0x4u, 0xd63084u);
    e.w32(0x109033cu, eax);
    goto L_b7e18d;
L_b7e183:;
    e.w32(0x109033cu, 0x0u);
L_b7e18d:;
    eax = e.r32(0x109033cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b7e19b;
    eax = (u32)(eax + 0x4u);
    goto L_b7e19d;
L_b7e19b:;
    eax = 0u;
L_b7e19d:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb7e1a3u); CallRet r = e.call(0x415350u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb7e1a3u, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonLifetime_GetManager
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb7e1aau); CallRet r = e.call(0xbd0c30u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb7e1aau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SingletonLifetime_Register
L_b7e1aa:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b7e1b9;
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0xffffffffu));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb7e1b9u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb7e1b9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b7e1b9:;
    eax = e.r32(0x109033cu);
    esi = e.sr32(esp); esp += 4;
L_b7e1bf:;
    ecx = e.sr32(esp + 0x8u);
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x7482b0 BSP_LandFort_InitSceneAndCreateStaticBody: 438 lenh exe, ret 0x0
template <int PC, class E> CallRet l_7482b0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc873a4u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0xf0u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebp = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x30u, ebp);
    { e.retslot(esp - 4, 0x7482dau); CallRet r = e.call(0x955420u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7482dau, 0); eax = r.eax; edx = r.edx; }   // BSP_UnitInstance_InitializeSceneBindings
    eax = e.r32(ebp + 0xc0u);
    ecx = e.r32(eax + 0x4u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    ebx = 0x2u;
    if (zf) goto L_748308;
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) goto L_7483f5;
    eax = e.r32(eax + 0x8u);
    eax = (u32)e.r8(eax + 0xc4u);
    e.w32(ebp + 0x58u, eax);
    goto L_7483f5;
L_748308:;
    esi = e.r32(eax + 0x8u);
    { u32 V = 0xcff648u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x748317u); CallRet r = e.call(0x48e9f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x748317u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Contains
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_7483cb;
    { u32 V = 0xcff648u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x74832bu); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x74832bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    edi = e.r32(eax + 0xcu);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((zf||sf!=of)) goto L_74833e;
    edx = e.r32(ebp);
    eax = e.r32(edx + 0x70u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x74833eu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x74833eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_74833e:;
    ecx = e.r32(ebp + 0x360u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_74834e;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x74834eu); CallRet r = e.call(0x710bb0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x74834eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ModelGroups_SelectVisibleGroup
L_74834e:;
    esi = e.r32(ebp + 0x48u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_748378;
L_748355:;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x5cu);
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x748360u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x748360u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_748371;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x1b4u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x748371u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x748371u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_748371:;
    esi = e.r32(esi + 0x44u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_748355; }
L_748378:;
    esi = e.r32(ebp);
    ecx = ebp;
    esi = (u32)(esi + 0x128u);
    { e.retslot(esp - 4, 0x748388u); CallRet r = e.call(0x927a80u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x748388u, 0); eax = r.eax; edx = r.edx; }   // BSP_PropertyBag_GetSkill
    edx = e.r32(esi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x74838fu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x74838fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = e.r32(ebp + 0x50u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7483f5;
    eax = e.r32(0xe188a8u);
    { u32 A = e.r32(eax + 0x1fe4u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7483f5;
    { u32 V = 0x558u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7483acu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x7483acu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x20u, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x108u, 0x0u);
    if (zf) goto L_7483d2;
    ecx = eax;
    { e.retslot(esp - 4, 0x7483c9u); CallRet r = e.call(0x864580u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7483c9u, 0); eax = r.eax; edx = r.edx; }   // BSP_UnitGunneryAi_Construct
    goto L_7483d4;
L_7483cb:;
    edi = 0u;
    e.tick(); goto L_74833e;
L_7483d2:;
    eax = 0u;
L_7483d4:;
    e.w32(ebp + 0x6dcu, eax);
    edx = e.r32(eax);
    edx = e.r32(edx + 0x4u);
    ecx = ebp + 0x310u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw32(esp + 0x10cu, 0xffffffffu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7483f5u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x7483f5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_7483f5:;
    eax = e.r32(ebp + 0x30u);
    { u8 A = e.r8(eax + 0x4a4u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_748436;
    ecx = e.r32(ebp + 0x4a4u);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x38u);
    esi = e.r32(ebp + 0x3cu);
    eax = ebp + 0x74u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x748415u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x748415u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edi = 0u;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_748438;
    ecx = e.r32(esi + 0x3d0u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x40u);
    { e.retslot(esp - 4, 0x748428u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x748428u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(ebp + 0x4a4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x748434u); CallRet r = e.call(0xb6e680u, ecx, A, 1, RET_EAX, edx); e.popchk(0x748434u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Node_SetParent
    goto L_748438;
L_748436:;
    edi = 0u;
L_748438:;
    e.sw32(esp + 0x14u, edi);
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0x1cu, edi);
    { u32 V = 0x1eu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    e.sw32(esp + 0x10cu, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x74845au); CallRet r = e.call(0x747cc0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x74845au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x38u, x0.u[0]);
    e.sw32(esp + 0x3cu, x0.u[0]);
    e.sw32(esp + 0x40u, x0.u[0]);
    e.sw32(esp + 0x44u, x0.u[0]);
    e.sw32(esp + 0x68u, x0.u[0]);
    e.sw32(esp + 0x58u, x0.u[0]);
    e.sw32(esp + 0x48u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x64u, x0.u[0]);
    e.sw32(esp + 0x60u, x0.u[0]);
    e.sw32(esp + 0x5cu, x0.u[0]);
    e.sw32(esp + 0x54u, x0.u[0]);
    e.sw32(esp + 0x50u, x0.u[0]);
    e.sw32(esp + 0x4cu, x0.u[0]);
    e.sw32(esp + 0x74u, x0.u[0]);
    e.sw32(esp + 0x70u, x0.u[0]);
    e.sw32(esp + 0x6cu, x0.u[0]);
    e.sw32(esp + 0x80u, x0.u[0]);
    e.sw32(esp + 0x7cu, x0.u[0]);
    e.sw32(esp + 0x78u, x0.u[0]);
    e.sw32(esp + 0x8cu, x0.u[0]);
    e.sw32(esp + 0x88u, x0.u[0]);
    e.sw32(esp + 0x84u, x0.u[0]);
    e.sw32(esp + 0x94u, x0.u[0]);
    e.sw32(esp + 0x98u, x0.u[0]);
    x0 = X{{e.r32(0xce3804u), 0u, 0u, 0u}};
    e.sw32(esp + 0xacu, edi);
    e.sw32(esp + 0xb0u, edi);
    e.sw32(esp + 0xb4u, edi);
    e.sw8(esp + 0x34u, 0x0u);
    e.sw32(esp + 0x90u, edi);
    e.sw32(esp + 0x9cu, x0.u[0]);
    e.sw32(esp + 0xa0u, x0.u[0]);
    e.sw32(esp + 0xa8u, edi);
    e.sw32(esp + 0xa4u, edi);
    eax = e.r32(ebp + 0x360u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x108u, (u8)ebx);
    if (zf) goto L_748569;
    eax = e.r32(eax + 0x160u);
    goto L_74856b;
L_748569:;
    eax = 0u;
L_74856b:;
    edi = e.r32(eax + 0x50u);
    { u32 A = edi, B = (u32)(e.r32(eax + 0x54u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    esi = eax + 0x4cu;
    if ((cf||zf)) goto L_74857b;
    { e.retslot(esp - 4, 0x74857bu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x74857bu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_74857b:;
    ebx = esi;
    e.sw32(esp + 0x20u, ebx);
    e.sw32(esp + 0x24u, edi);
L_748585:;
    ecx = ebp;
    { e.retslot(esp - 4, 0x74858cu); CallRet r = e.call(0x476b90u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x74858cu, 0); edx = r.edx; eax = r.eax; }   // BSP_Entity_GetVisualClassField160
    esi = eax;
    edi = e.r32(esi + 0x54u);
    esi = (u32)(esi + 0x4cu);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_74859e;
    { e.retslot(esp - 4, 0x74859eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x74859eu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_74859e:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    x0 = X{{0u, 0u, 0u, 0u}};
    if (zf) goto L_7485a9;
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7485b1;
L_7485a9:;
    { e.retslot(esp - 4, 0x7485aeu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7485aeu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    x0 = X{{0u, 0u, 0u, 0u}};
L_7485b1:;
    { u32 A = e.sr32(esp + 0x24u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7488a2;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_7485c7;
    { e.retslot(esp - 4, 0x7485c4u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7485c4u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    x0 = X{{0u, 0u, 0u, 0u}};
L_7485c7:;
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax, B = (u32)(e.r32(ebx + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_7485d8;
    { e.retslot(esp - 4, 0x7485d5u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7485d5u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    x0 = X{{0u, 0u, 0u, 0u}};
L_7485d8:;
    ecx = e.sr32(esp + 0x24u);
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    ebp = e.r32(ecx);
    ebx = 0u;
    edx = esp + 0xb8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    e.sw32(esp + 0xccu, 0x4u);
    e.sw32(esp + 0xbcu, x0.u[0]);
    e.sw32(esp + 0xc0u, x0.u[0]);
    e.sw32(esp + 0xc4u, ebx);
    e.sw32(esp + 0xc8u, ebx);
    e.sw32(esp + 0xd0u, ebx);
    e.sw32(esp + 0xf4u, x1.u[0]);
    e.sw32(esp + 0xe4u, x1.u[0]);
    e.sw32(esp + 0xd4u, x1.u[0]);
    e.sw32(esp + 0xf0u, x0.u[0]);
    e.sw32(esp + 0xecu, x0.u[0]);
    e.sw32(esp + 0xe8u, x0.u[0]);
    e.sw32(esp + 0xe0u, x0.u[0]);
    e.sw32(esp + 0xdcu, x0.u[0]);
    e.sw32(esp + 0xd8u, x0.u[0]);
    e.sw32(esp + 0x100u, x0.u[0]);
    e.sw32(esp + 0xfcu, x0.u[0]);
    e.sw32(esp + 0xf8u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x748697u); CallRet r = e.call(0x748150u, ecx, A, 1, RET_EAX, edx); e.popchk(0x748697u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_DynShapeDescVector48_PushBack
    eax = e.sr32(esp + 0x18u);
    { u32 A = e.sr32(esp + 0x14u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    esi = eax;
    if ((cf||zf)) goto L_7486ac;
    { e.retslot(esp - 4, 0x7486a8u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7486a8u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x18u);
L_7486ac:;
    ecx = esp + 0x10u;
    edi = ecx;
    ecx = esi - 0x48u;
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x2cu, esi);
    if (!(cf||zf)) goto L_7486c3;
    { u32 A = ecx, B = (u32)(e.sr32(esp + 0x14u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_7486c8;
L_7486c3:;
    { e.retslot(esp - 4, 0x7486c8u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7486c8u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_7486c8:;
    esi = (u32)(esi + 0xffffffb8u);
    { u32 A = esi, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_7486d5;
    { e.retslot(esp - 4, 0x7486d5u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7486d5u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_7486d5:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(esi + 0x4u, x0.u[0]);
    eax = e.sr32(esp + 0x18u);
    { u32 A = e.sr32(esp + 0x14u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    esi = eax;
    if ((cf||zf)) goto L_7486f7;
    { e.retslot(esp - 4, 0x7486f3u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7486f3u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x18u);
L_7486f7:;
    ecx = esp + 0x10u;
    edi = ecx;
    ecx = esi - 0x48u;
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x2cu, esi);
    if (!(cf||zf)) goto L_74870e;
    { u32 A = ecx, B = (u32)(e.sr32(esp + 0x14u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_748713;
L_74870e:;
    { e.retslot(esp - 4, 0x748713u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x748713u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_748713:;
    esi = (u32)(esi + 0xffffffb8u);
    { u32 A = esi, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_748720;
    { e.retslot(esp - 4, 0x748720u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x748720u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_748720:;
    ebp = (u32)(ebp + 0xcu);
    e.w32(esi + 0x14u, ebp);
    eax = e.sr32(esp + 0x18u);
    { u32 A = e.sr32(esp + 0x14u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    esi = eax;
    if ((cf||zf)) goto L_74873b;
    { e.retslot(esp - 4, 0x748737u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x748737u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x18u);
L_74873b:;
    ecx = esp + 0x10u;
    edi = ecx;
    ecx = esi - 0x48u;
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x2cu, esi);
    if (!(cf||zf)) goto L_748752;
    { u32 A = ecx, B = (u32)(e.sr32(esp + 0x14u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_748757;
L_748752:;
    { e.retslot(esp - 4, 0x748757u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x748757u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_748757:;
    esi = (u32)(esi + 0xffffffb8u);
    { u32 A = esi, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_748764;
    { e.retslot(esp - 4, 0x748764u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x748764u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_748764:;
    e.w32(esi + 0x8u, 0x1u);
    eax = e.sr32(esp + 0x18u);
    { u32 A = e.sr32(esp + 0x14u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    esi = eax;
    if ((cf||zf)) goto L_748780;
    { e.retslot(esp - 4, 0x74877cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x74877cu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x18u);
L_748780:;
    ecx = esp + 0x10u;
    edi = ecx;
    ecx = esi - 0x48u;
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x2cu, esi);
    if (!(cf||zf)) goto L_748797;
    { u32 A = ecx, B = (u32)(e.sr32(esp + 0x14u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_74879c;
L_748797:;
    { e.retslot(esp - 4, 0x74879cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x74879cu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_74879c:;
    esi = (u32)(esi + 0xffffffb8u);
    { u32 A = esi, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_7487a9;
    { e.retslot(esp - 4, 0x7487a9u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7487a9u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_7487a9:;
    e.w32(esi + 0xcu, 0xdu);
    eax = e.sr32(esp + 0x18u);
    { u32 A = e.sr32(esp + 0x14u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    esi = eax;
    if ((cf||zf)) goto L_7487c5;
    { e.retslot(esp - 4, 0x7487c1u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7487c1u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x18u);
L_7487c5:;
    ecx = esp + 0x10u;
    edi = ecx;
    ecx = esi - 0x48u;
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x2cu, esi);
    if (!(cf||zf)) goto L_7487dc;
    { u32 A = ecx, B = (u32)(e.sr32(esp + 0x14u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_7487e1;
L_7487dc:;
    { e.retslot(esp - 4, 0x7487e1u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7487e1u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_7487e1:;
    ebp = esi - 0x48u;
    { u32 A = ebp, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_7487ee;
    { e.retslot(esp - 4, 0x7487eeu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7487eeu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_7487ee:;
    eax = e.sr32(esp + 0xb4u);
    { u32 A = e.sr32(esp + 0xb0u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_74885f;
    eax = eax + eax + 0x2u;
    e.sw32(esp + 0xb4u, eax);
    eax = (u32)(eax + eax);
    eax = (u32)(eax + eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x748813u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0x748813u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    esi = eax;
    esp = (u32)(esp + 0x4u);
    eax = 0u;
    { u32 A = e.sr32(esp + 0xb0u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_748844;
    ecx = esi;
L_748825:;
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_748835;
    edx = e.sr32(esp + 0xacu);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_748835:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.sr32(esp + 0xb0u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_748825; }
L_748844:;
    eax = e.sr32(esp + 0xacu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_748858;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x748855u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x748855u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_748858:;
    e.sw32(esp + 0xacu, esi);
L_74885f:;
    eax = e.sr32(esp + 0xacu);
    ecx = e.sr32(esp + 0xb0u);
    eax = eax + ecx * 4;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_748876;
    e.w32(eax, ebp);
L_748876:;
    edx = e.sr32(esp + 0x20u);
    eax = e.sr32(esp + 0x24u);
    e.sw32(esp + 0xb0u, (u32)(e.sr32(esp + 0xb0u) + 0x1u));
    { u32 A = eax, B = (u32)(e.r32(edx + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_748890;
    { e.retslot(esp - 4, 0x748890u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x748890u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_748890:;
    e.sw32(esp + 0x24u, (u32)(e.sr32(esp + 0x24u) + 0x8u));
    ebp = e.sr32(esp + 0x30u);
    ebx = e.sr32(esp + 0x20u);
    e.tick(); goto L_748585;
L_7488a2:;
    { u32 A = e.sr32(esp + 0xb0u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_74893f;
    { u8 A = e.r8(ebp + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7488c1;
    esi = ebp + 0xccu;
    goto L_74890b;
L_7488c1:;
    ecx = e.r32(ebp + 0x3cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_7488cd;
    { e.retslot(esp - 4, 0x7488cdu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7488cdu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_7488cd:;
    eax = e.r32(ebp + 0x3cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_7488ec;
    eax = (u32)(eax + 0xccu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xbcu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7488eau); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0x7488eau, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    goto L_7488ef;
L_7488ec:;
    eax = ebp + 0x74u;
L_7488ef:;
    esi = ebp + 0xccu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7488fdu); CallRet r = e.call(0x4134f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7488fdu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Matrix_Copy4x4X87
    e.w8(ebp + 0xc8u, 0x1u);
    e.w8(ebp + 0x10cu, 0x0u);
L_74890b:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x748915u); CallRet r = e.call(0xc336c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x748915u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // 
    edx = e.r32(0xe188a8u);
    e.sw32(esp + 0x90u, (u32)(e.sr32(esp + 0x90u) | 0x1u));
    eax = esp + 0x34u;
    e.sw32(esp + 0xa8u, ebp);
    ecx = e.r32(edx + 0x18u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x748937u); CallRet r = e.call(0xc5d580u, ecx, A, 1, RET_EAX, edx); e.popchk(0x748937u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // Dyn_World_CreateBody
    e.w32(ebp + 0x754u, eax);
    goto L_748949;
L_74893f:;
    e.w32(ebp + 0x754u, 0x0u);
L_748949:;
    eax = e.sr32(esp + 0xacu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    if (zf) goto L_748961;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x74895eu); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x74895eu, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_748961:;
    eax = e.sr32(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_748972;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x74896fu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0x74896fu, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_748972:;
    ecx = e.sr32(esp + 0xf0u);
    ;
    esp = (u32)(esp + 0xfcu);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x74d800 BSP_LandVehicle_InitAll: 136 lenh exe, ret 0x0
template <int PC, class E> CallRet l_74d800(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = 0xc878d3u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x48u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    { e.retslot(esp - 4, 0x74d823u); CallRet r = e.call(0x955420u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x74d823u, 0); eax = r.eax; edx = r.edx; }   // BSP_UnitInstance_InitializeSceneBindings
    eax = e.r32(edi + 0xc0u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_74d88d;
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_74d88d;
    { u32 A = e.r32(edi + 0x50u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_74d88d;
    eax = e.r32(0xe188a8u);
    { u32 A = e.r32(eax + 0x1fe4u), B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_74d88d;
    { u32 V = 0x558u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x74d851u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x74d851u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x60u, 0x0u);
    if (zf) goto L_74d86d;
    ecx = eax;
    { e.retslot(esp - 4, 0x74d86bu); CallRet r = e.call(0x864580u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x74d86bu, 0); eax = r.eax; edx = r.edx; }   // BSP_UnitGunneryAi_Construct
    goto L_74d86f;
L_74d86d:;
    eax = 0u;
L_74d86f:;
    e.w32(edi + 0x6dcu, eax);
    edx = e.r32(eax);
    edx = e.r32(edx + 0x4u);
    ecx = edi + 0x310u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw32(esp + 0x64u, 0xffffffffu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x74d88du); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x74d88du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_74d88d:;
    eax = e.r32(edi + 0x538u);
    ecx = e.r32(eax + 0x14cu);
    { u32 A = ecx; u32 R = (u32)(0u - A); cf = A != 0; ecx = R; }
    ecx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = ecx, B = (u32)(0xe17bf8u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_74d9fa;
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x18u, x1.u[0]);
    e.sw32(esp + 0x1cu, x0.u[0]);
    e.sw32(esp + 0x20u, x0.u[0]);
    e.sw32(esp + 0x24u, x0.u[0]);
    e.sw32(esp + 0x28u, x0.u[0]);
    e.sw32(esp + 0x2cu, x1.u[0]);
    e.sw32(esp + 0x30u, x0.u[0]);
    e.sw32(esp + 0x34u, x0.u[0]);
    e.sw32(esp + 0x38u, x0.u[0]);
    e.sw32(esp + 0x3cu, x0.u[0]);
    e.sw32(esp + 0x40u, x1.u[0]);
    e.sw32(esp + 0x44u, x0.u[0]);
    e.sw32(esp + 0x48u, x0.u[0]);
    e.sw32(esp + 0x4cu, x0.u[0]);
    e.sw32(esp + 0x50u, x0.u[0]);
    e.sw32(esp + 0x54u, x1.u[0]);
    esi = e.r32(eax + 0x140u);
    ecx = e.r32(eax + 0x144u);
    edx = ecx + ecx * 2;
    eax = esi;
    ebp = eax + edx * 4;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_74d9fa;
L_74d930:;
    x0 = X{{e.r32(esi), 0u, 0u, 0u}};
    eax = e.r32(edi + 0x538u);
    ebx = e.r32(edi + 0x4a4u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x54u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x4u), 0u, 0u, 0u}};
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x5cu, x0.u[0]);
    x0 = X{{e.r32(esi + 0x8u), 0u, 0u, 0u}};
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x64u, x0.u[0]);
    ecx = esp;
    e.w32(ecx, 0x0u);
    eax = e.r32(eax + 0x14cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x28u, esp);
    if (zf) goto L_74d98a;
    e.w32(ecx, eax);
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x74d98au); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0x74d98au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_74d98a:;
    edx = ebx;
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x74d995u); CallRet r = e.call(0x8687c0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x74d995u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_PointEffect_CreateWithParentMatrix
    eax = e.sr32(esp + 0x10u);
    edx = eax;
    { u32 A = edx; u32 R = (u32)(0u - A); cf = A != 0; edx = R; }
    edx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = edx, B = (u32)(0xe186ecu); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x60u, 0x1u);
    if (zf) goto L_74d9c3;
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi + 0x72cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x74d9bfu); CallRet r = e.call(0x74d780u, ecx, A, 1, RET_EAX, edx); e.popchk(0x74d9bfu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LiveEffectReferences_Append
    eax = e.sr32(esp + 0x10u);
L_74d9c3:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x60u, 0xffffffffu);
    if (zf) goto L_74d9ef;
    ebx = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x74d9dbu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0x74d9dbu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_74d9e7;
    edx = e.r32(ebx);
    eax = e.r32(edx);
    ecx = ebx;
    { e.retslot(esp - 4, 0x74d9e7u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x74d9e7u, 0); eax = r.eax; edx = r.edx; }   // 
L_74d9e7:;
    e.sw32(esp + 0x10u, 0x0u);
L_74d9ef:;
    esi = (u32)(esi + 0xcu);
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_74d930; }
L_74d9fa:;
    ecx = e.sr32(esp + 0x58u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x54u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x7524d0 BSP_MetricsSystem_Init: 146 lenh exe, ret 0x0
template <int PC, class E> CallRet l_7524d0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc87d6fu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x54u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0xcu, 0x0u);
    esi = ebx + 0x20u;
    ecx = 0xe0a570u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = edi;
L_752500:;
    eax = e.r32(ecx);
    edi = eax + 0x1u;
L_752505:;
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)edx, B = (u8)((u8)edx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_752505; }
    eax = (u32)(eax - edi);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)((!(cf||zf)) ? 1 : 0);
    e.w8(esi, (u8)eax);
    ecx = (u32)(ecx + 0x4u);
    esi = (u32)(esi + 0x1u);
    { u32 A = ecx, B = (u32)(0xe0a5bcu); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_752500; }
    e.w8(ebx + 0x33u, (u8)edx);
    esi = 0xe0a5c0u;
    ebp = ebx + 0x34u;
L_752530:;
    ecx = 0u;
L_752532:;
    eax = e.r32(esi);
    edi = eax + 0x1u;
L_752537:;
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)edx, B = (u8)((u8)edx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_752537; }
    eax = (u32)(eax - edi);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    edx = (edx & 0xFFFFFF00u) | (u8)((!(cf||zf)) ? 1 : 0);
    e.w8(ecx + ebp, (u8)edx);
    ecx = (u32)(ecx + 0x1u);
    esi = (u32)(esi + 0x4u);
    { u32 A = ecx, B = (u32)(0x13u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_752532; }
    ebp = (u32)(ebp + 0x14u);
    { u32 A = esi, B = (u32)(0xe0ab64u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_752530; }
    ebp = 0u;
    eax = 0u;
    ecx = ebx + 0x47u;
    goto L_752570;
L_752570:;
    e.w8(ecx, 0x0u);
    e.w8(ebx + eax + 0x1b0u, 0x0u);
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x14u);
    { u32 A = eax, B = (u32)(0x13u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) { e.tick(); goto L_752570; }
    { u8 A = e.r8(ebx + 0x238u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_752679;
    { e.retslot(esp - 4, 0x752598u); CallRet r = e.call(0x752020u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x752598u, 0); eax = r.eax; edx = r.edx; }   // BSP_Metrics_StartLibrary
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_752679;
    { u32 V = 0x96u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7525aau); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0x7525aau, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    e.w32(ebx + 0x10u, eax);
    ecx = 0xfu;
    esi = 0xd012e8u;
    { u32 V = 0x64u; esp -= 4; e.sw32(esp, V); }
    for (; ecx; --ecx, esi += 4, edi += 4) e.w32(edi, e.r32(esi));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7525c2u); CallRet r = e.call(0xa51e50u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7525c2u, 0); eax = r.eax; edx = r.edx; }   // 
    esp = (u32)(esp + 0x8u);
    e.sw32(esp + 0x14u, eax);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x6cu, ebp);
    if (zf) goto L_7525da;
    ecx = eax;
    { e.retslot(esp - 4, 0x7525d8u); CallRet r = e.call(0xa4f7c0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7525d8u, 0); eax = r.eax; edx = r.edx; }   // 
    goto L_7525dc;
L_7525da:;
    eax = 0u;
L_7525dc:;
    { u32 V = 0x9cu; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x70u, 0xffffffffu);
    e.w32(ebx + 0x230u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7525f4u); CallRet r = e.call(0xa51e50u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7525f4u, 0); eax = r.eax; edx = r.edx; }   // 
    esi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x14u, esi);
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = 0x1u;
    e.sw32(esp + 0x6cu, edi);
    if (zf) goto L_75262e;
    eax = e.r32(ebx + 0x10u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x752618u); CallRet r = e.call(0xa57210u, ecx, A, 2, RET_EAX, edx); e.popchk(0x752618u, 0); eax = r.eax; edx = r.edx; }   // 
    esp = (u32)(esp + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0x70u, 0x2u);
    e.sw32(esp + 0x14u, edi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x75262cu); CallRet r = e.call(0xa50210u, ecx, A, 1, RET_EAX, edx); e.popchk(0x75262cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    goto L_752630;
L_75262e:;
    eax = 0u;
L_752630:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(ebx + 0x234u, eax);
    e.sw32(esp + 0x6cu, 0xffffffffu);
    if (zf) goto L_75264e;
    ecx = esp + 0x18u;
    { e.retslot(esp - 4, 0x75264eu); CallRet r = e.call(0xa56400u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x75264eu, 0); eax = r.eax; edx = r.edx; }   // 
L_75264e:;
    eax = e.r32(ebx + 0x234u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_75265d;
    eax = (u32)(eax + 0x10u);
    goto L_75265f;
L_75265d:;
    eax = 0u;
L_75265f:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x752665u); CallRet r = e.call(0xa4f040u, ecx, A, 1, RET_EAX, edx); e.popchk(0x752665u, 0); edx = r.edx; eax = r.eax; }   // 
    { u32 V = 0xd012c4u; esp -= 4; e.sw32(esp, V); }
    e.w8(ebx + 0x238u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x752676u); CallRet r = e.call(0x4254b0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x752676u, 0); edx = r.edx; }   // 
    esp = (u32)(esp + 0x8u);
L_752679:;
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    e.w32(ebx + 0x14u, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x752684u); CallRet r = e.call(e.r32(0xce2250u), ecx, A, 1, RET_EAX, edx); e.popchk(0x752684u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    if (zf) goto L_75268e;
    e.w32(ebx + 0x14u, eax);
L_75268e:;
    ecx = e.sr32(esp + 0x5cu);
    eax = (eax & 0xFFFFFF00u) | (u8)(0x4cu);
    e.w8(ebx + 0x1ceu, 0x4eu);
    e.w8(ebx + 0x1cfu, 0x55u);
    e.w8(ebx + 0x1d0u, (u8)eax);
    e.w8(ebx + 0x1d1u, (u8)eax);
    e.w8(ebx + 0x1d2u, 0x0u);
    e.w32(ebx + 0x22cu, 0xau);
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x60u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x7a2370 BSP_MovieKeyframe_ReadBits: 252 lenh exe, ret 0x4
template <int PC, class E> CallRet l_7a2370(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = 0xc8b726u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0xcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x28u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    eax = edi + 0xd9u;
    esi = (u32)(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7a23a3u); CallRet r = e.call(0x428d70u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7a23a3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_BitCursor_ReadBoolean
    s0 = ld(e.rf(0xce3918u));
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = edi + 0xccu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x7a23c1u); CallRet r = e.call(0x4293f0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x7a23c1u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_BitCursor_ReadNumericFloat
    s0 = ld(e.rf(0xd7a248u));
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    ebp = edi + 0x34u;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x7a23deu); CallRet r = e.call(0x4294f0u, ecx, A, 6, RET_EAX, edx); e.popchk(0x7a23deu, 6); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_BitCursor_ReadNumericFloatArray
    s0 = ld(e.rf(0xd7a248u));
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    edx = edi + 0x58u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x7a23fbu); CallRet r = e.call(0x4294f0u, ecx, A, 6, RET_EAX, edx); e.popchk(0x7a23fbu, 6); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_BitCursor_ReadNumericFloatArray
    s0 = ld(e.rf(0xce7820u));
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0xc4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x7a2419u); CallRet r = e.call(0x4293f0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x7a2419u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_BitCursor_ReadNumericFloat
    s0 = ld(e.rf(0xcf8b3cu));
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = edi + 0xf4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x7a2437u); CallRet r = e.call(0x4293f0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x7a2437u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_BitCursor_ReadNumericFloat
    s0 = ld(e.rf(0xcf8b3cu));
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    edx = edi + 0xf0u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x7a2455u); CallRet r = e.call(0x4293f0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x7a2455u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_BitCursor_ReadNumericFloat
    s0 = ld(e.rf(0xce3918u));
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0xd4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x7a2473u); CallRet r = e.call(0x4293f0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x7a2473u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_BitCursor_ReadNumericFloat
    ecx = edi + 0x28u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7a247eu); CallRet r = e.call(0x428d70u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7a247eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_BitCursor_ReadBoolean
    edx = edi + 0x25u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7a2489u); CallRet r = e.call(0x428d70u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7a2489u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_BitCursor_ReadBoolean
    eax = edi + 0x26u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7a2494u); CallRet r = e.call(0x428d70u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7a2494u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_BitCursor_ReadBoolean
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7a24a2u); CallRet r = e.call(0x428d10u, ecx, A, 2, RET_EAX, edx); e.popchk(0x7a24a2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_BitCursor_ReadUnsignedDword
    edx = e.sr32(esp + 0x14u);
    eax = edi + 0xd8u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(edi + 0x2cu, edx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7a24b7u); CallRet r = e.call(0x428d70u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7a24b7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_BitCursor_ReadBoolean
    ecx = edi + 0x27u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7a24c2u); CallRet r = e.call(0x428d70u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7a24c2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_BitCursor_ReadBoolean
    edx = edi + 0x30u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7a24cdu); CallRet r = e.call(0x428d70u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7a24cdu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_BitCursor_ReadBoolean
    eax = edi + 0xdcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7a24dbu); CallRet r = e.call(0x428d70u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7a24dbu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_BitCursor_ReadBoolean
    ebx = edi + 0x24u;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7a24e6u); CallRet r = e.call(0x428d70u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7a24e6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_BitCursor_ReadBoolean
    { u8 A = e.r8(ebx), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7a25b1;
    { u32 V = 0xcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7a24fdu); CallRet r = e.call(0x428e30u, ecx, A, 2, RET_EAX, edx); e.popchk(0x7a24fdu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_BitCursor_ReadWordBits
    eax = (u32)e.sr16(esp + 0x10u);
    { u32 A = eax, B = (u32)(e.r32(0xf89a10u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_7a251f;
    eax = (u32)(eax - e.r32(0xf89a0cu));
    edx = e.r32(0xf89a54u);
    { u32 A = eax; u32 R = A << 4; eax = R; }
    ebx = e.r32(eax + edx + 0xcu);
    goto L_7a2532;
L_7a251f:;
    eax = (u32)(eax - e.r32(0xf89a60u));
    ecx = e.r32(0xf89aa8u);
    { u32 A = eax; u32 R = A << 4; eax = R; }
    ebx = e.r32(eax + ecx + 0xcu);
L_7a2532:;
    ecx = e.r32(edi + 0x1cu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edx = edi + 0x8u;
    if (zf) goto L_7a2556;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_7a2545;
    { e.retslot(esp - 4, 0x7a2545u); CallRet r = e.call(0x6952a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7a2545u, 0); eax = r.eax; edx = r.edx; }   // BSP_Observer_UnregisterPair
L_7a2545:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edx = edi + 0x8u;
    e.w32(edx + 0x14u, ebx);
    if (zf) goto L_7a2556;
    ecx = ebx;
    { e.retslot(esp - 4, 0x7a2556u); CallRet r = e.call(0x694a60u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7a2556u, 0); eax = r.eax; edx = r.edx; }   // BSP_Observer_RegisterPair
L_7a2556:;
    ebx = e.r32(edi + 0x1cu);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_7a25b1;
    { u8 A = e.r8(ebx + 0x5eu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7a25b1;
    { u8 A = e.r8(ebx + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7a2573;
    ecx = ebx;
    { e.retslot(esp - 4, 0x7a2573u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7a2573u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_7a2573:;
    s0 = ld(e.rf(ebx + 0xfcu));
    edx = edi + 0x8u;
    s0 = xadd<PC>(s0, ld(e.rf(ebp)));
    e.wf(ebp, st32(s0));
    s0 = ld(e.rf(ebx + 0x100u));
    s0 = xadd<PC>(s0, ld(e.rf(ebp + 0x4u)));
    e.wf(ebp + 0x4u, st32(s0));
    s0 = ld(e.rf(ebx + 0x104u));
    s0 = xadd<PC>(s0, ld(e.rf(ebp + 0x8u)));
    e.wf(ebp + 0x8u, st32(s0));
    ecx = e.r32(edx + 0x14u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_7a25ad;
    { e.retslot(esp - 4, 0x7a25a6u); CallRet r = e.call(0x6952a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7a25a6u, 0); eax = r.eax; edx = r.edx; }   // BSP_Observer_UnregisterPair
    e.w32(edi + 0x1cu, 0x0u);
L_7a25ad:;
    e.w8(edi + 0x24u, 0x0u);
L_7a25b1:;
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7a25bfu); CallRet r = e.call(0x428d10u, ecx, A, 2, RET_EAX, edx); e.popchk(0x7a25bfu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_BitCursor_ReadUnsignedDword
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; eax = R; (void)R; }
    if (zf) goto L_7a263a;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; eax = R; (void)R; }
    if (zf) goto L_7a260f;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; eax = R; (void)R; }
    if (!zf) goto L_7a266f;
    { u32 V = 0x7cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7a25ddu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x7a25ddu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x18u, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, 0x1u);
    if (zf) goto L_7a2603;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7a25f9u); CallRet r = e.call(0x7a06d0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7a25f9u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GameCameraModifier_Construct
    e.sw32(esp + 0x24u, 0xffffffffu);
    goto L_7a2653;
L_7a2603:;
    eax = 0u;
    e.sw32(esp + 0x24u, 0xffffffffu);
    goto L_7a2653;
L_7a260f:;
    { u32 V = 0x64u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7a2616u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x7a2616u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x18u, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, 0x0u);
    if (zf) { e.tick(); goto L_7a2603; }
    ecx = eax;
    { e.retslot(esp - 4, 0x7a2630u); CallRet r = e.call(0x7a0650u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7a2630u, 0); edx = r.edx; eax = r.eax; }   // BSP_GoAroundModifier_Construct
    e.sw32(esp + 0x24u, 0xffffffffu);
    goto L_7a2653;
L_7a263a:;
    { u32 V = 0x2cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7a2641u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x7a2641u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_7a2651;
    ecx = eax;
    { e.retslot(esp - 4, 0x7a264fu); CallRet r = e.call(0x78e790u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7a264fu, 0); edx = r.edx; eax = r.eax; }   // BSP_OrbitInputModifier_Construct
    goto L_7a2653;
L_7a2651:;
    eax = 0u;
L_7a2653:;
    esi = eax;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_7a266f;
    ecx = e.sr32(esp + 0x2cu);
    eax = e.r32(esi);
    edx = e.r32(eax + 0x28u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7a2667u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x7a2667u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7a266fu); CallRet r = e.call(0x799de0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7a266fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_MovieKeyframe_SetModifier
L_7a266f:;
    ecx = e.sr32(esp + 0x1cu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x816650 BSP_UnitInstance_PickBodyFrameAimPoint: 203 lenh exe, ret 0x1c
template <int PC, class E> CallRet l_816650(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    esp = (u32)(esp - 0x10u);
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    if ((cf||zf)) goto L_816820;
    s0 = 1.0;
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = 0x1u;
    s0 = 0.0;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x816681u); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x816681u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    s1 = ld(e.srf(esp + 0x24u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_816820;
    x0 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_8166c8;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(esi + 0xa94u));
    { u8 A = (u8)eax; u8 R = (u8)(0u - A); cf = A != 0; eax = (eax & 0xFFFFFF00u) | (u8)(R); }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = eax, B = (u32)(0xf872d4u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8166c8;
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0xa20u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8166bcu); CallRet r = e.call(0x93a570u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8166bcu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ShipSectionList_Contains
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_8166c8;
    x0 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
    goto L_8166cb;
L_8166c8:;
    x0 = X{{0u, 0u, 0u, 0u}};
L_8166cb:;
    e.sw32(esp + 0x8u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x2cu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_816711;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(esi + 0xa74u));
    { u8 A = (u8)ecx; u8 R = (u8)(0u - A); cf = A != 0; ecx = (ecx & 0xFFFFFF00u) | (u8)(R); }
    ecx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = ecx, B = (u32)(0xf872d4u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_816711;
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0xa20u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8166ffu); CallRet r = e.call(0x93a570u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8166ffu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ShipSectionList_Contains
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_816711;
    s0 = ld(e.srf(esp + 0x8u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x2cu)));
    e.swf(esp + 0xcu, st32(s0));
    goto L_81671d;
L_816711:;
    x0 = X{{e.sr32(esp + 0x8u), 0u, 0u, 0u}};
    e.sw32(esp + 0xcu, x0.u[0]);
L_81671d:;
    x0 = X{{e.sr32(esp + 0x30u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_81675d;
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(esi + 0xa84u));
    { u8 A = (u8)edx; u8 R = (u8)(0u - A); cf = A != 0; edx = (edx & 0xFFFFFF00u) | (u8)(R); }
    edx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = edx, B = (u32)(0xf872d4u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_81675d;
    { u32 V = 0x6u; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0xa20u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x81674bu); CallRet r = e.call(0x93a570u, ecx, A, 1, RET_EAX, edx); e.popchk(0x81674bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ShipSectionList_Contains
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_81675d;
    s0 = ld(e.srf(esp + 0xcu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x10u, st32(s0));
    goto L_816769;
L_81675d:;
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    e.sw32(esp + 0x10u, x0.u[0]);
L_816769:;
    s0 = e.r64f(0xd7a268u);
    s1 = ld(e.srf(esp + 0x10u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_81681c;
    s0 = xsub<PC>(s1, s0);
    esp = (u32)(esp - 0x8u);
    ecx = 0x1u;
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    e.swf(esp + 0x4u, st32(s0));
    s0 = 0.0;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x81679bu); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x81679bu, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s1 = ld(e.srf(esp + 0x8u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_8167c7;
    x0 = X{{e.r32(esi + 0xa88u), 0u, 0u, 0u}};
    x1 = X{{e.r32(esi + 0xa8cu), 0u, 0u, 0u}};
    x2 = X{{e.r32(esi + 0xa90u), 0u, 0u, 0u}};
    goto L_816803;
L_8167c7:;
    s1 = ld(e.srf(esp + 0xcu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_8167eb;
    x0 = X{{e.r32(esi + 0xa68u), 0u, 0u, 0u}};
    x1 = X{{e.r32(esi + 0xa6cu), 0u, 0u, 0u}};
    x2 = X{{e.r32(esi + 0xa70u), 0u, 0u, 0u}};
    goto L_816803;
L_8167eb:;
    x0 = X{{e.r32(esi + 0xa78u), 0u, 0u, 0u}};
    x1 = X{{e.r32(esi + 0xa7cu), 0u, 0u, 0u}};
    x2 = X{{e.r32(esi + 0xa80u), 0u, 0u, 0u}};
L_816803:;
    eax = e.sr32(esp + 0x18u);
    e.w32(eax, x0.u[0]);
    e.w32(eax + 0x4u, x1.u[0]);
    e.w32(eax + 0x8u, x2.u[0]);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 32u); return CallRet{eax, 0.0, edx};
L_81681c:;
L_816820:;
    esi = e.r32(esi + 0x538u);
    s0 = ld(e.rf(esi + 0xa4u));
    x1 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    s1 = e.r64f(0xd7a280u);
    esp = (u32)(esp - 0x8u);
    s0 = xmul<PC>(s0, s1);
    ecx = 0x1u;
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x38u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0xa0u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.rf(esi + 0xa8u));
    esi = e.sr32(esp + 0x24u);
    s0 = xmul<PC>(s0, e.r64f(0xd7a348u));
    x0 = X{{e.r32(esi), 0u, 0u, 0u}};
    e.sw32(esp + 0x2cu, x0.u[0]);
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(x0.u[0]));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    e.swf(esp + 0x4u, st32(s0));
    e.sw32(esp, x1.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x816888u); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x816888u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.rf(esi + 0x4u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = 0x1u;
    s0 = 0.0;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8168a5u); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x8168a5u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.swf(esp + 0x1cu, st32(s0));
    x0 = X{{e.r32(esi + 0x8u), 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    e.sw32(esp + 0x24u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x24u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(x0.u[0]));
    ecx = 0x1u;
    e.sw32(esp, x1.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8168dau); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x8168dau, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    esi = e.sr32(esp + 0x20u);
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x28u)));
    s1 = xadd<PC>(s1, ld(e.rf(esi + 0x8u)));
    e.swf(esp + 0x28u, st32(s1));
    s1 = 0.0;
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_816905;
    x0 = X{{e.sr32(esp + 0x24u), 0u, 0u, 0u}};
    goto L_816913;
L_816905:;
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x24u)));
L_816913:;
    esp = (u32)(esp - 0x14u);
    e.sw32(esp + 0x38u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x38u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(0xd7a2f0u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = 1.0;
    e.swf(esp + 0x8u, st32(s0));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xce3d30u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x816946u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x816946u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    s1 = ld(e.srf(esp + 0x2cu));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x30u)));
    eax = e.sr32(esp + 0x18u);
    x0 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
    e.w32(eax + 0x8u, x0.u[0]);
    s0 = xmul<PC>(s0, s1);
    s0 = xadd<PC>(s0, ld(e.rf(esi)));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x4u)));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x4u)));
    esi = e.sr32(esp); esp += 4;
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x4u));
    e.wf(eax, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    e.wf(eax + 0x4u, st32(s0));
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 32u); return CallRet{eax, 0.0, edx};
}

// 0x82bb60 STL_UninitializedFillN_0082BB60: 42 lenh exe, ret 0x10
template <int PC, class E> CallRet l_82bb60(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc91b91u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x14u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ebx = 0u;
    e.sw32(ebp - 0x10u, esp);
    edi = edx;
    e.sw32(ebp - 0x14u, ecx);
    e.sw32(ebp - 0x18u, esi);
    e.sw32(ebp - 0x4u, ebx);
L_82bb90:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_82bbdc;
    e.sw32(ebp - 0x1cu, esi);
    e.sw32(ebp - 0x20u, esi);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(ebp - 0x4u, 0x1u);
    if (zf) goto L_82bbad;
    eax = e.sr32(ebp + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x82bbadu); CallRet r = e.call(0x82b270u, ecx, A, 1, RET_EAX, edx); e.popchk(0x82bbadu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeStringPair_CopyConstruct
L_82bbad:;
    edi = (u32)(edi - 0x1u);
    esi = (u32)(esi + 0x10u);
    e.sw8(ebp - 0x4u, (u8)ebx);
    e.sw32(ebp - 0x14u, esi);
    e.tick(); goto L_82bb90;
L_82bbdc:;
    ecx = e.sr32(ebp - 0xcu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0x839df0 STL_UninitializedCopySettingsKeyedStrings_00839DF0: 67 lenh exe, ret 0x10
template <int PC, class E> CallRet l_839df0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc928c1u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x18u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(ebp + 0x8u);
    e.sw32(ebp - 0x10u, esp);
    e.sw32(ebp - 0x18u, edx);
    e.sw32(ebp - 0x14u, ecx);
    e.sw32(ebp - 0x1cu, edi);
    e.sw32(ebp - 0x4u, 0x0u);
L_839e24:;
    { u32 A = ecx, B = (u32)(e.sr32(ebp - 0x18u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_839ec0;
    e.sw32(ebp - 0x20u, edi);
    e.sw32(ebp - 0x24u, edi);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(ebp - 0x4u, 0x1u);
    if (zf) goto L_839e89;
    eax = e.r32(ecx);
    esi = edi + 0x4u;
    ebx = ecx + 0x4u;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(edi, eax);
    e.w32(esi, 0x0u);
    e.w32(esi + 0x4u, 0x0u);
    if (zf) goto L_839e7d;
    eax = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x839e62u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x839e62u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_839e7a;
    eax = e.r32(esi);
    ecx = e.r32(ebx + 0x4u);
    edx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x839e77u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x839e77u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_839e7a:;
    ecx = e.sr32(ebp - 0x14u);
L_839e7d:;
    s0 = ld(e.rf(ecx + 0xcu));
    e.wf(edi + 0xcu, st32(s0));
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(ecx + 0x10u));
    e.w8(edi + 0x10u, (u8)eax);
L_839e89:;
    edi = (u32)(edi + 0x14u);
    ecx = (u32)(ecx + 0x14u);
    e.sw8(ebp - 0x4u, 0x0u);
    e.sw32(ebp + 0x8u, edi);
    e.sw32(ebp - 0x14u, ecx);
    e.tick(); goto L_839e24;
L_839ec0:;
    ecx = e.sr32(ebp - 0xcu);
    eax = edi;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0x9295b0 SEntity_DefaultInitSlotA4: 168 lenh exe, ret 0x0
template <int PC, class E> CallRet l_9295b0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    bool cf = false, zf = false, sf = false, of = false, pf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca71c8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x28u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    { e.retslot(esp - 4, 0x9295d2u); CallRet r = e.call(0x923860u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9295d2u, 0); edx = r.edx; }   // 
    eax = e.r32(edi + 0xc0u);
    ebx = 0u;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9297e2;
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x3u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9297e2;
    esp = (u32)(esp - 0x14u);
    eax = esp;
    e.sw32(esp + 0x24u, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9295fdu); CallRet r = e.call(0x9238a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9295fdu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // SEntity_GetSavedEntityLuaData
    ecx = esp + 0x34u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x929606u); CallRet r = e.call(0x4425c0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x929606u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_LuaReader_Construct
    esp = (u32)(esp - 0x8u);
    eax = esp;
    ecx = esp + 0x28u;
    e.sw32(esp + 0x44u, ebx);
    e.sw32(esp + 0x18u, esp);
    e.w32(eax, ebx);
    e.w32(eax + 0x4u, 0xd192b0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x929625u); CallRet r = e.call(0xbd8e20u, ecx, A, 2, RET_EAX, edx); e.popchk(0x929625u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaReader_EnterKey
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, ebx);
    e.w32(eax + 0x4u, 0xce3a0cu);
    e.sw32(esp + 0x18u, esp);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.sw32(esp + 0x20u, esp);
    e.w32(eax, ebx);
    ecx = esp + 0x28u;
    e.w32(eax + 0x4u, ecx);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    ecx = esp + 0x38u;
    e.sw8(esp + 0x54u, 0x1u);
    e.sw32(esp + 0x28u, esp);
    e.w32(eax, ebx);
    e.w32(eax + 0x4u, 0xd192a0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x929671u); CallRet r = e.call(0xbd68d0u, ecx, A, 6, RET_EAX, edx); e.popchk(0x929671u, 6); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_LuaReader_ReadFieldOrDefault
    { u32 A = e.sr32(esp + 0x18u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_92968c;
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_929684;
    eax = 0xf89ac8u;
L_929684:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x92968cu); CallRet r = e.call(0x88a330u, ecx, A, 1, RET_EAX, edx); e.popchk(0x92968cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Entity_SetThinkScriptName
L_92968c:;
    x0 = X{{0u, 0u, 0u, 0u}};
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x2u);
    e.w32(eax + 0x4u, x0.u[0]);
    e.sw32(esp + 0x18u, esp);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.sw32(esp + 0x20u, esp);
    e.w32(eax, 0x2u);
    edx = esp + 0x1cu;
    e.w32(eax + 0x4u, edx);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    ecx = esp + 0x38u;
    e.sw32(esp + 0x28u, esp);
    e.w32(eax, ebx);
    e.w32(eax + 0x4u, 0xd19298u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x9296d4u); CallRet r = e.call(0xbd68d0u, ecx, A, 6, RET_EAX, edx); e.popchk(0x9296d4u, 6); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_LuaReader_ReadFieldOrDefault
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (!pf) goto L_9296f6;
    e.w32(edi + 0x1e0u, x0.u[0]);
    e.w8(edi + 0x1dcu, 0x1u);
L_9296f6:;
    eax = e.r32(edi);
    edx = e.r32(eax + 0x148u);
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1ffu; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x929709u); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); e.popchk(0x929709u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    esp = (u32)(esp - 0x8u);
    eax = esp;
    ecx = esp + 0x28u;
    e.sw32(esp + 0x18u, esp);
    e.w32(eax, ebx);
    e.w32(eax + 0x4u, 0xd19288u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x929724u); CallRet r = e.call(0xbd8e20u, ecx, A, 2, RET_EAX, edx); e.popchk(0x929724u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaReader_EnterKey
    esi = 0u;
    edi = (u32)(edi + 0x188u);
L_929730:;
    esp = (u32)(esp - 0x8u);
    eax = esp;
    ecx = esp + 0x28u;
    e.sw32(esp + 0x1cu, esp);
    e.w32(eax, 0x1u);
    e.w32(eax + 0x4u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x92974bu); CallRet r = e.call(0xbd5eb0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x92974bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaReader_HasKey
    { u8 A = (u8)eax, B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_929777;
    esp = (u32)(esp - 0x8u);
    eax = esp;
    ecx = 0x1u;
    edx = esp + 0x18u;
    e.w32(eax, ecx);
    e.w32(eax + 0x4u, edx);
    eax = e.sr32(esp + 0x28u);
    edx = e.r32(eax + 0x10u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x929771u); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); e.popchk(0x929771u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    eax = e.sr32(esp + 0x10u);
    e.w32(edi, eax);
L_929777:;
    esi = (u32)(esi + 0x1u);
    edi = (u32)(edi + 0x4u);
    { u32 A = esi, B = (u32)(0x9u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_929730; }
    ecx = esp + 0x20u;
    { e.retslot(esp - 4, 0x92978bu); CallRet r = e.call(0xbd7a20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x92978bu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaReader_LeaveKeyThunk
    ecx = esp + 0x20u;
    { e.retslot(esp - 4, 0x929794u); CallRet r = e.call(0xbd7a20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x929794u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaReader_LeaveKeyThunk
    ecx = e.sr32(esp + 0x1cu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x3cu, (u8)ebx);
    if (zf) goto L_9297b7;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9297b0u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x9297b0u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9297b7u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x9297b7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_9297b7:;
    e.sw32(esp + 0x20u, 0xce44fcu);
    ecx = esp + 0x24u;
    e.sw32(esp + 0x3cu, 0x2u);
    { e.retslot(esp - 4, 0x9297d0u); CallRet r = e.call(0x441210u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9297d0u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObjectVector_Tidy
    ecx = e.sr32(esp + 0x34u);
    ;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x34u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_9297e2:;
    ecx = edi;
    { e.retslot(esp - 4, 0x9297e9u); CallRet r = e.call(0x928100u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9297e9u, 0); eax = r.eax; edx = r.edx; }   // SEntity_MirrorIdentityToThisTable
    ecx = e.sr32(esp + 0x34u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x34u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x931cb0 uninit_swap_move_vectors_00931cb0: 66 lenh exe, ret 0x10
template <int PC, class E> CallRet l_931cb0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca75c9u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x24u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(ebp + 0x8u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    ecx = 0u;
    e.sw32(ebp - 0x10u, esp);
    e.sw32(ebp - 0x14u, edx);
    e.sw32(ebp - 0x18u, esi);
    e.sw32(ebp - 0x2cu, ecx);
    e.sw32(ebp - 0x28u, ecx);
    e.sw32(ebp - 0x24u, ecx);
    e.sw32(ebp - 0x4u, ecx);
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
L_931cec:;
    { u32 A = edi, B = (u32)(e.sr32(ebp - 0x14u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(ebp - 0x4u, (u8)ebx);
    if (zf) goto L_931d68;
    e.sw32(ebp - 0x1cu, esi);
    e.sw32(ebp - 0x20u, esi);
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(ebp - 0x4u, 0x2u);
    if (zf) goto L_931d0f;
    eax = ebp - 0x30u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x931d0du); CallRet r = e.call(0x930ce0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x931d0du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = 0u;
L_931d0f:;
    edx = e.r32(edi + 0x4u);
    eax = e.r32(esi + 0x4u);
    e.w32(esi + 0x4u, edx);
    e.w32(edi + 0x4u, eax);
    edx = e.r32(edi + 0x8u);
    eax = e.r32(esi + 0x8u);
    e.w32(esi + 0x8u, edx);
    e.w32(edi + 0x8u, eax);
    edx = e.r32(edi + 0xcu);
    eax = e.r32(esi + 0xcu);
    e.w32(esi + 0xcu, edx);
    esi = (u32)(esi + 0x10u);
    e.w32(edi + 0xcu, eax);
    e.sw32(ebp + 0x8u, esi);
    edi = (u32)(edi + 0x10u);
    e.tick(); goto L_931cec;
L_931d68:;
    eax = e.sr32(ebp - 0x2cu);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_931d78;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x931d75u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0x931d75u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_931d78:;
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

// 0xb51090 BSP_LuminanceOwner_Initialize_D61FE0: 658 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b51090(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbff01u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x14u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ebp = 0u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x10u, ebp);
    ebx = esi + 0x228u;
    ebx = ebx;
L_b510c0:;
    ecx = ebp;
    edi = 0x1u;
    { u32 V = 0x18u; esp -= 4; e.sw32(esp, V); }
    { u32 A = edi; edi = A << (ecx & 31); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb510d0u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb510d0u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x14u, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, 0x0u);
    if (zf) goto L_b510f6;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x72u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xb510f4u); CallRet r = e.call(0xb4e020u, ecx, A, 6, RET_EAX, edx); e.popchk(0xb510f4u, 6); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_RenderTextureSurfaceOwner_Construct_D61EB8
    goto L_b510f8;
L_b510f6:;
    eax = 0u;
L_b510f8:;
    e.w32(ebx, eax);
    ebp = (u32)(ebp + 0x2u);
    ebx = (u32)(ebx + 0x4u);
    { u32 A = ebp, B = (u32)(0x8u); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.sw32(esp + 0x2cu, 0xffffffffu);
    if (cf) { e.tick(); goto L_b510c0; }
    { u32 V = 0x18u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb51114u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb51114u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x14u, eax);
    ebp = 0u;
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = 0x1u;
    e.sw32(esp + 0x2cu, ebx);
    if (zf) goto L_b5113a;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x72u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xb51138u); CallRet r = e.call(0xb4e020u, ecx, A, 6, RET_EAX, edx); e.popchk(0xb51138u, 6); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_RenderTextureSurfaceOwner_Construct_D61EB8
    goto L_b5113c;
L_b5113a:;
    eax = 0u;
L_b5113c:;
    edi = (u32)(edi | 0xffffffffu);
    { u32 V = 0x18u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x30u, edi);
    e.w32(esi + 0x238u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb51150u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb51150u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x14u, eax);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, 0x2u);
    if (zf) goto L_b51173;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x72u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xb51171u); CallRet r = e.call(0xb4e020u, ecx, A, 6, RET_EAX, edx); e.popchk(0xb51171u, 6); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_RenderTextureSurfaceOwner_Construct_D61EB8
    goto L_b51175;
L_b51173:;
    eax = 0u;
L_b51175:;
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x30u, edi);
    e.w32(esi + 0x23cu, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb51186u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb51186u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x14u, edi);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, 0x3u);
    if (zf) goto L_b511e7;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x11u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw32(esp + 0x24u, ebp);
    e.sw32(esp + 0x28u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb511afu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb511afu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b511cd;
    ecx = e.sr32(esp + 0x1cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5e1d0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb511cau); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb511cau, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b511cd:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x24u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0x4u);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb511e5u); CallRet r = e.call(0xb4e470u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb511e5u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_PostEffect20h_Construct
    goto L_b511ed;
L_b511e7:;
    ebx = e.sr32(esp + 0x10u);
    eax = 0u;
L_b511ed:;
    { u8 A = (u8)ebx, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x210u, eax);
    e.sw32(esp + 0x2cu, 0xffffffffu);
    if (zf) goto L_b51222;
    ecx = e.sr32(esp + 0x20u);
    ebx = (u32)(ebx & 0xfffffffeu);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b51222;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5121bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5121bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb51222u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb51222u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b51222:;
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb51229u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb51229u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x14u, edi);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, 0x6u);
    if (zf) goto L_b5128e;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x11u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw32(esp + 0x24u, ebp);
    e.sw32(esp + 0x28u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb51253u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb51253u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b51271;
    ecx = e.sr32(esp + 0x1cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62050u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5126eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5126eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b51271:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x24u;
    ebx = (u32)(ebx | 0x2u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0x7u);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5128cu); CallRet r = e.call(0xb4e470u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5128cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_PostEffect20h_Construct
    goto L_b51290;
L_b5128e:;
    eax = 0u;
L_b51290:;
    edi = (u32)(edi | 0xffffffffu);
    { u8 A = (u8)ebx, B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x214u, eax);
    e.sw32(esp + 0x2cu, edi);
    if (zf) goto L_b512c4;
    ecx = e.sr32(esp + 0x20u);
    ebx = (u32)(ebx & 0xfffffffdu);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b512c4;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb512bdu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb512bdu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb512c4u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb512c4u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b512c4:;
    ecx = e.sr32(esp + 0x34u);
    { e.retslot(esp - 4, 0xb512cdu); CallRet r = e.call(0xb4cb10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb512cdu, 0); edx = r.edx; eax = r.eax; }   // BSP_ShadowTextureHolder_GetTexture
    ecx = e.r32(esi + 0x214u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb512dau); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb512dau, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb512e1u); CallRet r = e.call(0xb189f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb512e1u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_SetTextureSlot
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw32(esp + 0x24u, ebp);
    e.sw32(esp + 0x28u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb512f6u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb512f6u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b51314;
    ecx = e.sr32(esp + 0x1cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5e40cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb51311u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb51311u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b51314:;
    ecx = e.r32(esi + 0x214u);
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    eax = esi + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x24u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x38u, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb51332u); CallRet r = e.call(0xb4cba0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb51332u, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb51339u); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb51339u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, edi);
    if (zf) goto L_b5135c;
    ecx = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb51355u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb51355u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5135cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5135cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b5135c:;
    ecx = e.r32(esi + 0x234u);
    { e.retslot(esp - 4, 0xb51367u); CallRet r = e.call(0xb4cb20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb51367u, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderTextureSurfaceOwner_GetPrimarySurface
    ecx = e.r32(esi + 0x214u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb51373u); CallRet r = e.call(0xb4cb70u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb51373u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PostEffect_SetColor0Surface
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb5137au); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb5137au, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x34u, edi);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, 0xau);
    if (zf) goto L_b513df;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x13u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw32(esp + 0x24u, ebp);
    e.sw32(esp + 0x28u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb513a4u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb513a4u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b513c2;
    ecx = e.sr32(esp + 0x1cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd6203cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb513bfu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb513bfu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b513c2:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x24u;
    ebx = (u32)(ebx | 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0xbu);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb513ddu); CallRet r = e.call(0xb4e470u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb513ddu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_PostEffect20h_Construct
    goto L_b513e1;
L_b513df:;
    eax = 0u;
L_b513e1:;
    edi = (u32)(edi | 0xffffffffu);
    { u8 A = (u8)ebx, B = (u8)(0x4u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x218u, eax);
    e.sw32(esp + 0x2cu, edi);
    if (zf) goto L_b51415;
    ecx = e.sr32(esp + 0x20u);
    ebx = (u32)(ebx & 0xfffffffbu);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b51415;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5140eu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5140eu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb51415u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb51415u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b51415:;
    ecx = e.r32(esi + 0x234u);
    { e.retslot(esp - 4, 0xb51420u); CallRet r = e.call(0xb4cb10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb51420u, 0); edx = r.edx; eax = r.eax; }   // BSP_ShadowTextureHolder_GetTexture
    ecx = e.r32(esi + 0x218u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5142du); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb5142du, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb51434u); CallRet r = e.call(0xb189f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb51434u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_SetTextureSlot
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw32(esp + 0x24u, ebp);
    e.sw32(esp + 0x28u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb51449u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb51449u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b51467;
    ecx = e.sr32(esp + 0x1cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5e40cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb51464u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb51464u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b51467:;
    ecx = e.r32(esi + 0x218u);
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    eax = esi + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x24u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x38u, 0xdu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb51485u); CallRet r = e.call(0xb4cba0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb51485u, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5148cu); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5148cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, edi);
    if (zf) goto L_b514af;
    ecx = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb514a8u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb514a8u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb514afu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb514afu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b514af:;
    ecx = e.r32(esi + 0x230u);
    { e.retslot(esp - 4, 0xb514bau); CallRet r = e.call(0xb4cb20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb514bau, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderTextureSurfaceOwner_GetPrimarySurface
    ecx = e.r32(esi + 0x218u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb514c6u); CallRet r = e.call(0xb4cb70u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb514c6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PostEffect_SetColor0Surface
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb514cdu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb514cdu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x34u, edi);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, 0xeu);
    if (zf) goto L_b51532;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x13u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw32(esp + 0x24u, ebp);
    e.sw32(esp + 0x28u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb514f7u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb514f7u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b51515;
    ecx = e.sr32(esp + 0x1cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd6203cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb51512u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb51512u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b51515:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x24u;
    ebx = (u32)(ebx | 0x8u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0xfu);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb51530u); CallRet r = e.call(0xb4e470u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb51530u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_PostEffect20h_Construct
    goto L_b51534;
L_b51532:;
    eax = 0u;
L_b51534:;
    edi = (u32)(edi | 0xffffffffu);
    { u8 A = (u8)ebx, B = (u8)(0x8u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x21cu, eax);
    e.sw32(esp + 0x2cu, edi);
    if (zf) goto L_b51568;
    ecx = e.sr32(esp + 0x20u);
    ebx = (u32)(ebx & 0xfffffff7u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b51568;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb51561u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb51561u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb51568u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb51568u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b51568:;
    ecx = e.r32(esi + 0x230u);
    { e.retslot(esp - 4, 0xb51573u); CallRet r = e.call(0xb4cb10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb51573u, 0); edx = r.edx; eax = r.eax; }   // BSP_ShadowTextureHolder_GetTexture
    ecx = e.r32(esi + 0x21cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb51580u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb51580u, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb51587u); CallRet r = e.call(0xb189f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb51587u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_SetTextureSlot
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw32(esp + 0x24u, ebp);
    e.sw32(esp + 0x28u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5159cu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb5159cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b515ba;
    ecx = e.sr32(esp + 0x1cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5e40cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb515b7u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb515b7u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b515ba:;
    ecx = e.r32(esi + 0x21cu);
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    eax = esi + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x24u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x38u, 0x11u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb515d8u); CallRet r = e.call(0xb4cba0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb515d8u, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb515dfu); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb515dfu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, edi);
    if (zf) goto L_b51602;
    ecx = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb515fbu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb515fbu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb51602u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb51602u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b51602:;
    ecx = e.r32(esi + 0x22cu);
    { e.retslot(esp - 4, 0xb5160du); CallRet r = e.call(0xb4cb20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb5160du, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderTextureSurfaceOwner_GetPrimarySurface
    ecx = e.r32(esi + 0x21cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb51619u); CallRet r = e.call(0xb4cb70u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb51619u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PostEffect_SetColor0Surface
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb51620u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb51620u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x34u, edi);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, 0x12u);
    if (zf) goto L_b51685;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x16u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw32(esp + 0x24u, ebp);
    e.sw32(esp + 0x28u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5164au); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb5164au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b51668;
    ecx = e.sr32(esp + 0x1cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62024u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb51665u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb51665u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b51668:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x24u;
    ebx = (u32)(ebx | 0x10u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0x13u);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb51683u); CallRet r = e.call(0xb4e470u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb51683u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_PostEffect20h_Construct
    goto L_b51687;
L_b51685:;
    eax = 0u;
L_b51687:;
    edi = (u32)(edi | 0xffffffffu);
    { u8 A = (u8)ebx, B = (u8)(0x10u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x220u, eax);
    e.sw32(esp + 0x2cu, edi);
    if (zf) goto L_b516bb;
    ecx = e.sr32(esp + 0x20u);
    ebx = (u32)(ebx & 0xffffffefu);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b516bb;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb516b4u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb516b4u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb516bbu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb516bbu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b516bb:;
    ecx = e.r32(esi + 0x22cu);
    { e.retslot(esp - 4, 0xb516c6u); CallRet r = e.call(0xb4cb10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb516c6u, 0); edx = r.edx; eax = r.eax; }   // BSP_ShadowTextureHolder_GetTexture
    ecx = e.r32(esi + 0x220u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb516d3u); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb516d3u, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb516dau); CallRet r = e.call(0xb189f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb516dau, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_SetTextureSlot
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw32(esp + 0x24u, ebp);
    e.sw32(esp + 0x28u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb516efu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb516efu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b5170d;
    ecx = e.sr32(esp + 0x1cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5e40cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5170au); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5170au, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b5170d:;
    ecx = e.r32(esi + 0x220u);
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    eax = esi + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x24u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x38u, 0x15u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5172bu); CallRet r = e.call(0xb4cba0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5172bu, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb51732u); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb51732u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, edi);
    if (zf) goto L_b51755;
    ecx = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5174eu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5174eu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb51755u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb51755u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b51755:;
    ecx = e.r32(esi + 0x228u);
    { e.retslot(esp - 4, 0xb51760u); CallRet r = e.call(0xb4cb20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb51760u, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderTextureSurfaceOwner_GetPrimarySurface
    ecx = e.r32(esi + 0x220u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb5176cu); CallRet r = e.call(0xb4cb70u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb5176cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PostEffect_SetColor0Surface
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb51773u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb51773u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x34u, edi);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, 0x16u);
    if (zf) goto L_b517d8;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x18u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw32(esp + 0x24u, ebp);
    e.sw32(esp + 0x28u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5179du); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb5179du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b517bb;
    ecx = e.sr32(esp + 0x1cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62008u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb517b8u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb517b8u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b517bb:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x24u;
    ebx = (u32)(ebx | 0x20u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x38u, 0x17u);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb517d6u); CallRet r = e.call(0xb4e470u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb517d6u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_PostEffect20h_Construct
    goto L_b517da;
L_b517d8:;
    eax = 0u;
L_b517da:;
    edi = (u32)(edi | 0xffffffffu);
    { u8 A = (u8)ebx, B = (u8)(0x20u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x224u, eax);
    e.sw32(esp + 0x2cu, edi);
    if (zf) goto L_b5180b;
    ecx = e.sr32(esp + 0x20u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b5180b;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb51804u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb51804u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5180bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5180bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b5180b:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x12u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x1cu, ebp);
    e.sw32(esp + 0x20u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb51820u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb51820u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b5183e;
    ecx = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd61ff4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5183bu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5183bu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b5183e:;
    ecx = e.r32(esi + 0x224u);
    edx = esi + 0x240u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, 0x19u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5185du); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb5185du, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb51864u); CallRet r = e.call(0xb18b20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb51864u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloatParameter
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, edi);
    if (zf) goto L_b51887;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb51880u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb51880u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb51887u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb51887u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b51887:;
    ecx = e.r32(0xf8d394u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x88u);
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x72u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0xb518a1u); CallRet r = e.call(eax, ecx, A, 5, RET_EAX, edx); e.popchk(0xb518a1u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // 
    e.w32(esi + 0x244u, eax);
    edx = e.r32(eax);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    eax = e.r32(edx + 0x30u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb518b2u); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); e.popchk(0xb518b2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = e.sr32(esp + 0x24u);
    edi = e.sr32(esp); esp += 4;
    e.w32(esi + 0x248u, eax);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x20u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x8890b0 singleton_destruct_008890b0: 3 lenh exe, ret 0x0
template <int PC, class E> CallRet l_8890b0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    e.w32(0xf87908u, 0x0u);
    e.w32(ecx, 0xce3818u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb3c960 BSP_CockpitHelper_BeginFrame: 220 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b3c960(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0xacu);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = ecx;
    eax = e.r32(ebp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b3cc74;
    { u8 A = e.r8(eax + 0x44u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    if (zf) goto L_b3c9ad;
    esi = eax;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b3cc73;
    eax = esi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3c98fu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb3c98fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b3c99b;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0xb3c99bu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb3c99bu, 0); eax = r.eax; edx = r.edx; }   // 
L_b3c99b:;
    esi = e.sr32(esp); esp += 4;
    e.w32(ebp + 0x8u, 0x0u);
    ebp = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xacu);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
L_b3c9ad:;
    esi = e.sr32(esp + 0xb8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { e.retslot(esp - 4, 0xb3c9bcu); CallRet r = e.call(0xb6fde0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb3c9bcu, 0); edx = r.edx; eax = r.eax; }   // BSP_Camera_GetViewport
    ecx = eax;
    { e.retslot(esp - 4, 0xb3c9c3u); CallRet r = e.call(0xb1f740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb3c9c3u, 0); edx = r.edx; eax = r.eax; }   // BSP_Viewport_GetSize
    ecx = e.r32(ebp + 0xcu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3c9ccu); CallRet r = e.call(0xb6fde0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3c9ccu, 0); edx = r.edx; eax = r.eax; }   // BSP_Camera_GetViewport
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3c9d3u); CallRet r = e.call(0xb1f940u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3c9d3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Viewport_SetDimensions
    s0 = ld(e.rf(esi + 0x1c4u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(ebp + 0xcu);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3c9e5u); CallRet r = e.call(0xb6fbb0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3c9e5u, 1); edx = r.edx; esp += 4; }   // BSP_Camera_SetFieldOfView
    ecx = e.r32(esi + 0x184u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(ebp + 0xcu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3c9f4u); CallRet r = e.call(0xb71940u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3c9f4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetSystemFogOwner
    s0 = ld(e.rf(esi + 0x1c8u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(ebp + 0xcu);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3ca06u); CallRet r = e.call(0xb6fbd0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3ca06u, 1); edx = r.edx; esp += 4; }   // BSP_Camera_SetAspectRatio
    ecx = e.r32(ebp + 0x8u);
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x2u);
    { u8 A = e.r8(ecx + 0x5cu), B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b3ca15;
    { e.retslot(esp - 4, 0xb3ca15u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb3ca15u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_b3ca15:;
    { u8 A = e.r8(esi + 0x5cu), B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b3ca21;
    ecx = esi;
    { e.retslot(esp - 4, 0xb3ca21u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb3ca21u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_b3ca21:;
    x0 = X{{e.r32(esi + 0x120u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1cu, x0.u[0]);
    x0 = X{{e.r32(esi + 0x124u), 0u, 0u, 0u}};
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(ebp + 0x8u);
    { u8 A = e.r8(edi + 0x5cu), B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x128u), 0u, 0u, 0u}};
    e.sw32(esp + 0x28u, x0.u[0]);
    if (!zf) goto L_b3ca5b;
    ecx = edi;
    { e.retslot(esp - 4, 0xb3ca5bu); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb3ca5bu, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_b3ca5b:;
    s0 = ld(e.rf(edi + 0x120u));
    ecx = esi;
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.rf(edi + 0x124u));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.rf(edi + 0x128u));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x28u)));
    e.swf(esp + 0x18u, st32(s0));
    { e.retslot(esp - 4, 0xb3caa4u); CallRet r = e.call(0xb6fcb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb3caa4u, 0); eax = r.eax; edx = r.edx; }   // BSP_Camera_GetViewMatrix
    x0 = X{{0u, 0u, 0u, 0u}};
    ecx = 0x10u;
    esi = eax;
    edi = esp + 0x7cu;
    for (; ecx; --ecx, esi += 4, edi += 4) e.w32(edi, e.r32(esi));
    esi = e.r32(ebp + 0x8u);
    e.sw32(esp + 0xacu, x0.u[0]);
    e.sw32(esp + 0xb0u, x0.u[0]);
    e.sw32(esp + 0xb4u, x0.u[0]);
    { u8 A = e.r8(esi + 0x5cu), B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b3cade;
    ecx = esi;
    { e.retslot(esp - 4, 0xb3cadeu); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb3cadeu, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_b3cade:;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    esi = (u32)(esi + 0xf0u);
    ecx = 0x10u;
    edi = esp + 0x3cu;
    for (; ecx; --ecx, esi += 4, edi += 4) e.w32(edi, e.r32(esi));
    ecx = e.r32(ebp + 0x8u);
    e.sw32(esp + 0x6cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    e.sw32(esp + 0x70u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    e.sw32(esp + 0x74u, x0.u[0]);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x34u);
    eax = esp + 0x3cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3cb22u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3cb22u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.r32(ebp + 0xcu);
    eax = esp + 0x7cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3cb2fu); CallRet r = e.call(0xb71490u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3cb2fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetViewMatrix
    ecx = e.r32(ebp + 0x8u);
    ecx = e.r32(ecx + 0xa4u);
    { e.retslot(esp - 4, 0xb3cb3du); CallRet r = e.call(0xb72110u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb3cb3du, 0); edx = r.edx; eax = r.eax; }   // BSP_Scene_GetLightingOwner
    s0 = 1.0;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(ebp + 0x8u);
    e.swf(esp, st32(s0));
    esi = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb3cb4fu); CallRet r = e.call(0xb6da70u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb3cb4fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SceneNode_SetVisibilityFactor
    eax = e.r32(0xf8bbf0u);
    { u8 A = e.r8(eax + 0xcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b3cc71;
    { u8 A = e.r8(eax + 0xdu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b3cc71;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b3cc71;
    edx = e.r32(esi + 0x1cu);
    edi = e.r32(edx);
    { u32 A = edi, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b3cb7e;
    { e.retslot(esp - 4, 0xb3cb7eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb3cb7eu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b3cb7e:;
    ecx = e.r32(edi + 0x8u);
    { e.retslot(esp - 4, 0xb3cb86u); CallRet r = e.call(0xb7aab0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb3cb86u, 0); edx = r.edx; eax = r.eax; }   // BSP_Light_GetShadowMapOwner
    edi = eax;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b3cc71;
    ecx = e.r32(ebp + 0x8u);
    eax = e.r32(ecx);
    eax = e.r32(eax + 0x44u);
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3cb9fu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3cb9fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    esi = e.r32(ebp + 0xcu);
    { u8 A = e.r8(esi + 0x5cu), B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
    e.sw32(esp + 0x38u, x0.u[0]);
    if (!zf) goto L_b3cbb9;
    ecx = esi;
    { e.retslot(esp - 4, 0xb3cbb9u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb3cbb9u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_b3cbb9:;
    s0 = ld(e.rf(esi + 0x120u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(esi + 0x124u));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(esi + 0x128u));
    esi = e.r32(ebp + 0xcu);
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = ld(e.srf(esp + 0x38u));
    s2 = s1;
    s0 = xadd<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x20u, st32(s1));
    s1 = ld(e.srf(esp + 0x14u));
    s1 = xadd<PC>(s1, s0);
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.srf(esp + 0x18u));
    s1 = xadd<PC>(s1, s0);
    e.swf(esp + 0x28u, st32(s1));
    { u8 A = e.r8(esi + 0x5cu), B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b3cc12;
    ecx = esi;
    { e.retslot(esp - 4, 0xb3cc0eu); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb3cc0eu, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
    s0 = ld(e.srf(esp + 0x38u));
L_b3cc12:;
    s1 = ld(e.rf(esi + 0x120u));
    eax = e.r32(ebp + 0xcu);
    e.swf(esp + 0x10u, st32(s1));
    ecx = esp + 0x20u;
    s1 = ld(e.rf(esi + 0x124u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(ebp + 0x8u);
    e.swf(esp + 0x18u, st32(s1));
    s1 = ld(e.rf(esi + 0x128u));
    edx = esp + 0x30u;
    e.swf(esp + 0x1cu, st32(s1));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    s1 = ld(e.srf(esp + 0x18u));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    s1 = xsub<PC>(s1, s0);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.srf(esp + 0x24u));
    s1 = xsub<PC>(s1, s0);
    e.swf(esp + 0x40u, st32(s1));
    s0 = xsub<PC>(ld(e.srf(esp + 0x28u)), s0);
    e.swf(esp + 0x44u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb3cc65u); CallRet r = e.call(0xa8e180u, ecx, A, 4, RET_EAX, edx); e.popchk(0xb3cc65u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_DirectionalShadowOwner_RenderSingleView
    { e.retslot(esp - 4, 0xb3cc6au); CallRet r = e.call(0x4c11f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb3cc6au, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderCommandQueue_GetSingleton
    ecx = eax;
    { e.retslot(esp - 4, 0xb3cc71u); CallRet r = e.call(0xb1e6d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb3cc71u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderCommandQueue_ExecuteAndPopLast
L_b3cc71:;
    edi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
L_b3cc73:;
    esi = e.sr32(esp); esp += 4;
L_b3cc74:;
    ebp = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xacu);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb540b0 BSP_DepthDownscalePass_Initialize: 159 lenh exe, ret 0x10
template <int PC, class E> CallRet l_b540b0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc00e7u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x1cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb540dbu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb540dbu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x14u, esi);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, ebx);
    if (zf) goto L_b5411a;
    { u32 V = 0xd620c0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb540fau); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb540fau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x24u;
    ebx = 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0x40u, 0x1u);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb54118u); CallRet r = e.call(0xb4e470u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb54118u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_PostEffect20h_Construct
    goto L_b5411c;
L_b5411a:;
    eax = 0u;
L_b5411c:;
    { u8 A = (u8)ebx, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(edi + 0x8u, eax);
    e.sw32(esp + 0x34u, 0xffffffffu);
    if (zf) goto L_b5414b;
    ecx = e.sr32(esp + 0x20u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5414b;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb54144u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb54144u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5414bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5414bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b5414b:;
    ebx = e.sr32(esp + 0x40u);
    ecx = ebx + ebx;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x40u, ecx);
    s0 = (double)(i32)e.sr32(esp + 0x40u);
    if ((sf==of)) goto L_b54164;
    s0 = xadd<PC>(s0, e.r64f(0xd57da0u));
L_b54164:;
    s1 = e.r64f(0xd7a280u);
    ebp = e.sr32(esp + 0x44u);
    s2 = s1;
    edx = ebp + ebp;
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    s0 = xdiv<PC>(s2, s0);
    e.sw32(esp + 0x40u, edx);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x1cu, st32(s1));
    s1 = (double)(i32)e.sr32(esp + 0x40u);
    if ((sf==of)) goto L_b5418e;
    s1 = xadd<PC>(s1, e.r64f(0xd57da0u));
L_b5418e:;
    s0 = xdiv<PC>(s0, s1);
    x0 = X{{0u, 0u, 0u, 0u}};
    esi = edi + 0x10u;
    eax = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.w32(esi + 0x8u, x0.u[0]);
    e.w32(esi + 0xcu, x0.u[0]);
    e.sw32(esp + 0x1cu, eax);
    e.sw32(esp + 0x20u, eax);
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.wf(esi, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    e.wf(esi + 0x4u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb541c8u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb541c8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b541e6;
    ecx = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5e40cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb541e3u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb541e3u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b541e6:;
    ecx = e.r32(edi + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x40u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb541feu); CallRet r = e.call(0xb4cba0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb541feu, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb54205u); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb54205u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x18u);
    esi = (u32)(esi | 0xffffffffu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, esi);
    if (zf) goto L_b5422b;
    ecx = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb54224u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb54224u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5422bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb5422bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b5422b:;
    ecx = e.sr32(esp + 0x3cu);
    { e.retslot(esp - 4, 0xb54234u); CallRet r = e.call(0xb4cb10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb54234u, 0); edx = r.edx; eax = r.eax; }   // BSP_ShadowTextureHolder_GetTexture
    ecx = e.r32(edi + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5423fu); CallRet r = e.call(0xb4cba0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb5423fu, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderChild_GetMaterial14
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb54246u); CallRet r = e.call(0xb189f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb54246u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_SetTextureSlot
    { u32 V = 0x18u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb5424du); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb5424du, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x40u, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, 0x4u);
    if (zf) goto L_b54276;
    ecx = e.sr32(esp + 0x48u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xb54274u); CallRet r = e.call(0xb4e020u, ecx, A, 6, RET_EAX, edx); e.popchk(0xb54274u, 6); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_RenderTextureSurfaceOwner_Construct_D61EB8
    goto L_b54278;
L_b54276:;
    eax = 0u;
L_b54278:;
    ecx = eax;
    e.sw32(esp + 0x34u, esi);
    e.w32(edi + 0xcu, eax);
    { e.retslot(esp - 4, 0xb54286u); CallRet r = e.call(0xb4cb20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb54286u, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderTextureSurfaceOwner_GetPrimarySurface
    ecx = e.r32(edi + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb5428fu); CallRet r = e.call(0xb4cb70u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb5428fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PostEffect_SetColor0Surface
    ecx = e.sr32(esp + 0x2cu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x28u);
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0xbeb2c0 BSP_SaveStorage_Initialize: 262 lenh exe, ret 0x0
template <int PC, class E> CallRet l_beb2c0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc72ffu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x120u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x24u, ebp);
    { e.retslot(esp - 4, 0xbeb2e9u); CallRet r = e.call(0xbd47b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbeb2e9u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_ConstructBase
    ebx = 0u;
    e.w32(ebp, 0xd68c10u);
    e.sw32(esp + 0x134u, ebx);
    e.w32(ebp + 0x530u, ebx);
    e.w32(ebp + 0x534u, ebx);
    e.w32(ebp + 0x538u, ebx);
    e.w32(ebp + 0x53cu, ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x30u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x144u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xbeb329u); CallRet r = e.call(e.r32(0xce22f0u), ecx, A, 4, RET_EAX, edx); e.popchk(0xbeb329u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x17u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x1cu, ebx);
    e.sw32(esp + 0x20u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbeb33eu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbeb33eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x18u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_beb35c;
    ecx = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd15af0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbeb359u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbeb359u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_beb35c:;
    eax = esp + 0x28u;
    e.sw8(esp + 0x134u, 0x3u);
    e.sw32(esp + 0xcu, ebx);
    e.sw32(esp + 0x10u, ebx);
    edx = eax + 0x1u;
L_beb373:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_beb373; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbeb38bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbeb38bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x14u);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_beb3a9;
    edx = e.sr32(esp + 0x10u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x30u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbeb3a6u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbeb3a6u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_beb3a9:;
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x24u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw8(esp + 0x140u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbeb3c4u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbeb3c4u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x138u, 0x6u);
    if (zf) goto L_beb3e7;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbeb3e0u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbeb3e0u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbeb3e7u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbeb3e7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_beb3e7:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x138u, 0x7u);
    if (zf) goto L_beb40a;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbeb403u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbeb403u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbeb40au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbeb40au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_beb40a:;
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_beb417;
    eax = 0x109db8cu;
L_beb417:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbeb41fu); CallRet r = e.call(e.r32(0xce227cu), ecx, A, 2, RET_EAX, edx); e.popchk(0xbeb41fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, ebx);
    e.sw32(esp + 0x24u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbeb434u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbeb434u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x1cu);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x18u);
    if (zf) goto L_beb452;
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd68c5cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbeb44fu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbeb44fu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_beb452:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x138u, 0x8u);
    if (zf) goto L_beb487;
    eax = e.sr32(esp + 0x20u);
    ebp = eax;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + edi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbeb472u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbeb472u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ecx = e.sr32(esp + 0x24u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + ebp);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbeb480u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbeb480u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    ebp = e.sr32(esp + 0x34u);
    esp = (u32)(esp + 0xcu);
L_beb487:;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x138u, 0x7u);
    if (zf) goto L_beb4a6;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = (u32)(edi + 0x1u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbeb49fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbeb49fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbeb4a6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbeb4a6u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_beb4a6:;
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_beb4b3;
    eax = 0x109db8cu;
L_beb4b3:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbeb4bbu); CallRet r = e.call(e.r32(0xce227cu), ecx, A, 2, RET_EAX, edx); e.popchk(0xbeb4bbu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    edx = esp + 0x20u;
    esi = ebp + 0x530u;
    { u32 A = esi, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_beb4f1;
    eax = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbeb4d7u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbeb4d7u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.sr32(esp + 0x20u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_beb4f1;
    eax = e.r32(esi);
    ecx = e.sr32(esp + 0x24u);
    edx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbeb4eeu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbeb4eeu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_beb4f1:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbeb506u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbeb506u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_beb524;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd68c58u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbeb521u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbeb521u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_beb524:;
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0x140u, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbeb53du); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbeb53du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    esi = eax;
    edi = ebp + 0x538u;
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x138u, 0xau);
    if (zf) goto L_beb574;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbeb55du); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbeb55du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_beb574;
    eax = e.r32(edi);
    ecx = e.r32(esi + 0x4u);
    edx = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbeb571u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbeb571u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_beb574:;
    ecx = e.sr32(esp + 0x1cu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x138u, 0x9u);
    esi = e.sr32(esp); esp += 4;
    if (zf) goto L_beb59c;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbeb595u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbeb595u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbeb59cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbeb59cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_beb59c:;
    ecx = e.sr32(esp + 0x10u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x134u, 0x7u);
    if (zf) goto L_beb5c3;
    eax = e.sr32(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbeb5bcu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbeb5bcu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbeb5c3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbeb5c3u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_beb5c3:;
    ecx = e.sr32(esp + 0x20u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x134u, 0x2u);
    if (zf) goto L_beb5ea;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbeb5e3u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbeb5e3u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbeb5eau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbeb5eau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_beb5ea:;
    ecx = e.sr32(esp + 0x12cu);
    edi = e.sr32(esp); esp += 4;
    eax = ebp;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x12cu);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

}  // namespace ac
