#pragma once
// SINH TU DONG boi tools\fxlift.py - khong sua tay
#include "ll_lift.h"
namespace lua_lift {

// 0x927f60 BSP_MissionScoring_NotifyEntity: 67 lenh exe, ret 0x0
template <int PC, class E> CallRet l_927f60(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(0xf876a4u));
    x0 = X{{e.r32(0xf876a4u), 0u, 0u, 0u}};
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    s0 = xsub<PC>(s0, ld(e.rf(esi + 0x1d0u)));
    eax = e.r32(esi);
    edx = e.r32(eax + 0x5cu);
    { u32 V = 0xfu; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0xcu, st32(s0));
    e.w32(esi + 0x1d0u, x0.u[0]);
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x927f90u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_927fea;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(esi + 0x9d4u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_927fe7;
    ecx = esi;
    { e.retslot(esp - 4, 0x927fa6u); CallRet r = e.call(0x7b8ad0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_Unit_IsSquadronFlightLeader
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_927fe7;
    eax = 0u;
    { u32 A = e.r32(edi + 0x3ccu), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_927fe9;
    edx = edi + 0x3d0u;
    ebx = ebx;
L_927fc0:;
    { u32 A = eax, B = (u32)(0x4u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) goto L_927fc9;
    ecx = e.r32(edx);
    goto L_927fcb;
L_927fc9:;
    ecx = 0u;
L_927fcb:;
    s0 = ld(e.rf(esi + 0x1d0u));
    eax = (u32)(eax + 0x1u);
    e.wf(ecx + 0x1d0u, st32(s0));
    edx = (u32)(edx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(edi + 0x3ccu)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_927fc0; }
    goto L_927fe9;
L_927fe7:;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
L_927fe9:;
    edi = e.sr32(esp); esp += 4;
L_927fea:;
    { u32 A = e.r32(esi + 0x1acu), B = (u32)(0x7u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) goto L_928027;
    eax = e.r32(esi);
    edx = e.r32(eax + 0x5cu);
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x927ffeu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_928027;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_928027;
    s0 = ld(e.srf(esp + 0x8u));
    eax = e.r32(esi + 0x1acu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(0xe188a8u);
    e.swf(esp, st32(s0));
    ecx = e.r32(ecx + 0x21a0u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x928027u); CallRet r = e.call(0x90ed40u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_MissionScoring_AddUnitFloat
L_928027:;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x928a00 BSP_MissionEntity_CreateLuaSelfTable: 187 lenh exe, ret 0x0
template <int PC, class E> CallRet l_928a00(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca7078u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x4cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    { e.retslot(esp - 4, 0x928a23u); CallRet r = e.call(0x927050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_MissionEntity_ApplySpawnDescriptor
    eax = (u32)e.r16(edi + 0x174u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x928a34u); CallRet r = e.call(0x4260b0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_FromInt
    ebp = eax;
    esi = edi + 0x178u;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x64u, 0x0u);
    ebx = 0x1u;
    if (zf) goto L_928a72;
    eax = e.r32(ebp);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x928a59u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebp), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_928a72;
    eax = e.r32(esi);
    ecx = e.r32(ebp + 0x4u);
    edx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x928a6fu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_928a72:;
    ecx = e.sr32(esp + 0x1cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x64u, 0xffffffffu);
    if (zf) goto L_928a98;
    eax = e.sr32(esp + 0x18u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x928a91u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x928a98u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_928a98:;
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x928aa4u); CallRet r = e.call(0x927b40u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_MissionEntity_LuaSelfObject
    eax = e.r32(edi + 0xc0u);
    ebp = 0u;
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x64u, ebx);
    if (zf) goto L_928abe;
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x3u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_928bee;
L_928abe:;
    ecx = esp + 0x20u;
    { e.retslot(esp - 4, 0x928ac7u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_928b1f;
    ecx = e.r32(0xe188a8u);
    edx = esp + 0x48u;
    ecx = (u32)(ecx + 0x1a0cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x928ae1u); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xce7494u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x6cu, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x928af7u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x68u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x928b04u); CallRet r = e.call(0xb67350u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_SetNil
    ecx = esp + 0x34u;
    e.sw8(esp + 0x64u, 0x2u);
    { e.retslot(esp - 4, 0x928b12u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x48u;
    e.sw8(esp + 0x64u, (u8)ebx);
    { e.retslot(esp - 4, 0x928b1fu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_928b1f:;
    ecx = e.r32(0xe188a8u);
    edx = esp + 0x34u;
    ecx = (u32)(ecx + 0x1a0cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x928b35u); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xce7494u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x6cu, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x928b4bu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x68u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x928b58u); CallRet r = e.call(0xb67580u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_SetNewTable
    ecx = esp + 0x48u;
    e.sw8(esp + 0x64u, 0x4u);
    { e.retslot(esp - 4, 0x928b66u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x34u;
    e.sw8(esp + 0x64u, (u8)ebx);
    { e.retslot(esp - 4, 0x928b73u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    edx = esp + 0x48u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x928b7fu); CallRet r = e.call(0x927b40u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_MissionEntity_LuaSelfObject
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw8(esp + 0x68u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x928b8eu); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0x48u;
    e.sw8(esp + 0x64u, (u8)ebx);
    { e.retslot(esp - 4, 0x928b9bu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce59b4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x928baau); CallRet r = e.call(0xb67630u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetString
    { u32 V = 0xcf829cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x928bb8u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    e.sw8(esp + 0x6cu, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x928bccu); CallRet r = e.call(0xb673a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetBoolean
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x64u, (u8)ebx);
    if (zf) goto L_928bee;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x928be7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x928beeu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_928bee:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebp);
    e.sw32(esp + 0x1cu, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x928c02u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_928c20;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcfad08u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x928c1du); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_928c20:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    e.sw8(esp + 0x6cu, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x928c34u); CallRet r = e.call(0xb67530u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetLightUserdata
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x64u, (u8)ebx);
    if (zf) goto L_928c56;
    eax = e.sr32(esp + 0x10u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x928c4fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x928c56u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_928c56:;
    ecx = esp + 0x20u;
    e.sw32(esp + 0x64u, 0xffffffffu);
    { e.retslot(esp - 4, 0x928c67u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x5cu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x58u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x928c80 BSP_MissionEntity_OnKilledReleaseLuaSelf: 200 lenh exe, ret 0x0
template <int PC, class E> CallRet l_928c80(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.fs_r32(0u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca70d0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x44u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0x178u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_928ed9;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x928cafu); CallRet r = e.call(0x4c1570u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_MissionEntityLock_Get
    edi = e.r32(eax + 0x4u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, 0xce37fcu);
    e.sw32(esp + 0x14u, edi);
    if (zf) goto L_928ccd;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x928cc9u); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(edi + 0x18u, (u32)(e.r32(edi + 0x18u) + 0x1u));
L_928ccd:;
    eax = esp + 0x38u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x58u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x928ce1u); CallRet r = e.call(0x927b40u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_MissionEntity_LuaSelfObject
    { u32 V = 0xcfad08u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xcu;
    e.sw8(esp + 0x58u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x928cf4u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xcu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    e.sw8(esp + 0x5cu, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x928d09u); CallRet r = e.call(0xb67530u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetLightUserdata
    ecx = e.sr32(esp + 0xcu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x54u, 0x1u);
    if (zf) goto L_928d2d;
    eax = e.sr32(esp + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x928d26u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x928d2du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_928d2d:;
    { u32 V = 0xd19454u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xcu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x928d3bu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    edx = esp + 0x8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    e.sw8(esp + 0x58u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x928d4eu); CallRet r = e.call(0xb67580u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_SetNewTable
    ecx = e.sr32(esp + 0xcu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x54u, 0x1u);
    if (zf) goto L_928d72;
    eax = e.sr32(esp + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x928d6bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x928d72u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_928d72:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd19454u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x2cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x44u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x928d86u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x4u);
    e.sw8(esp + 0x58u, (u8)ebx);
    if (!zf) goto L_928d9c;
    ecx = esi;
    { e.retslot(esp - 4, 0x928d9cu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_928d9c:;
    x0 = X{{e.r32(esi + 0x100u), 0u, 0u, 0u}};
    s0 = ld(e.rf(esi + 0xfcu));
    e.sw32(esp + 0x20u, x0.u[0]);
    e.swf(esp + 0x1cu, st32(s0));
    x0 = X{{e.r32(esi + 0x104u), 0u, 0u, 0u}};
    { u32 V = 0xceb488u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    e.sw32(esp + 0x28u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x928dd0u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    s0 = ld(e.srf(esp + 0x1cu));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    e.swf(esp, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    e.sw8(esp + 0x60u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x928debu); CallRet r = e.call(0xb67400u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetNumberField
    ecx = e.sr32(esp + 0x10u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x58u, (u8)ebx);
    if (zf) goto L_928e0e;
    eax = e.sr32(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x928e07u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x928e0eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_928e0e:;
    { u32 V = 0xd045f8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x928e1cu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    s0 = ld(e.srf(esp + 0x20u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x10u;
    e.swf(esp, st32(s0));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    e.sw8(esp + 0x60u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x928e37u); CallRet r = e.call(0xb67400u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetNumberField
    ecx = e.sr32(esp + 0x10u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x58u, (u8)ebx);
    if (zf) goto L_928e5a;
    eax = e.sr32(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x928e53u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x928e5au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_928e5a:;
    { u32 V = 0xcfd718u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x928e68u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    s0 = ld(e.srf(esp + 0x24u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x10u;
    e.swf(esp, st32(s0));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    e.sw8(esp + 0x60u, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x928e83u); CallRet r = e.call(0xb67400u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetNumberField
    ecx = e.sr32(esp + 0x10u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x58u, (u8)ebx);
    ebx = e.sr32(esp); esp += 4;
    if (zf) goto L_928ea7;
    eax = e.sr32(esp + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x928ea0u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x928ea7u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_928ea7:;
    ecx = esp + 0x24u;
    e.sw8(esp + 0x54u, 0x1u);
    { e.retslot(esp - 4, 0x928eb5u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x38u;
    e.sw8(esp + 0x54u, 0x0u);
    { e.retslot(esp - 4, 0x928ec3u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = (u32)(eax | 0xffffffffu);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x54u, eax);
    if (zf) goto L_928ed8;
    e.w32(edi + 0x18u, (u32)(e.r32(edi + 0x18u) + eax));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x928ed8u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_928ed8:;
    edi = e.sr32(esp); esp += 4;
L_928ed9:;
    { u32 A = e.r32(esi + 0x154u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ecx = e.r32(esi + 0xc4u);
    ecx = e.r32(ecx * 4 + 0xe0cd80u);
    if (zf) goto L_928f00;
    eax = e.r32(esi + 0x158u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_928f05;
    eax = 0xf89ac8u;
    goto L_928f05;
L_928f00:;
    eax = 0xce3870u;
L_928f05:;
    edx = (u32)e.r16(esi + 0x174u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd19438u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x928f19u); CallRet r = e.call(0x4254b0u, ecx, A, 4, RET_EAX, edx); edx = r.edx; }   // 
    esp = (u32)(esp + 0x10u);
    { u32 A = e.r32(esi + 0x30u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_928f2e;
    eax = e.r32(esi);
    edx = e.r32(eax + 0x134u);
    ecx = esi;
    { e.retslot(esp - 4, 0x928f2eu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_928f2e:;
    ecx = esi;
    { e.retslot(esp - 4, 0x928f35u); CallRet r = e.call(0x923050u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; }   // 
    ecx = e.sr32(esp + 0x48u);
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x50u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x928f50 BSP_MissionEntity_SetPartyRaceLuaMirror: 102 lenh exe, ret 0xc
template <int PC, class E> CallRet l_928f50(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca70f8u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x1cu);
    eax = e.sr32(esp + 0x34u);
    edx = e.sr32(esp + 0x2cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ecx = e.sr32(esp + 0x38u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x928f82u); CallRet r = e.call(0x923b80u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Entity_SetPartyRace
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x928f8eu); CallRet r = e.call(0x927b40u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_MissionEntity_LuaSelfObject
    ebx = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    e.sw32(esp + 0x34u, ebx);
    e.sw32(esp + 0x10u, ebx);
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x928fa9u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0xcu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_928fc7;
    ecx = e.sr32(esp + 0x8u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce8ee0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x928fc4u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_928fc7:;
    edx = e.r32(esi + 0x58u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw8(esp + 0x34u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x928fdeu); CallRet r = e.call(0xb67460u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetNativeStringInteger
    ecx = e.sr32(esp + 0xcu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, (u8)ebx);
    if (zf) goto L_929001;
    eax = e.sr32(esp + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x928ffau); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x929001u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_929001:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    e.sw32(esp + 0x10u, ebx);
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x929016u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0xcu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_929034;
    ecx = e.sr32(esp + 0x8u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce5804u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x929031u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_929034:;
    edx = e.r32(esi + 0x54u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw8(esp + 0x34u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x92904bu); CallRet r = e.call(0xb67460u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetNativeStringInteger
    ecx = e.sr32(esp + 0xcu);
    esi = e.sr32(esp); esp += 4;
    e.sw8(esp + 0x28u, (u8)ebx);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp); esp += 4;
    if (zf) goto L_92906f;
    eax = e.sr32(esp);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x929068u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x92906fu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_92906f:;
    ecx = esp + 0x8u;
    e.sw32(esp + 0x24u, 0xffffffffu);
    { e.retslot(esp - 4, 0x929080u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x1cu);
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x28u);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0x9290a0 BSP_MissionEntity_RegisterLuaScript: 46 lenh exe, ret 0x10
template <int PC, class E> CallRet l_9290a0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.fs_r32(0u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca711eu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x8u);
    { u8 A = e.r8(0xf89ad0u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    if (!zf) goto L_929112;
    e.w32(0xf89ad0u, (u32)(e.r32(0xf89ad0u) | 0x1u));
    { u32 V = 0xd19464u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x8u;
    e.sw32(esp + 0x18u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9290e1u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.sr32(esp + 0x8u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(0xf89accu, 0x0u);
    if (zf) goto L_92910a;
    eax = e.sr32(esp + 0x4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x929103u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x92910au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_92910a:;
    e.sw32(esp + 0x14u, 0xffffffffu);
L_929112:;
    eax = e.sr32(esp + 0x28u);
    ecx = e.sr32(esp + 0x24u);
    edx = e.sr32(esp + 0x20u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.sr32(esp + 0x20u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(0xe188a8u);
    ecx = e.r32(ecx + 0x1a08u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edi = (u32)(edi + 0x178u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x92913eu); CallRet r = e.call(0x887e50u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_MissionLuaHost_CallNamedThreadSafe
    ecx = e.sr32(esp + 0xcu);
    edi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0x929150 BSP_EntityThink_CallScriptFunction: 39 lenh exe, ret 0x0
template <int PC, class E> CallRet l_929150(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.fs_r32(0u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca7138u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0x1d8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9291c0;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x8u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x92917fu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x24u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x929199u); CallRet r = e.call(0x9290a0u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_MissionEntity_RegisterLuaScript
    eax = e.sr32(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14u, 0xffffffffu);
    if (zf) goto L_9291c0;
    ecx = e.sr32(esp + 0x4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9291b9u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9291c0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_9291c0:;
    ecx = e.sr32(esp + 0xcu);
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x929800 BSP_MissionEntity_PublishLuaDead: 221 lenh exe, ret 0x0
template <int PC, class E> CallRet l_929800(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.fs_r32(0u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca7246u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x8cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0x178u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = esi + 0x178u;
    ebx = 0u;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_929b46;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x92983cu); CallRet r = e.call(0x4c1570u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_MissionEntityLock_Get
    ebp = e.r32(eax + 0x4u);
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x48u, 0xce37fcu);
    e.sw32(esp + 0x4cu, ebp);
    if (zf) goto L_92985a;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x929856u); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(ebp + 0x18u, (u32)(e.r32(ebp + 0x18u) + 0x1u));
L_92985a:;
    eax = esp + 0x50u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0xa8u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x92986du); CallRet r = e.call(0x927b40u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_MissionEntity_LuaSelfObject
    { u32 V = 0xcf829cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw8(esp + 0xa8u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x929883u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    e.sw8(esp + 0xacu, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x92989bu); CallRet r = e.call(0xb673a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetBoolean
    ecx = e.sr32(esp + 0x2cu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xa4u, 0x1u);
    if (zf) goto L_9298c2;
    eax = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9298bbu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9298c2u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_9298c2:;
    eax = e.r32(esi + 0x70u);
    eax = e.r32(eax * 4 + 0xe0cf04u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd19494u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9298dbu); CallRet r = e.call(0xb66790u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetCString
    { u32 A = e.r32(esi + 0x1d8u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_929b0d;
    e.sw32(esp + 0x1cu, ebx);
    e.sw32(esp + 0x20u, ebx);
    e.sw32(esp + 0x24u, ebx);
    ecx = esp + 0x10u;
    e.sw8(esp + 0xa4u, 0x3u);
    { e.retslot(esp - 4, 0x929904u); CallRet r = e.call(0x6edea0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_MissionLuaVariant_AllocateLinkRecord
    e.sw32(esp + 0x14u, eax);
    e.w8(eax + 0x31u, 0x1u);
    eax = e.sr32(esp + 0x14u);
    e.w32(eax + 0x4u, eax);
    eax = e.sr32(esp + 0x14u);
    e.w32(eax, eax);
    eax = e.sr32(esp + 0x14u);
    e.w32(eax + 0x8u, eax);
    e.sw32(esp + 0x18u, ebx);
    { u32 V = 0xcfacfcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    e.sw8(esp + 0xa8u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x92993au); CallRet r = e.call(0x884d90u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // lua_key_construct_text_00884d90
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x68u;
    e.sw8(esp + 0xa8u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x92994cu); CallRet r = e.call(0x884a00u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // variant_construct_int_00884a00
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x38u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x80u;
    e.sw8(esp + 0xacu, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x929966u); CallRet r = e.call(0x6ee0d0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaVariantPair_Construct
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x2cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw8(esp + 0xacu, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x92997du); CallRet r = e.call(0x6ee4e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaVariantMap_InsertUnique
    ecx = esp + 0x78u;
    e.sw8(esp + 0xa4u, 0x6u);
    { e.retslot(esp - 4, 0x92998eu); CallRet r = e.call(0x6ee040u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_MissionLuaVariantMap_DestroyNode
    ecx = esp + 0x64u;
    e.sw8(esp + 0xa4u, 0x5u);
    { e.retslot(esp - 4, 0x92999fu); CallRet r = e.call(0x884af0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // variant_destruct_00884af0
    eax = e.sr32(esp + 0x3cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xa4u, 0x4u);
    if (zf) goto L_9299c6;
    ecx = e.sr32(esp + 0x38u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9299bfu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9299c6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_9299c6:;
    { u32 V = 0xce59b4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9299d4u); CallRet r = e.call(0x884d90u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // lua_key_construct_text_00884d90
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x68u;
    e.sw8(esp + 0xa8u, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9299e6u); CallRet r = e.call(0x884fc0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // variant_construct_string_00884fc0
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x80u;
    e.sw8(esp + 0xacu, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x929a00u); CallRet r = e.call(0x6ee0d0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaVariantPair_Construct
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x2cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw8(esp + 0xacu, 0xau);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x929a17u); CallRet r = e.call(0x6ee4e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaVariantMap_InsertUnique
    ecx = esp + 0x78u;
    e.sw8(esp + 0xa4u, 0x9u);
    { e.retslot(esp - 4, 0x929a28u); CallRet r = e.call(0x6ee040u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_MissionLuaVariantMap_DestroyNode
    ecx = esp + 0x64u;
    e.sw8(esp + 0xa4u, 0x8u);
    { e.retslot(esp - 4, 0x929a39u); CallRet r = e.call(0x884af0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // variant_destruct_00884af0
    eax = e.sr32(esp + 0x3cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xa4u, 0x4u);
    if (zf) goto L_929a60;
    ecx = e.sr32(esp + 0x38u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x929a59u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x929a60u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_929a60:;
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x929a6eu); CallRet r = e.call(0x886840u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // variant_construct_map_00886840
    ecx = esp + 0x34u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0xa8u, 0xbu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x929a84u); CallRet r = e.call(0x6edf00u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaVariantVector_PushBack
    ecx = esp + 0x34u;
    e.sw8(esp + 0xa4u, 0x4u);
    { e.retslot(esp - 4, 0x929a95u); CallRet r = e.call(0x884af0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // variant_destruct_00884af0
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x929aa1u); CallRet r = e.call(0x9291d0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_EntityInvokeThinkOnce
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = 0xf89ab0u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x929aacu); CallRet r = e.call(0x928300u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_EntityList_EraseByEntity
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = 0xf89abcu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x929ab7u); CallRet r = e.call(0x928300u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_EntityList_EraseByEntity
    eax = e.sr32(esp + 0x14u);
    edx = e.r32(eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x38u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0xb8u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x929ad9u); CallRet r = e.call(0x6ee960u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // 
    ecx = e.sr32(esp + 0x14u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x929ae3u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    e.sw8(esp + 0xa8u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x929b00u); CallRet r = e.call(0x6b88e0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaVariantVector_Resize
    edx = e.sr32(esp + 0x1cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x929b0au); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_929b0d:;
    eax = e.r32(esi + 0x1d8u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_929b26;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x929b1du); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    e.w32(esi + 0x1d8u, ebx);
L_929b26:;
    ecx = esp + 0x50u;
    e.sw8(esp + 0xa4u, (u8)ebx);
    { e.retslot(esp - 4, 0x929b36u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_929b45;
    e.w32(ebp + 0x18u, (u32)(e.r32(ebp + 0x18u) + 0xffffffffu));
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x929b45u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_929b45:;
    ebp = e.sr32(esp); esp += 4;
L_929b46:;
    ecx = e.sr32(esp + 0x98u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x98u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x949750 BSP_SpawnManager_LuaSpawnNew: 527 lenh exe, ret 0x4
template <int PC, class E> CallRet l_949750(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{}, x3{}, x4{};
    double s0 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca8625u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x824u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    e.sw32(esp + 0x10u, edi);
    { u8 A = e.r8(0xf89b70u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x30u, ecx);
    if (!zf) goto L_9497ce;
    e.w32(0xf89b70u, (u32)(e.r32(0xf89b70u) | 0x1u));
    { u32 V = 0xd11294u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x840u, edi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x94979eu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.sr32(esp + 0x2cu);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(0xf89b6cu, edi);
    if (zf) goto L_9497c3;
    eax = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9497bcu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9497c3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_9497c3:;
    e.sw32(esp + 0x83cu, 0xffffffffu);
L_9497ce:;
    eax = e.sr32(esp + 0x844u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x370u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9497e2u); CallRet r = e.call(0xb66c00u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_ConstructBorrowed
    ecx = esp + 0x190u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x370u;
    e.sw32(esp + 0x840u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x949801u); CallRet r = e.call(0xb679b0u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_OpenCallFrame
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x70u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x198u;
    e.sw8(esp + 0x844u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x94981bu); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    { u32 V = 0xd14754u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x84u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    e.sw8(esp + 0x844u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x949839u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x840u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x949849u); CallRet r = e.call(0xb66380u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaReference_GetIntegerOrDefault
    ecx = esp + 0x80u;
    ebp = eax;
    e.sw8(esp + 0x83cu, 0x3u);
    { e.retslot(esp - 4, 0x94985fu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd199d0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x84u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x949875u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x840u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x949886u); CallRet r = e.call(0xb66380u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaReference_GetIntegerOrDefault
    ecx = esp + 0x80u;
    e.sw32(esp + 0x58u, eax);
    e.sw8(esp + 0x83cu, 0x3u);
    { e.retslot(esp - 4, 0x94989eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xce49c0u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1fcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9498b4u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x68u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x844u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9498cdu); CallRet r = e.call(0xb685c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ConstructStringOrDefault
    ecx = esp + 0x1f8u;
    e.sw8(esp + 0x83cu, 0x8u);
    { e.retslot(esp - 4, 0x9498e1u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    x0 = X{{e.r32(0xce3d08u), 0u, 0u, 0u}};
    x1 = X{{e.r32(0xcffd60u), 0u, 0u, 0u}};
    e.sw32(esp + 0x94u, x0.u[0]);
    e.sw32(esp + 0x9cu, x0.u[0]);
    x0 = X{{e.r32(0xce397cu), 0u, 0u, 0u}};
    e.sw32(esp + 0xa0u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0xa4u, x0.u[0]);
    x0 = X{{e.r32(0xce3d64u), 0u, 0u, 0u}};
    esp = (u32)(esp - 0x14u);
    e.sw32(esp + 0xbcu, x0.u[0]);
    x0 = X{{e.r32(0xd19914u), 0u, 0u, 0u}};
    edx = esp;
    e.sw32(esp + 0x3cu, esp);
    e.sw32(esp + 0xacu, x1.u[0]);
    e.sw32(esp + 0xc0u, x0.u[0]);
    { u32 V = 0xd199b8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x88u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x949966u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0xa8u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x949972u); CallRet r = e.call(0x9481a0u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_SpawnRequest_ReadExcludeRadius
    { u32 V = 0xcf16bcu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1e8u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x949988u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x50u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x844u, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9499a1u); CallRet r = e.call(0xb685c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ConstructStringOrDefault
    ecx = esp + 0x1e4u;
    e.sw8(esp + 0x83cu, 0xbu);
    { e.retslot(esp - 4, 0x9499b5u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd199a8u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xc8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9499cbu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0x1cu, edi);
    e.sw32(esp + 0x20u, edi);
    ecx = esp + 0xb0u;
    e.sw8(esp + 0x83cu, 0xdu);
    { e.retslot(esp - 4, 0x9499ebu); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x154u;
    e.sw8(esp + 0x83cu, 0xeu);
    { e.retslot(esp - 4, 0x9499ffu); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    eax = esp + 0x154u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xccu;
    e.sw8(esp + 0x844u, 0xfu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x949a23u); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    edx = esp + 0xb0u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xc8u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x949a37u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_949b1a;
    ebx = esp + 0x14u;
L_949a43:;
    eax = esp + 0x154u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x88u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x949a58u); CallRet r = e.call(0x945c30u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SpawnMember_Construct
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw8(esp + 0x840u, 0x10u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x949a6au); CallRet r = e.call(0x949610u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.sr32(esp + 0x88u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x83cu, 0xfu);
    if (zf) goto L_949a97;
    ecx = e.sr32(esp + 0x84u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x949a90u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x949a97u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_949a97:;
    ecx = e.sr32(esp + 0x1cu);
    { u32 A = e.sr32(esp + 0x18u), B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    esi = ecx;
    if ((cf||zf)) goto L_949aac;
    { e.retslot(esp - 4, 0x949aa8u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    ecx = e.sr32(esp + 0x1cu);
L_949aac:;
    eax = esi - 0x10u;
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    edi = ebx;
    e.sw32(esp + 0x2cu, esi);
    if (!(cf||zf)) goto L_949abf;
    { u32 A = eax, B = (u32)(e.sr32(esp + 0x18u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_949ac4;
L_949abf:;
    { e.retslot(esp - 4, 0x949ac4u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_949ac4:;
    esi = (u32)(esi + 0xfffffff0u);
    { u32 A = esi, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_949ad1;
    { e.retslot(esp - 4, 0x949ad1u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_949ad1:;
    ecx = e.r32(esi + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd09980u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x949ae0u); CallRet r = e.call(0x8f3710u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ScenePropertyBag_AddIntProperty
    ecx = esp + 0x154u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xb4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xccu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x949afcu); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    eax = esp + 0xb0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xc8u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x949b10u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    edi = 0u;
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_949a43; }
L_949b1a:;
    { u32 V = 0xd199a0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xdcu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x949b30u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0xd19998u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x130u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xe0u;
    e.sw8(esp + 0x844u, 0x11u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x949b51u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x12cu;
    e.sw8(esp + 0x83cu, 0x12u);
    { e.retslot(esp - 4, 0x949b65u); CallRet r = e.call(0x8889c0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaValue_IsEntityHandle
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_949b94;
    ecx = esp + 0x12cu;
    { e.retslot(esp - 4, 0x949b75u); CallRet r = e.call(0x888aa0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ObjectHandle_FromLuaTable
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x318u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x949b82u); CallRet r = e.call(0x8f8530u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SpawnRefFrame_ConstructFromEntity
    e.sw8(esp + 0x83cu, 0x13u);
    ebx = 0x1u;
    goto L_949c74;
L_949b94:;
    edx = esp + 0x12cu;
    ecx = esp + 0x80u;
    { e.retslot(esp - 4, 0x949ba7u); CallRet r = e.call(0x888760u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_ReadVector3
    x2 = X{{e.r32(eax), 0u, 0u, 0u}};
    x3 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    x4 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    eax = esp + 0xecu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x268u;
    e.sw32(esp + 0xf0u, x1.u[0]);
    e.sw32(esp + 0xf4u, x0.u[0]);
    e.sw32(esp + 0xf8u, x0.u[0]);
    e.sw32(esp + 0xfcu, x0.u[0]);
    e.sw32(esp + 0x100u, x0.u[0]);
    e.sw32(esp + 0x104u, x1.u[0]);
    e.sw32(esp + 0x108u, x0.u[0]);
    e.sw32(esp + 0x10cu, x0.u[0]);
    e.sw32(esp + 0x110u, x0.u[0]);
    e.sw32(esp + 0x114u, x0.u[0]);
    e.sw32(esp + 0x118u, x1.u[0]);
    e.sw32(esp + 0x11cu, x0.u[0]);
    e.sw32(esp + 0x120u, x2.u[0]);
    e.sw32(esp + 0x124u, x3.u[0]);
    e.sw32(esp + 0x128u, x4.u[0]);
    e.sw32(esp + 0x12cu, x1.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x949c64u); CallRet r = e.call(0x8f84d0u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_SpawnRefFrame_ConstructFromMatrix
    e.sw32(esp + 0x83cu, 0x14u);
    ebx = 0x2u;
L_949c74:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x210u;
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x949c85u); CallRet r = e.call(0x8f8610u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SpawnRefFrame_CopyConstruct
    { u8 A = (u8)ebx, B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x83cu, 0x16u);
    if (zf) goto L_949ca8;
    ebx = (u32)(ebx & 0xfffffffdu);
    ecx = esp + 0x264u;
    e.sw32(esp + 0x10u, ebx);
    { e.retslot(esp - 4, 0x949ca8u); CallRet r = e.call(0x695870u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_CallbackOwner_Destroy
L_949ca8:;
    { u8 A = (u8)ebx, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x83cu, 0x17u);
    if (zf) goto L_949cc1;
    ecx = esp + 0x314u;
    { e.retslot(esp - 4, 0x949cc1u); CallRet r = e.call(0x695870u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_CallbackOwner_Destroy
L_949cc1:;
    { u32 V = 0xd1998cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x180u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xe0u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x949cdau); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x3cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x184u;
    e.sw8(esp + 0x844u, 0x18u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x949cf5u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ecx = eax;
    e.sw8(esp + 0x83cu, 0x19u);
    { e.retslot(esp - 4, 0x949d04u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x28u, st32(s0));
    ecx = esp + 0x38u;
    e.sw8(esp + 0x83cu, 0x18u);
    { e.retslot(esp - 4, 0x949d19u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x3cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x184u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x949d2cu); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ecx = eax;
    e.sw8(esp + 0x83cu, 0x1au);
    { e.retslot(esp - 4, 0x949d3bu); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x54u, st32(s0));
    ecx = esp + 0x38u;
    e.sw8(esp + 0x83cu, 0x18u);
    { e.retslot(esp - 4, 0x949d50u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd19980u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x144u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xe0u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x949d69u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    x0 = X{{e.r32(0xd19908u), 0u, 0u, 0u}};
    e.sw32(esp + 0x10u, x0.u[0]);
    x0 = X{{e.r32(0xd1990cu), 0u, 0u, 0u}};
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1bu);
    ecx = esp + 0x140u;
    e.sw8(esp + 0x83cu, (u8)ebx);
    e.sw32(esp + 0x34u, x0.u[0]);
    { e.retslot(esp - 4, 0x949d9au); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_949e0a;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x3cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x148u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x949db1u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ecx = eax;
    e.sw8(esp + 0x83cu, 0x1cu);
    { e.retslot(esp - 4, 0x949dc0u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x10u, st32(s0));
    ecx = esp + 0x38u;
    e.sw8(esp + 0x83cu, (u8)ebx);
    { e.retslot(esp - 4, 0x949dd4u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x3cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x148u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x949de7u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ecx = eax;
    e.sw8(esp + 0x83cu, 0x1du);
    { e.retslot(esp - 4, 0x949df6u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x34u, st32(s0));
    ecx = esp + 0x38u;
    e.sw8(esp + 0x83cu, (u8)ebx);
    { e.retslot(esp - 4, 0x949e0au); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_949e0a:;
    x0 = X{{e.r32(0xce38b8u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.sr32(esp + 0x10u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x24u, x0.u[0]);
    eax = esp + 0x24u;
    if (!(cf||zf)) goto L_949e27;
    eax = esp + 0x10u;
L_949e27:;
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    { u32 V = 0xd19978u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x16cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xe0u;
    e.sw32(esp + 0x18u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x949e4au); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x168u;
    e.sw8(esp + 0x83cu, 0x1eu);
    { e.retslot(esp - 4, 0x949e5eu); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_949f2b;
    edx = esp + 0x168u;
    ecx = esp + 0x38u;
    { e.retslot(esp - 4, 0x949e76u); CallRet r = e.call(0x888760u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_ReadVector3
    ecx = esp + 0x20cu;
    { e.retslot(esp - 4, 0x949e82u); CallRet r = e.call(0x8f8680u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SpawnRefFrame_GetMatrix
    s0 = ld(e.srf(esp + 0x38u));
    esi = eax;
    ecx = 0x10u;
    edi = esp + 0x1a4u;
    for (; ecx; --ecx, esi += 4, edi += 4) e.w32(edi, e.r32(esi));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x1d4u)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x1d8u)));
    e.swf(esp + 0x5cu, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x1dcu)));
    ecx = esp + 0x1a4u;
    e.swf(esp + 0x60u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp + 0x1c4u, st32(s0));
    s0 = ld(e.srf(esp + 0x5cu));
    e.swf(esp + 0x1c8u, st32(s0));
    s0 = ld(e.srf(esp + 0x60u));
    e.swf(esp + 0x1ccu, st32(s0));
    { e.retslot(esp - 4, 0x949eecu); CallRet r = e.call(0x85dc80u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_Matrix_OrthonormalizeBasisRows
    edx = esp + 0x1a4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2c0u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x949f00u); CallRet r = e.call(0x8f84d0u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_SpawnRefFrame_ConstructFromMatrix
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x210u;
    e.sw8(esp + 0x840u, 0x1fu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x949f15u); CallRet r = e.call(0x8f84a0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SpawnRefFrame_Assign
    ecx = esp + 0x2bcu;
    e.sw8(esp + 0x83cu, 0x1eu);
    { e.retslot(esp - 4, 0x949f29u); CallRet r = e.call(0x695870u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_CallbackOwner_Destroy
    edi = 0u;
L_949f2b:;
    eax = e.r32(0xe0cf74u);
    { u32 A = eax, B = (u32)(0x3e80u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_949f3c;
    eax = 0x1u;
L_949f3c:;
    s0 = ld(e.srf(esp + 0x34u));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    e.w32(0xe0cf74u, eax);
    eax = esp + 0x54u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xa0u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(esp + 0x68u);
    eax = esp + 0x74u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x10u);
    e.swf(esp + 0xcu, st32(s0));
    eax = esp + 0x238u;
    s0 = ld(e.srf(esp + 0x3cu));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x80u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x54u));
    e.swf(esp, st32(s0));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x68u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28), e.sr32(esp + 32), e.sr32(esp + 36), e.sr32(esp + 40), e.sr32(esp + 44), e.sr32(esp + 48), e.sr32(esp + 52)}; e.retslot(esp - 4, 0x949f9cu); CallRet r = e.call(0x949530u, ecx, A, 14, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 56; }   // BSP_SpawnManager_EnqueueRequest
    ecx = esp + 0x190u;
    { e.retslot(esp - 4, 0x949fa8u); CallRet r = e.call(0xb66400u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_ResultCount
    ecx = esp + 0x168u;
    esi = eax;
    e.sw8(esp + 0x83cu, (u8)ebx);
    { e.retslot(esp - 4, 0x949fbdu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x140u;
    e.sw8(esp + 0x83cu, 0x18u);
    { e.retslot(esp - 4, 0x949fd1u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x17cu;
    e.sw8(esp + 0x83cu, 0x17u);
    { e.retslot(esp - 4, 0x949fe5u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x20cu;
    e.sw8(esp + 0x83cu, 0x12u);
    { e.retslot(esp - 4, 0x949ff9u); CallRet r = e.call(0x695870u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_CallbackOwner_Destroy
    ecx = esp + 0x12cu;
    e.sw8(esp + 0x83cu, 0x11u);
    { e.retslot(esp - 4, 0x94a00du); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xd8u;
    e.sw8(esp + 0x83cu, 0xfu);
    { e.retslot(esp - 4, 0x94a021u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x154u;
    e.sw8(esp + 0x83cu, 0xeu);
    { e.retslot(esp - 4, 0x94a035u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xb0u;
    e.sw8(esp + 0x83cu, 0xdu);
    { e.retslot(esp - 4, 0x94a049u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x83cu, 0xcu);
    if (zf) goto L_94a079;
    edx = e.sr32(esp + 0x30u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(esp + 0x20u);
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x94a06cu); CallRet r = e.call(0x946d70u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = e.sr32(esp + 0x18u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x94a076u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_94a079:;
    ecx = esp + 0xc4u;
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0x1cu, edi);
    e.sw32(esp + 0x20u, edi);
    e.sw8(esp + 0x83cu, 0xbu);
    { e.retslot(esp - 4, 0x94a099u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x50u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x83cu, 0x8u);
    if (zf) goto L_94a0c0;
    eax = e.sr32(esp + 0x4cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x94a0b9u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x94a0c0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_94a0c0:;
    ecx = e.sr32(esp + 0x68u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x83cu, 0x3u);
    if (zf) goto L_94a0e7;
    eax = e.sr32(esp + 0x64u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x94a0e0u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x94a0e7u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_94a0e7:;
    ecx = esp + 0x6cu;
    e.sw8(esp + 0x83cu, 0x2u);
    { e.retslot(esp - 4, 0x94a0f8u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x190u;
    e.sw8(esp + 0x83cu, 0x1u);
    { e.retslot(esp - 4, 0x94a10cu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x36cu;
    e.sw32(esp + 0x83cu, 0xffffffffu);
    { e.retslot(esp - 4, 0x94a123u); CallRet r = e.call(0xb669a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Close_00b669a0
    ecx = e.sr32(esp + 0x834u);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x830u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x95c1c0 BSP_Scene_ClassPreloadAliasForLuaClass: 209 lenh exe, ret 0x0
template <int PC, class E> CallRet l_95c1c0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca92dau; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x80u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    ebp = 0u;
    esi = edx;
    e.sw32(esp + 0x20u, edi);
    e.sw32(esp + 0x98u, ebp);
    e.sw32(esp + 0x18u, ebp);
    { e.retslot(esp - 4, 0x95c1f9u); CallRet r = e.call(0x437f50u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_VehicleClassRegistry_GetSingleton
    eax = e.r32(eax + esi * 4 + 0x10u);
    e.sw32(esp + 0x1cu, eax);
    { e.retslot(esp - 4, 0x95c206u); CallRet r = e.call(0x437f50u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_VehicleClassRegistry_GetSingleton
    esi = e.r32(eax + esi * 4 + 0x10u);
    { u32 V = 0xd1a95cu; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x95c216u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(0xe188a8u);
    edx = esp + 0x54u;
    ebx = 0x1u;
    ecx = (u32)(ecx + 0x1a0cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x9cu, ebp);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x95c23cu); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xce5880u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x44u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw32(esp + 0xa0u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x95c254u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x54u;
    e.sw8(esp + 0x98u, 0x3u);
    { e.retslot(esp - 4, 0x95c265u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x30u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x95c274u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    { u32 V = 0xce4780u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x6cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.sw8(esp + 0xa0u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x95c28fu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x98u, 0x5u);
    { e.retslot(esp - 4, 0x95c29eu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x95c2a8u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esp + 0x68u;
    e.sw8(esp + 0x98u, 0x7u);
    { e.retslot(esp - 4, 0x95c2b9u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ebx = e.sr32(esp + 0x28u);
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_95c2dc;
    { u32 V = 0xcff62cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x95c2ccu); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_95c35e;
L_95c2dc:;
    { u32 V = 0xd0d084u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x95c2eau); CallRet r = e.call(0x425850u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_EqualsCStringInsensitive
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_95c35e;
    { u32 V = 0xd0d074u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x95c2fcu); CallRet r = e.call(0x425850u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_EqualsCStringInsensitive
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_95c35e;
    { u32 V = 0xcebbe8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x95c30eu); CallRet r = e.call(0x425850u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_EqualsCStringInsensitive
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_95c35e;
    { u32 V = 0xcff620u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x95c320u); CallRet r = e.call(0x425850u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_EqualsCStringInsensitive
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_95c35e;
    { u32 V = 0xcff610u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x95c332u); CallRet r = e.call(0x425850u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_EqualsCStringInsensitive
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_95c35e;
    { u32 V = 0xcfa714u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x95c344u); CallRet r = e.call(0x425850u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_EqualsCStringInsensitive
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_95c35e;
    { u32 V = 0xd0d068u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x95c356u); CallRet r = e.call(0x425850u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_EqualsCStringInsensitive
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_95c459;
L_95c35e:;
    { u32 V = 0xce8ee0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x80u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x95c374u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x9cu, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x95c384u); CallRet r = e.call(0xb66380u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaReference_GetIntegerOrDefault
    ecx = esp + 0x7cu;
    ebx = eax;
    e.sw8(esp + 0x98u, 0x7u);
    { e.retslot(esp - 4, 0x95c397u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 A = ebx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, ebp);
    if (zf) goto L_95c3a5;
    { u32 A = ebx, B = (u32)(0x4u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_95c3ad;
L_95c3a5:;
    e.sw32(esp + 0x10u, 0x1u);
L_95c3ad:;
    { e.retslot(esp - 4, 0x95c3b2u); CallRet r = e.call(0x437f50u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_VehicleClassRegistry_GetSingleton
    ebp = e.r32(eax + esi * 4 + 0x10u);
    { e.retslot(esp - 4, 0x95c3bbu); CallRet r = e.call(0x437f50u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_VehicleClassRegistry_GetSingleton
    { u32 A = ebp, B = (u32)(e.r32(eax + 0x4014u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    ebx = eax + 0x4010u;
    if ((sf!=of)) goto L_95c3d4;
    edx = ebp + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x95c3d4u); CallRet r = e.call(0x4359e0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_VehicleClassPartyRows_Resize
L_95c3d4:;
    ecx = e.sr32(esp + 0x10u);
    eax = ebp + ebp * 2;
    eax = (u32)(eax + e.r32(ebx));
    e.w8(eax + ecx, 0x1u);
    ecx = esi;
    { e.retslot(esp - 4, 0x95c3e9u); CallRet r = e.call(0x95bab0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_VehicleClass_IsEnemyOfLocalParty
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    eax = 0xd1a954u;
    if (!zf) goto L_95c3f7;
    eax = 0xd1a94cu;
L_95c3f7:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x95c401u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    esi = e.sr32(esp + 0x10u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x14u);
    e.sw8(esp + 0x98u, 0x9u);
    if (zf) goto L_95c434;
    ebx = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esi + ebx;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x95c424u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.r32(edi + 0x4u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + ebx);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x95c431u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_95c434:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x98u, 0x7u);
    if (zf) goto L_95c453;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x95c44cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x95c453u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_95c453:;
    ebx = e.sr32(esp + 0x28u);
    ebp = 0u;
L_95c459:;
    ecx = e.sr32(esp + 0x1cu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x95c465u); CallRet r = e.call(0x4caca0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_AppendInt
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x98u, 0x4u);
    if (zf) goto L_95c488;
    eax = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x95c481u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x95c488u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_95c488:;
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x98u, 0x3u);
    { e.retslot(esp - 4, 0x95c499u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x40u;
    e.sw8(esp + 0x98u, 0x0u);
    { e.retslot(esp - 4, 0x95c4aau); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x90u);
    eax = edi;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x8cu);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x95e5b0 BSP_Unit_ReadCommonLuaProperties: 257 lenh exe, ret 0x0
template <int PC, class E> CallRet l_95e5b0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.fs_r32(0u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca9513u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x18u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ecx = e.r32(esi + 0x390u);
    eax = e.r32(esi + 0x38cu);
    edx = e.r32(eax);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = esi + 0x38cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x95e5e5u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = esi;
    { e.retslot(esp - 4, 0x95e5ecu); CallRet r = e.call(0x95de00u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_Unit_AttachFlagNode
    ecx = esi;
    { e.retslot(esp - 4, 0x95e5f3u); CallRet r = e.call(0x87bf80u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_UnitTickableEntity_SEntityInitSlotA4
    ecx = esi;
    { e.retslot(esp - 4, 0x95e5fau); CallRet r = e.call(0x956c20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_Unit_RebuildWeaponCategoryIndex
    eax = e.r32(esi + 0xc0u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_95e918;
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x3u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_95e89f;
    esp = (u32)(esp - 0x14u);
    eax = esp;
    e.sw32(esp + 0x1cu, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x95e623u); CallRet r = e.call(0x9238a0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // SEntity_GetSavedEntityLuaData
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x95e62cu); CallRet r = e.call(0x4425c0u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_LuaReader_Construct
    esp = (u32)(esp - 0x8u);
    eax = esp;
    ecx = esp + 0x14u;
    e.sw32(esp + 0x30u, 0x0u);
    e.sw32(esp + 0x10u, esp);
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xd1a930u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x95e653u); CallRet r = e.call(0xbd8e20u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaReader_EnterKey
    esp = (u32)(esp - 0x8u);
    eax = esp;
    ecx = esp + 0x14u;
    e.sw32(esp + 0x10u, esp);
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xd1a91cu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x95e672u); CallRet r = e.call(0xbd8e20u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaReader_EnterKey
    ecx = esp + 0xcu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x95e67eu); CallRet r = e.call(0x6e6360u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SkillLevel_Read
    ecx = esp + 0xcu;
    { e.retslot(esp - 4, 0x95e687u); CallRet r = e.call(0xbd7a20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaReader_LeaveKeyThunk
    x0 = X{{e.r32(0xd1a918u), 0u, 0u, 0u}};
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x2u);
    e.w32(eax + 0x4u, x0.u[0]);
    e.sw32(esp + 0x10u, esp);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.sw32(esp + 0x18u, esp);
    e.w32(eax, 0x2u);
    edx = esi + 0x6f0u;
    e.w32(eax + 0x4u, edx);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    ecx = esp + 0x24u;
    e.sw32(esp + 0x20u, esp);
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xd1a90cu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x95e6dau); CallRet r = e.call(0xbd68d0u, ecx, A, 6, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_LuaReader_ReadFieldOrDefault
    x0 = X{{e.r32(0xce4adcu), 0u, 0u, 0u}};
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x2u);
    e.w32(eax + 0x4u, x0.u[0]);
    e.sw32(esp + 0x10u, esp);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.sw32(esp + 0x18u, esp);
    e.w32(eax, 0x2u);
    ecx = esi + 0x700u;
    e.w32(eax + 0x4u, ecx);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    ecx = esp + 0x24u;
    e.sw32(esp + 0x20u, esp);
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xd1a8fcu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x95e72du); CallRet r = e.call(0xbd68d0u, ecx, A, 6, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_LuaReader_ReadFieldOrDefault
    x0 = X{{e.r32(0xce4adcu), 0u, 0u, 0u}};
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.sw32(esp + 0x10u, esp);
    esp = (u32)(esp - 0x8u);
    e.w32(eax, 0x2u);
    e.w32(eax + 0x4u, x0.u[0]);
    eax = esp;
    edx = esi + 0x704u;
    e.sw32(esp + 0x18u, esp);
    e.w32(eax, 0x2u);
    e.w32(eax + 0x4u, edx);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    ecx = esp + 0x24u;
    e.sw32(esp + 0x20u, esp);
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xd1a8ecu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x95e780u); CallRet r = e.call(0xbd68d0u, ecx, A, 6, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_LuaReader_ReadFieldOrDefault
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.sw32(esp + 0x10u, esp);
    e.w32(eax, 0x3u);
    ecx = esi + 0x6c8u;
    e.w32(eax + 0x4u, ecx);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x18u, esp);
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xd1a8d8u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x95e7b7u); CallRet r = e.call(0xbd6830u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_LuaReader_ReadField
    esp = (u32)(esp - 0x8u);
    eax = esp;
    edx = 0xd1a8ccu;
    ecx = 0u;
    e.w32(eax, 0x1u);
    edi = esp + 0x10u;
    e.w32(eax + 0x4u, edi);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(esp + 0x18u);
    eax = e.r32(edx + 0x10u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x95e7dfu); CallRet r = e.call(eax, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    ecx = e.sr32(esp + 0x8u);
    esp = (u32)(esp - 0x8u);
    e.w32(esi + 0x6e4u, ecx);
    eax = esp;
    e.sw32(esp + 0x10u, esp);
    e.w32(eax, 0x2u);
    edx = esi + 0x6d4u;
    e.w32(eax + 0x4u, edx);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x18u, esp);
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xd1a8b8u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x95e820u); CallRet r = e.call(0xbd6830u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_LuaReader_ReadField
    esp = (u32)(esp - 0x8u);
    eax = esp;
    ecx = esp + 0x14u;
    e.sw32(esp + 0x10u, esp);
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xd1a8a8u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x95e83fu); CallRet r = e.call(0xbd5eb0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaReader_HasKey
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_95e883;
    { u32 V = 0x558u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x95e84du); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x8u, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x28u, 0x1u);
    if (zf) goto L_95e866;
    ecx = eax;
    { e.retslot(esp - 4, 0x95e864u); CallRet r = e.call(0x864580u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_UnitGunneryAi_Construct
    goto L_95e868;
L_95e866:;
    eax = 0u;
L_95e868:;
    e.w32(esi + 0x6dcu, eax);
    edx = e.r32(eax);
    edx = e.r32(edx + 0x4u);
    ecx = esi + 0x310u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x2cu, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x95e883u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_95e883:;
    ecx = esp + 0xcu;
    { e.retslot(esp - 4, 0x95e88cu); CallRet r = e.call(0xbd7a20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaReader_LeaveKeyThunk
    ecx = esp + 0xcu;
    e.sw32(esp + 0x28u, 0xffffffffu);
    { e.retslot(esp - 4, 0x95e89du); CallRet r = e.call(0x441a20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaReader_DestroyStackInstance
    goto L_95e918;
L_95e89f:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_95e918;
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_95e918;
    eax = e.r32(eax + 0x8u);
    { u32 V = 0xcfc840u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x95e8b8u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_95e8d2;
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_95e8d2;
    edx = e.r32(esi);
    eax = e.r32(eax + 0xcu);
    edx = e.r32(edx + 0x1bcu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x95e8d2u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_95e8d2:;
    eax = e.r32(esi + 0xc0u);
    ecx = e.r32(eax + 0x8u);
    { u32 V = 0xce9270u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x95e8e5u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_95e8f8;
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_95e8f8;
    ecx = e.r32(eax + 0xcu);
    e.w32(esi + 0x530u, ecx);
L_95e8f8:;
    edx = e.r32(esi + 0xc0u);
    ecx = e.r32(edx + 0x8u);
    { u32 V = 0xd1a98cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x95e90bu); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_95e918;
    eax = e.r32(eax + 0xcu);
    e.w32(esi + 0x534u, eax);
L_95e918:;
    ecx = e.r32(esi + 0x538u);
    edx = e.r32(ecx + 0xc8u);
    ecx = esi;
    e.w32(esi + 0x638u, edx);
    { e.retslot(esp - 4, 0x95e931u); CallRet r = e.call(0x953b80u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // unit_gather_gun_ranges_00953b80
    eax = e.r32(esi + 0x310u);
    edx = e.r32(eax + 0xcu);
    ecx = esi + 0x310u;
    { e.retslot(esp - 4, 0x95e942u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    eax = e.r32(esi);
    edx = e.r32(eax + 0xd8u);
    ecx = esi;
    { e.retslot(esp - 4, 0x95e94eu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    { u8 A = e.r8(0xf87152u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_95e960;
    { u8 A = e.r8(esi + 0x2f0u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_95e96a;
L_95e960:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    goto L_95e972;
L_95e96a:;
    x0 = X{{e.r32(esi + 0x2f4u), 0u, 0u, 0u}};
L_95e972:;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0xcu, x0.u[0]);
    s0 = ld(e.srf(esp + 0xcu));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x4a4u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x95e98du); CallRet r = e.call(0xb6da70u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SceneNode_SetVisibilityFactor
    ecx = e.sr32(esp + 0x20u);
    edi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x24u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x960230 BSP_VehicleClass_ReadLuaFields: 2999 lenh exe, ret 0x4
template <int PC, class E> CallRet l_960230(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca9bddu; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x238u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(ebp + 0x8u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    ebx = 0u;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x38u, edi);
    e.sw32(esp + 0xd8u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x96026cu); CallRet r = e.call(0x87ca80u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_DamageableClass_ReadLuaFields
    { u32 V = 0xd1acb8u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x208u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x960280u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x204u;
    e.sw32(esp + 0x24cu, ebx);
    { e.retslot(esp - 4, 0x960293u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9602f4;
    ecx = esp + 0x204u;
    { e.retslot(esp - 4, 0x9602a3u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9602adu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw8(esp + 0x24cu, 0x1u);
    { e.retslot(esp - 4, 0x9602bau); CallRet r = e.call(0x4c12b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_GuiManager_GetOrCreate
    ecx = esp + 0x28u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9602c6u); CallRet r = e.call(0xaa2b30u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GUI_PreloadTexture
    e.w32(edi + 0xd4u, eax);
    eax = e.sr32(esp + 0x2cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24cu, (u8)ebx);
    if (zf) goto L_960348;
    ecx = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9602ebu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9602f2u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    goto L_960348;
L_9602f4:;
    { u32 V = 0xd1aca4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960302u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ebx = eax;
    e.sw8(esp + 0x24cu, 0x2u);
    { e.retslot(esp - 4, 0x960311u); CallRet r = e.call(0x4c12b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_GuiManager_GetOrCreate
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960319u); CallRet r = e.call(0xaa2b30u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GUI_PreloadTexture
    e.w32(edi + 0xd4u, eax);
    eax = e.sr32(esp + 0x2cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24cu, 0x0u);
    if (zf) goto L_960346;
    ecx = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x96033fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x960346u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_960346:;
    ebx = 0u;
L_960348:;
    { u32 V = 0xd0cb40u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x960359u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x24cu, 0x3u);
    { e.retslot(esp - 4, 0x960368u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.wf(edi + 0xa4u, st32(s0));
    ecx = esp + 0x10u;
    e.sw8(esp + 0x24cu, 0x0u);
    { e.retslot(esp - 4, 0x96037fu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd0d8acu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x960390u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x24cu, 0x4u);
    { e.retslot(esp - 4, 0x96039fu); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.wf(edi + 0xa0u, st32(s0));
    ecx = esp + 0x10u;
    e.sw8(esp + 0x24cu, 0x0u);
    { e.retslot(esp - 4, 0x9603b6u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xce9524u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9603c7u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x24cu, 0x5u);
    { e.retslot(esp - 4, 0x9603d6u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.wf(edi + 0xa8u, st32(s0));
    ecx = esp + 0x10u;
    e.sw8(esp + 0x24cu, 0x0u);
    { e.retslot(esp - 4, 0x9603edu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd1ac98u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9603feu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    s0 = ld(e.rf(edi + 0xa8u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.swf(esp, st32(s0));
    e.sw8(esp + 0x250u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960417u); CallRet r = e.call(0xb66330u, ecx, A, 1, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_LuaReference_GetFloatOrDefault
    e.wf(edi + 0xacu, st32(s0));
    ecx = esp + 0x10u;
    e.sw8(esp + 0x24cu, 0x0u);
    { e.retslot(esp - 4, 0x96042eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xcfa1b4u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x96043fu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    s0 = 1.0;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    ecx = eax;
    e.sw8(esp + 0x250u, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960454u); CallRet r = e.call(0xb66330u, ecx, A, 1, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_LuaReference_GetFloatOrDefault
    e.wf(edi + 0xb0u, st32(s0));
    ecx = esp + 0x10u;
    e.sw8(esp + 0x24cu, 0x0u);
    { e.retslot(esp - 4, 0x96046bu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xce46f8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1d8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x96047fu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x1d4u;
    e.sw8(esp + 0x24cu, 0x8u);
    { e.retslot(esp - 4, 0x960493u); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_960592;
    { u32 V = 0xd1ac88u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1dcu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9604b1u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x250u, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9604c2u); CallRet r = e.call(0xb66380u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaReference_GetIntegerOrDefault
    ecx = esp + 0x10u;
    e.w32(edi + 0xc0u, eax);
    e.sw8(esp + 0x24cu, 0x8u);
    { e.retslot(esp - 4, 0x9604d9u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd1ac7cu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1dcu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9604efu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x250u, 0xau);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9604ffu); CallRet r = e.call(0xb66380u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaReference_GetIntegerOrDefault
    ecx = esp + 0x10u;
    e.w32(edi + 0xc8u, eax);
    e.sw8(esp + 0x24cu, 0x8u);
    { e.retslot(esp - 4, 0x960516u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd1ac68u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1dcu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x96052cu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x250u, 0xbu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x96053cu); CallRet r = e.call(0xb66380u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaReference_GetIntegerOrDefault
    ecx = esp + 0x10u;
    e.w32(edi + 0xccu, eax);
    e.sw8(esp + 0x24cu, 0x8u);
    { e.retslot(esp - 4, 0x960553u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xcf69acu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1dcu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x960569u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x250u, 0xcu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960579u); CallRet r = e.call(0xb66380u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaReference_GetIntegerOrDefault
    ecx = esp + 0x10u;
    e.w32(edi + 0xc4u, eax);
    e.sw8(esp + 0x24cu, 0x8u);
    { e.retslot(esp - 4, 0x960590u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    goto L_9605a8;
L_960592:;
    e.w32(edi + 0xc0u, 0xffffffffu);
    e.w32(edi + 0xccu, ebx);
    e.w32(edi + 0xc8u, ebx);
L_9605a8:;
    { u32 V = 0xd1ac5cu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x230u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9605bcu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x254u, 0xdu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9605d8u); CallRet r = e.call(0xb685c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ConstructStringOrDefault
    ecx = esp + 0x22cu;
    e.sw8(esp + 0x24cu, 0xfu);
    { e.retslot(esp - 4, 0x9605ecu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 A = e.sr32(esp + 0x108u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_96064d;
    eax = e.sr32(esp + 0x10cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_960605;
    eax = 0xf8a0beu;
L_960605:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x96060fu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esp + 0x28u;
    e.sw8(esp + 0x24cu, 0x10u);
    { e.retslot(esp - 4, 0x960620u); CallRet r = e.call(0x7188a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_Resource_LoadWithGameFactory
    e.w32(edi + 0x80u, eax);
    eax = e.sr32(esp + 0x2cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24cu, 0xfu);
    if (zf) goto L_96064d;
    ecx = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x960646u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x96064du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_96064d:;
    { u32 V = 0xd1ac48u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x96065eu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0xf87574u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x254u, 0x11u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x960677u); CallRet r = e.call(0xb680a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetVector3OrDefault
    s0 = ld(e.rf(eax));
    e.wf(edi + 0x84u, st32(s0));
    ecx = esp + 0x10u;
    s0 = ld(e.rf(eax + 0x4u));
    e.sw8(esp + 0x24cu, 0xfu);
    e.wf(edi + 0x88u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(edi + 0x8cu, st32(s0));
    { e.retslot(esp - 4, 0x9606a2u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd1ac3cu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x21cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(edi + 0x90u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9606bcu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x104u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x254u, 0x12u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9606d8u); CallRet r = e.call(0xb685c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ConstructStringOrDefault
    ecx = esp + 0x218u;
    e.sw8(esp + 0x24cu, 0x14u);
    { e.retslot(esp - 4, 0x9606ecu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = e.sr32(esp + 0x104u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_960716;
    { u32 V = 0xd1ac2cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x960702u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_960716;
    e.w32(edi + 0x90u, ebx);
    goto L_960735;
L_960716:;
    { u32 V = 0xd1ac20u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x104u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960727u); CallRet r = e.call(0x425850u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_EqualsCStringInsensitive
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_960735;
    e.w32(edi + 0x90u, 0x22u);
L_960735:;
    { u32 V = 0xd1ac14u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x58u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x960746u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x54u;
    e.sw8(esp + 0x24cu, 0x15u);
    { e.retslot(esp - 4, 0x960757u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_96109a;
    { u32 V = 0xd1ac04u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x960772u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x24cu, 0x16u);
    { e.retslot(esp - 4, 0x960781u); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    ecx = esp + 0x10u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0x24cu, 0x15u);
    { e.retslot(esp - 4, 0x960794u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_960820;
    { u32 V = 0xd1ac04u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9607afu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x17u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x250u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9607c1u); CallRet r = e.call(0xb66290u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    edx = eax;
    ecx = esp + 0x10u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9607ccu); CallRet r = e.call(0x870cd0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_EffectHandle_Acquire
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi + 0xe8u;
    e.sw8(esp + 0x250u, 0x18u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9607e0u); CallRet r = e.call(0x440580u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.sr32(esp + 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24cu, (u8)ebx);
    if (zf) goto L_96080f;
    esi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9607fbu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_960807;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0x960807u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_960807:;
    e.sw32(esp + 0xcu, 0x0u);
L_96080f:;
    ecx = esp + 0x10u;
    e.sw8(esp + 0x24cu, 0x15u);
    { e.retslot(esp - 4, 0x960820u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_960820:;
    { u32 V = 0xcfe790u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x960833u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x24cu, 0x19u);
    { e.retslot(esp - 4, 0x960842u); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    ecx = esp + 0x10u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0x24cu, 0x15u);
    { e.retslot(esp - 4, 0x960855u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9608e1;
    { u32 V = 0xcfe790u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x960870u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1au);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x250u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960882u); CallRet r = e.call(0xb66290u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    edx = eax;
    ecx = esp + 0x10u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x96088du); CallRet r = e.call(0x870cd0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_EffectHandle_Acquire
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi + 0xecu;
    e.sw8(esp + 0x250u, 0x1bu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9608a1u); CallRet r = e.call(0x440580u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.sr32(esp + 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24cu, (u8)ebx);
    if (zf) goto L_9608d0;
    esi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9608bcu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9608c8;
    eax = e.r32(esi);
    edx = e.r32(eax);
    ecx = esi;
    { e.retslot(esp - 4, 0x9608c8u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_9608c8:;
    e.sw32(esp + 0xcu, 0x0u);
L_9608d0:;
    ecx = esp + 0x10u;
    e.sw8(esp + 0x24cu, 0x15u);
    { e.retslot(esp - 4, 0x9608e1u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_9608e1:;
    { u32 V = 0xd1abf8u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9608f4u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x24cu, 0x1cu);
    { e.retslot(esp - 4, 0x960903u); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    ecx = esp + 0x10u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0x24cu, 0x15u);
    { e.retslot(esp - 4, 0x960916u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9609d0;
    { u32 V = 0xd1abf8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x960931u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1du);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x250u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960943u); CallRet r = e.call(0xb66290u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    edx = eax;
    ecx = esp + 0x10u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x96094eu); CallRet r = e.call(0x870cd0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_EffectHandle_Acquire
    eax = e.r32(eax);
    esi = e.r32(edi + 0xf0u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24cu, 0x1eu);
    if (zf) goto L_960990;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(edi + 0xf0u, eax);
    if (zf) goto L_960976;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960976u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_960976:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_960990;
    edx = esi + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960984u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_960990;
    eax = e.r32(esi);
    edx = e.r32(eax);
    ecx = esi;
    { e.retslot(esp - 4, 0x960990u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_960990:;
    eax = e.sr32(esp + 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24cu, (u8)ebx);
    if (zf) goto L_9609bf;
    esi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9609abu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9609b7;
    eax = e.r32(esi);
    edx = e.r32(eax);
    ecx = esi;
    { e.retslot(esp - 4, 0x9609b7u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_9609b7:;
    e.sw32(esp + 0xcu, 0x0u);
L_9609bf:;
    ecx = esp + 0x10u;
    e.sw8(esp + 0x24cu, 0x15u);
    { e.retslot(esp - 4, 0x9609d0u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_9609d0:;
    { u32 V = 0xd1abf0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9609e3u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x24cu, 0x1fu);
    { e.retslot(esp - 4, 0x9609f2u); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    ecx = esp + 0x10u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0x24cu, 0x15u);
    { e.retslot(esp - 4, 0x960a05u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_960abf;
    { u32 V = 0xd1abf0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x960a20u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x250u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960a32u); CallRet r = e.call(0xb66290u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    edx = eax;
    ecx = esp + 0x10u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960a3du); CallRet r = e.call(0x870cd0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_EffectHandle_Acquire
    eax = e.r32(eax);
    esi = e.r32(edi + 0xf4u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24cu, 0x21u);
    if (zf) goto L_960a7f;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(edi + 0xf4u, eax);
    if (zf) goto L_960a65;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960a65u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_960a65:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_960a7f;
    edx = esi + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960a73u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_960a7f;
    eax = e.r32(esi);
    edx = e.r32(eax);
    ecx = esi;
    { e.retslot(esp - 4, 0x960a7fu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_960a7f:;
    eax = e.sr32(esp + 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24cu, (u8)ebx);
    if (zf) goto L_960aae;
    esi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960a9au); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_960aa6;
    eax = e.r32(esi);
    edx = e.r32(eax);
    ecx = esi;
    { e.retslot(esp - 4, 0x960aa6u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_960aa6:;
    e.sw32(esp + 0xcu, 0x0u);
L_960aae:;
    ecx = esp + 0x10u;
    e.sw8(esp + 0x24cu, 0x15u);
    { e.retslot(esp - 4, 0x960abfu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_960abf:;
    { u32 V = 0xd1abe4u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x960ad2u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x24cu, 0x22u);
    { e.retslot(esp - 4, 0x960ae1u); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    ecx = esp + 0x10u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0x24cu, 0x15u);
    { e.retslot(esp - 4, 0x960af4u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_960bae;
    { u32 V = 0xd1abe4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x960b0fu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x23u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x250u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960b21u); CallRet r = e.call(0xb66290u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    edx = eax;
    ecx = esp + 0x10u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960b2cu); CallRet r = e.call(0x870cd0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_EffectHandle_Acquire
    eax = e.r32(eax);
    esi = e.r32(edi + 0xf8u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24cu, 0x24u);
    if (zf) goto L_960b6e;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(edi + 0xf8u, eax);
    if (zf) goto L_960b54;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960b54u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_960b54:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_960b6e;
    edx = esi + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960b62u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_960b6e;
    eax = e.r32(esi);
    edx = e.r32(eax);
    ecx = esi;
    { e.retslot(esp - 4, 0x960b6eu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_960b6e:;
    eax = e.sr32(esp + 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24cu, (u8)ebx);
    if (zf) goto L_960b9d;
    esi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960b89u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_960b95;
    eax = e.r32(esi);
    edx = e.r32(eax);
    ecx = esi;
    { e.retslot(esp - 4, 0x960b95u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_960b95:;
    e.sw32(esp + 0xcu, 0x0u);
L_960b9d:;
    ecx = esp + 0x10u;
    e.sw8(esp + 0x24cu, 0x15u);
    { e.retslot(esp - 4, 0x960baeu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_960bae:;
    { u32 V = 0xd1abd4u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x960bc1u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x24cu, 0x25u);
    { e.retslot(esp - 4, 0x960bd0u); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    ecx = esp + 0x10u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0x24cu, 0x15u);
    { e.retslot(esp - 4, 0x960be3u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_960c9d;
    { u32 V = 0xd1abd4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x960bfeu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x26u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x250u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960c10u); CallRet r = e.call(0xb66290u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    edx = eax;
    ecx = esp + 0x10u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960c1bu); CallRet r = e.call(0x870cd0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_EffectHandle_Acquire
    eax = e.r32(eax);
    esi = e.r32(edi + 0xfcu);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24cu, 0x27u);
    if (zf) goto L_960c5d;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(edi + 0xfcu, eax);
    if (zf) goto L_960c43;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960c43u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_960c43:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_960c5d;
    edx = esi + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960c51u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_960c5d;
    eax = e.r32(esi);
    edx = e.r32(eax);
    ecx = esi;
    { e.retslot(esp - 4, 0x960c5du); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_960c5d:;
    eax = e.sr32(esp + 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24cu, (u8)ebx);
    if (zf) goto L_960c8c;
    esi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960c78u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_960c84;
    eax = e.r32(esi);
    edx = e.r32(eax);
    ecx = esi;
    { e.retslot(esp - 4, 0x960c84u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_960c84:;
    e.sw32(esp + 0xcu, 0x0u);
L_960c8c:;
    ecx = esp + 0x10u;
    e.sw8(esp + 0x24cu, 0x15u);
    { e.retslot(esp - 4, 0x960c9du); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_960c9d:;
    { u32 V = 0xd1abc4u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x960cb0u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x24cu, 0x28u);
    { e.retslot(esp - 4, 0x960cbfu); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    ecx = esp + 0x10u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0x24cu, 0x15u);
    { e.retslot(esp - 4, 0x960cd2u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_960d8c;
    { u32 V = 0xd1abc4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x960cedu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x29u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x250u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960cffu); CallRet r = e.call(0xb66290u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    edx = eax;
    ecx = esp + 0x10u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960d0au); CallRet r = e.call(0x870cd0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_EffectHandle_Acquire
    eax = e.r32(eax);
    esi = e.r32(edi + 0x100u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24cu, 0x2au);
    if (zf) goto L_960d4c;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(edi + 0x100u, eax);
    if (zf) goto L_960d32;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960d32u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_960d32:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_960d4c;
    edx = esi + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960d40u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_960d4c;
    eax = e.r32(esi);
    edx = e.r32(eax);
    ecx = esi;
    { e.retslot(esp - 4, 0x960d4cu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_960d4c:;
    eax = e.sr32(esp + 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24cu, (u8)ebx);
    if (zf) goto L_960d7b;
    esi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960d67u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_960d73;
    eax = e.r32(esi);
    edx = e.r32(eax);
    ecx = esi;
    { e.retslot(esp - 4, 0x960d73u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_960d73:;
    e.sw32(esp + 0xcu, 0x0u);
L_960d7b:;
    ecx = esp + 0x10u;
    e.sw8(esp + 0x24cu, 0x15u);
    { e.retslot(esp - 4, 0x960d8cu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_960d8c:;
    { u32 V = 0xd1abb8u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x960d9fu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x24cu, 0x2bu);
    { e.retslot(esp - 4, 0x960daeu); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    ecx = esp + 0x10u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0x24cu, 0x15u);
    { e.retslot(esp - 4, 0x960dc1u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_960e7b;
    { u32 V = 0xd1abb8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x960ddcu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x2cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x250u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960deeu); CallRet r = e.call(0xb66290u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    edx = eax;
    ecx = esp + 0x10u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960df9u); CallRet r = e.call(0x870cd0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_EffectHandle_Acquire
    eax = e.r32(eax);
    esi = e.r32(edi + 0x104u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24cu, 0x2du);
    if (zf) goto L_960e3b;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(edi + 0x104u, eax);
    if (zf) goto L_960e21;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960e21u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_960e21:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_960e3b;
    edx = esi + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960e2fu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_960e3b;
    eax = e.r32(esi);
    edx = e.r32(eax);
    ecx = esi;
    { e.retslot(esp - 4, 0x960e3bu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_960e3b:;
    eax = e.sr32(esp + 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24cu, (u8)ebx);
    if (zf) goto L_960e6a;
    esi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960e56u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_960e62;
    eax = e.r32(esi);
    edx = e.r32(eax);
    ecx = esi;
    { e.retslot(esp - 4, 0x960e62u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_960e62:;
    e.sw32(esp + 0xcu, 0x0u);
L_960e6a:;
    ecx = esp + 0x10u;
    e.sw8(esp + 0x24cu, 0x15u);
    { e.retslot(esp - 4, 0x960e7bu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_960e7b:;
    { u32 V = 0xd1abacu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x960e8eu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x24cu, 0x2eu);
    { e.retslot(esp - 4, 0x960e9du); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    ecx = esp + 0x10u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0x24cu, 0x15u);
    { e.retslot(esp - 4, 0x960eb0u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_960f6a;
    { u32 V = 0xd1abacu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x960ecbu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x2fu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x250u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960eddu); CallRet r = e.call(0xb66290u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    edx = eax;
    ecx = esp + 0x10u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960ee8u); CallRet r = e.call(0x870cd0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_EffectHandle_Acquire
    eax = e.r32(eax);
    esi = e.r32(edi + 0x108u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24cu, 0x30u);
    if (zf) goto L_960f2a;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(edi + 0x108u, eax);
    if (zf) goto L_960f10;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960f10u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_960f10:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_960f2a;
    edx = esi + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960f1eu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_960f2a;
    eax = e.r32(esi);
    edx = e.r32(eax);
    ecx = esi;
    { e.retslot(esp - 4, 0x960f2au); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_960f2a:;
    eax = e.sr32(esp + 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24cu, (u8)ebx);
    if (zf) goto L_960f59;
    esi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960f45u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_960f51;
    eax = e.r32(esi);
    edx = e.r32(eax);
    ecx = esi;
    { e.retslot(esp - 4, 0x960f51u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_960f51:;
    e.sw32(esp + 0xcu, 0x0u);
L_960f59:;
    ecx = esp + 0x10u;
    e.sw8(esp + 0x24cu, 0x15u);
    { e.retslot(esp - 4, 0x960f6au); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_960f6a:;
    { u32 V = 0xce60dcu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x960f7du); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x24cu, 0x31u);
    { e.retslot(esp - 4, 0x960f8cu); CallRet r = e.call(0xb660a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsString
    ecx = esp + 0x10u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0x24cu, 0x15u);
    { e.retslot(esp - 4, 0x960f9fu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_96109a;
    { u32 V = 0xce60dcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x960fbau); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x24cu, 0x32u);
    { e.retslot(esp - 4, 0x960fc9u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x960fd3u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(0xf8bbe8u);
    edx = esp + 0x28u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x10u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x33u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x254u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x960ff1u); CallRet r = e.call(0xa83fd0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SoundSampleCache_AcquireByName
    eax = e.r32(eax);
    esi = e.r32(edi + 0x10cu);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24cu, 0x34u);
    if (zf) goto L_961033;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(edi + 0x10cu, eax);
    if (zf) goto L_961019;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x961019u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_961019:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_961033;
    ecx = esi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x961027u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_961033;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0x961033u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_961033:;
    eax = e.sr32(esp + 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24cu, (u8)ebx);
    if (zf) goto L_961062;
    esi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x96104eu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_96105a;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0x96105au); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_96105a:;
    e.sw32(esp + 0xcu, 0x0u);
L_961062:;
    ecx = e.sr32(esp + 0x2cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24cu, 0x32u);
    if (zf) goto L_961089;
    eax = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x961082u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x961089u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_961089:;
    ecx = esp + 0x10u;
    e.sw8(esp + 0x24cu, 0x15u);
    { e.retslot(esp - 4, 0x96109au); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_96109a:;
    ecx = esp + 0x54u;
    e.sw8(esp + 0x24cu, 0x14u);
    { e.retslot(esp - 4, 0x9610abu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ebx = e.sr32(ebp + 0x8u);
    { u32 V = 0xd1aba4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9610bfu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x250u, 0x35u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9610d0u); CallRet r = e.call(0xb66380u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaReference_GetIntegerOrDefault
    ecx = esp + 0x10u;
    e.w32(edi + 0x124u, eax);
    e.sw8(esp + 0x24cu, 0x14u);
    { e.retslot(esp - 4, 0x9610e7u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xceb734u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1b0u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9610fbu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x1acu;
    e.sw8(esp + 0x24cu, 0x36u);
    { e.retslot(esp - 4, 0x96110fu); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_961c90;
    ecx = esp + 0x68u;
    { e.retslot(esp - 4, 0x961120u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x90u;
    e.sw8(esp + 0x24cu, 0x37u);
    { e.retslot(esp - 4, 0x961134u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    eax = esp + 0x90u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x6cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1b4u;
    e.sw8(esp + 0x254u, 0x38u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x961155u); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    edx = esp + 0x68u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1b0u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x961166u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_961c64;
    edi = edi;
L_961170:;
    { u32 V = 0x98u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x96117au); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x4cu, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24cu, 0x39u);
    if (zf) goto L_96119c;
    ecx = eax;
    { e.retslot(esp - 4, 0x961194u); CallRet r = e.call(0x7f7110u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_GunPlatform_Construct
    ebx = eax;
    e.sw32(esp + 0x30u, eax);
    goto L_9611a2;
L_96119c:;
    ebx = 0u;
    e.sw32(esp + 0x30u, ebx);
L_9611a2:;
    e.sw32(esp + 0x4cu, ebx);
    ecx = esp + 0x68u;
    e.sw8(esp + 0x24cu, 0x3au);
    { e.retslot(esp - 4, 0x9611b7u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    e.w32(ebx + 0x8u, eax);
    { u32 V = 0xd1ab98u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9611d0u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x10u;
    e.sw8(esp + 0x24cu, 0x3bu);
    { e.retslot(esp - 4, 0x9611e1u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9611eb;
    e.w8(ebx + 0xcu, 0x0u);
    goto L_9611f7;
L_9611eb:;
    ecx = esp + 0x10u;
    { e.retslot(esp - 4, 0x9611f4u); CallRet r = e.call(0xb66250u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetBoolean
    e.w8(ebx + 0xcu, (u8)eax);
L_9611f7:;
    { u8 A = e.r8(ebx + 0xcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_96123c;
    { u32 V = 0xd1ab8cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1ecu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x961216u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x24cu, 0x3cu);
    { e.retslot(esp - 4, 0x961225u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.wf(ebx + 0x48u, st32(s0));
    ecx = esp + 0x1e8u;
    e.sw8(esp + 0x24cu, 0x3bu);
    { e.retslot(esp - 4, 0x96123cu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_96123c:;
    { u32 V = 0xd1ab80u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x174u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x961255u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x170u;
    e.sw8(esp + 0x24cu, 0x3du);
    { e.retslot(esp - 4, 0x961269u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_961273;
    e.w8(ebx + 0xdu, 0x0u);
    goto L_961282;
L_961273:;
    ecx = esp + 0x170u;
    { e.retslot(esp - 4, 0x96127fu); CallRet r = e.call(0xb66250u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetBoolean
    e.w8(ebx + 0xdu, (u8)eax);
L_961282:;
    { u32 V = 0xd1ab70u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x188u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x96129bu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x184u;
    e.sw8(esp + 0x24cu, 0x3eu);
    { e.retslot(esp - 4, 0x9612afu); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9612b9;
    e.w8(ebx + 0xeu, 0x0u);
    goto L_9612c8;
L_9612b9:;
    ecx = esp + 0x184u;
    { e.retslot(esp - 4, 0x9612c5u); CallRet r = e.call(0xb66250u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetBoolean
    e.w8(ebx + 0xeu, (u8)eax);
L_9612c8:;
    { u32 V = 0xce8ed0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9612deu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x38u;
    e.sw8(esp + 0x24cu, 0x3fu);
    { e.retslot(esp - 4, 0x9612efu); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_961300;
    ecx = esp + 0x38u;
    { e.retslot(esp - 4, 0x9612fcu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ecx = eax;
    goto L_961305;
L_961300:;
    ecx = 0xce3a0cu;
L_961305:;
    { e.retslot(esp - 4, 0x96130au); CallRet r = e.call(0x438e40u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_NativeString_Duplicate
    ecx = esp + 0x38u;
    e.w32(ebx + 0x8cu, eax);
    e.sw8(esp + 0x24cu, 0x3eu);
    { e.retslot(esp - 4, 0x961321u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xceb730u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xbcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x96133au); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0xb8u;
    e.sw8(esp + 0x24cu, 0x40u);
    { e.retslot(esp - 4, 0x96134eu); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_961442;
    ecx = esp + 0xa4u;
    { e.retslot(esp - 4, 0x961362u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x38u;
    e.sw8(esp + 0x24cu, 0x41u);
    { e.retslot(esp - 4, 0x961373u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    eax = esp + 0x38u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xc0u;
    e.sw8(esp + 0x254u, 0x42u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x961394u); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    edx = esp + 0xa4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xbcu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9613a8u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_96141d;
L_9613b0:;
    ecx = esp + 0x38u;
    { e.retslot(esp - 4, 0x9613b9u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    esi = e.r32(ebx + 0x14u);
    edx = e.r32(esi + 0x4u);
    ecx = ebx + 0x10u;
    e.sw32(esp + 0xccu, eax);
    eax = esp + 0xccu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9613d8u); CallRet r = e.call(0x4857f0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // 
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = ebx + 0x10u;
    edi = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9613e4u); CallRet r = e.call(0x48fc80u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0x4u, edi);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, edi);
    eax = esp + 0x38u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xc0u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x961405u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    edx = esp + 0xa4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xbcu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x961419u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_9613b0; }
L_96141d:;
    ecx = esp + 0x38u;
    e.sw8(esp + 0x24cu, 0x41u);
    { e.retslot(esp - 4, 0x96142eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xa4u;
    e.sw8(esp + 0x24cu, 0x40u);
    { e.retslot(esp - 4, 0x961442u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_961442:;
    ecx = esp + 0xb8u;
    e.sw8(esp + 0x24cu, 0x3eu);
    { e.retslot(esp - 4, 0x961456u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd1ab64u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x19cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x96146fu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x198u;
    e.sw8(esp + 0x24cu, 0x43u);
    { e.retslot(esp - 4, 0x961483u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9614ab;
    { u32 A = e.r32(ebx + 0x18u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9614a3;
    eax = e.r32(ebx + 0x14u);
    esi = e.r32(eax);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_96149b;
    { e.retslot(esp - 4, 0x96149bu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_96149b:;
    esi = e.r32(esi + 0x8u);
    e.w32(ebx + 0x38u, esi);
    goto L_9614ba;
L_9614a3:;
    esi = (u32)(esi | 0xffffffffu);
    e.w32(ebx + 0x38u, esi);
    goto L_9614ba;
L_9614ab:;
    ecx = esp + 0x198u;
    { e.retslot(esp - 4, 0x9614b7u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    e.w32(ebx + 0x38u, eax);
L_9614ba:;
    eax = e.r32(ebx + 0x14u);
    edi = e.r32(eax);
    e.sw32(esp + 0x2cu, edi);
L_9614c3:;
    ecx = e.r32(ebx + 0x14u);
    esi = ebx + 0x10u;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x200u, ecx);
    if (zf) goto L_9614d9;
    { e.retslot(esp - 4, 0x9614d9u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_9614d9:;
    { u32 A = edi, B = (u32)(e.sr32(esp + 0x200u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_961587;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9614f0;
    { e.retslot(esp - 4, 0x9614f0u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_9614f0:;
    eax = e.sr32(esp + 0x2cu);
    ecx = e.r32(eax + 0x8u);
    edx = (edx & 0xFFFFFF00u) | (u8)(0x1u);
    { e.retslot(esp - 4, 0x9614feu); CallRet r = e.call(0x443090u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_DeviceClass_ResolveFromLua
    e.sw32(esp + 0xcu, eax);
    esi = e.sr32(esp + 0x30u);
    edi = e.r32(esi + 0x20u);
    edx = e.r32(edi + 0x4u);
    esi = (u32)(esi + 0x1cu);
    ecx = esp + 0xcu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0x258u, 0x44u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x961525u); CallRet r = e.call(0x958e90u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // new_class_entry_00958e90
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    ebx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x961530u); CallRet r = e.call(0x95a5e0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = e.sr32(esp + 0xcu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(edi + 0x4u, ebx);
    eax = e.r32(ebx + 0x4u);
    e.w32(eax, ebx);
    e.sw8(esp + 0x24cu, 0x43u);
    if (zf) goto L_961561;
    esi = e.sr32(esp + 0xcu);
    eax = esi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x961555u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_961561;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0x961561u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_961561:;
    eax = e.sr32(esp + 0x30u);
    esi = e.sr32(esp + 0x2cu);
    eax = (u32)(eax + 0x10u);
    { u32 A = esi, B = (u32)(e.r32(eax + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_961576;
    { e.retslot(esp - 4, 0x961576u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_961576:;
    ecx = e.r32(esi);
    ebx = e.sr32(esp + 0x30u);
    e.sw32(esp + 0x2cu, ecx);
    edi = ecx;
    e.tick(); goto L_9614c3;
L_961587:;
    ecx = e.r32(ebx + 0x38u);
    { u32 A = ecx, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_9615f9;
    edx = (edx & 0xFFFFFF00u) | (u8)(0x1u);
    { e.retslot(esp - 4, 0x961596u); CallRet r = e.call(0x443090u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_DeviceClass_ResolveFromLua
    e.sw32(esp + 0xcu, eax);
    esi = e.sr32(esp + 0x30u);
    edi = e.r32(esi + 0x20u);
    eax = e.r32(edi + 0x4u);
    esi = (u32)(esi + 0x1cu);
    edx = esp + 0xcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0x258u, 0x45u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9615bdu); CallRet r = e.call(0x958e90u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // new_class_entry_00958e90
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    ebx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9615c8u); CallRet r = e.call(0x95a5e0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = e.sr32(esp + 0xcu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(edi + 0x4u, ebx);
    eax = e.r32(ebx + 0x4u);
    e.w32(eax, ebx);
    e.sw8(esp + 0x24cu, 0x43u);
    if (zf) goto L_9615f9;
    esi = e.sr32(esp + 0xcu);
    ecx = esi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9615edu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9615f9;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0x9615f9u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_9615f9:;
    { u32 V = 0xceb714u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x961612u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x38u;
    e.sw8(esp + 0x24cu, 0x46u);
    { e.retslot(esp - 4, 0x961623u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0xb8u;
    e.sw8(esp + 0x24cu, 0x47u);
    { e.retslot(esp - 4, 0x961637u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0xa4u;
    e.sw8(esp + 0x24cu, 0x48u);
    { e.retslot(esp - 4, 0x96164bu); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9618ab;
    edx = esp + 0xb8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x3cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xacu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x96166cu); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    ecx = esp + 0x38u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa8u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x96167du); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9618ab;
    ebx = e.sr32(esp + 0x30u);
L_961690:;
    { u32 V = 0xd1ab5cu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1ecu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xc0u;
    e.sw8(esp + 0xe0u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9616b1u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x1e8u;
    e.sw8(esp + 0x24cu, 0x49u);
    { e.retslot(esp - 4, 0x9616c5u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9616e1;
    ecx = esp + 0x1e8u;
    { e.retslot(esp - 4, 0x9616d5u); CallRet r = e.call(0xb66250u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetBoolean
    { u8 A = (u8)eax, B = (u8)(0x1u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9616e1;
    e.sw8(esp + 0xd8u, (u8)(e.sr8(esp + 0xd8u) & 0xfdu));
L_9616e1:;
    { u32 V = 0xceb704u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x80u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xc0u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9616fau); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x24cu, 0x4au);
    { e.retslot(esp - 4, 0x961709u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0xdcu, st32(s0));
    ecx = esp + 0x7cu;
    e.sw8(esp + 0x24cu, 0x49u);
    { e.retslot(esp - 4, 0x961721u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xceb6f4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x80u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xc0u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x96173au); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x24cu, 0x4bu);
    { e.retslot(esp - 4, 0x961749u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0xe0u, st32(s0));
    ecx = esp + 0x7cu;
    e.sw8(esp + 0x24cu, 0x49u);
    { e.retslot(esp - 4, 0x961761u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xceb6e4u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x80u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xc0u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x96177au); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x24cu, 0x4cu);
    { e.retslot(esp - 4, 0x961789u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0xe4u, st32(s0));
    ecx = esp + 0x7cu;
    e.sw8(esp + 0x24cu, 0x49u);
    { e.retslot(esp - 4, 0x9617a1u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xceb6d4u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x80u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xc0u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9617bau); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x24cu, 0x4du);
    { e.retslot(esp - 4, 0x9617c9u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0xe8u, st32(s0));
    ecx = esp + 0x7cu;
    e.sw8(esp + 0x24cu, 0x49u);
    { e.retslot(esp - 4, 0x9617e1u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    s0 = ld(e.srf(esp + 0xe8u));
    s1 = e.r64f(0xcedcd0u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_961817;
    x0 = X{{e.sr32(esp + 0xe8u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xce398cu)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_961817;
    x0 = X{{e.r32(0xd1ab58u), 0u, 0u, 0u}};
    e.sw32(esp + 0xe8u, x0.u[0]);
L_961817:;
    s0 = ld(e.srf(esp + 0xe0u));
    s1 = s0;
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0xdcu)));
    s2 = e.r64f(0xce3d28u);
    { double T = s2; s2 = s1; s1 = T; }
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s1 = s2;
    if ((cf||zf)) goto L_961850;
    s2 = e.r64f(0xd1ab50u);
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_961852;
    s0 = xsub<PC>(s0, e.r64f(0xd7a318u));
    e.swf(esp + 0xe0u, st32(s0));
    goto L_961854;
L_961850:;
L_961852:;
L_961854:;
    ecx = esp + 0xd8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x961863u); CallRet r = e.call(0x7f6b10u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GunPlatform_AddAuthoredArc
    ecx = esp + 0x1e8u;
    e.sw8(esp + 0x24cu, 0x48u);
    { e.retslot(esp - 4, 0x961877u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    edx = esp + 0xb8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x3cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xacu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x961890u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    ecx = esp + 0x38u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa8u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9618a1u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_961690; }
    goto L_9618af;
L_9618ab:;
    ebx = e.sr32(esp + 0x30u);
L_9618af:;
    ecx = esp + 0xb8u;
    e.sw8(esp + 0x24cu, 0x47u);
    { e.retslot(esp - 4, 0x9618c3u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x38u;
    e.sw8(esp + 0x24cu, 0x46u);
    { e.retslot(esp - 4, 0x9618d4u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xa4u;
    e.sw8(esp + 0x24cu, 0x43u);
    { e.retslot(esp - 4, 0x9618e8u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd1ab34u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xf0u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x961901u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0xecu;
    e.sw8(esp + 0x24cu, 0x4eu);
    { e.retslot(esp - 4, 0x961915u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_961a3c;
    ecx = esp + 0x38u;
    { e.retslot(esp - 4, 0x961926u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0xa4u;
    e.sw8(esp + 0x24cu, 0x4fu);
    { e.retslot(esp - 4, 0x96193au); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    eax = esp + 0xa4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xf4u;
    e.sw8(esp + 0x254u, 0x50u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x96195bu); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    edx = esp + 0x38u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xf0u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x96196cu); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_961a17;
    esi = ebx + 0x28u;
    goto L_961980;
L_961980:;
    ecx = esp + 0xa4u;
    { e.retslot(esp - 4, 0x96198cu); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    edx = e.r32(esi + 0x4u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xccu, eax);
    if (!zf) goto L_96199e;
    edi = 0u;
    goto L_9619a6;
L_96199e:;
    edi = e.r32(esi + 0x8u);
    edi = (u32)(edi - edx);
    { u32 A = edi; u32 R = (u32)((i32)A >> 2); edi = R; }
L_9619a6:;
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9619c3;
    ecx = e.r32(esi + 0xcu);
    ecx = (u32)(ecx - edx);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); ecx = R; }
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_9619c3;
    ecx = e.r32(esi + 0x8u);
    e.w32(ecx, eax);
    ecx = (u32)(ecx + 0x4u);
    e.w32(esi + 0x8u, ecx);
    goto L_9619e5;
L_9619c3:;
    edi = e.r32(esi + 0x8u);
    { u32 A = edx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_9619cf;
    { e.retslot(esp - 4, 0x9619cfu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_9619cf:;
    eax = esp + 0xccu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x9619e5u); CallRet r = e.call(0x441f30u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
L_9619e5:;
    edx = esp + 0xa4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x3cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xf4u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9619feu); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    ecx = esp + 0x38u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xf0u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x961a0fu); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_961980; }
L_961a17:;
    ecx = esp + 0xa4u;
    e.sw8(esp + 0x24cu, 0x4fu);
    { e.retslot(esp - 4, 0x961a2bu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x38u;
    e.sw8(esp + 0x24cu, 0x4eu);
    { e.retslot(esp - 4, 0x961a3cu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_961a3c:;
    x0 = X{{e.r32(0xd7a248u), 0u, 0u, 0u}};
    e.w32(ebx + 0x94u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    { u32 V = 0xceb71cu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x3cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    e.w32(ebx + 0x90u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x961a6du); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x38u;
    e.sw8(esp + 0x24cu, 0x51u);
    { e.retslot(esp - 4, 0x961a7eu); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_961b54;
    ecx = esp + 0xa4u;
    { e.retslot(esp - 4, 0x961a92u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x80u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    e.sw8(esp + 0x254u, 0x52u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x961aadu); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa8u;
    e.sw8(esp + 0x250u, 0x53u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x961ac2u); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0x7cu;
    e.sw8(esp + 0x24cu, 0x52u);
    { e.retslot(esp - 4, 0x961ad3u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xa4u;
    { e.retslot(esp - 4, 0x961adfu); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.wf(ebx + 0x94u, st32(s0));
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x80u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x961af8u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa8u;
    e.sw8(esp + 0x250u, 0x54u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x961b0du); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0x7cu;
    e.sw8(esp + 0x24cu, 0x52u);
    { e.retslot(esp - 4, 0x961b1eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xa4u;
    { e.retslot(esp - 4, 0x961b2au); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_961b40;
    ecx = esp + 0xa4u;
    { e.retslot(esp - 4, 0x961b3au); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.wf(ebx + 0x90u, st32(s0));
L_961b40:;
    ecx = esp + 0xa4u;
    e.sw8(esp + 0x24cu, 0x51u);
    { e.retslot(esp - 4, 0x961b54u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_961b54:;
    ecx = esp + 0x38u;
    e.sw8(esp + 0x24cu, 0x4eu);
    { e.retslot(esp - 4, 0x961b65u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    edi = e.sr32(esp + 0x34u);
    esi = e.r32(ebx + 0x8u);
    edi = (u32)(edi + 0x94u);
    { u32 A = esi, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_961b82;
    edx = esi + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x961b82u); CallRet r = e.call(0x5471b0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RefCountedPointerArray_Resize
L_961b82:;
    eax = e.r32(edi);
    eax = eax + esi * 4;
    esi = e.r32(eax);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_961bb3;
    ecx = ebx + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.w32(eax, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x961b99u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_961bb3;
    edx = esi + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x961ba7u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_961bb3;
    eax = e.r32(esi);
    edx = e.r32(eax);
    ecx = esi;
    { e.retslot(esp - 4, 0x961bb3u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_961bb3:;
    ecx = esp + 0xecu;
    e.sw8(esp + 0x24cu, 0x43u);
    { e.retslot(esp - 4, 0x961bc7u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x198u;
    e.sw8(esp + 0x24cu, 0x3eu);
    { e.retslot(esp - 4, 0x961bdbu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x184u;
    e.sw8(esp + 0x24cu, 0x3du);
    { e.retslot(esp - 4, 0x961befu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x170u;
    e.sw8(esp + 0x24cu, 0x3bu);
    { e.retslot(esp - 4, 0x961c03u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x10u;
    e.sw8(esp + 0x24cu, 0x3au);
    { e.retslot(esp - 4, 0x961c14u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = ebx + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x250u, 0x38u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x961c26u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_961c32;
    edx = e.r32(ebx);
    eax = e.r32(edx);
    ecx = ebx;
    { e.retslot(esp - 4, 0x961c32u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_961c32:;
    ecx = esp + 0x90u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x6cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1b4u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x961c4bu); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    eax = esp + 0x68u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1b0u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x961c5cu); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_961170; }
L_961c64:;
    ecx = esp + 0x90u;
    e.sw8(esp + 0x24cu, 0x37u);
    { e.retslot(esp - 4, 0x961c78u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x68u;
    e.sw8(esp + 0x24cu, 0x36u);
    { e.retslot(esp - 4, 0x961c89u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    edi = e.sr32(esp + 0x34u);
    ebx = e.sr32(ebp + 0x8u);
L_961c90:;
    { u32 V = 0xd1ab24u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x6cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x961ca1u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x68u;
    e.sw8(esp + 0x24cu, 0x55u);
    { e.retslot(esp - 4, 0x961cb2u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_961ef9;
    ecx = esp + 0xecu;
    { e.retslot(esp - 4, 0x961cc6u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0xb8u;
    e.sw8(esp + 0x24cu, 0x56u);
    { e.retslot(esp - 4, 0x961cdau); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    edx = esp + 0xb8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xf0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x70u;
    e.sw8(esp + 0x254u, 0x57u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x961cfbu); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    ecx = esp + 0xecu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x6cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x961d0cu); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_961ece;
    ebx = edi + 0xd8u;
    ebx = ebx;
L_961d20:;
    eax = e.r32(ebx + 0x4u);
    esi = 0u;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_961d2d;
    ecx = 0u;
    goto L_961d35;
L_961d2d:;
    ecx = e.r32(ebx + 0x8u);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 4); ecx = R; }
L_961d35:;
    esp = (u32)(esp - 0x10u);
    eax = esp;
    ecx = (u32)(ecx + 0x1u);
    e.sw32(esp + 0x5cu, esp);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.w32(eax + 0x4u, esi);
    e.w32(eax + 0x8u, esi);
    e.w32(eax + 0xcu, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x961d52u); CallRet r = e.call(0x6a4710u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // STL_CheckedDwordVectorVector_Resize_006A4710
    eax = e.r32(ebx + 0x4u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_961d5d;
    esi = 0u;
    goto L_961d65;
L_961d5d:;
    esi = e.r32(ebx + 0x8u);
    esi = (u32)(esi - eax);
    { u32 A = esi; u32 R = (u32)((i32)A >> 4); esi = R; }
L_961d65:;
    ecx = eax;
    esi = (u32)(esi + 0xffffffffu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_961d7a;
    eax = e.r32(ebx + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 4); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_961d7f;
L_961d7a:;
    { e.retslot(esp - 4, 0x961d7fu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_961d7f:;
    { u32 A = esi; u32 R = A << 4; esi = R; }
    esi = (u32)(esi + e.r32(ebx + 0x4u));
    ecx = esp + 0x38u;
    { e.retslot(esp - 4, 0x961d8eu); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0xa4u;
    e.sw8(esp + 0x24cu, 0x58u);
    { e.retslot(esp - 4, 0x961da2u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    edx = esp + 0xa4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x3cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xc0u;
    e.sw8(esp + 0x254u, 0x59u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x961dc3u); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    ecx = esp + 0x38u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xbcu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x961dd4u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_961e77;
L_961ddc:;
    ecx = esp + 0xa4u;
    { e.retslot(esp - 4, 0x961de8u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    edx = e.r32(esi + 0x4u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xccu, eax);
    if (!zf) goto L_961dfa;
    edi = 0u;
    goto L_961e02;
L_961dfa:;
    edi = e.r32(esi + 0x8u);
    edi = (u32)(edi - edx);
    { u32 A = edi; u32 R = (u32)((i32)A >> 2); edi = R; }
L_961e02:;
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_961e1f;
    ecx = e.r32(esi + 0xcu);
    ecx = (u32)(ecx - edx);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); ecx = R; }
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_961e1f;
    ecx = e.r32(esi + 0x8u);
    e.w32(ecx, eax);
    ecx = (u32)(ecx + 0x4u);
    e.w32(esi + 0x8u, ecx);
    goto L_961e41;
L_961e1f:;
    edi = e.r32(esi + 0x8u);
    { u32 A = edx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_961e2b;
    { e.retslot(esp - 4, 0x961e2bu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_961e2b:;
    edx = esp + 0xccu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x60u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x961e41u); CallRet r = e.call(0x441f30u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
L_961e41:;
    ecx = esp + 0xa4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x3cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xc0u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x961e5au); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    eax = esp + 0x38u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xbcu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x961e6bu); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_961ddc; }
    edi = e.sr32(esp + 0x34u);
L_961e77:;
    ecx = esp + 0xa4u;
    e.sw8(esp + 0x24cu, 0x58u);
    { e.retslot(esp - 4, 0x961e8bu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x38u;
    e.sw8(esp + 0x24cu, 0x57u);
    { e.retslot(esp - 4, 0x961e9cu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xb8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xf0u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x70u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x961eb5u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    eax = esp + 0xecu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x6cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x961ec6u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_961d20; }
L_961ece:;
    ecx = esp + 0xb8u;
    e.sw8(esp + 0x24cu, 0x56u);
    { e.retslot(esp - 4, 0x961ee2u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xecu;
    e.sw8(esp + 0x24cu, 0x55u);
    { e.retslot(esp - 4, 0x961ef6u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ebx = e.sr32(ebp + 0x8u);
L_961ef9:;
    ecx = esp + 0x68u;
    e.sw8(esp + 0x24cu, 0x36u);
    { e.retslot(esp - 4, 0x961f0au); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd1ab10u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x961f1bu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x10u;
    e.sw8(esp + 0x24cu, 0x5au);
    { e.retslot(esp - 4, 0x961f2cu); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_961f3c;
    e.w32(edi + 0x134u, 0x0u);
    goto L_961f4b;
L_961f3c:;
    ecx = esp + 0x10u;
    { e.retslot(esp - 4, 0x961f45u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    e.w32(edi + 0x134u, eax);
L_961f4b:;
    { u32 V = 0xd1ab04u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x3cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x961f5cu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x38u;
    e.sw8(esp + 0x24cu, 0x5bu);
    { e.retslot(esp - 4, 0x961f6du); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_962378;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xdcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    e.sw32(esp + 0xd4u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x961f93u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ecx = esp + 0xd8u;
    e.sw8(esp + 0x24cu, 0x5cu);
    { e.retslot(esp - 4, 0x961fa7u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_96235d;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x5eu);
L_961fb1:;
    { u32 V = 0xcu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x961fb8u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    ecx = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_961fcf;
    e.w32(eax, ecx);
    e.w32(eax + 0x4u, ecx);
    e.w32(eax + 0x8u, ecx);
    e.sw32(esp + 0x30u, eax);
    goto L_961fd3;
L_961fcf:;
    e.sw32(esp + 0x30u, ecx);
L_961fd3:;
    ecx = esp + 0x68u;
    { e.retslot(esp - 4, 0x961fdcu); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x90u;
    e.sw8(esp + 0x24cu, 0x5du);
    { e.retslot(esp - 4, 0x961ff0u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x90u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x6cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xe0u;
    e.sw8(esp + 0x254u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x962010u); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    eax = esp + 0x68u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xdcu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x962021u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_96228d;
L_962030:;
    ecx = esp + 0x68u;
    { e.retslot(esp - 4, 0x962039u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    x0 = X{{e.r32(0xce38c8u), 0u, 0u, 0u}};
    ecx = esp + 0x90u;
    e.sw32(esp + 0x4cu, eax);
    esi = 0x1u;
    e.sw32(esp + 0xcu, x0.u[0]);
    { e.retslot(esp - 4, 0x96205cu); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_962073;
    ecx = esp + 0x90u;
    { e.retslot(esp - 4, 0x96206cu); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    edi = eax;
    goto L_9621ee;
L_962073:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x80u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x962089u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ecx = eax;
    e.sw8(esp + 0x24cu, 0x5fu);
    { e.retslot(esp - 4, 0x962098u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    ecx = esp + 0x7cu;
    e.sw8(esp + 0x27u, (u8)eax);
    e.sw8(esp + 0x24cu, (u8)ebx);
    { e.retslot(esp - 4, 0x9620acu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = e.sr8(esp + 0x27u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    edx = esp + 0x7cu;
    ecx = esp + 0x90u;
    if (zf) goto L_96214b;
    { u32 V = 0xd0dae4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9620cdu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x24cu, 0x60u);
    { e.retslot(esp - 4, 0x9620dcu); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x7cu;
    edi = eax;
    e.sw8(esp + 0x24cu, (u8)ebx);
    { e.retslot(esp - 4, 0x9620eeu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xcfe7ccu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x80u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x962107u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x24cu, 0x61u);
    { e.retslot(esp - 4, 0x962116u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x7cu;
    esi = eax;
    e.sw8(esp + 0x24cu, (u8)ebx);
    { e.retslot(esp - 4, 0x962128u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xcfe7b4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x80u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x962141u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    e.sw8(esp + 0x24cu, 0x62u);
    goto L_9621c9;
L_96214b:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x962153u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ecx = eax;
    e.sw8(esp + 0x24cu, 0x63u);
    { e.retslot(esp - 4, 0x962162u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x7cu;
    edi = eax;
    e.sw8(esp + 0x24cu, (u8)ebx);
    { e.retslot(esp - 4, 0x962174u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x80u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x96218au); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ecx = eax;
    e.sw8(esp + 0x24cu, 0x64u);
    { e.retslot(esp - 4, 0x962199u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x7cu;
    esi = eax;
    e.sw8(esp + 0x24cu, (u8)ebx);
    { e.retslot(esp - 4, 0x9621abu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x80u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9621c1u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    e.sw8(esp + 0x24cu, 0x65u);
L_9621c9:;
    s0 = ld(e.rf(0xce38c8u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9621dau); CallRet r = e.call(0xb66330u, ecx, A, 1, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_LuaReference_GetFloatOrDefault
    e.swf(esp + 0xcu, st32(s0));
    ecx = esp + 0x7cu;
    e.sw8(esp + 0x24cu, (u8)ebx);
    { e.retslot(esp - 4, 0x9621eeu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_9621ee:;
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9621f5u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_962219;
    edx = e.sr32(esp + 0x4cu);
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    e.w32(eax + 0x4u, edi);
    e.w32(eax + 0x8u, esi);
    e.w32(eax, edx);
    e.w32(eax + 0xcu, x0.u[0]);
    esi = eax;
    edi = 0u;
    goto L_96221d;
L_962219:;
    edi = 0u;
    esi = 0u;
L_96221d:;
    { u32 V = 0xcu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x962224u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_962235;
    e.w32(eax, edi);
    e.w32(eax + 0x4u, edi);
    e.w32(eax + 0x8u, edi);
    goto L_962237;
L_962235:;
    eax = 0u;
L_962237:;
    ecx = e.sr32(esp + 0x30u);
    e.w32(eax + 0x8u, esi);
    edx = e.r32(ecx + 0x8u);
    e.w32(eax, edx);
    { u32 A = e.r32(ecx), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_96224f;
    edx = e.r32(ecx + 0x8u);
    e.w32(edx + 0x4u, eax);
    goto L_962252;
L_96224f:;
    e.w32(ecx + 0x4u, eax);
L_962252:;
    e.w32(ecx + 0x8u, eax);
    e.w32(eax + 0x4u, edi);
    e.w32(ecx, (u32)(e.r32(ecx) + 0x1u));
    eax = esp + 0x90u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x6cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xe0u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x962274u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    edx = esp + 0x68u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xdcu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x962285u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_962030; }
L_96228d:;
    { u32 V = 0xcu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x962294u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edx = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9622a7;
    e.w32(eax, edx);
    e.w32(eax + 0x4u, edx);
    e.w32(eax + 0x8u, edx);
    goto L_9622a9;
L_9622a7:;
    eax = 0u;
L_9622a9:;
    ecx = e.sr32(esp + 0x30u);
    e.w32(eax + 0x8u, ecx);
    ecx = e.sr32(esp + 0x34u);
    esi = e.r32(ecx + 0x130u);
    e.w32(eax, esi);
    { u32 A = e.r32(ecx + 0x128u), B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9622cf;
    esi = e.r32(ecx + 0x130u);
    e.w32(esi + 0x4u, eax);
    goto L_9622d5;
L_9622cf:;
    e.w32(ecx + 0x12cu, eax);
L_9622d5:;
    e.w32(ecx + 0x130u, eax);
    e.w32(eax + 0x4u, edx);
    e.w32(ecx + 0x128u, (u32)(e.r32(ecx + 0x128u) + 0x1u));
    ecx = esp + 0x90u;
    e.sw8(esp + 0x24cu, 0x5du);
    { e.retslot(esp - 4, 0x9622f9u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x68u;
    e.sw8(esp + 0x24cu, 0x5cu);
    { e.retslot(esp - 4, 0x96230au); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xd8u;
    e.sw8(esp + 0x24cu, 0x5bu);
    { e.retslot(esp - 4, 0x96231eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = e.sr32(esp + 0xccu);
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xdcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    e.sw32(esp + 0xd4u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x962341u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ecx = esp + 0xd8u;
    e.sw8(esp + 0x24cu, 0x5cu);
    { e.retslot(esp - 4, 0x962355u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_961fb1; }
L_96235d:;
    ecx = esp + 0xd8u;
    e.sw8(esp + 0x24cu, 0x5bu);
    { e.retslot(esp - 4, 0x962371u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ebx = e.sr32(ebp + 0x8u);
    edi = e.sr32(esp + 0x34u);
L_962378:;
    ecx = esp + 0x38u;
    e.sw8(esp + 0x24cu, 0x5au);
    { e.retslot(esp - 4, 0x962389u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x10u;
    e.sw8(esp + 0x24cu, 0x36u);
    { e.retslot(esp - 4, 0x96239au); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd1aaf4u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x80u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9623aeu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    s0 = 1.0;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    ecx = eax;
    e.sw8(esp + 0x250u, 0x66u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9623c3u); CallRet r = e.call(0xb66330u, ecx, A, 1, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_LuaReference_GetFloatOrDefault
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    ecx = esp + 0x7cu;
    s0 = xmul<PC>(s0, s0);
    e.sw8(esp + 0x24cu, 0x36u);
    e.wf(edi + 0xb8u, st32(s0));
    { e.retslot(esp - 4, 0x9623e4u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd08ff8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9623f5u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x10u;
    e.sw8(esp + 0x24cu, 0x67u);
    { e.retslot(esp - 4, 0x962406u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_962488;
    ecx = esp + 0x10u;
    { e.retslot(esp - 4, 0x962413u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    edx = eax;
    ecx = esp + 0x4cu;
    { e.retslot(esp - 4, 0x96241eu); CallRet r = e.call(0x808f90u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SensorClassTable_Resolve
    eax = e.r32(eax);
    esi = e.r32(edi + 0xb4u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24cu, 0x68u);
    if (zf) goto L_962460;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(edi + 0xb4u, eax);
    if (zf) goto L_962446;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x962446u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_962446:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_962460;
    edx = esi + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x962454u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_962460;
    eax = e.r32(esi);
    edx = e.r32(eax);
    ecx = esi;
    { e.retslot(esp - 4, 0x962460u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_962460:;
    eax = e.sr32(esp + 0x4cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24cu, 0x67u);
    if (zf) goto L_962488;
    esi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x96247cu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_962488;
    eax = e.r32(esi);
    edx = e.r32(eax);
    ecx = esi;
    { e.retslot(esp - 4, 0x962488u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_962488:;
    ecx = esp + 0x10u;
    e.sw8(esp + 0x24cu, 0x36u);
    { e.retslot(esp - 4, 0x962499u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd1aadcu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xdcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9624adu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0xd8u;
    e.sw8(esp + 0x24cu, 0x69u);
    { e.retslot(esp - 4, 0x9624c1u); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_962d8f;
    { u32 V = 0x18u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9624d0u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x4cu, edi);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_962516;
    ebx = 0u;
    e.w32(edi, ebx);
    e.w32(edi + 0x4u, ebx);
    e.w32(edi + 0x8u, ebx);
    esi = edi + 0xcu;
    ecx = esi;
    e.sw8(esp + 0x24cu, 0x6bu);
    { e.retslot(esp - 4, 0x9624f9u); CallRet r = e.call(0x955be0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.w32(esi + 0x4u, eax);
    e.w8(eax + 0x21u, 0x1u);
    eax = e.r32(esi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(esi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(esi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(esi + 0x8u, ebx);
    goto L_96251a;
L_962516:;
    edi = 0u;
    ebx = 0u;
L_96251a:;
    ecx = e.sr32(esp + 0x34u);
    { u32 V = 0xd1aad0u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x3cu;
    e.w32(ecx + 0xbcu, edi);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xe0u;
    e.sw8(esp + 0x254u, 0x69u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x962542u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x68u;
    e.sw8(esp + 0x24cu, 0x6cu);
    { e.retslot(esp - 4, 0x962553u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x90u;
    e.sw8(esp + 0x24cu, 0x6du);
    { e.retslot(esp - 4, 0x962567u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    eax = esp + 0x90u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x6cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    e.sw8(esp + 0x254u, 0x6eu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x962585u); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    edx = esp + 0x68u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x962593u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9629f1;
    goto L_9625a0;
L_9625a0:;
    ecx = esp + 0x68u;
    { e.retslot(esp - 4, 0x9625a9u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    esi = eax;
    esi = (u32)(esi - 0x1u);
    e.sw32(esp + 0x110u, ebx);
    e.sw32(esp + 0x114u, ebx);
    ecx = esp + 0x158u;
    e.sw8(esp + 0x24cu, 0x6fu);
    { e.retslot(esp - 4, 0x9625d0u); CallRet r = e.call(0x78e230u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_VehicleCameraLimits_Initialize
    { u32 V = 0xd1aac4u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x80u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    e.sw8(esp + 0x254u, 0x70u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9625f1u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x250u, 0x71u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x962601u); CallRet r = e.call(0xb662f0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaReference_GetBooleanOrDefault
    ecx = esp + 0x7cu;
    e.sw8(esp + 0x168u, (u8)eax);
    e.sw8(esp + 0x24cu, 0x70u);
    { e.retslot(esp - 4, 0x962619u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = e.sr8(esp + 0x168u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_96282b;
    { u32 V = 0xce8ed0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x80u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x962640u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x2cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x254u, 0x72u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x962659u); CallRet r = e.call(0xb685c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ConstructStringOrDefault
    edi = eax;
    eax = esp + 0x110u;
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24cu, 0x73u);
    if (zf) goto L_96269f;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x118u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x96267fu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_96269f;
    ecx = e.sr32(esp + 0x110u);
    edx = e.r32(edi + 0x4u);
    eax = e.sr32(esp + 0x114u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x96269cu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_96269f:;
    ecx = e.sr32(esp + 0x2cu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24cu, 0x72u);
    if (zf) goto L_9626c6;
    eax = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9626bfu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9626c6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_9626c6:;
    ecx = esp + 0x7cu;
    e.sw8(esp + 0x24cu, 0x70u);
    { e.retslot(esp - 4, 0x9626d7u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xceb704u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x19cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9626f0u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0xceb6f4u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x188u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    e.sw8(esp + 0x254u, 0x74u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x962711u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x198u;
    e.sw8(esp + 0x24cu, 0x75u);
    { e.retslot(esp - 4, 0x962725u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_962739;
    ecx = esp + 0x184u;
    { e.retslot(esp - 4, 0x962735u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_96275f;
L_962739:;
    ecx = esp + 0x198u;
    { e.retslot(esp - 4, 0x962745u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x158u, st32(s0));
    ecx = esp + 0x184u;
    { e.retslot(esp - 4, 0x962758u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x15cu, st32(s0));
L_96275f:;
    { u32 V = 0xceb6e4u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x174u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x962778u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0xceb6d4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    e.sw8(esp + 0x254u, 0x76u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x962796u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x170u;
    e.sw8(esp + 0x24cu, 0x77u);
    { e.retslot(esp - 4, 0x9627aau); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9627bb;
    ecx = esp + 0x10u;
    { e.retslot(esp - 4, 0x9627b7u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9627de;
L_9627bb:;
    ecx = esp + 0x170u;
    { e.retslot(esp - 4, 0x9627c7u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x160u, st32(s0));
    ecx = esp + 0x10u;
    { e.retslot(esp - 4, 0x9627d7u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x164u, st32(s0));
L_9627de:;
    ecx = esp + 0x10u;
    e.sw8(esp + 0x24cu, 0x76u);
    { e.retslot(esp - 4, 0x9627efu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x170u;
    e.sw8(esp + 0x24cu, 0x75u);
    { e.retslot(esp - 4, 0x962803u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x184u;
    e.sw8(esp + 0x24cu, 0x74u);
    { e.retslot(esp - 4, 0x962817u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x198u;
    e.sw8(esp + 0x24cu, 0x70u);
    { e.retslot(esp - 4, 0x96282bu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_96282b:;
    edx = e.sr32(esp + 0x34u);
    edi = e.r32(edx + 0xbcu);
    { u32 A = esi, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_962845;
    eax = esi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x962845u); CallRet r = e.call(0x5cd640u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_VehicleCameraArray_Resize
L_962845:;
    esi = esi * 0x5cu;
    esi = (u32)(esi + e.r32(edi));
    ecx = esp + 0x110u;
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_962886;
    edx = e.sr32(esp + 0x110u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x962866u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.sr32(esp + 0x110u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_962886;
    eax = e.r32(esi);
    ecx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.sr32(esp + 0x118u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x962883u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_962886:;
    x0 = X{{e.sr32(esp + 0x118u), 0u, 0u, 0u}};
    e.w32(esi + 0x8u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x11cu), 0u, 0u, 0u}};
    e.w32(esi + 0xcu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x120u), 0u, 0u, 0u}};
    e.w32(esi + 0x10u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x124u), 0u, 0u, 0u}};
    e.w32(esi + 0x14u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x128u), 0u, 0u, 0u}};
    e.w32(esi + 0x18u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x12cu), 0u, 0u, 0u}};
    e.w32(esi + 0x1cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x130u), 0u, 0u, 0u}};
    e.w32(esi + 0x20u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x134u), 0u, 0u, 0u}};
    e.w32(esi + 0x24u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x138u), 0u, 0u, 0u}};
    e.w32(esi + 0x28u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x13cu), 0u, 0u, 0u}};
    e.w32(esi + 0x2cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x140u), 0u, 0u, 0u}};
    e.w32(esi + 0x30u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x144u), 0u, 0u, 0u}};
    e.w32(esi + 0x34u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x148u), 0u, 0u, 0u}};
    e.w32(esi + 0x38u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x14cu), 0u, 0u, 0u}};
    e.w32(esi + 0x3cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x150u), 0u, 0u, 0u}};
    e.w32(esi + 0x40u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x154u), 0u, 0u, 0u}};
    e.w32(esi + 0x44u, x0.u[0]);
    edx = e.sr32(esp + 0x158u);
    e.w32(esi + 0x48u, edx);
    eax = e.sr32(esp + 0x15cu);
    e.w32(esi + 0x4cu, eax);
    ecx = e.sr32(esp + 0x160u);
    e.w32(esi + 0x50u, ecx);
    edx = e.sr32(esp + 0x164u);
    e.w32(esi + 0x54u, edx);
    eax = (eax & 0xFFFFFF00u) | (u8)(e.sr8(esp + 0x168u));
    e.w8(esi + 0x58u, (u8)eax);
    ecx = e.sr32(esp + 0x114u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24cu, 0x6eu);
    if (zf) goto L_9629c5;
    eax = e.sr32(esp + 0x110u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9629beu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9629c5u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_9629c5:;
    ecx = esp + 0x90u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x6cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9629dbu); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    eax = esp + 0x68u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9629e9u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_9625a0; }
L_9629f1:;
    ecx = esp + 0x90u;
    e.sw8(esp + 0x24cu, 0x6du);
    { e.retslot(esp - 4, 0x962a05u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x68u;
    e.sw8(esp + 0x24cu, 0x6cu);
    { e.retslot(esp - 4, 0x962a16u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x38u;
    e.sw8(esp + 0x24cu, 0x69u);
    { e.retslot(esp - 4, 0x962a27u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd1aab4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xe0u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x962a40u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0xecu;
    e.sw8(esp + 0x24cu, 0x78u);
    { e.retslot(esp - 4, 0x962a54u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0xb8u;
    e.sw8(esp + 0x24cu, 0x79u);
    { e.retslot(esp - 4, 0x962a68u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    edx = esp + 0xb8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xf0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xacu;
    e.sw8(esp + 0x254u, 0x7au);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x962a8cu); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    ecx = esp + 0xecu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa8u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x962aa0u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_962d51;
    goto L_962ab0;
L_962ab0:;
    ecx = esp + 0xecu;
    { e.retslot(esp - 4, 0x962abcu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    edi = 0u;
    esi = eax;
    e.sw32(esp + 0x4cu, edi);
    e.sw32(esp + 0x50u, edi);
    edx = eax + 0x1u;
    goto L_962ad0;
L_962ad0:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_962ad0; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x962ae7u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x50u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_962b01;
    edx = e.sr32(esp + 0x4cu);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x962afeu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_962b01:;
    esi = 0u;
    e.sw32(esp + 0x54u, edi);
    e.sw32(esp + 0x58u, esi);
    e.sw32(esp + 0x5cu, edi);
    ecx = esp + 0x68u;
    e.sw8(esp + 0x24cu, 0x7cu);
    { e.retslot(esp - 4, 0x962b20u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x38u;
    e.sw8(esp + 0x24cu, 0x7du);
    { e.retslot(esp - 4, 0x962b31u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    eax = esp + 0x38u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x6cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xc0u;
    e.sw8(esp + 0x254u, 0x7eu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x962b4fu); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    edx = esp + 0x68u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xbcu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x962b60u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_962c0f;
    goto L_962b70;
L_962b70:;
    ecx = esp + 0x68u;
    { e.retslot(esp - 4, 0x962b79u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ebx = eax;
    ebx = (u32)(ebx - 0x1u);
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_962bcd;
    edi = ebx + 0x1u;
    { u32 A = edi, B = (u32)(e.sr32(esp + 0x5cu)); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_962b99;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x962b95u); CallRet r = e.call(0x4674f0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PodPointerArray_Reserve
    esi = e.sr32(esp + 0x58u);
L_962b99:;
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_962bbc;
    eax = e.sr32(esp + 0x54u);
    ecx = edi;
    eax = eax + esi * 4;
    ecx = (u32)(ecx - esi);
L_962ba8:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_962bb2;
    e.w32(eax, 0x0u);
L_962bb2:;
    eax = (u32)(eax + 0x4u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) { e.tick(); goto L_962ba8; }
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
L_962bbc:;
    if ((sf==of)) goto L_962bc7;
    edi = edi;
L_962bc0:;
    esi = (u32)(esi - 0x1u);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_962bc0; }
L_962bc7:;
    esi = edi;
    e.sw32(esp + 0x58u, esi);
L_962bcd:;
    ecx = esp + 0x38u;
    { e.retslot(esp - 4, 0x962bd6u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = e.sr32(esp + 0x54u);
    eax = (u32)(eax - 0x1u);
    e.w32(ecx + ebx * 4, eax);
    edx = esp + 0x38u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x6cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xc0u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x962bf6u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    ecx = esp + 0x68u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xbcu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x962c07u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_962b70; }
L_962c0f:;
    eax = e.sr32(esp + 0x34u);
    ecx = e.r32(eax + 0xbcu);
    edx = esp + 0x4cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0xcu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x962c26u); CallRet r = e.call(0x7a4590u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = esp + 0x54u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x962c32u); CallRet r = e.call(0x799350u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PodPointerArray_Assign
    ecx = esp + 0x38u;
    e.sw8(esp + 0x24cu, 0x7du);
    { e.retslot(esp - 4, 0x962c43u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x68u;
    e.sw8(esp + 0x24cu, 0x7cu);
    { e.retslot(esp - 4, 0x962c54u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = e.sr32(esp + 0x5cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw8(esp + 0x24cu, 0x7bu);
    if ((sf==of)) goto L_962cab;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_962cab;
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x962c70u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // operator_new
    esp = (u32)(esp + 0x4u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    edi = eax;
    if ((zf||sf!=of)) goto L_962c92;
    edx = e.sr32(esp + 0x54u);
    edx = (u32)(edx - edi);
    ecx = esi;
L_962c81:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_962c8a;
    ebx = e.r32(edx + eax);
    e.w32(eax, ebx);
L_962c8a:;
    eax = (u32)(eax + 0x4u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) { e.tick(); goto L_962c81; }
L_962c92:;
    edx = e.sr32(esp + 0x54u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x962c9cu); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x54u, edi);
    e.sw32(esp + 0x5cu, 0x1u);
L_962cab:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf==of)) goto L_962cd4;
    eax = e.sr32(esp + 0x54u);
    ecx = esi;
    eax = eax + esi * 4;
    { u32 A = ecx; u32 R = (u32)(0u - A); ecx = R; }
    ebx = ebx;
L_962cc0:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_962cca;
    e.w32(eax, 0x0u);
L_962cca:;
    eax = (u32)(eax + 0x4u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) { e.tick(); goto L_962cc0; }
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
L_962cd4:;
    if ((zf||sf!=of)) goto L_962cdd;
L_962cd6:;
    esi = (u32)(esi - 0x1u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((!zf&&sf==of)) { e.tick(); goto L_962cd6; }
L_962cdd:;
    ecx = e.sr32(esp + 0x54u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x5cu, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x962cefu); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    ecx = e.sr32(esp + 0x54u);
    esp = (u32)(esp + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24cu, 0x7au);
    if (zf) goto L_962d19;
    eax = e.sr32(esp + 0x4cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x962d12u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x962d19u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_962d19:;
    edx = esp + 0xb8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xf0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xacu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x962d35u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    ecx = esp + 0xecu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa8u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x962d49u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_962ab0; }
L_962d51:;
    ecx = esp + 0xb8u;
    e.sw8(esp + 0x24cu, 0x79u);
    { e.retslot(esp - 4, 0x962d65u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xecu;
    e.sw8(esp + 0x24cu, 0x78u);
    { e.retslot(esp - 4, 0x962d79u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xa4u;
    e.sw8(esp + 0x24cu, 0x69u);
    { e.retslot(esp - 4, 0x962d8du); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    goto L_962d99;
L_962d8f:;
    e.w32(edi + 0xbcu, 0x0u);
L_962d99:;
    esi = e.sr32(ebp + 0x8u);
    ecx = esp + 0xd8u;
    e.sw8(esp + 0x24cu, 0x36u);
    { e.retslot(esp - 4, 0x962db0u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd0aa7cu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x962dc1u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ebx = 0x7fu;
    ecx = eax;
    e.sw8(esp + 0x24cu, (u8)ebx);
    { e.retslot(esp - 4, 0x962dd4u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_962ddc;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    goto L_962e0a;
L_962ddc:;
    { u32 V = 0xd0aa7cu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x80u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x962df0u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x24cu, 0x80u);
    e.sw32(esp + 0xd4u, 0x1u);
    { e.retslot(esp - 4, 0x962e0au); CallRet r = e.call(0xb66250u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetBoolean
L_962e0a:;
    { u8 A = e.sr8(esp + 0xd4u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x34u);
    e.w8(edi + 0xd0u, (u8)eax);
    e.sw32(esp + 0x24cu, ebx);
    if (zf) goto L_962e2e;
    ecx = esp + 0x7cu;
    { e.retslot(esp - 4, 0x962e2eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_962e2e:;
    ecx = esp + 0x10u;
    e.sw8(esp + 0x24cu, 0x36u);
    { e.retslot(esp - 4, 0x962e3fu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd09a68u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1c4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x962e53u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x1c0u;
    e.sw8(esp + 0x24cu, 0x81u);
    { e.retslot(esp - 4, 0x962e67u); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_963171;
    ecx = esp + 0xecu;
    { e.retslot(esp - 4, 0x962e7bu); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x68u;
    e.sw8(esp + 0x24cu, 0x82u);
    { e.retslot(esp - 4, 0x962e8cu); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    edx = esp + 0x68u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xf0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1c8u;
    e.sw8(esp + 0x254u, 0x83u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x962eadu); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    ecx = esp + 0xecu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1c4u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x962ec1u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_96314c;
    edi = (u32)(edi + 0x110u);
    e.sw32(esp + 0xd4u, edi);
    goto L_962ee0;
L_962ee0:;
    ecx = esp + 0xecu;
    { e.retslot(esp - 4, 0x962eecu); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    edi = e.sr32(esp + 0xd4u);
    esi = eax;
    eax = e.r32(edi + 0x4u);
    ebx = 0u;
    esi = (u32)(esi - 0x1u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_962f1b;
    ecx = e.r32(edi + 0x8u);
    ecx = (u32)(ecx - eax);
    eax = 0x66666667u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 3); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) goto L_962f44;
L_962f1b:;
    x0 = X{{0u, 0u, 0u, 0u}};
    esp = (u32)(esp - 0x14u);
    eax = esp;
    e.w32(eax, x0.u[0]);
    e.w32(eax + 0x4u, x0.u[0]);
    edx = esi + 0x1u;
    e.sw32(esp + 0x60u, esp);
    e.w32(eax + 0x8u, ebx);
    e.w32(eax + 0xcu, ebx);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.w32(eax + 0x10u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x962f44u); CallRet r = e.call(0x95d850u, ecx, A, 6, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 24; }   // 
L_962f44:;
    eax = e.r32(edi + 0x4u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_962f65;
    ecx = e.r32(edi + 0x8u);
    ecx = (u32)(ecx - eax);
    eax = 0x66666667u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 3); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_962f6a;
L_962f65:;
    { e.retslot(esp - 4, 0x962f6au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_962f6a:;
    ecx = edi;
    edx = e.r32(ecx + 0x4u);
    eax = esi + esi * 4;
    esi = edx + eax * 4;
    { u32 V = 0xd1aaa4u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x80u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x70u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x962f8bu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    s0 = ld(e.rf(0xcf87c8u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.swf(esp, st32(s0));
    e.sw8(esp + 0x250u, 0x84u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x962fa4u); CallRet r = e.call(0xb66330u, ecx, A, 1, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_LuaReference_GetFloatOrDefault
    e.wf(esi, st32(s0));
    ecx = esp + 0x7cu;
    e.sw8(esp + 0x24cu, 0x83u);
    { e.retslot(esp - 4, 0x962fb7u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd1aa94u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x80u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x70u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x962fcdu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    s0 = ld(e.rf(0xce380cu));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.swf(esp, st32(s0));
    e.sw8(esp + 0x250u, 0x85u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x962fe6u); CallRet r = e.call(0xb66330u, ecx, A, 1, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_LuaReference_GetFloatOrDefault
    e.wf(esi + 0x4u, st32(s0));
    ecx = esp + 0x7cu;
    e.sw8(esp + 0x24cu, 0x83u);
    { e.retslot(esp - 4, 0x962ffau); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd1aa84u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x80u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x70u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x963010u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xd0u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x254u, 0x86u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x96302cu); CallRet r = e.call(0xb685c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ConstructStringOrDefault
    edi = eax;
    ebx = esi + 0x8u;
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24cu, 0x87u);
    if (zf) goto L_963061;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x963049u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_963061;
    eax = e.r32(ebx);
    edx = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(ebx + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x96305eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_963061:;
    ecx = e.sr32(esp + 0xd0u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24cu, 0x86u);
    if (zf) goto L_96308e;
    eax = e.sr32(esp + 0xccu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x963087u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x96308eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_96308e:;
    ecx = esp + 0x7cu;
    e.sw8(esp + 0x24cu, 0x83u);
    { e.retslot(esp - 4, 0x96309fu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9630adu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x2cu);
    if (!zf) goto L_9630c0;
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    goto L_9630db;
L_9630c0:;
    { u32 A = e.sr32(esp + 0x28u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9630ce;
    eax = 0x1u;
    goto L_9630db;
L_9630ce:;
    ecx = e.r32(ebx + 0x4u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9630d8u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
L_9630db:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x27u, (!zf) ? 1 : 0);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9630fd;
    eax = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9630f6u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9630fdu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_9630fd:;
    { u8 A = e.sr8(esp + 0x27u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_963117;
    ecx = e.r32(0xf8d394u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x64u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x963114u); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    e.w32(esi + 0x10u, eax);
L_963117:;
    ecx = esp + 0x68u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xf0u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1c8u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x963130u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    eax = esp + 0xecu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1c4u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x963144u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_962ee0; }
L_96314c:;
    ecx = esp + 0x68u;
    e.sw8(esp + 0x24cu, 0x82u);
    { e.retslot(esp - 4, 0x96315du); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xecu;
    e.sw8(esp + 0x24cu, 0x81u);
    { e.retslot(esp - 4, 0x963171u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_963171:;
    ecx = esp + 0x1c0u;
    e.sw8(esp + 0x24cu, 0x36u);
    { e.retslot(esp - 4, 0x963185u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x1acu;
    e.sw8(esp + 0x24cu, 0x14u);
    { e.retslot(esp - 4, 0x963199u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = e.sr32(esp + 0x104u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24cu, 0xfu);
    if (zf) goto L_9631c6;
    ecx = e.sr32(esp + 0x100u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9631bfu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9631c6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_9631c6:;
    ecx = e.sr32(esp + 0x10cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24cu, 0x8u);
    if (zf) goto L_9631f3;
    eax = e.sr32(esp + 0x108u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9631ecu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9631f3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_9631f3:;
    ecx = esp + 0x1d4u;
    e.sw8(esp + 0x24cu, 0x0u);
    { e.retslot(esp - 4, 0x963207u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x204u;
    e.sw32(esp + 0x24cu, 0xffffffffu);
    { e.retslot(esp - 4, 0x96321eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x244u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x964020 BSP_VehicleClass_CreateFromLuaType_Unreferenced: 496 lenh exe, ret 0x0
template <int PC, class E> CallRet l_964020(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcaa040u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x74u);
    ecx = e.r32(0xe188a8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x58u;
    ecx = (u32)(ecx + 0x1a0cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x964058u); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xce5880u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    ecx = eax;
    e.sw32(esp + 0x94u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x964072u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x58u;
    e.sw8(esp + 0x8cu, 0x2u);
    { e.retslot(esp - 4, 0x964083u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0x96408cu); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x30u;
    e.sw8(esp + 0x8cu, 0x3u);
    { e.retslot(esp - 4, 0x96409du); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    edx = esp + 0x30u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    e.sw8(esp + 0x94u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9640b8u); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9640c6u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9646d9;
    edi = edi;
L_9640d0:;
    { u32 V = 0xce4780u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x70u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9640e3u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x8cu, 0x5u);
    { e.retslot(esp - 4, 0x9640f2u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    esi = eax;
    e.sw32(esp + 0x14u, ebx);
    e.sw32(esp + 0x18u, ebx);
    edx = eax + 0x1u;
L_964100:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_964100; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x964117u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x18u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_964131;
    eax = e.sr32(esp + 0x14u);
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x96412eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_964131:;
    ecx = esp + 0x6cu;
    e.sw8(esp + 0x8cu, 0x7u);
    { e.retslot(esp - 4, 0x964142u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9642c5;
    { u32 V = 0xceb7d4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x964155u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u8 A = (u8)eax, B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9641ac;
    { u32 V = 0x808u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x96416bu); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // operator_new
    { u32 V = 0x808u; esp -= 4; e.sw32(esp, V); }
    esi = eax;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x964179u); CallRet r = e.call(0xbf79f0u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memset
    esp = (u32)(esp + 0x10u);
    e.sw32(esp + 0x10u, esi);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x8u);
    if (zf) goto L_9641a5;
    ecx = esi;
    { e.retslot(esp - 4, 0x964193u); CallRet r = e.call(0x963380u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ShipClass_ConstructBase
    e.w32(esi, 0xd1acf8u);
    e.w32(esi + 0x6cu, 0xd1acf4u);
    goto L_964622;
L_9641a5:;
    esi = 0u;
    goto L_964622;
L_9641ac:;
    { u32 V = 0xceb7e8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9641b7u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u8 A = (u8)eax, B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_964207;
    { u32 V = 0x80cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9641cdu); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // operator_new
    { u32 V = 0x80cu; esp -= 4; e.sw32(esp, V); }
    esi = eax;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x9641dbu); CallRet r = e.call(0xbf79f0u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memset
    esp = (u32)(esp + 0x10u);
    e.sw32(esp + 0x10u, esi);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x9u);
    if (zf) { e.tick(); goto L_9641a5; }
    ecx = esi;
    { e.retslot(esp - 4, 0x9641f5u); CallRet r = e.call(0x963380u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ShipClass_ConstructBase
    e.w32(esi, 0xd1ad38u);
    e.w32(esi + 0x6cu, 0xd1ad34u);
    goto L_964622;
L_964207:;
    { u32 V = 0xceb7e0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x964212u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u8 A = (u8)eax, B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_964266;
    { u32 V = 0x80cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x964228u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // operator_new
    { u32 V = 0x80cu; esp -= 4; e.sw32(esp, V); }
    esi = eax;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x964236u); CallRet r = e.call(0xbf79f0u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memset
    esp = (u32)(esp + 0x10u);
    e.sw32(esp + 0x10u, esi);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0xau);
    if (zf) { e.tick(); goto L_9641a5; }
    ecx = esi;
    { e.retslot(esp - 4, 0x964254u); CallRet r = e.call(0x963380u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ShipClass_ConstructBase
    e.w32(esi, 0xd1adbcu);
    e.w32(esi + 0x6cu, 0xd1adb8u);
    goto L_964622;
L_964266:;
    { u32 V = 0xceb7f0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x964271u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u8 A = (u8)eax, B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9642c5;
    { u32 V = 0x80cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x964287u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // operator_new
    { u32 V = 0x80cu; esp -= 4; e.sw32(esp, V); }
    esi = eax;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x964295u); CallRet r = e.call(0xbf79f0u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memset
    esp = (u32)(esp + 0x10u);
    e.sw32(esp + 0x10u, esi);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0xbu);
    if (zf) { e.tick(); goto L_9641a5; }
    ecx = esi;
    { e.retslot(esp - 4, 0x9642b3u); CallRet r = e.call(0x963380u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ShipClass_ConstructBase
    e.w32(esi, 0xd1adf8u);
    e.w32(esi + 0x6cu, 0xd1adf4u);
    goto L_964622;
L_9642c5:;
    { u32 V = 0xceb7b0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9642d3u); CallRet r = e.call(0x425850u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_EqualsCStringInsensitive
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_964312;
    { u32 V = 0x840u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9642e1u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // operator_new
    { u32 V = 0x840u; esp -= 4; e.sw32(esp, V); }
    esi = eax;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x9642efu); CallRet r = e.call(0xbf79f0u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memset
    esp = (u32)(esp + 0x10u);
    e.sw32(esp + 0x10u, esi);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0xcu);
    if (zf) goto L_96461e;
    ecx = esi;
    { e.retslot(esp - 4, 0x96430du); CallRet r = e.call(0x963db0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_VehicleClass_ConstructSubmarine
    goto L_964620;
L_964312:;
    { u32 V = 0xceb7c8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x964320u); CallRet r = e.call(0x425850u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_EqualsCStringInsensitive
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_96435f;
    { u32 V = 0x814u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x96432eu); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // operator_new
    { u32 V = 0x814u; esp -= 4; e.sw32(esp, V); }
    esi = eax;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x96433cu); CallRet r = e.call(0xbf79f0u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memset
    esp = (u32)(esp + 0x10u);
    e.sw32(esp + 0x10u, esi);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0xdu);
    if (zf) goto L_96461e;
    ecx = esi;
    { e.retslot(esp - 4, 0x96435au); CallRet r = e.call(0x963e40u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_VehicleClass_ConstructTorpedoBoat
    goto L_964620;
L_96435f:;
    { u32 V = 0xceb7fcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x96436du); CallRet r = e.call(0x425850u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_EqualsCStringInsensitive
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_96439b;
    ecx = 0x870u;
    { e.retslot(esp - 4, 0x96437bu); CallRet r = e.call(0x470b80u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_Memory_AllocZeroed
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0xeu);
    if (zf) goto L_96461e;
    ecx = eax;
    { e.retslot(esp - 4, 0x964396u); CallRet r = e.call(0x963ec0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_VehicleClass_ConstructMotherShip
    goto L_964620;
L_96439b:;
    { u32 V = 0xcff62cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9643a9u); CallRet r = e.call(0x425850u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_EqualsCStringInsensitive
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9643d7;
    ecx = 0x60cu;
    { e.retslot(esp - 4, 0x9643b7u); CallRet r = e.call(0x470b80u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_Memory_AllocZeroed
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0xfu);
    if (zf) goto L_96461e;
    ecx = eax;
    { e.retslot(esp - 4, 0x9643d2u); CallRet r = e.call(0x951aa0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_VehicleClass_ConstructReconPlane
    goto L_964620;
L_9643d7:;
    { u32 V = 0xcebbe8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9643e5u); CallRet r = e.call(0x425850u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_EqualsCStringInsensitive
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_964413;
    ecx = 0x60cu;
    { e.retslot(esp - 4, 0x9643f3u); CallRet r = e.call(0x470b80u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_Memory_AllocZeroed
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x10u);
    if (zf) goto L_96461e;
    ecx = eax;
    { e.retslot(esp - 4, 0x96440eu); CallRet r = e.call(0x951af0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_VehicleClass_ConstructFighter
    goto L_964620;
L_964413:;
    { u32 V = 0xcff620u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x964421u); CallRet r = e.call(0x425850u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_EqualsCStringInsensitive
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_96444f;
    ecx = 0x60cu;
    { e.retslot(esp - 4, 0x96442fu); CallRet r = e.call(0x470b80u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_Memory_AllocZeroed
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x11u);
    if (zf) goto L_96461e;
    ecx = eax;
    { e.retslot(esp - 4, 0x96444au); CallRet r = e.call(0x951b40u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_VehicleClass_ConstructDiveBomber
    goto L_964620;
L_96444f:;
    { u32 V = 0xcff610u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x96445du); CallRet r = e.call(0x425850u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_EqualsCStringInsensitive
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_96448b;
    ecx = 0x60cu;
    { e.retslot(esp - 4, 0x96446bu); CallRet r = e.call(0x470b80u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_Memory_AllocZeroed
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x12u);
    if (zf) goto L_96461e;
    ecx = eax;
    { e.retslot(esp - 4, 0x964486u); CallRet r = e.call(0x951c20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_VehicleClass_ConstructTorpedoBomber
    goto L_964620;
L_96448b:;
    { u32 V = 0xcfa714u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x964499u); CallRet r = e.call(0x425850u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_EqualsCStringInsensitive
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9644c7;
    ecx = 0x60cu;
    { e.retslot(esp - 4, 0x9644a7u); CallRet r = e.call(0x470b80u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_Memory_AllocZeroed
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x13u);
    if (zf) goto L_96461e;
    ecx = eax;
    { e.retslot(esp - 4, 0x9644c2u); CallRet r = e.call(0x951d00u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_VehicleClass_ConstructKamikaze
    goto L_964620;
L_9644c7:;
    { u32 V = 0xcff608u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9644d5u); CallRet r = e.call(0x425850u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_EqualsCStringInsensitive
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_964503;
    ecx = 0x60cu;
    { e.retslot(esp - 4, 0x9644e3u); CallRet r = e.call(0x470b80u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_Memory_AllocZeroed
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x14u);
    if (zf) goto L_96461e;
    ecx = eax;
    { e.retslot(esp - 4, 0x9644feu); CallRet r = e.call(0x951de0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_VehicleClass_ConstructLevelBomber
    goto L_964620;
L_964503:;
    { u32 V = 0xce5738u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x964511u); CallRet r = e.call(0x425850u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_EqualsCStringInsensitive
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_96453f;
    ecx = 0x140u;
    { e.retslot(esp - 4, 0x96451fu); CallRet r = e.call(0x470b80u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_Memory_AllocZeroed
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x15u);
    if (zf) goto L_96461e;
    ecx = eax;
    { e.retslot(esp - 4, 0x96453au); CallRet r = e.call(0x95fee0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_VehicleClass_ConstructAirField
    goto L_964620;
L_96453f:;
    { u32 V = 0xce56e8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x96454du); CallRet r = e.call(0x425850u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_EqualsCStringInsensitive
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_96457b;
    ecx = 0x138u;
    { e.retslot(esp - 4, 0x96455bu); CallRet r = e.call(0x470b80u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_Memory_AllocZeroed
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x16u);
    if (zf) goto L_96461e;
    ecx = eax;
    { e.retslot(esp - 4, 0x964576u); CallRet r = e.call(0x95ff50u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_VehicleClass_ConstructShipyard
    goto L_964620;
L_96457b:;
    { u32 V = 0xce5858u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x964589u); CallRet r = e.call(0x425850u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_EqualsCStringInsensitive
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9645b0;
    ecx = 0x150u;
    { e.retslot(esp - 4, 0x964597u); CallRet r = e.call(0x470b80u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_Memory_AllocZeroed
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x17u);
    if (zf) goto L_96461e;
    ecx = eax;
    { e.retslot(esp - 4, 0x9645aeu); CallRet r = e.call(0x95ffc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_VehicleClass_ConstructLandVehicle
    goto L_964620;
L_9645b0:;
    { u32 V = 0xce5864u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9645beu); CallRet r = e.call(0x425850u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_EqualsCStringInsensitive
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9645e5;
    ecx = 0x180u;
    { e.retslot(esp - 4, 0x9645ccu); CallRet r = e.call(0x470b80u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_Memory_AllocZeroed
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x18u);
    if (zf) goto L_96461e;
    ecx = eax;
    { e.retslot(esp - 4, 0x9645e3u); CallRet r = e.call(0x749180u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_VehicleClass_ConstructLandFort
    goto L_964620;
L_9645e5:;
    { u32 V = 0xce5870u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9645f3u); CallRet r = e.call(0x425850u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_EqualsCStringInsensitive
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_964727;
    ecx = 0x1acu;
    { e.retslot(esp - 4, 0x964605u); CallRet r = e.call(0x470b80u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_Memory_AllocZeroed
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x19u);
    if (zf) goto L_96461e;
    ecx = eax;
    { e.retslot(esp - 4, 0x96461cu); CallRet r = e.call(0x951e30u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_VehicleClass_ConstructCommandBuilding
    goto L_964620;
L_96461e:;
    eax = 0u;
L_964620:;
    esi = eax;
L_964622:;
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x8cu, 0x7u);
    { e.retslot(esp - 4, 0x964633u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    edx = e.r32(esi);
    edx = e.r32(edx + 0x8u);
    e.w32(esi + 0x70u, eax);
    eax = esp + 0x30u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x964644u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { e.retslot(esp - 4, 0x964649u); CallRet r = e.call(0x437f50u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_VehicleClassRegistry_GetSingleton
    edi = e.r32(esi + 0x70u);
    { u32 A = edi, B = (u32)(e.r32(eax + 0x8u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    ebp = eax + 0x4u;
    if ((sf!=of)) goto L_96465f;
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x96465fu); CallRet r = e.call(0x437bd0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_VehicleClassRegistry_ResizeCache
L_96465f:;
    ecx = e.sr32(ebp);
    ebp = e.r32(ecx + edi * 4);
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = ecx + edi * 4;
    if (zf) goto L_964685;
    edx = ebp + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x964676u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_964683;
    eax = e.sr32(ebp);
    edx = e.r32(eax);
    ecx = ebp;
    { e.retslot(esp - 4, 0x964683u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_964683:;
    e.w32(edi, ebx);
L_964685:;
    { u32 A = e.sr32(esp + 0x18u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(edi, esi);
    e.sw8(esp + 0x8cu, 0x4u);
    if (zf) goto L_9646b0;
    eax = e.sr32(esp + 0x14u);
    eax = (u32)(eax + 0x1u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.sr32(esp + 0x20u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9646a9u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9646b0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_9646b0:;
    ecx = esp + 0x30u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9646c3u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9646d1u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_9640d0; }
L_9646d9:;
    ecx = esp + 0x30u;
    e.sw8(esp + 0x8cu, 0x3u);
    { e.retslot(esp - 4, 0x9646eau); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x8cu, 0x2u);
    { e.retslot(esp - 4, 0x9646fbu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x44u;
    e.sw32(esp + 0x8cu, 0xffffffffu);
    { e.retslot(esp - 4, 0x96470fu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    ecx = e.sr32(esp + 0x84u);
    e.fs_w32(0u, ecx);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_964727:;
    ecx = esp + 0x14u;
    e.sw8(esp + 0x8cu, 0x4u);
    { e.retslot(esp - 4, 0x964738u); CallRet r = e.call(0x41dd20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_NativeString_DestroyStorage
    ecx = esp + 0x30u;
    e.sw8(esp + 0x8cu, 0x3u);
    { e.retslot(esp - 4, 0x964749u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x8cu, 0x2u);
    { e.retslot(esp - 4, 0x96475au); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x44u;
    e.sw32(esp + 0x8cu, 0xffffffffu);
    { e.retslot(esp - 4, 0x96476eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x84u);
    edi = e.sr32(esp); esp += 4;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    e.fs_w32(0u, ecx);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x968940 BSP_FireSubscription_Matches: 48 lenh exe, ret 0x4
template <int PC, class E> CallRet l_968940(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x8u);
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    if (zf) goto L_968959;
    ecx = e.r32(esi + 0x8u);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); zf = R == 0; ecx = R; }
    if (!zf) goto L_96895e;
L_968959:;
    { e.retslot(esp - 4, 0x96895eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_96895e:;
    eax = e.r32(esi + 0x4u);
    edx = e.r32(edi + 0xcu);
    eax = e.r32(eax);
    edx = e.r32(edx);
    ecx = edi + 0xcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x96896eu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9689ad;
    ecx = e.r32(esi + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_968986;
    eax = e.r32(esi + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) goto L_96898b;
L_968986:;
    { e.retslot(esp - 4, 0x96898bu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_96898b:;
    esi = e.r32(esi + 0x4u);
    eax = e.r32(edi + 0x1cu);
    edx = e.r32(esi + 0x4u);
    eax = e.r32(eax);
    ecx = edi + 0x1cu;
    esi = (u32)(esi + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x96899fu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9689ad;
    edi = e.sr32(esp); esp += 4;
    eax = 0x1u;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_9689ad:;
    edi = e.sr32(esp); esp += 4;
    eax = 0u;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x968e00 BSP_GenerateSubscription_Matches: 48 lenh exe, ret 0x4
template <int PC, class E> CallRet l_968e00(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x8u);
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    if (zf) goto L_968e19;
    ecx = e.r32(esi + 0x8u);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); zf = R == 0; ecx = R; }
    if (!zf) goto L_968e1e;
L_968e19:;
    { e.retslot(esp - 4, 0x968e1eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_968e1e:;
    eax = e.r32(esi + 0x4u);
    edx = e.r32(edi + 0xcu);
    eax = e.r32(eax);
    edx = e.r32(edx);
    ecx = edi + 0xcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x968e2eu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_968e6d;
    ecx = e.r32(esi + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_968e46;
    eax = e.r32(esi + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) goto L_968e4b;
L_968e46:;
    { e.retslot(esp - 4, 0x968e4bu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_968e4b:;
    esi = e.r32(esi + 0x4u);
    eax = e.r32(edi + 0x1cu);
    edx = e.r32(esi + 0x4u);
    eax = e.r32(eax);
    ecx = edi + 0x1cu;
    esi = (u32)(esi + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x968e5fu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_968e6d;
    edi = e.sr32(esp); esp += 4;
    eax = 0x1u;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_968e6d:;
    edi = e.sr32(esp); esp += 4;
    eax = 0u;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x968ff0 BSP_EntityKilledSubscription_Matches: 48 lenh exe, ret 0x4
template <int PC, class E> CallRet l_968ff0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x8u);
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    if (zf) goto L_969009;
    ecx = e.r32(esi + 0x8u);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); zf = R == 0; ecx = R; }
    if (!zf) goto L_96900e;
L_969009:;
    { e.retslot(esp - 4, 0x96900eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_96900e:;
    eax = e.r32(esi + 0x4u);
    edx = e.r32(edi + 0xcu);
    eax = e.r32(eax);
    edx = e.r32(edx);
    ecx = edi + 0xcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x96901eu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_96905d;
    ecx = e.r32(esi + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_969036;
    eax = e.r32(esi + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) goto L_96903b;
L_969036:;
    { e.retslot(esp - 4, 0x96903bu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_96903b:;
    esi = e.r32(esi + 0x4u);
    eax = e.r32(edi + 0x1cu);
    edx = e.r32(esi + 0x4u);
    eax = e.r32(eax);
    ecx = edi + 0x1cu;
    esi = (u32)(esi + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x96904fu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_96905d;
    edi = e.sr32(esp); esp += 4;
    eax = 0x1u;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_96905d:;
    edi = e.sr32(esp); esp += 4;
    eax = 0u;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x9690b0 BSP_HpEventSubscription_Matches: 48 lenh exe, ret 0x4
template <int PC, class E> CallRet l_9690b0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x8u);
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    if (zf) goto L_9690c9;
    ecx = e.r32(esi + 0x8u);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); zf = R == 0; ecx = R; }
    if (!zf) goto L_9690ce;
L_9690c9:;
    { e.retslot(esp - 4, 0x9690ceu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_9690ce:;
    eax = e.r32(esi + 0x4u);
    edx = e.r32(edi + 0xcu);
    eax = e.r32(eax);
    edx = e.r32(edx);
    ecx = edi + 0xcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9690deu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_96911d;
    ecx = e.r32(esi + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9690f6;
    eax = e.r32(esi + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) goto L_9690fb;
L_9690f6:;
    { e.retslot(esp - 4, 0x9690fbu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_9690fb:;
    esi = e.r32(esi + 0x4u);
    eax = e.r32(edi + 0x1cu);
    edx = e.r32(esi + 0x4u);
    eax = e.r32(eax);
    ecx = edi + 0x1cu;
    esi = (u32)(esi + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x96910fu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_96911d;
    edi = e.sr32(esp); esp += 4;
    eax = 0x1u;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_96911d:;
    edi = e.sr32(esp); esp += 4;
    eax = 0u;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x971130 BSP_MusicOverSubscription_Load: 27 lenh exe, ret 0x4
template <int PC, class E> CallRet l_971130(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0xcu);
    esi = ecx;
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    ecx = esi + 0x4u;
    e.w32(eax + 0x4u, ecx);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xce49c0u);
    edx = e.r32(edi);
    eax = e.r32(edx + 0x10u);
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x971164u); CallRet r = e.call(eax, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    esp = (u32)(esp - 0x8u);
    eax = esp;
    edx = esi + 0xcu;
    ecx = edi;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xd1b128u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x971180u); CallRet r = e.call(0x970ff0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ArchiveReader_LoadStringSet
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x9728a0 BSP_LeakSubscription_Load: 34 lenh exe, ret 0x4
template <int PC, class E> CallRet l_9728a0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0xcu);
    esi = ecx;
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    ecx = esi + 0x4u;
    e.w32(eax + 0x4u, ecx);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xce49c0u);
    edx = e.r32(edi);
    eax = e.r32(edx + 0x10u);
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x9728d4u); CallRet r = e.call(eax, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    esp = (u32)(esp - 0x8u);
    eax = esp;
    edx = esi + 0xcu;
    ecx = edi;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xce5818u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9728f0u); CallRet r = e.call(0x9721c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ArchiveReader_LoadEntitySet
    esp = (u32)(esp - 0x8u);
    eax = esp;
    edx = esi + 0x1cu;
    ecx = edi;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xcf7b2cu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x97290cu); CallRet r = e.call(0x96aad0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Subscription_LoadMinMax
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x972920 BSP_FireSubscription_Load: 34 lenh exe, ret 0x4
template <int PC, class E> CallRet l_972920(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0xcu);
    esi = ecx;
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    ecx = esi + 0x4u;
    e.w32(eax + 0x4u, ecx);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xce49c0u);
    edx = e.r32(edi);
    eax = e.r32(edx + 0x10u);
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x972954u); CallRet r = e.call(eax, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    esp = (u32)(esp - 0x8u);
    eax = esp;
    edx = esi + 0xcu;
    ecx = edi;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xce5818u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x972970u); CallRet r = e.call(0x9721c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ArchiveReader_LoadEntitySet
    esp = (u32)(esp - 0x8u);
    eax = esp;
    edx = esi + 0x1cu;
    ecx = edi;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xcf7b2cu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x97298cu); CallRet r = e.call(0x96aad0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Subscription_LoadMinMax
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x972fe0 BSP_HpEventSubscription_Load: 47 lenh exe, ret 0x4
template <int PC, class E> CallRet l_972fe0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x8u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    ecx = edi + 0x4u;
    e.w32(eax + 0x4u, ecx);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xce49c0u);
    edx = e.r32(esi);
    eax = e.r32(edx + 0x10u);
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x973014u); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    esp = (u32)(esp - 0x8u);
    eax = esp;
    edx = edi + 0xcu;
    ecx = esi;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xce5818u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x973030u); CallRet r = e.call(0x9721c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ArchiveReader_LoadEntitySet
    esp = (u32)(esp - 0x8u);
    eax = esp;
    edx = edi + 0x1cu;
    ecx = esi;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xd1b210u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x97304cu); CallRet r = e.call(0x970ff0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ArchiveReader_LoadStringSet
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x2u);
    edi = (u32)(edi + 0x2cu);
    e.w32(eax + 0x4u, edi);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xd1b20cu);
    edx = e.r32(esi);
    eax = e.r32(edx + 0x10u);
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x973078u); CallRet r = e.call(eax, ecx, A, 6, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 24; }   // 
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x979140 BSP_SubscriptionSet_MatchesOrEmpty: 33 lenh exe, ret 0x4
template <int PC, class E> CallRet l_979140(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x8u);
    { u32 A = e.r32(ecx + 0xcu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_979187;
    eax = e.sr32(esp + 0xcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.r32(ecx + 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx + 0x4u;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x979166u); CallRet r = e.call(0x9790d0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    edi = eax;
    eax = e.r32(edi);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_979172;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_979177;
L_979172:;
    { e.retslot(esp - 4, 0x979177u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_979177:;
    { u32 A = e.r32(edi + 0x4u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    if (!zf) goto L_979187;
    eax = 0u;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_979187:;
    eax = 0x1u;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x97a330 BSP_ReconSubscription_Destruct: 104 lenh exe, ret 0x0
template <int PC, class E> CallRet l_97a330(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcab0a9u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0xcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    e.sw32(esp + 0xcu, edi);
    eax = e.r32(edi + 0x44u);
    ecx = e.r32(eax);
    esi = edi + 0x40u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x34u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x97a371u); CallRet r = e.call(0x971910u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // 
    eax = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x97a37au); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    ebx = 0u;
    e.w32(esi + 0x4u, ebx);
    e.w32(esi + 0x8u, ebx);
    eax = e.r32(edi + 0x34u);
    ecx = e.r32(eax);
    esp = (u32)(esp + 0x4u);
    esi = edi + 0x30u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0x34u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x97a3a2u); CallRet r = e.call(0x971910u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // 
    eax = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x97a3abu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    e.w32(esi + 0x4u, ebx);
    e.w32(esi + 0x8u, ebx);
    eax = e.r32(edi + 0x24u);
    ecx = e.r32(eax);
    esp = (u32)(esp + 0x4u);
    esi = edi + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0x34u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x97a3d1u); CallRet r = e.call(0x971910u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // 
    eax = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x97a3dau); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    e.w32(esi + 0x4u, ebx);
    e.w32(esi + 0x8u, ebx);
    eax = e.r32(edi + 0x14u);
    ecx = e.r32(eax);
    esp = (u32)(esp + 0x4u);
    esi = edi + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0x34u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x97a3ffu); CallRet r = e.call(0x971840u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // 
    eax = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x97a408u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    e.w32(esi + 0x4u, ebx);
    e.w32(esi + 0x8u, ebx);
    e.w32(edi, 0xd1af88u);
    eax = e.r32(edi + 0x8u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0xffffffffu);
    if (zf) goto L_97a43c;
    edi = e.r32(edi + 0x4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = (u32)(edi + 0x1u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x97a435u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x97a43cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_97a43c:;
    ecx = e.sr32(esp + 0x18u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x97b140 BSP_StockSubscription_Destruct: 86 lenh exe, ret 0x0
template <int PC, class E> CallRet l_97b140(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcab36eu; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0xcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    e.sw32(esp + 0xcu, edi);
    eax = e.r32(edi + 0x34u);
    ecx = e.r32(eax);
    esi = edi + 0x30u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x34u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x97b181u); CallRet r = e.call(0x971910u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // 
    eax = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x97b18au); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    ebx = 0u;
    e.w32(esi + 0x4u, ebx);
    e.w32(esi + 0x8u, ebx);
    eax = e.r32(edi + 0x24u);
    ecx = e.r32(eax);
    esp = (u32)(esp + 0x4u);
    esi = edi + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0x34u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x97b1b2u); CallRet r = e.call(0x971910u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // 
    eax = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x97b1bbu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    e.w32(esi + 0x4u, ebx);
    e.w32(esi + 0x8u, ebx);
    eax = e.r32(edi + 0x14u);
    ecx = e.r32(eax);
    esp = (u32)(esp + 0x4u);
    esi = edi + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0x34u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x97b1e0u); CallRet r = e.call(0x971840u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // 
    eax = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x97b1e9u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    e.w32(esi + 0x4u, ebx);
    e.w32(esi + 0x8u, ebx);
    e.w32(edi, 0xd1af88u);
    eax = e.r32(edi + 0x8u);
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0xffffffffu);
    if (zf) goto L_97b21d;
    edi = e.r32(edi + 0x4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = (u32)(edi + 0x1u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x97b216u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x97b21du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_97b21d:;
    ecx = e.sr32(esp + 0x18u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x97c6d0 BSP_ZoneSubscription_Construct: 68 lenh exe, ret 0x0
template <int PC, class E> CallRet l_97c6d0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcab60eu; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ebp = 0u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x10u, esi);
    e.w32(esi + 0x4u, ebp);
    e.w32(esi + 0x8u, ebp);
    edi = esi + 0x10u;
    e.w32(esi, 0xd1b760u);
    ecx = edi;
    e.sw32(esp + 0x1cu, ebp);
    e.w32(esi + 0xcu, 0xd1b670u);
    { e.retslot(esp - 4, 0x97c713u); CallRet r = e.call(0x96ba00u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.w32(edi + 0x4u, eax);
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
    e.w8(eax + 0xfu, (u8)ebx);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebp);
    edi = esi + 0x20u;
    ecx = edi;
    e.sw8(esp + 0x1cu, (u8)ebx);
    e.w32(esi + 0x1cu, 0xd1b73cu);
    { e.retslot(esp - 4, 0x97c744u); CallRet r = e.call(0x4c26b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_RawTreeNode_Allocate18_004c26b0
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x15u, (u8)ebx);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebp);
    edi = esi + 0x30u;
    ecx = edi;
    e.sw8(esp + 0x1cu, 0x2u);
    e.w32(esi + 0x2cu, 0xd1b678u);
    { e.retslot(esp - 4, 0x97c774u); CallRet r = e.call(0x96baa0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ecx = e.sr32(esp + 0x14u);
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0xeu, (u8)ebx);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebp);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x97cb80 BSP_GuiSubscription_Destruct: 68 lenh exe, ret 0x0
template <int PC, class E> CallRet l_97cb80(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcab703u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0xcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    e.sw32(esp + 0xcu, edi);
    eax = e.r32(edi + 0x24u);
    ecx = e.r32(eax);
    esi = edi + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x34u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x97cbc1u); CallRet r = e.call(0x9719e0u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // 
    eax = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x97cbcau); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    ebx = 0u;
    e.w32(esi + 0x4u, ebx);
    e.w32(esi + 0x8u, ebx);
    eax = e.r32(edi + 0x14u);
    ecx = e.r32(eax);
    esp = (u32)(esp + 0x4u);
    esi = edi + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0x34u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x97cbf1u); CallRet r = e.call(0x4d1a50u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_RawStringTree_EraseRange_004d1a50
    eax = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x97cbfau); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    e.w32(esi + 0x4u, ebx);
    e.w32(esi + 0x8u, ebx);
    e.w32(edi, 0xd1af88u);
    eax = e.r32(edi + 0x8u);
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0xffffffffu);
    if (zf) goto L_97cc2e;
    edi = e.r32(edi + 0x4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = (u32)(edi + 0x1u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x97cc27u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x97cc2eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_97cc2e:;
    ecx = e.sr32(esp + 0x18u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x97ccf0 BSP_GenerateSubscription_Destruct: 68 lenh exe, ret 0x0
template <int PC, class E> CallRet l_97ccf0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcab743u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0xcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    e.sw32(esp + 0xcu, edi);
    eax = e.r32(edi + 0x24u);
    ecx = e.r32(eax);
    esi = edi + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x34u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x97cd31u); CallRet r = e.call(0x971910u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // 
    eax = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x97cd3au); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    ebx = 0u;
    e.w32(esi + 0x4u, ebx);
    e.w32(esi + 0x8u, ebx);
    eax = e.r32(edi + 0x14u);
    ecx = e.r32(eax);
    esp = (u32)(esp + 0x4u);
    esi = edi + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0x34u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x97cd61u); CallRet r = e.call(0x4d1a50u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_RawStringTree_EraseRange_004d1a50
    eax = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x97cd6au); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    e.w32(esi + 0x4u, ebx);
    e.w32(esi + 0x8u, ebx);
    e.w32(edi, 0xd1af88u);
    eax = e.r32(edi + 0x8u);
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0xffffffffu);
    if (zf) goto L_97cd9e;
    edi = e.r32(edi + 0x4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = (u32)(edi + 0x1u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x97cd97u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x97cd9eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_97cd9e:;
    ecx = e.sr32(esp + 0x18u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x97cfa0 BSP_MusicOverSubscription_Destruct: 47 lenh exe, ret 0x0
template <int PC, class E> CallRet l_97cfa0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcab7b8u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0xcu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    e.sw32(esp + 0x8u, edi);
    eax = e.r32(edi + 0x14u);
    ecx = e.r32(eax);
    esi = edi + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x30u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x97cfe0u); CallRet r = e.call(0x4d1a50u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_RawStringTree_EraseRange_004d1a50
    eax = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x97cfe9u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    e.w32(esi + 0x4u, 0x0u);
    e.w32(esi + 0x8u, 0x0u);
    e.w32(edi, 0xd1af88u);
    eax = e.r32(edi + 0x8u);
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1cu, 0xffffffffu);
    if (zf) goto L_97d025;
    edi = e.r32(edi + 0x4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = (u32)(edi + 0x1u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x97d01eu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x97d025u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_97d025:;
    ecx = e.sr32(esp + 0x14u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x97d040 BSP_ChatSubscription_Construct: 68 lenh exe, ret 0x0
template <int PC, class E> CallRet l_97d040(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcab7eeu; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ebp = 0u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x10u, esi);
    e.w32(esi + 0x4u, ebp);
    e.w32(esi + 0x8u, ebp);
    edi = esi + 0x10u;
    e.w32(esi, 0xd1b7c0u);
    ecx = edi;
    e.sw32(esp + 0x1cu, ebp);
    e.w32(esi + 0xcu, 0xd1b674u);
    { e.retslot(esp - 4, 0x97d083u); CallRet r = e.call(0x96ba50u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.w32(edi + 0x4u, eax);
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
    e.w8(eax + 0x11u, (u8)ebx);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebp);
    edi = esi + 0x20u;
    ecx = edi;
    e.sw8(esp + 0x1cu, (u8)ebx);
    e.w32(esi + 0x1cu, 0xd1b73cu);
    { e.retslot(esp - 4, 0x97d0b4u); CallRet r = e.call(0x4c26b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_RawTreeNode_Allocate18_004c26b0
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x15u, (u8)ebx);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebp);
    edi = esi + 0x30u;
    ecx = edi;
    e.sw8(esp + 0x1cu, 0x2u);
    e.w32(esi + 0x2cu, 0xd1b674u);
    { e.retslot(esp - 4, 0x97d0e4u); CallRet r = e.call(0x96ba50u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ecx = e.sr32(esp + 0x14u);
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x11u, (u8)ebx);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebp);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x97d120 BSP_ChatSubscription_Destruct: 86 lenh exe, ret 0x0
template <int PC, class E> CallRet l_97d120(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcab81eu; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0xcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    e.sw32(esp + 0xcu, edi);
    eax = e.r32(edi + 0x34u);
    ecx = e.r32(eax);
    esi = edi + 0x30u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x34u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x97d161u); CallRet r = e.call(0x971910u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // 
    eax = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x97d16au); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    ebx = 0u;
    e.w32(esi + 0x4u, ebx);
    e.w32(esi + 0x8u, ebx);
    eax = e.r32(edi + 0x24u);
    ecx = e.r32(eax);
    esp = (u32)(esp + 0x4u);
    esi = edi + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0x34u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x97d192u); CallRet r = e.call(0x4d1a50u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_RawStringTree_EraseRange_004d1a50
    eax = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x97d19bu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    e.w32(esi + 0x4u, ebx);
    e.w32(esi + 0x8u, ebx);
    eax = e.r32(edi + 0x14u);
    ecx = e.r32(eax);
    esp = (u32)(esp + 0x4u);
    esi = edi + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0x34u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x97d1c0u); CallRet r = e.call(0x971910u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // 
    eax = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x97d1c9u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    e.w32(esi + 0x4u, ebx);
    e.w32(esi + 0x8u, ebx);
    e.w32(edi, 0xd1af88u);
    eax = e.r32(edi + 0x8u);
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0xffffffffu);
    if (zf) goto L_97d1fd;
    edi = e.r32(edi + 0x4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = (u32)(edi + 0x1u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x97d1f6u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x97d1fdu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_97d1fd:;
    ecx = e.sr32(esp + 0x18u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x97d380 BSP_HpEventSubscription_Construct: 51 lenh exe, ret 0x0
template <int PC, class E> CallRet l_97d380(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcab883u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ebp = 0u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0xcu, esi);
    e.w32(esi + 0x4u, ebp);
    e.w32(esi + 0x8u, ebp);
    edi = esi + 0x10u;
    e.w32(esi, 0xd1b7e0u);
    ecx = edi;
    e.sw32(esp + 0x18u, ebp);
    e.w32(esi + 0xcu, 0xd1b670u);
    { e.retslot(esp - 4, 0x97d3c2u); CallRet r = e.call(0x96ba00u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0xfu, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebp);
    edi = esi + 0x20u;
    ecx = edi;
    e.sw8(esp + 0x18u, 0x1u);
    e.w32(esi + 0x1cu, 0xd1b73cu);
    { e.retslot(esp - 4, 0x97d3f3u); CallRet r = e.call(0x4c26b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_RawTreeNode_Allocate18_004c26b0
    ecx = e.sr32(esp + 0x10u);
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x15u, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebp);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xa13960 BSP_AiCommandMove_DescribeLua: 69 lenh exe, ret 0x4
template <int PC, class E> CallRet l_a13960(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb1c70u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x1cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi);
    edx = e.r32(eax + 0x4u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xa13983u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    eax = e.r32(eax * 4 + 0xe0e308u);
    edi = e.sr32(esp + 0x34u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd22a88u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa1399bu); CallRet r = e.call(0xb66790u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetCString
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    e.sw32(esp + 0x10u, 0x0u);
    e.sw32(esp + 0x14u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa139b8u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a139d6;
    ecx = e.sr32(esp + 0x8u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd22c78u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa139d3u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a139d6:;
    edx = esp + 0x8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x30u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa139eau); CallRet r = e.call(0xb67580u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_SetNewTable
    ecx = e.sr32(esp + 0xcu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, 0xffffffffu);
    if (zf) goto L_a13a11;
    eax = e.sr32(esp + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa13a0au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa13a11u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a13a11:;
    { u32 V = 0xd22c78u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa13a22u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    edx = esi + 0x8u;
    ecx = eax;
    e.sw32(esp + 0x2cu, 0x1u);
    { e.retslot(esp - 4, 0xa13a34u); CallRet r = e.call(0x88ba30u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_SetVector3Fields
    ecx = esp + 0x10u;
    e.sw32(esp + 0x2cu, 0xffffffffu);
    { e.retslot(esp - 4, 0xa13a45u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x24u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x28u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xa16ef0 BSP_AiGroup_CreateFromScript: 254 lenh exe, ret 0x0
template <int PC, class E> CallRet l_a16ef0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb1dabu; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x14u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = edx;
    esi = e.r32(edi + 0x4u);
    { u32 A = esi, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0xcu, ecx);
    if ((cf||zf)) goto L_a16f20;
    { e.retslot(esp - 4, 0xa16f1du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    { u32 A = esi, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
L_a16f20:;
    if (cf) goto L_a16f27;
    { e.retslot(esp - 4, 0xa16f27u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a16f27:;
    ecx = e.r32(esi);
    { e.retslot(esp - 4, 0xa16f2eu); CallRet r = e.call(0x9ffd20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_Unit_LossCountingSlot
    eax = e.r32(eax * 4 + 0xf8a89cu);
    esi = 0u;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x8u, eax);
    if (zf) goto L_a171ef;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x5660u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa16f4eu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    ebx = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x18u, ebx);
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x28u, esi);
    if (zf) goto L_a16f82;
    esi = e.r32(edi + 0x4u);
    { u32 A = esi, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_a16f6f;
    { e.retslot(esp - 4, 0xa16f6cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    { u32 A = esi, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
L_a16f6f:;
    if (cf) goto L_a16f76;
    { e.retslot(esp - 4, 0xa16f76u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a16f76:;
    eax = e.r32(esi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa16f80u); CallRet r = e.call(0xa2dfa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AiGroup_Construct
    esi = eax;
L_a16f82:;
    ebx = e.r32(edi + 0x4u);
    { u32 A = ebx, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x28u, 0xffffffffu);
    if ((cf||zf)) goto L_a16f97;
    { e.retslot(esp - 4, 0xa16f97u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a16f97:;
    { u32 A = ebx, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.sw32(esp + 0x1cu, ebx);
    if (cf) goto L_a16fa5;
    { e.retslot(esp - 4, 0xa16fa5u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a16fa5:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
L_a16fa6:;
    ebp = e.r32(edi + 0x8u);
    ebx = (u32)(ebx + 0x4u);
    { u32 A = e.r32(edi + 0x4u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_a16fb6;
    { e.retslot(esp - 4, 0xa16fb6u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a16fb6:;
    eax = edi;
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a16fc1;
    { e.retslot(esp - 4, 0xa16fc1u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a16fc1:;
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a16fe7;
    ebp = edi;
    { u32 A = ebx, B = (u32)(e.r32(ebp + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_a16fd1;
    { e.retslot(esp - 4, 0xa16fd1u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a16fd1:;
    ecx = e.r32(ebx);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa16fdbu); CallRet r = e.call(0xa2d8e0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AiGroup_AddEntity
    { u32 A = ebx, B = (u32)(e.r32(ebp + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_a16fa6; }
    { e.retslot(esp - 4, 0xa16fe5u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    e.tick(); goto L_a16fa6;
L_a16fe7:;
    ecx = e.r32(0xe188a8u);
    { e.retslot(esp - 4, 0xa16ff2u); CallRet r = e.call(0x4bca50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_Game_GetEffectiveGameMode
    { u32 A = eax, B = (u32)(0x4u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp); esp += 4;
    if (!zf) goto L_a17017;
    edx = e.sr32(esp + 0xcu);
    ecx = e.r32(edx + 0x10u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa17005u); CallRet r = e.call(0xa22750u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AiPlanner_ClaimGroup
    ebx = e.sr32(esp); esp += 4;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp + 0x14u);
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x20u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_a17017:;
    { u32 A = eax, B = (u32)(0x5u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a1703b;
    eax = e.sr32(esp + 0xcu);
    ecx = e.r32(eax + 0x14u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa17029u); CallRet r = e.call(0xa22750u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AiPlanner_ClaimGroup
    ebx = e.sr32(esp); esp += 4;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp + 0x14u);
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x20u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_a1703b:;
    { u32 A = eax, B = (u32)(0x6u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a1705f;
    ecx = e.sr32(esp + 0xcu);
    ecx = e.r32(ecx + 0x18u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa1704du); CallRet r = e.call(0xa22750u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AiPlanner_ClaimGroup
    ebx = e.sr32(esp); esp += 4;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp + 0x14u);
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x20u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_a1705f:;
    { u32 A = eax, B = (u32)(0x7u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a17083;
    edx = e.sr32(esp + 0xcu);
    ecx = e.r32(edx + 0x1cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa17071u); CallRet r = e.call(0xa22750u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AiPlanner_ClaimGroup
    ebx = e.sr32(esp); esp += 4;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp + 0x14u);
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x20u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_a17083:;
    ecx = esi;
    { e.retslot(esp - 4, 0xa1708au); CallRet r = e.call(0xa2be20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_AiGroup_IssueDefendPosition
    edi = e.sr32(esp + 0x10u);
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa1709eu); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    { u32 V = 0xd22ca8u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa170aau); CallRet r = e.call(0x425850u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_EqualsCStringInsensitive
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a170cb;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa170c4u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa170cbu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a170cb:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a1715e;
    ebx = e.sr32(esp + 0xcu);
    ecx = e.r32(ebx + 0xcu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa170e0u); CallRet r = e.call(0xa22750u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AiPlanner_ClaimGroup
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa170f3u); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    eax = e.r32(eax + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x28u, 0x1u);
    if (!zf) goto L_a17107;
    eax = 0xf8a9bcu;
L_a17107:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa1710du); CallRet r = e.call(0xbf8417u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    esp = (u32)(esp + 0x4u);
    ecx = eax;
    { e.retslot(esp - 4, 0xa17117u); CallRet r = e.call(0x521e30u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_EntityHandleTable_Resolve
    ecx = e.r32(ebx + 0xcu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa17121u); CallRet r = e.call(0xa1a720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AiPlanner_OrderCaptureGroup
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x28u, 0xffffffffu);
    if (zf) goto L_a171ee;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa17145u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa1714cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    ebx = e.sr32(esp); esp += 4;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp + 0x14u);
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x20u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_a1715e:;
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa1716eu); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    { u32 V = 0xd22c9cu; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa1717au); CallRet r = e.call(0x425850u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_EqualsCStringInsensitive
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a1719b;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa17194u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa1719bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a1719b:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a171ee;
    ebx = e.sr32(esp + 0xcu);
    ecx = e.r32(ebx);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa171abu); CallRet r = e.call(0xa22750u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AiPlanner_ClaimGroup
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa171beu); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    ecx = eax;
    e.sw32(esp + 0x28u, 0x2u);
    { e.retslot(esp - 4, 0xa171cdu); CallRet r = e.call(0x425bd0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_NativeString_ToLong
    ecx = eax;
    { e.retslot(esp - 4, 0xa171d4u); CallRet r = e.call(0x521e30u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_EntityHandleTable_Resolve
    ecx = e.r32(ebx);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa171ddu); CallRet r = e.call(0xa1a6d0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AiPlanner_OrderDefendGroup
    ecx = esp + 0x10u;
    e.sw32(esp + 0x28u, 0xffffffffu);
    { e.retslot(esp - 4, 0xa171eeu); CallRet r = e.call(0x41dd20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_NativeString_DestroyStorage
L_a171ee:;
    ebx = e.sr32(esp); esp += 4;
L_a171ef:;
    ecx = e.sr32(esp + 0x1cu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x20u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xa2eee0 BSP_AiGroup_FillLuaInfo: 586 lenh exe, ret 0x4
template <int PC, class E> CallRet l_a2eee0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb29b9u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x90u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    { u32 A = e.r32(edi + 0x5644u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, edi);
    if (zf) goto L_a2f6cd;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcfd760u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2ef1fu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = e.r32(edi + 0x5640u);
    esi = e.r32(eax);
    edi = (u32)(edi + 0x563cu);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xa4u, 0x0u);
    if (!zf) goto L_a2ef41;
    { e.retslot(esp - 4, 0xa2ef41u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2ef41:;
    ecx = e.r32(esi + 0x8u);
    eax = esp + 0x38u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2ef4eu); CallRet r = e.call(0x927b40u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_MissionEntity_LuaSelfObject
    esi = e.sr32(esp + 0xacu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0xacu, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2ef6au); CallRet r = e.call(0xb675d0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetObject
    ecx = esp + 0x38u;
    e.sw8(esp + 0xa4u, 0x0u);
    { e.retslot(esp - 4, 0xa2ef7bu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = e.sr32(esp + 0x18u);
    ebx = (u32)(ebx | 0xffffffffu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xa4u, ebx);
    if (zf) goto L_a2efa4;
    ecx = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2ef9du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2efa4u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a2efa4:;
    { u32 V = 0xd230ccu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2efb2u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0xa8u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2efc9u); CallRet r = e.call(0xb67580u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_SetNewTable
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xa4u, ebx);
    if (zf) goto L_a2efef;
    ecx = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2efe8u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2efefu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a2efef:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd230ccu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x68u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2f001u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    eax = e.r32(edi + 0x4u);
    eax = e.r32(eax);
    e.sw32(esp + 0xa8u, 0x3u);
    ebp = 0x1u;
    esi = eax;
L_a2f018:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = e.r32(edi + 0x4u);
    if (zf) goto L_a2f023;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2f028;
L_a2f023:;
    { e.retslot(esp - 4, 0xa2f028u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2f028:;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2f081;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2f035;
    { e.retslot(esp - 4, 0xa2f035u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2f035:;
    { u32 A = esi, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2f03f;
    { e.retslot(esp - 4, 0xa2f03fu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2f03f:;
    ecx = esp + 0x3cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x8u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2f04cu); CallRet r = e.call(0x927b40u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_MissionEntity_LuaSelfObject
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x6cu;
    e.sw8(esp + 0xb0u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2f05fu); CallRet r = e.call(0xb666c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetObjectAtIndex
    ecx = esp + 0x3cu;
    e.sw8(esp + 0xa8u, 0x3u);
    { e.retslot(esp - 4, 0xa2f070u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 A = esi, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2f07a;
    { e.retslot(esp - 4, 0xa2f07au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2f07a:;
    esi = e.r32(esi);
    ebp = (u32)(ebp + 0x1u);
    e.tick(); goto L_a2f018;
L_a2f081:;
    eax = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, eax);
    e.sw32(esp + 0x1cu, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2f098u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    ebx = 0u;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2f0b8;
    edx = e.sr32(esp + 0x10u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd230bcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f0b5u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a2f0b8:;
    esi = e.sr32(esp + 0x38u);
    eax = (u32)e.r8(esi + 0x5648u);
    edi = e.sr32(esp + 0xb0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0xb0u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2f0dfu); CallRet r = e.call(0xb673a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetBoolean
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xa8u, 0x3u);
    if (zf) goto L_a2f106;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f0ffu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f106u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a2f106:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2f11bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2f139;
    edx = e.sr32(esp + 0x10u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd14754u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f136u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a2f139:;
    eax = e.r32(esi + 0x5638u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0xb0u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2f154u); CallRet r = e.call(0xb67460u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetNativeStringInteger
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xa8u, 0x3u);
    if (zf) goto L_a2f17b;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f174u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f17bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a2f17b:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xbu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2f190u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2f1ae;
    edx = e.sr32(esp + 0x10u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf9d28u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f1abu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a2f1ae:;
    eax = e.r32(esi + 0x5634u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0xb0u, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2f1c9u); CallRet r = e.call(0xb67460u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetNativeStringInteger
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xa8u, 0x3u);
    if (zf) goto L_a2f1f0;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f1e9u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f1f0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a2f1f0:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2f205u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2f223;
    edx = e.sr32(esp + 0x10u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd230b0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f220u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a2f223:;
    ecx = esi;
    e.sw8(esp + 0xa8u, 0x8u);
    { e.retslot(esp - 4, 0xa2f232u); CallRet r = e.call(0xa2c3d0u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_AiGroup_ReconRatio
    eax = (u32)ftol_sse(s0);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2f244u); CallRet r = e.call(0xb67460u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetNativeStringInteger
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xa8u, 0x3u);
    if (zf) goto L_a2f26b;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f264u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f26bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a2f26b:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2f280u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2f29e;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd2309cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f29bu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a2f29e:;
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0xacu, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2f2b2u); CallRet r = e.call(0xb67580u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_SetNewTable
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xa8u, 0x3u);
    if (zf) goto L_a2f2d9;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f2d2u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f2d9u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a2f2d9:;
    { u32 V = 0xd2309cu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x7cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2f2eau); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x2cu;
    e.sw8(esp + 0xa8u, 0xau);
    { e.retslot(esp - 4, 0xa2f2fbu); CallRet r = e.call(0x4c1630u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.sw32(esp + 0x30u, eax);
    e.sw32(esp + 0x34u, ebx);
    edx = e.r32(esi + 0x5638u);
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0xb0u, 0xbu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2f31eu); CallRet r = e.call(0xa2def0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AiGroup_CollectMembersInWorldSet
    eax = e.sr32(esp + 0x30u);
    esi = e.r32(eax);
    ebp = 0x1u;
    edi = esp + 0x2cu;
    ecx = ecx;
L_a2f330:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x30u);
    if (zf) goto L_a2f340;
    ecx = esp + 0x2cu;
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2f345;
L_a2f340:;
    { e.retslot(esp - 4, 0xa2f345u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2f345:;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2f3a1;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2f352;
    { e.retslot(esp - 4, 0xa2f352u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2f352:;
    { u32 A = esi, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2f35c;
    { e.retslot(esp - 4, 0xa2f35cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2f35c:;
    ecx = e.r32(esi + 0x8u);
    edx = esp + 0x3cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2f369u); CallRet r = e.call(0x927b40u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_MissionEntity_LuaSelfObject
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x80u;
    e.sw8(esp + 0xb0u, 0xcu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2f37fu); CallRet r = e.call(0xb666c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetObjectAtIndex
    ecx = esp + 0x3cu;
    e.sw8(esp + 0xa8u, 0xbu);
    { e.retslot(esp - 4, 0xa2f390u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 A = esi, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2f39a;
    { e.retslot(esp - 4, 0xa2f39au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2f39a:;
    esi = e.r32(esi);
    ebp = (u32)(ebp + 0x1u);
    e.tick(); goto L_a2f330;
L_a2f3a1:;
    eax = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, eax);
    e.sw32(esp + 0x1cu, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2f3b8u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    ebx = 0u;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2f3d8;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd23090u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f3d5u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a2f3d8:;
    esi = e.sr32(esp + 0xb0u);
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0xacu, 0xdu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2f3f3u); CallRet r = e.call(0xb67580u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_SetNewTable
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xa8u, 0xbu);
    if (zf) goto L_a2f41a;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f413u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f41au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a2f41a:;
    { u32 V = 0xd23090u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x54u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2f42bu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x20u;
    e.sw8(esp + 0xa8u, 0xeu);
    { e.retslot(esp - 4, 0xa2f43cu); CallRet r = e.call(0x5827f0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.sw32(esp + 0x24u, eax);
    e.w8(eax + 0x15u, 0x1u);
    eax = e.sr32(esp + 0x24u);
    e.w32(eax + 0x4u, eax);
    eax = e.sr32(esp + 0x24u);
    e.w32(eax, eax);
    eax = e.sr32(esp + 0x24u);
    e.w32(eax + 0x8u, eax);
    e.sw32(esp + 0x28u, ebx);
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x3cu);
    e.sw8(esp + 0xacu, 0xfu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2f472u); CallRet r = e.call(0xa2e1e0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AiGroup_CountUnitTypes
    edx = e.sr32(esp + 0x24u);
    eax = e.r32(edx);
    ecx = esp + 0x20u;
    ebp = ecx;
    esi = eax;
    e.sw32(esp + 0x18u, ebp);
    e.sw32(esp + 0x1cu, esi);
L_a2f488:;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x24u);
    if (zf) goto L_a2f498;
    eax = esp + 0x20u;
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2f49d;
L_a2f498:;
    { e.retslot(esp - 4, 0xa2f49du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2f49d:;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2f562;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2f4ae;
    { e.retslot(esp - 4, 0xa2f4aeu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2f4ae:;
    { u32 A = esi, B = (u32)(e.r32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2f4b8;
    { e.retslot(esp - 4, 0xa2f4b8u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2f4b8:;
    eax = e.r32(esi + 0xcu);
    edi = e.r32(eax * 4 + 0xe0b590u);
    eax = edi;
    e.sw32(esp + 0x10u, ebx);
    e.sw32(esp + 0x14u, ebx);
    edx = eax + 0x1u;
L_a2f4d0:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a2f4d0; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2f4e7u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2f501;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f4feu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a2f501:;
    { u32 A = esi, B = (u32)(e.r32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xa8u, 0x10u);
    if (!zf) goto L_a2f513;
    { e.retslot(esp - 4, 0xa2f513u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2f513:;
    edx = e.r32(esi + 0x10u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2f525u); CallRet r = e.call(0xb67460u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetNativeStringInteger
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xa8u, 0xfu);
    if (zf) goto L_a2f54c;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f545u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f54cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a2f54c:;
    ecx = esp + 0x18u;
    { e.retslot(esp - 4, 0xa2f555u); CallRet r = e.call(0x57f4a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    esi = e.sr32(esp + 0x1cu);
    ebp = e.sr32(esp + 0x18u);
    e.tick(); goto L_a2f488;
L_a2f562:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x7u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2f577u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp); esp += 4;
    if (zf) goto L_a2f596;
    ecx = e.sr32(esp + 0xcu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd186c4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f593u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a2f596:;
    esi = e.sr32(esp + 0xacu);
    edx = esp + 0xcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0xa8u, 0x11u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2f5b1u); CallRet r = e.call(0xb67580u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_SetNewTable
    ecx = e.sr32(esp + 0x10u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xa4u, 0xfu);
    if (zf) goto L_a2f5d8;
    eax = e.sr32(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f5d1u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f5d8u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a2f5d8:;
    { u32 V = 0xd186c4u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x8cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2f5ecu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = e.sr32(esp + 0x34u);
    ecx = e.r32(ecx + 0x564cu);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x18u);
    eax = esp + 0x88u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0xa8u, 0x12u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2f60du); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = esp + 0x88u;
    e.sw8(esp + 0xa4u, 0xfu);
    { e.retslot(esp - 4, 0xa2f621u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = e.sr32(esp + 0x20u);
    edx = e.r32(eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0xb8u, 0xeu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0xa2f643u); CallRet r = e.call(0x58ad40u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // STL_MissionScalarTree_EraseRange_0058ad40
    ecx = e.sr32(esp + 0x20u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2f64du); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    ecx = esp + 0x4cu;
    e.sw32(esp + 0x20u, ebx);
    e.sw32(esp + 0x24u, ebx);
    e.sw8(esp + 0xa4u, 0xbu);
    { e.retslot(esp - 4, 0xa2f669u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x2cu);
    eax = e.r32(ecx);
    e.w32(ecx, ecx);
    ecx = e.sr32(esp + 0x2cu);
    e.w32(ecx + 0x4u, ecx);
    ecx = e.sr32(esp + 0x2cu);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x30u, ebx);
    if (zf) goto L_a2f699;
L_a2f684:;
    esi = e.r32(eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2f68cu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    ecx = e.sr32(esp + 0x30u);
    esp = (u32)(esp + 0x4u);
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = esi;
    if (!zf) { e.tick(); goto L_a2f684; }
L_a2f699:;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2f69fu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    ecx = esp + 0x74u;
    e.sw32(esp + 0x2cu, ebx);
    e.sw8(esp + 0xa4u, 0x3u);
    { e.retslot(esp - 4, 0xa2f6b7u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x60u;
    e.sw32(esp + 0xa4u, 0xffffffffu);
    { e.retslot(esp - 4, 0xa2f6cbu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
L_a2f6cd:;
    ecx = e.sr32(esp + 0x94u);
    edi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x9cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xa38430 BSP_LuaBinding_AISetTargetWeight: 363 lenh exe, ret 0x0
template <int PC, class E> CallRet l_a38430(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.fs_r32(0u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb3d5eu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x518u);
    { u8 A = e.r8(0xf8abc8u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    if (!zf) goto L_a384a6;
    e.w32(0xf8abc8u, (u32)(e.r32(0xf8abc8u) | 0x1u));
    edi = 0u;
    { u32 V = 0xd11294u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xcu;
    e.sw32(esp + 0x52cu, edi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa38476u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.sr32(esp + 0xcu);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(0xf8abc4u, edi);
    if (zf) goto L_a3849b;
    eax = e.sr32(esp + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa38494u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa3849bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a3849b:;
    e.sw32(esp + 0x528u, 0xffffffffu);
L_a384a6:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa384b2u); CallRet r = e.call(0xb66c00u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_ConstructBorrowed
    eax = esp + 0x2cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    e.sw32(esp + 0x534u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa384cbu); CallRet r = e.call(0xb679b0u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_OpenCallFrame
    edi = 0u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.sw8(esp + 0x538u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa384e4u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x530u, 0x3u);
    { e.retslot(esp - 4, 0xa384f3u); CallRet r = e.call(0xb660a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsString
    ecx = esp + 0x18u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0x530u, 0x2u);
    { e.retslot(esp - 4, 0xa38506u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a38613;
    e.sw32(esp + 0x10u, edi);
    e.sw32(esp + 0x14u, edi);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.sw8(esp + 0x538u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa3852du); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x530u, 0x5u);
    { e.retslot(esp - 4, 0xa3853cu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    esi = eax;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a38552;
    edx = eax + 0x1u;
L_a38545:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a38545; }
    eax = (u32)(eax - edx);
    goto L_a38554;
L_a38552:;
    eax = 0u;
L_a38554:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa3855fu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x14u);
    { u32 A = ebp, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a38576;
    eax = e.sr32(esp + 0x10u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa38573u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a38576:;
    ecx = esp + 0x18u;
    e.sw8(esp + 0x530u, 0x4u);
    { e.retslot(esp - 4, 0xa38587u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x10u;
    ebx = (u32)(ebx | 0xffffffffu);
    esi = 0u;
    { e.retslot(esp - 4, 0xa38595u); CallRet r = e.call(0x419ca0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_NativeString_DataOrEmpty
    edi = eax;
    goto L_a385a0;
L_a385a0:;
    edx = e.r32(esi * 4 + 0xe0cd80u);
    ecx = edi;
L_a385b0:;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(ecx));
    { u8 A = (u8)eax, B = (u8)(e.r8(edx)); u8 R = (u8)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!zf) goto L_a385d0;
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a385cc;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(ecx + 0x1u));
    { u8 A = (u8)eax, B = (u8)(e.r8(edx + 0x1u)); u8 R = (u8)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!zf) goto L_a385d0;
    ecx = (u32)(ecx + 0x2u);
    edx = (u32)(edx + 0x2u);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a385b0; }
L_a385cc:;
    eax = 0u;
    goto L_a385d5;
L_a385d0:;
    { u32 A = eax, B = (u32)(eax); u32 C = cf ? 1 : 0; u32 R = (u32)(A - B - C); cf = (u64)A < (u64)B + C; eax = R; (void)R; }
    eax = (u32)(eax - 0xffffffffu - (cf ? 1u : 0u));
L_a385d5:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a385e3;
    esi = (u32)(esi + 0x1u);
    { u32 A = esi, B = (u32)(0x61u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_a385a0; }
    goto L_a385e5;
L_a385e3:;
    ebx = esi;
L_a385e5:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x40u, ebx);
    e.sw8(esp + 0x5du, 0x0u);
    e.sw8(esp + 0x530u, 0x2u);
    if (zf) goto L_a3864b;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa3860au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa38611u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    goto L_a3864b;
L_a38613:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa38622u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x530u, 0x6u);
    { e.retslot(esp - 4, 0xa38631u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x18u;
    e.sw32(esp + 0x40u, eax);
    e.sw8(esp + 0x530u, 0x2u);
    { e.retslot(esp - 4, 0xa38646u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    e.sw8(esp + 0x5du, 0x1u);
L_a3864b:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa3865bu); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x530u, 0x7u);
    { e.retslot(esp - 4, 0xa3866au); CallRet r = e.call(0xb660a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsString
    ecx = esp + 0x18u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0x530u, 0x2u);
    { e.retslot(esp - 4, 0xa3867du); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a38793;
    ebp = 0u;
    e.sw32(esp + 0x10u, ebp);
    e.sw32(esp + 0x14u, ebp);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.sw8(esp + 0x538u, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa386a7u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x530u, 0x9u);
    { e.retslot(esp - 4, 0xa386b6u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebx = eax;
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a386ff;
    esi = ebx;
    ecx = esi + 0x1u;
L_a386c1:;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(esi));
    esi = (u32)(esi + 0x1u);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a386c1; }
    esi = (u32)(esi - ecx);
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a386ff;
    edi = esi + 0x1u;
    { e.retslot(esp - 4, 0xa386d8u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa386e2u); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebp = eax;
    e.sw32(esp + 0x14u, ebp);
    e.sw32(esp + 0x10u, esi);
    e.w8(eax + esi, 0x0u);
    if (zf) goto L_a386ff;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa386fcu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a386ff:;
    ecx = esp + 0x18u;
    e.sw8(esp + 0x530u, 0x8u);
    { e.retslot(esp - 4, 0xa38710u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x10u;
    ebx = (u32)(ebx | 0xffffffffu);
    esi = 0u;
    { e.retslot(esp - 4, 0xa3871eu); CallRet r = e.call(0x419ca0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_NativeString_DataOrEmpty
    edi = eax;
L_a38720:;
    edx = e.r32(esi * 4 + 0xe0cd80u);
    ecx = edi;
L_a38730:;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(ecx));
    { u8 A = (u8)eax, B = (u8)(e.r8(edx)); u8 R = (u8)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!zf) goto L_a38750;
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a3874c;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(ecx + 0x1u));
    { u8 A = (u8)eax, B = (u8)(e.r8(edx + 0x1u)); u8 R = (u8)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!zf) goto L_a38750;
    ecx = (u32)(ecx + 0x2u);
    edx = (u32)(edx + 0x2u);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a38730; }
L_a3874c:;
    eax = 0u;
    goto L_a38755;
L_a38750:;
    { u32 A = eax, B = (u32)(eax); u32 C = cf ? 1 : 0; u32 R = (u32)(A - B - C); cf = (u64)A < (u64)B + C; eax = R; (void)R; }
    eax = (u32)(eax - 0xffffffffu - (cf ? 1u : 0u));
L_a38755:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a38763;
    esi = (u32)(esi + 0x1u);
    { u32 A = esi, B = (u32)(0x61u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_a38720; }
    goto L_a38765;
L_a38763:;
    ebx = esi;
L_a38765:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, ebx);
    e.sw8(esp + 0x5eu, 0x0u);
    e.sw8(esp + 0x530u, 0x2u);
    if (zf) goto L_a387cc;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa3878au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa38791u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    goto L_a387cc;
L_a38793:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa387a3u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x530u, 0xau);
    { e.retslot(esp - 4, 0xa387b2u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x18u;
    e.sw32(esp + 0x44u, eax);
    e.sw8(esp + 0x530u, 0x2u);
    { e.retslot(esp - 4, 0xa387c7u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    e.sw8(esp + 0x5eu, 0x1u);
L_a387cc:;
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa387dcu); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x530u, 0xbu);
    { e.retslot(esp - 4, 0xa387ebu); CallRet r = e.call(0xb66250u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetBoolean
    ecx = esp + 0x18u;
    e.sw8(esp + 0x48u, (u8)eax);
    e.sw8(esp + 0x530u, 0x2u);
    { e.retslot(esp - 4, 0xa38800u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x2cu;
    { e.retslot(esp - 4, 0xa38809u); CallRet r = e.call(0xb663f0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_NativeTaggedB6_ReadDword0C_00b663f0
    { u32 A = eax, B = (u32)(0x4u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    if ((zf||sf!=of)) goto L_a388cf;
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x50u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa38829u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x528u, 0xcu);
    { e.retslot(esp - 4, 0xa38838u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x10u;
    e.sw32(esp + 0x4cu, eax);
    e.sw8(esp + 0x528u, 0x2u);
    { e.retslot(esp - 4, 0xa3884du); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa3885du); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x528u, 0xdu);
    { e.retslot(esp - 4, 0xa3886cu); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x10u;
    e.sw32(esp + 0x50u, eax);
    e.sw8(esp + 0x528u, 0x2u);
    { e.retslot(esp - 4, 0xa38881u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa38891u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x528u, 0xeu);
    { e.retslot(esp - 4, 0xa388a0u); CallRet r = e.call(0xb66250u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetBoolean
    ecx = esp + 0x10u;
    e.sw8(esp + 0x54u, (u8)eax);
    e.sw8(esp + 0x528u, 0x2u);
    { e.retslot(esp - 4, 0xa388b5u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0x6u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa388c5u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    e.sw8(esp + 0x528u, 0xfu);
    goto L_a388ea;
L_a388cf:;
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x50u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa388e2u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    e.sw8(esp + 0x528u, 0x10u);
L_a388ea:;
    ecx = eax;
    { e.retslot(esp - 4, 0xa388f1u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x44u, st32(s0));
    ecx = esp + 0x10u;
    e.sw8(esp + 0x528u, 0x2u);
    { e.retslot(esp - 4, 0xa38906u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    edx = (edx & 0xFFFFFF00u) | (u8)(0x1u);
    ecx = esp + 0x3cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa38913u); CallRet r = e.call(0xa32500u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Ai_ForcedTargetWeightInsert
    ecx = esp + 0x24u;
    { e.retslot(esp - 4, 0xa3891cu); CallRet r = e.call(0xb66400u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_ResultCount
    ecx = esp + 0x24u;
    esi = eax;
    e.sw8(esp + 0x528u, 0x1u);
    { e.retslot(esp - 4, 0xa3892fu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x58u;
    e.sw32(esp + 0x528u, 0xffffffffu);
    { e.retslot(esp - 4, 0xa38943u); CallRet r = e.call(0xb669a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Close_00b669a0
    ecx = e.sr32(esp + 0x520u);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x524u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xa666e0 luaB_pairs: 16 lenh exe, ret 0x0
template <int PC, class E> CallRet l_a666e0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    edx = 0x1u;
    esi = ecx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa666efu); CallRet r = e.call(0xa6a450u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = 0xffffd8edu;
    ecx = esi;
    { e.retslot(esp - 4, 0xa666fbu); CallRet r = e.call(0xa67570u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    edx = 0x1u;
    ecx = esi;
    { e.retslot(esp - 4, 0xa66707u); CallRet r = e.call(0xa67570u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ecx = esi;
    { e.retslot(esp - 4, 0xa6670eu); CallRet r = e.call(0xa679c0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // 
    eax = 0x3u;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xa66cb0 luaB_newproxy: 67 lenh exe, ret 0x0
template <int PC, class E> CallRet l_a66cb0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = 0x1u;
    esi = ecx;
    { e.retslot(esp - 4, 0xa66cbdu); CallRet r = e.call(0xa673e0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    edx = 0u;
    ecx = esi;
    { e.retslot(esp - 4, 0xa66cc6u); CallRet r = e.call(0xa68480u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    edx = 0x1u;
    ecx = esi;
    { e.retslot(esp - 4, 0xa66cd2u); CallRet r = e.call(0xa677e0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a66d8c;
    edx = 0x1u;
    ecx = esi;
    { e.retslot(esp - 4, 0xa66ce6u); CallRet r = e.call(0xa675a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ecx = esi;
    if (!zf) goto L_a66d2b;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    edx = 0u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa66cf6u); CallRet r = e.call(0xa67d10u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = (u32)(edx | 0xffffffffu);
    ecx = esi;
    { e.retslot(esp - 4, 0xa66d00u); CallRet r = e.call(0xa67570u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    edx = 0x1u;
    ecx = esi;
    { e.retslot(esp - 4, 0xa66d0cu); CallRet r = e.call(0xa67bc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    edx = 0xffffd8edu;
    ecx = esi;
    { e.retslot(esp - 4, 0xa66d18u); CallRet r = e.call(0xa67ea0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // lua_rawset
    edx = 0x2u;
    ecx = esi;
    { e.retslot(esp - 4, 0xa66d24u); CallRet r = e.call(0xa67f70u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    eax = 0x1u;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_a66d2b:;
    edx = 0x1u;
    { e.retslot(esp - 4, 0xa66d35u); CallRet r = e.call(0xa67d50u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a66d63;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = 0xffffd8edu;
    ecx = esi;
    { e.retslot(esp - 4, 0xa66d46u); CallRet r = e.call(0xa67ca0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    edx = (u32)(edx | 0xffffffffu);
    ecx = esi;
    { e.retslot(esp - 4, 0xa66d50u); CallRet r = e.call(0xa677e0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    edx = 0xfffffffeu;
    ecx = esi;
    edi = eax;
    { e.retslot(esp - 4, 0xa66d5eu); CallRet r = e.call(0xa673e0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(esp); esp += 4;
    if (!zf) goto L_a66d74;
L_a66d63:;
    { u32 V = 0xd57ee4u; esp -= 4; e.sw32(esp, V); }
    edx = 0x1u;
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa66d74u); CallRet r = e.call(0xa6a290u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_a66d74:;
    edx = 0x1u;
    ecx = esi;
    { e.retslot(esp - 4, 0xa66d80u); CallRet r = e.call(0xa67d50u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    edx = 0x2u;
    ecx = esi;
    { e.retslot(esp - 4, 0xa66d8cu); CallRet r = e.call(0xa67f70u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_a66d8c:;
    eax = 0x1u;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xa66ed0 luaB_auxwrap: 32 lenh exe, ret 0x0
template <int PC, class E> CallRet l_a66ed0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = 0xffffd8edu;
    edi = ecx;
    { e.retslot(esp - 4, 0xa66edeu); CallRet r = e.call(0xa67930u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ecx = edi;
    esi = eax;
    { e.retslot(esp - 4, 0xa66ee7u); CallRet r = e.call(0xa673d0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // 
    { e.retslot(esp - 4, 0xa66eecu); CallRet r = e.callx(0xa66da0u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; }   // 
    esi = eax;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf==of)) goto L_a66f2d;
    edx = (u32)(edx | 0xffffffffu);
    ecx = edi;
    { e.retslot(esp - 4, 0xa66efcu); CallRet r = e.call(0xa67630u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a66f24;
    edx = 0x1u;
    ecx = edi;
    { e.retslot(esp - 4, 0xa66f0cu); CallRet r = e.call(0xa69850u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // luaL_where
    edx = 0xfffffffeu;
    ecx = edi;
    { e.retslot(esp - 4, 0xa66f18u); CallRet r = e.call(0xa67470u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // lua_insert
    edx = 0x2u;
    ecx = edi;
    { e.retslot(esp - 4, 0xa66f24u); CallRet r = e.call(0xa683d0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_a66f24:;
    ecx = edi;
    { e.retslot(esp - 4, 0xa66f2bu); CallRet r = e.call(0xa68390u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // lua_error
    eax = esi;
L_a66f2d:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xa67210 luaopen_base: 10 lenh exe, ret 0x0
template <int PC, class E> CallRet l_a67210(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { e.retslot(esp - 4, 0xa67218u); CallRet r = e.callx(0xa67100u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0xd57d38u; esp -= 4; e.sw32(esp, V); }
    edx = 0xd57fd8u;
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa67229u); CallRet r = e.call(0xa6aa00u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = 0x2u;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xa672d0 luaA_pushobject: 11 lenh exe, ret 0x0
template <int PC, class E> CallRet l_a672d0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(ecx + 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(edx);
    e.w32(eax, esi);
    esi = e.r32(edx + 0x4u);
    e.w32(eax + 0x4u, esi);
    edx = e.r32(edx + 0x8u);
    e.w32(eax + 0x8u, edx);
    e.w32(ecx + 0x8u, (u32)(e.r32(ecx + 0x8u) + 0x10u));
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xa7ff80 BSP_SoundSystem_InitializeLuaConfiguration: 1335 lenh exe, ret 0x0
template <int PC, class E> CallRet l_a7ff80(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0;
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb5aafu; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x8e4u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebp = ecx;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    { u32 V = 0x1bu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xc4u;
    e.sw32(esp + 0x4cu, ebp);
    e.sw32(esp + 0xc4u, ebx);
    e.sw32(esp + 0xc8u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa7ffcbu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0xc0u);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a7ffff;
    edi = e.sr32(esp + 0xbcu);
    edi = (u32)(edi + 0x1u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5afe4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa7ffecu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa7fff8u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa7ffffu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a7ffff:;
    ecx = e.sr32(ebp + 0x44u);
    eax = ebp + 0x140u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8000fu); CallRet r = e.call(0xc2de84u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    { u32 A = eax, B = (u32)(0x2bu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a80026;
    edx = esp + 0x30u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xf4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa80026u); CallRet r = e.call(0xc2ddeeu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
L_a80026:;
    ecx = esp + 0x428u;
    { e.retslot(esp - 4, 0xa80032u); CallRet r = e.call(0xb66bd0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Construct
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x42cu;
    e.sw32(esp + 0x900u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80047u); CallRet r = e.call(0xb6a020u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_Open
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x14u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x8cu;
    e.sw32(esp + 0x8cu, ebx);
    e.sw32(esp + 0x90u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa80065u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x88u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a80089;
    ecx = e.sr32(esp + 0x84u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5afccu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa80086u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a80089:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x88u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x430u;
    e.sw8(esp + 0x904u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa800a6u); CallRet r = e.call(0xb66ca0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaStateOwner_LoadAndCallChunk
    ecx = e.sr32(esp + 0x88u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8fcu, 0x0u);
    if (zf) goto L_a800d3;
    eax = e.sr32(esp + 0x84u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa800ccu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa800d3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a800d3:;
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xa800dcu); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    eax = esp + 0x400u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x2u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x42cu;
    e.sw8(esp + 0x900u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa800f9u); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xd5afb8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x300u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x904u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa80115u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0x900u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80127u); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0x2fcu;
    e.sw8(esp + 0x8fcu, 0x3u);
    { e.retslot(esp - 4, 0xa8013bu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x400u;
    e.sw8(esp + 0x8fcu, (u8)ebx);
    { e.retslot(esp - 4, 0xa8014eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xa80157u); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a80167;
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xa80164u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(ebp + 0x4u, st32(s0));
L_a80167:;
    edx = esp + 0x194u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x42cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8017bu); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xd5afa8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2d8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x904u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa80197u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0x900u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa801a9u); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0x2d4u;
    e.sw8(esp + 0x8fcu, 0x5u);
    { e.retslot(esp - 4, 0xa801bdu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x194u;
    e.sw8(esp + 0x8fcu, (u8)ebx);
    { e.retslot(esp - 4, 0xa801d0u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xa801d9u); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a801e9;
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xa801e6u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(ebp + 0x8u, st32(s0));
L_a801e9:;
    edx = esp + 0x1bcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x42cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa801fdu); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xd5af98u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x418u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x904u, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa80219u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0x900u, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8022bu); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0x414u;
    e.sw8(esp + 0x8fcu, 0x7u);
    { e.retslot(esp - 4, 0xa8023fu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x1bcu;
    e.sw8(esp + 0x8fcu, (u8)ebx);
    { e.retslot(esp - 4, 0xa80252u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xa8025bu); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a8026b;
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xa80268u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(ebp + 0xcu, st32(s0));
L_a8026b:;
    edx = esp + 0x1e4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x42cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8027fu); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xd5af8cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x15cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x904u, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8029bu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0x900u, 0xau);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa802adu); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0x158u;
    e.sw8(esp + 0x8fcu, 0x9u);
    { e.retslot(esp - 4, 0xa802c1u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x1e4u;
    e.sw8(esp + 0x8fcu, (u8)ebx);
    { e.retslot(esp - 4, 0xa802d4u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xa802ddu); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a802ed;
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xa802eau); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(ebp + 0x10u, st32(s0));
L_a802ed:;
    edx = esp + 0x20cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x42cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80301u); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xd5af7cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3a0u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x904u, 0xbu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8031du); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0x900u, 0xcu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8032fu); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0x39cu;
    e.sw8(esp + 0x8fcu, 0xbu);
    { e.retslot(esp - 4, 0xa80343u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x20cu;
    e.sw8(esp + 0x8fcu, (u8)ebx);
    { e.retslot(esp - 4, 0xa80356u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xa8035fu); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a8036f;
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xa8036cu); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(ebp + 0x14u, st32(s0));
L_a8036f:;
    edx = esp + 0x234u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x42cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80383u); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xd5af70u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x328u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x904u, 0xdu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8039fu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0x900u, 0xeu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa803b1u); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0x324u;
    e.sw8(esp + 0x8fcu, 0xdu);
    { e.retslot(esp - 4, 0xa803c5u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x234u;
    e.sw8(esp + 0x8fcu, (u8)ebx);
    { e.retslot(esp - 4, 0xa803d8u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xa803e1u); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a803f1;
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xa803eeu); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(ebp + 0x18u, st32(s0));
L_a803f1:;
    edx = esp + 0x25cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x42cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80405u); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xd5af64u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3f0u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x904u, 0xfu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa80421u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0x900u, 0x10u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80433u); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0x3ecu;
    e.sw8(esp + 0x8fcu, 0xfu);
    { e.retslot(esp - 4, 0xa80447u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x25cu;
    e.sw8(esp + 0x8fcu, (u8)ebx);
    { e.retslot(esp - 4, 0xa8045au); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xa80463u); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a80473;
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xa80470u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(ebp + 0x1cu, st32(s0));
L_a80473:;
    edx = esp + 0x284u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x42cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80487u); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xd5af54u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x350u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x904u, 0x11u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa804a3u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0x900u, 0x12u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa804b5u); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0x34cu;
    e.sw8(esp + 0x8fcu, 0x11u);
    { e.retslot(esp - 4, 0xa804c9u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x284u;
    e.sw8(esp + 0x8fcu, (u8)ebx);
    { e.retslot(esp - 4, 0xa804dcu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xa804e5u); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a804f5;
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xa804f2u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(ebp + 0x20u, st32(s0));
L_a804f5:;
    edx = esp + 0x2acu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x42cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80509u); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xd5af44u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3c8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x904u, 0x13u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa80525u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0x900u, 0x14u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80537u); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0x3c4u;
    e.sw8(esp + 0x8fcu, 0x13u);
    { e.retslot(esp - 4, 0xa8054bu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x2acu;
    e.sw8(esp + 0x8fcu, (u8)ebx);
    { e.retslot(esp - 4, 0xa8055eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xa80567u); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a80577;
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xa80574u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(ebp + 0x24u, st32(s0));
L_a80577:;
    edx = esp + 0x16cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x42cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8058bu); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xd5af34u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x378u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x904u, 0x15u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa805a7u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0x900u, 0x16u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa805b9u); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0x374u;
    e.sw8(esp + 0x8fcu, 0x15u);
    { e.retslot(esp - 4, 0xa805cdu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x16cu;
    e.sw8(esp + 0x8fcu, (u8)ebx);
    { e.retslot(esp - 4, 0xa805e0u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xa805e9u); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a805f9;
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xa805f6u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(ebp + 0x28u, st32(s0));
L_a805f9:;
    edx = esp + 0x1a8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x42cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8060du); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xd5af24u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x184u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x904u, 0x17u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa80629u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0x900u, 0x18u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8063bu); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0x180u;
    e.sw8(esp + 0x8fcu, 0x17u);
    { e.retslot(esp - 4, 0xa8064fu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x1a8u;
    e.sw8(esp + 0x8fcu, (u8)ebx);
    { e.retslot(esp - 4, 0xa80662u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xa8066bu); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a8067b;
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xa80678u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(ebp + 0x2cu, st32(s0));
L_a8067b:;
    edx = esp + 0x1f8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x42cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8068fu); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xd5af14u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1d4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x904u, 0x19u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa806abu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0x900u, 0x1au);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa806bdu); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0x1d0u;
    e.sw8(esp + 0x8fcu, 0x19u);
    { e.retslot(esp - 4, 0xa806d1u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x1f8u;
    e.sw8(esp + 0x8fcu, (u8)ebx);
    { e.retslot(esp - 4, 0xa806e4u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xa806edu); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a806fd;
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xa806fau); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(ebp + 0x30u, st32(s0));
L_a806fd:;
    edx = esp + 0x248u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x42cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80711u); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xd5af08u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x224u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x904u, 0x1bu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8072du); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0x900u, 0x1cu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8073fu); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0x220u;
    e.sw8(esp + 0x8fcu, 0x1bu);
    { e.retslot(esp - 4, 0xa80753u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x248u;
    e.sw8(esp + 0x8fcu, (u8)ebx);
    { e.retslot(esp - 4, 0xa80766u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xa8076fu); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a8077f;
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xa8077cu); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(ebp + 0x34u, st32(s0));
L_a8077f:;
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x8fcu, 0x0u);
    { e.retslot(esp - 4, 0xa80790u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0x44u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x114u;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa807a1u); CallRet r = e.call(0xbf79f0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memset
    ecx = e.sr32(ebp + 0x44u);
    esp = (u32)(esp + 0xcu);
    eax = esp + 0x110u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x118u, 0x44u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa807c0u); CallRet r = e.call(0xc2de7eu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    { u32 A = eax, B = (u32)(0x2bu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a807da;
    edx = esp + 0xecu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xecu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa807dau); CallRet r = e.call(0xc2ddeeu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
L_a807da:;
    x0 = X{{e.sr32(ebp + 0x8u), 0u, 0u, 0u}};
    edx = e.sr32(ebp + 0x44u);
    e.sw32(esp + 0x134u, x0.u[0]);
    x0 = X{{e.sr32(ebp + 0xcu), 0u, 0u, 0u}};
    ecx = esp + 0x110u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x13cu, x0.u[0]);
    x0 = X{{e.sr32(ebp + 0x10u), 0u, 0u, 0u}};
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x144u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa80815u); CallRet r = e.call(0xc2de78u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    { u32 A = eax, B = (u32)(0x2bu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a8082f;
    eax = esp + 0xf4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xccu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8082fu); CallRet r = e.call(0xc2ddeeu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
L_a8082f:;
    edx = esp + 0x270u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x42cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80843u); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xd5aef8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x904u, 0x1du);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8085cu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x270u;
    e.sw8(esp + 0x8fcu, 0x1fu);
    { e.retslot(esp - 4, 0xa80870u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x5cu;
    { e.retslot(esp - 4, 0xa80879u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x90u;
    e.sw8(esp + 0x8fcu, 0x20u);
    { e.retslot(esp - 4, 0xa8088du); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    edx = esp + 0x90u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x60u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x78u;
    e.sw8(esp + 0x904u, 0x21u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa808abu); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    ecx = esp + 0x5cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa808b9u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a80a72;
L_a808c1:;
    edx = esp + 0xccu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    e.sw8(esp + 0x92u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa808dau); CallRet r = e.call(0xb68630u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_ToDisplayString
    ecx = e.sr32(esp + 0xd0u);
    edi = 0u;
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a80901;
    eax = e.sr32(esp + 0xccu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa808fau); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa80901u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a80901:;
    { u32 V = 0xd5aef0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8090fu); CallRet r = e.call(0xb660f0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_EqualsCString
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a80a09;
    ecx = esp + 0x5cu;
    { e.retslot(esp - 4, 0xa80920u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    esi = eax;
    e.sw32(esp + 0xb4u, edi);
    e.sw32(esp + 0xb8u, edi);
    edx = eax + 0x1u;
L_a80933:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a80933; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xbcu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8094du); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0xb8u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0xb4u);
    if (zf) goto L_a8096d;
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa8096au); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a8096d:;
    eax = e.sr32(ebp + 0x130u);
    { u32 A = e.sr32(ebp + 0x12cu), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = ebp + 0x128u;
    e.sw8(esp + 0x8fcu, 0x22u);
    if (!zf) goto L_a8099e;
    eax = (u32)(eax + 0x10u);
    { u32 A = eax, B = (u32)(0x10u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_a80996;
    eax = 0x10u;
L_a80996:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8099eu); CallRet r = e.call(0xa7f160u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SoundConfiguredGroups_Reserve
L_a8099e:;
    eax = e.r32(esi + 0x4u);
    edx = e.r32(esi);
    ecx = eax + eax * 2;
    eax = edx + ecx * 8;
    ecx = 0u;
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a809c0;
    e.w32(eax, ecx);
    e.w32(eax + 0x4u, ecx);
    e.w32(eax + 0x8u, ecx);
    e.w32(eax + 0xcu, ecx);
    e.w32(eax + 0x10u, ecx);
    e.w32(eax + 0x14u, ecx);
L_a809c0:;
    e.w32(esi + 0x4u, (u32)(e.r32(esi + 0x4u) + 0x1u));
    eax = e.r32(esi + 0x4u);
    ecx = esp + 0x90u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi);
    edx = esp + 0xb8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = eax + eax * 2;
    edx = ecx + eax * 8 - 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa809e8u); CallRet r = e.call(0xa7de10u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SoundSystem_ConfigureChannelGroup
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8fcu, 0x21u);
    if (zf) goto L_a80a46;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa80a00u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa80a07u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    goto L_a80a46;
L_a80a09:;
    { u32 V = 0xd5ae2cu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x29cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa80a22u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.sw8(esp + 0x900u, 0x23u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80a32u); CallRet r = e.call(0xa7e0d0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SoundSystem_ConfigureSystemDsps
    ecx = esp + 0x298u;
    e.sw8(esp + 0x8fcu, 0x21u);
    { e.retslot(esp - 4, 0xa80a46u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_a80a46:;
    ecx = esp + 0x90u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x60u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x78u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa80a5cu); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    eax = esp + 0x5cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80a6au); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_a808c1; }
L_a80a72:;
    ecx = esp + 0x2e8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x42cu;
    e.sw8(esp + 0x93u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80a8eu); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xd5aee4u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x2c4u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x24u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x904u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa80aabu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    e.sw8(esp + 0x900u, 0x25u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80abdu); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0x2c0u;
    e.sw8(esp + 0x8fcu, (u8)ebx);
    { e.retslot(esp - 4, 0xa80ad0u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x2e8u;
    e.sw8(esp + 0x8fcu, 0x21u);
    { e.retslot(esp - 4, 0xa80ae4u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = esp + 0x90u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x78u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa80afau); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    edx = esp + 0x5cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80b08u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a80c9b;
L_a80b10:;
    esi = 0u;
    e.sw32(esp + 0x34u, 0xceb130u);
    e.sw32(esp + 0x38u, 0x1u);
    e.sw32(esp + 0x34u, 0xd5abb0u);
    e.sw32(esp + 0x3cu, esi);
    e.sw32(esp + 0x40u, esi);
    ecx = esp + 0x90u;
    e.sw8(esp + 0x8fcu, 0x26u);
    { e.retslot(esp - 4, 0xa80b46u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebx = eax;
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a80b5f;
    edx = eax + 0x1u;
L_a80b50:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a80b50; }
    eax = (u32)(eax - edx);
    esi = eax;
    goto L_a80b61;
L_a80b5f:;
    esi = 0u;
L_a80b61:;
    eax = e.sr32(esp + 0x3cu);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a80bd7;
    edi = 0u;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a80b94;
    ecx = e.sr32(esp + 0x40u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a80b8a;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa80b83u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa80b8au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a80b8a:;
    e.sw32(esp + 0x40u, edi);
    e.sw32(esp + 0x3cu, edi);
    goto L_a80bea;
L_a80b94:;
    edi = esi + 0x1u;
    { e.retslot(esp - 4, 0xa80b9cu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa80ba6u); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    edi = eax;
    eax = e.sr32(esp + 0x40u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a80bc7;
    ecx = e.sr32(esp + 0x3cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa80bc0u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa80bc7u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a80bc7:;
    e.sw32(esp + 0x3cu, esi);
    e.sw32(esp + 0x40u, edi);
    e.w8(esi + edi, 0x0u);
    eax = e.sr32(esp + 0x3cu);
L_a80bd7:;
    ecx = e.sr32(esp + 0x40u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a80bea;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa80be7u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a80bea:;
    eax = esp + 0x34u;
    edi = ebp + 0xa4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80bfcu); CallRet r = e.call(0xa7f9f0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SoundListenerTable_AppendCopy
    esi = e.sr32(esp + 0x40u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a80c09;
    esi = 0xf8bbe0u;
L_a80c09:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80c11u); CallRet r = e.call(0xa7ae00u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SoundListenerTable_FindIndexOrZero
    ecx = e.sr32(ebp + 0x10cu);
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a80c2f;
    e.sw32(ebp + 0x110u, ecx);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(ebp + 0x10cu, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80c2fu); CallRet r = e.call(0xa7ae80u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SoundListenerTable_SelectByName
L_a80c2f:;
    e.sw32(esp + 0x34u, 0xd5abb0u);
    ecx = e.sr32(esp + 0x40u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8fcu, 0x27u);
    if (zf) goto L_a80c5e;
    eax = e.sr32(esp + 0x3cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa80c57u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa80c5eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a80c5e:;
    ecx = esp + 0x34u;
    e.sw8(esp + 0x8fcu, 0x21u);
    { e.retslot(esp - 4, 0xa80c6fu); CallRet r = e.call(0xbd30f0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; }   // BSP_RefCounted_DestroyBase_00bd30f0
    ecx = esp + 0x90u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x60u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x78u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa80c85u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    eax = esp + 0x5cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80c93u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_a80b10; }
L_a80c9b:;
    ecx = esp + 0x338u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x42cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80cafu); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xd5aed8u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x314u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x28u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x904u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa80cccu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    e.sw8(esp + 0x900u, 0x29u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80cdeu); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0x310u;
    e.sw8(esp + 0x8fcu, (u8)ebx);
    { e.retslot(esp - 4, 0xa80cf1u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x338u;
    e.sw8(esp + 0x8fcu, 0x21u);
    { e.retslot(esp - 4, 0xa80d05u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = esp + 0x90u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x78u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa80d1bu); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    edx = esp + 0x5cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80d29u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a80f53;
    ebx = ebp + 0x98u;
L_a80d37:;
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80d3eu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xc8u, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8fcu, 0x2au);
    if (zf) goto L_a80d5f;
    ecx = eax;
    { e.retslot(esp - 4, 0xa80d5bu); CallRet r = e.call(0xa7c350u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SoundClass_Construct
    esi = eax;
    goto L_a80d61;
L_a80d5f:;
    esi = 0u;
L_a80d61:;
    e.sw32(esp + 0xf8u, esi);
    { u32 V = 0xce8ed0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x364u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    e.sw8(esp + 0x904u, 0x2bu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa80d89u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x8fcu, 0x2cu);
    { e.retslot(esp - 4, 0xa80d98u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebp = eax;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x30u, ebp);
    if (zf) goto L_a80db4;
    edx = eax + 0x1u;
L_a80da5:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a80da5; }
    eax = (u32)(eax - edx);
    edi = eax;
    goto L_a80db6;
L_a80db4:;
    edi = 0u;
L_a80db6:;
    ecx = e.r32(esi + 0x18u);
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a80e24;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a80de5;
    eax = e.r32(esi + 0x1cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a80ddb;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa80dd4u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa80ddbu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a80ddb:;
    eax = 0u;
    e.w32(esi + 0x1cu, eax);
    e.w32(esi + 0x18u, eax);
    goto L_a80e24;
L_a80de5:;
    ebp = edi + 0x1u;
    { e.retslot(esp - 4, 0xa80dedu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa80df7u); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    ecx = e.r32(esi + 0x18u);
    ebp = eax;
    eax = e.r32(esi + 0x1cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a80e16;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa80e0fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa80e16u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a80e16:;
    e.w32(esi + 0x1cu, ebp);
    e.w32(esi + 0x18u, edi);
    e.w8(edi + ebp, 0x0u);
    ebp = e.sr32(esp + 0x30u);
L_a80e24:;
    eax = e.r32(esi + 0x1cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a80e39;
    ecx = e.r32(esi + 0x18u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa80e36u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a80e39:;
    ecx = esp + 0x360u;
    e.sw8(esp + 0x8fcu, 0x2bu);
    { e.retslot(esp - 4, 0xa80e4du); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd5ae30u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa80e66u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    s0 = 1.0;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    ecx = eax;
    e.sw8(esp + 0x900u, 0x2du);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80e7bu); CallRet r = e.call(0xb66330u, ecx, A, 1, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_LuaReference_GetFloatOrDefault
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    ecx = esp + 0x388u;
    e.wf(esi + 0x10u, st32(s0));
    e.sw8(esp + 0x8fcu, 0x2bu);
    { e.retslot(esp - 4, 0xa80e9au); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ebp = e.r32(0xce221cu);
    edi = esi + 0x4u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0xc8u, esi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80eadu); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = e.sr32(esp + 0x44u);
    eax = e.r32(edx + 0x9cu);
    e.w32(esi + 0x8u, eax);
    eax = e.r32(ebx + 0x8u);
    { u32 A = e.r32(ebx + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8fcu, 0x2eu);
    if (!zf) goto L_a80ede;
    eax = (u32)(eax + eax);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_a80ed6;
    eax = 0x1u;
L_a80ed6:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80edeu); CallRet r = e.call(0xa7bbe0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SoundClassTable_Reserve
L_a80ede:;
    eax = e.r32(ebx + 0x4u);
    ecx = e.r32(ebx);
    eax = ecx + eax * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a80eef;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.w32(eax, esi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80eefu); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_a80eef:;
    ebp = e.r32(0xce2220u);
    e.w32(ebx + 0x4u, (u32)(e.r32(ebx + 0x4u) + 0x1u));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x900u, 0x2bu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80f04u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a80f10;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0xa80f10u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_a80f10:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x900u, 0x21u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80f1bu); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a80f27;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0xa80f27u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_a80f27:;
    ecx = esp + 0x90u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x60u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x78u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa80f3du); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    eax = esp + 0x5cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80f4bu); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_a80d37; }
L_a80f53:;
    ecx = esp + 0x3d8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x42cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80f67u); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xd5aeccu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x3b4u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x30u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x904u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa80f84u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    e.sw8(esp + 0x900u, 0x31u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80f96u); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0x3b0u;
    e.sw8(esp + 0x8fcu, (u8)ebx);
    { e.retslot(esp - 4, 0xa80fa9u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x3d8u;
    e.sw8(esp + 0x8fcu, 0x21u);
    { e.retslot(esp - 4, 0xa80fbdu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = esp + 0x90u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x78u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa80fd3u); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    edx = esp + 0x5cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa80fe1u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a813f9;
    eax = e.sr32(esp + 0x44u);
    eax = (u32)(eax + 0x38u);
    e.sw32(esp + 0x30u, eax);
L_a80ff4:;
    ebx = 0u;
    edi = 0u;
    e.sw32(esp + 0x48u, ebx);
    e.sw32(esp + 0x4cu, edi);
    e.sw32(esp + 0x50u, ebx);
    e.sw32(esp + 0x54u, ebx);
    e.sw32(esp + 0x58u, ebx);
    ecx = esp + 0x5cu;
    e.sw8(esp + 0x8fcu, 0x32u);
    { e.retslot(esp - 4, 0xa8101du); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebp = eax;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a81066;
    esi = ebp;
    ecx = esi + 0x1u;
L_a81028:;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(esi));
    esi = (u32)(esi + 0x1u);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a81028; }
    esi = (u32)(esi - ecx);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a81066;
    edi = esi + 0x1u;
    { e.retslot(esp - 4, 0xa8103fu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa81049u); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = eax;
    e.sw32(esp + 0x4cu, edi);
    e.sw32(esp + 0x48u, esi);
    e.w8(esi + eax, 0x0u);
    if (zf) goto L_a81066;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa81063u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a81066:;
    ecx = esp + 0xd4u;
    { e.retslot(esp - 4, 0xa81072u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0xfcu;
    e.sw8(esp + 0x8fcu, 0x33u);
    { e.retslot(esp - 4, 0xa81086u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0xfcu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xd8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    e.sw8(esp + 0x904u, 0x34u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa810aau); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    eax = esp + 0xd4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x94u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa810beu); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a812aa;
    goto L_a810d0;
L_a810d0:;
    ecx = esp + 0xd4u;
    { e.retslot(esp - 4, 0xa810dcu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebp = 0u;
    esi = eax;
    e.sw32(esp + 0xacu, ebp);
    e.sw32(esp + 0xb0u, ebp);
    edx = eax + 0x1u;
L_a810f1:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a810f1; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb4u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8110bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0xb0u);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a8112b;
    ecx = e.sr32(esp + 0xacu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa81128u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a8112b:;
    ecx = esp + 0xfcu;
    e.sw8(esp + 0x8fcu, 0x35u);
    { e.retslot(esp - 4, 0xa8113fu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    esi = eax;
    e.sw32(esp + 0xa4u, ebp);
    e.sw32(esp + 0xa8u, ebp);
    edx = eax + 0x1u;
L_a81152:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a81152; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xacu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8116cu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0xa8u);
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a8118c;
    edx = e.sr32(esp + 0xa4u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa81189u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a8118c:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8fcu, 0x36u);
    eax = edi;
    if (!zf) goto L_a8119f;
    eax = 0xf8bbe0u;
L_a8119f:;
    ecx = e.sr32(esp + 0x44u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0xa4u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa811afu); CallRet r = e.call(0xa7ae00u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SoundListenerTable_FindIndexOrZero
    edi = eax;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_a81203;
    esi = edi + 0x1u;
    { u32 A = esi, B = (u32)(e.sr32(esp + 0x58u)); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_a811cc;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa811c8u); CallRet r = e.call(0xa7a9e0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SoundSamplePointers_Reserve
    ebx = e.sr32(esp + 0x54u);
L_a811cc:;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_a811f4;
    eax = e.sr32(esp + 0x50u);
    ecx = esi;
    eax = eax + ebx * 4;
    ecx = (u32)(ecx - ebx);
    goto L_a811e0;
L_a811e0:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a811ea;
    e.w32(eax, 0x0u);
L_a811ea:;
    eax = (u32)(eax + 0x4u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) { e.tick(); goto L_a811e0; }
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
L_a811f4:;
    if ((sf==of)) goto L_a811fd;
L_a811f6:;
    ebx = (u32)(ebx - 0x1u);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_a811f6; }
L_a811fd:;
    ebx = esi;
    e.sw32(esp + 0x54u, ebx);
L_a81203:;
    ecx = esp + 0xa4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x48u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa81214u); CallRet r = e.call(0xa7b120u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SoundSystem_FindChannelGroup
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edx = e.sr32(esp + 0x50u);
    e.w32(edx + edi * 4, eax);
    e.sw8(esp + 0x8fcu, 0x35u);
    if (zf) goto L_a81241;
    eax = e.sr32(esp + 0xa4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa8123au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa81241u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a81241:;
    ecx = e.sr32(esp + 0xb0u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8fcu, 0x34u);
    if (zf) goto L_a8126e;
    eax = e.sr32(esp + 0xacu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa81267u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa8126eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a8126e:;
    eax = esp + 0xfcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xd8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8128au); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    edx = esp + 0xd4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x94u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8129eu); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_a810d0; }
    edi = e.sr32(esp + 0x4cu);
L_a812aa:;
    esi = e.sr32(esp + 0x30u);
    eax = e.r32(esi + 0x8u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a812ca;
    eax = (u32)(eax + eax);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_a812c2;
    eax = 0x1u;
L_a812c2:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa812cau); CallRet r = e.call(0xa7fbd0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SoundConfiguredTypes_Reserve
L_a812ca:;
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(esi);
    eax = eax + eax * 4;
    ecx = ecx + eax * 4;
    e.sw32(esp + 0xc4u, ecx);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8fcu, 0x37u);
    if (zf) goto L_a812f2;
    edx = esp + 0x48u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa812f2u); CallRet r = e.call(0xa7fb50u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SoundConfiguredType_CopyConstruct
L_a812f2:;
    e.w32(esi + 0x4u, (u32)(e.r32(esi + 0x4u) + 0x1u));
    ecx = esp + 0xfcu;
    e.sw8(esp + 0x8fcu, 0x33u);
    { e.retslot(esp - 4, 0xa8130au); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xd4u;
    e.sw8(esp + 0x8fcu, 0x32u);
    { e.retslot(esp - 4, 0xa8131eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = e.sr32(esp + 0x58u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw8(esp + 0x8fcu, 0x38u);
    if ((sf==of)) goto L_a8136d;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_a8136d;
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8133au); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // operator_new
    esp = (u32)(esp + 0x4u);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    esi = eax;
    if ((zf||sf!=of)) goto L_a8135c;
    edx = e.sr32(esp + 0x50u);
    edx = (u32)(edx - esi);
    ecx = ebx;
L_a8134b:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a81354;
    ebp = e.r32(edx + eax);
    e.w32(eax, ebp);
L_a81354:;
    eax = (u32)(eax + 0x4u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) { e.tick(); goto L_a8134b; }
L_a8135c:;
    eax = e.sr32(esp + 0x50u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa81366u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x50u, esi);
L_a8136d:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf==of)) goto L_a81394;
    ecx = e.sr32(esp + 0x50u);
    eax = ecx + ebx * 4;
    ecx = ebx;
    { u32 A = ecx; u32 R = (u32)(0u - A); ecx = R; }
L_a81380:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a8138a;
    e.w32(eax, 0x0u);
L_a8138a:;
    eax = (u32)(eax + 0x4u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) { e.tick(); goto L_a81380; }
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
L_a81394:;
    if ((zf||sf!=of)) goto L_a8139d;
L_a81396:;
    ebx = (u32)(ebx - 0x1u);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((!zf&&sf==of)) { e.tick(); goto L_a81396; }
L_a8139d:;
    edx = e.sr32(esp + 0x50u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa813a7u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8fcu, 0x21u);
    if (zf) goto L_a813cd;
    eax = e.sr32(esp + 0x48u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa813c6u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa813cdu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a813cd:;
    eax = esp + 0x90u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x78u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa813e3u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    edx = esp + 0x5cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa813f1u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_a80ff4; }
L_a813f9:;
    ecx = esp + 0x90u;
    e.sw8(esp + 0x8fcu, 0x20u);
    { e.retslot(esp - 4, 0xa8140du); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x5cu;
    e.sw8(esp + 0x8fcu, 0x1fu);
    { e.retslot(esp - 4, 0xa8141eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x70u;
    e.sw8(esp + 0x8fcu, 0x0u);
    { e.retslot(esp - 4, 0xa8142fu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x428u;
    e.sw32(esp + 0x8fcu, 0xffffffffu);
    { e.retslot(esp - 4, 0xa81446u); CallRet r = e.call(0xb669a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Close_00b669a0
    ecx = e.sr32(esp + 0x8f4u);
    edi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xac5770 BSP_GuiLayer_ComposeScriptPath: 35 lenh exe, ret 0x4
template <int PC, class E> CallRet l_ac5770(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    esi = esp;
    edi = ecx + 0x100u;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, 0x0u);
    e.sw32(esp + 0x10u, esp);
    e.w32(esi, 0x0u);
    e.w32(esi + 0x4u, 0x0u);
    if (zf) goto L_ac57bf;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xac57a7u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ac57bf;
    ecx = e.r32(esi);
    edx = e.r32(edi + 0x4u);
    eax = e.r32(esi + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xac57bcu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ac57bf:;
    esi = e.sr32(esp + 0x18u);
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xac57cau); CallRet r = e.call(0xac5600u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiScreen_ComposeScriptPath
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xac6600 BSP_GuiLayer_ConstructFromScript: 162 lenh exe, ret 0xc
template <int PC, class E> CallRet l_ac6600(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb8a93u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x4e8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x30u, esi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xac662cu); CallRet r = e.call(0xaa9390u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_UIContext_Construct
    ebp = e.sr32(esp + 0x508u);
    x0 = X{{0u, 0u, 0u, 0u}};
    ebx = 0u;
    edi = esi + 0x100u;
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(esi, 0xd5be38u);
    e.w32(esi + 0xecu, ebx);
    e.w32(esi + 0xf0u, ebx);
    e.w8(esi + 0xf5u, (u8)ebx);
    e.w32(esi + 0xf8u, x0.u[0]);
    e.w32(esi + 0xfcu, ebx);
    e.sw32(esp + 0x500u, ebx);
    e.w32(edi, ebx);
    e.w32(edi + 0x4u, ebx);
    if (zf) goto L_ac6699;
    eax = e.r32(ebp);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xac6681u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebp), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ac6699;
    eax = e.r32(edi);
    ecx = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(ebp + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xac6696u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ac6699:;
    x0 = X{{e.r32(0xd7a2f0u), 0u, 0u, 0u}};
    x1 = X{{0u, 0u, 0u, 0u}};
    edx = (edx & 0xFFFFFF00u) | (u8)(e.sr8(esp + 0x510u));
    eax = e.sr32(esp + 0x50cu);
    e.w32(esi + 0x108u, ebx);
    e.w32(esi + 0x10cu, x0.u[0]);
    x0 = X{{e.r32(0xce3804u), 0u, 0u, 0u}};
    e.w32(esi + 0x110u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(esi + 0x114u, x0.u[0]);
    e.w32(esi + 0x118u, ebx);
    e.w32(esi + 0x11cu, x1.u[0]);
    e.w8(esi + 0x120u, (u8)edx);
    e.w8(esi + 0x121u, (u8)ebx);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0x504u, 0x1u);
    e.w32(esi + 0x20u, x0.u[0]);
    e.w32(esi + 0x24u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xac6714u); CallRet r = e.call(0xaa6720u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GuiWidget_SetSceneNode
    ecx = esp + 0x30u;
    { e.retslot(esp - 4, 0xac671du); CallRet r = e.call(0xb66bd0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Construct
    { u32 V = 0x65u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.sw8(esp + 0x504u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xac6730u); CallRet r = e.call(0xb6a020u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_Open
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    ecx = esp;
    e.sw32(esp + 0x1cu, esp);
    { u32 V = 0xd5cb64u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xac6744u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xac674du); CallRet r = e.call(0xac5600u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiScreen_ComposeScriptPath
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    e.sw8(esp + 0x508u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xac675fu); CallRet r = e.call(0xb69d40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaStateOwner_RunScriptWithOverrides
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x500u, 0x2u);
    if (zf) goto L_ac6786;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xac677fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xac6786u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ac6786:;
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xac6792u); CallRet r = e.call(0xac5770u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiLayer_ComposeScriptPath
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    e.sw8(esp + 0x508u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xac67a5u); CallRet r = e.call(0xb69d40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaStateOwner_RunScriptWithOverrides
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x500u, 0x2u);
    if (zf) goto L_ac67cc;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xac67c5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xac67ccu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ac67cc:;
    esp = (u32)(esp - 0x14u);
    edx = esp;
    e.sw32(esp + 0x24u, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xac67dfu); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0xac67e8u); CallRet r = e.call(0x4425c0u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_LuaReader_Construct
    ecx = 0xd5cb24u;
    eax = 0u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.sr32(esp + 0x20u);
    edx = e.r32(eax + 0x4u);
    ecx = esp + 0x20u;
    e.sw8(esp + 0x508u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xac6806u); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    eax = e.r32(esi);
    edx = e.r32(eax + 0x18u);
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xac6814u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.sr32(esp + 0x18u);
    edx = e.r32(eax + 0x8u);
    ecx = esp + 0x18u;
    { e.retslot(esp - 4, 0xac6821u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(esi + 0x4cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xac682au); CallRet r = e.call(0xb6d890u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Node_PropagateRootRegistration
    e.sw32(esp + 0x18u, 0xce44fcu);
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x500u, 0x6u);
    { e.retslot(esp - 4, 0xac6843u); CallRet r = e.call(0x441210u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObjectVector_Tidy
    ecx = esp + 0x30u;
    e.sw32(esp + 0x18u, 0xce374cu);
    e.sw8(esp + 0x500u, 0x1u);
    { e.retslot(esp - 4, 0xac685cu); CallRet r = e.call(0xb669a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Close_00b669a0
    ecx = e.sr32(esp + 0x4f8u);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x4f4u);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

}  // namespace lua_lift
