#pragma once
// SINH TU DONG boi tools\fxlift.py - khong sua tay
#include "ll_lift.h"
namespace lua_lift {

// 0x5c9b60 BSP_MissionTree_DestroyGroup: 53 lenh exe, ret 0x0
template <int PC, class E> CallRet l_5c9b60(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc732beu; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.sw32(esp + 0x4u, esi);
    ecx = esi + 0x24u;
    e.sw32(esp + 0x10u, 0x2u);
    { e.retslot(esp - 4, 0x5c9b8du); CallRet r = e.call(0x5c9370u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    eax = e.r32(esi + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x10u, 0x1u);
    if (zf) goto L_5c9baf;
    ecx = e.r32(esi + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c9ba8u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c9bafu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_5c9baf:;
    eax = e.r32(esi + 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x10u, 0x0u);
    if (zf) goto L_5c9bd1;
    ecx = e.r32(esi + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c9bcau); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c9bd1u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_5c9bd1:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, 0xffffffffu);
    if (zf) goto L_5c9bf5;
    esi = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c9beeu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c9bf5u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_5c9bf5:;
    ecx = e.sr32(esp + 0x8u);
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x5ca300 BSP_MissionTree_CopyGroupRange: 42 lenh exe, ret 0x10
template <int PC, class E> CallRet l_5ca300(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc73341u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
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
L_5ca330:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_5ca37c;
    e.sw32(ebp - 0x1cu, esi);
    e.sw32(ebp - 0x20u, esi);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(ebp - 0x4u, 0x1u);
    if (zf) goto L_5ca34d;
    eax = e.sr32(ebp + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5ca34du); CallRet r = e.call(0x5c9830u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_MissionGroup_CopyConstruct
L_5ca34d:;
    edi = (u32)(edi - 0x1u);
    esi = (u32)(esi + 0x34u);
    e.sw8(ebp - 0x4u, (u8)ebx);
    e.sw32(ebp - 0x14u, esi);
    e.tick(); goto L_5ca330;
L_5ca37c:;
    ecx = e.sr32(ebp - 0xcu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0x5ca900 BSP_MissionTreeScreen_Destruct: 26 lenh exe, ret 0x0
template <int PC, class E> CallRet l_5ca900(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc733dau; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.sw32(esp + 0x8u, esi);
    e.w32(esi, 0xcf170cu);
    e.w32(esi + 0x8u, 0xcf16f8u);
    ecx = esi + 0x24u;
    e.sw32(esp + 0x14u, 0x2u);
    { e.retslot(esp - 4, 0x5ca93cu); CallRet r = e.call(0x5c9370u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ecx = esi + 0x14u;
    e.sw8(esp + 0x14u, 0x1u);
    { e.retslot(esp - 4, 0x5ca949u); CallRet r = e.call(0x5ca520u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ecx = esi;
    e.w32(esi + 0x8u, 0xceb0fcu);
    e.sw32(esp + 0x14u, 0xffffffffu);
    { e.retslot(esp - 4, 0x5ca95fu); CallRet r = e.call(0x4f71a0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_FrontEndScreen_Destruct
    ecx = e.sr32(esp + 0xcu);
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x5e2f00 BSP_Game_SyncLobbySettingsFromLua: 236 lenh exe, ret 0x0
template <int PC, class E> CallRet l_5e2f00(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc74f38u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x54u);
    eax = e.r32(0xe08904u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5e2f2fu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(0xe188a8u);
    edx = esp + 0x30u;
    ecx = (u32)(ecx + 0x1a0cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x68u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5e2f4du); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x68u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5e2f5eu); CallRet r = e.call(0xb67350u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_SetNil
    ecx = esp + 0x30u;
    e.sw8(esp + 0x64u, 0x0u);
    { e.retslot(esp - 4, 0x5e2f6cu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x64u, 0xffffffffu);
    if (zf) goto L_5e2f93;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5e2f8cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5e2f93u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_5e2f93:;
    ecx = e.r32(0xe188a8u);
    { u32 A = e.r32(ecx + 0x1fe4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_5e2fc5;
    { u8 A = e.r8(ecx + 0x61cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_5e2fce;
    e.w8(0xe0c978u, 0x1u);
    e.w8(0xe17bf2u, 0x0u);
    e.w8(0xe08880u, 0x1u);
    goto L_5e321f;
L_5e2fc5:;
    { u8 A = e.r8(ecx + 0x61cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5e2fe2;
L_5e2fce:;
    { e.retslot(esp - 4, 0x5e2fd3u); CallRet r = e.call(0x4bca50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_Game_GetEffectiveGameMode
    { u32 A = eax, B = (u32)(0x3u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.w32(0xe19564u, eax);
    if (!(cf||zf)) goto L_5e2fe2;
    e.w32(0xe19568u, eax);
L_5e2fe2:;
    { u32 A = e.r32(0xe19584u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edx = (edx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u32 A = e.r32(0xe1958cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w8(0xe0c978u, (u8)edx);
    edx = e.r32(0xe08904u);
    eax = (eax & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u32 A = e.r32(0xe19588u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = (ecx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    e.w8(0xe08880u, (u8)ecx);
    ecx = esp + 0x14u;
    e.w8(0xe17bf2u, (u8)eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5e3021u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(0xe188a8u);
    eax = esp + 0x44u;
    ecx = (u32)(ecx + 0x1a0cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x68u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5e303fu); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x68u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5e3050u); CallRet r = e.call(0xb67580u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_SetNewTable
    ecx = esp + 0x44u;
    e.sw8(esp + 0x64u, 0x2u);
    { e.retslot(esp - 4, 0x5e305eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x64u, 0xffffffffu);
    if (zf) goto L_5e3085;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5e307eu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5e3085u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_5e3085:;
    ecx = e.r32(0xe188a8u);
    edx = esp + 0x44u;
    ecx = (u32)(ecx + 0x1a0cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5e309bu); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    ecx = e.r32(0xe08904u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x34u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw32(esp + 0x6cu, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5e30b6u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x6u);
    ecx = esp + 0x44u;
    e.sw8(esp + 0x64u, (u8)ebx);
    { e.retslot(esp - 4, 0x5e30c5u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    esi = 0u;
L_5e30c7:;
    { u32 A = esi, B = (u32)(0xdu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5e31fc;
    ecx = esi;
    { e.retslot(esp - 4, 0x5e30d7u); CallRet r = e.call(0x5d5500u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LobbySettings_MenuRowForSlot
    { u32 A = eax, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_5e3122;
    { u32 A = esi, B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5e3122;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_5e3122;
    eax = e.r32(esi * 4 + 0xe08908u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5e30f6u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.sw8(esp + 0x68u, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5e3109u); CallRet r = e.call(0xb67350u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_SetNil
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x64u, (u8)ebx);
    if (zf) goto L_5e31fc;
    ecx = e.sr32(esp + 0x18u);
    goto L_5e31e9;
L_5e3122:;
    e.sw32(esp + 0xcu, 0x0u);
    e.sw32(esp + 0x10u, esi);
    { e.retslot(esp - 4, 0x5e3133u); CallRet r = e.call(0x576b10u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_MultiLobbyOptionRegistry_GetSingleton
    edx = esp + 0xcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5e3145u); CallRet r = e.call(0x575fd0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5e314cu); CallRet r = e.call(0x573410u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = e.r32(eax), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5e31b7;
    eax = e.r32(esi * 4 + 0xe08908u);
    edx = e.r32(esi * 4 + 0xe1955cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw32(esp + 0x14u, edx);
    e.sw32(esp + 0x10u, esi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5e3171u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw8(esp + 0x64u, 0x7u);
    { e.retslot(esp - 4, 0x5e317bu); CallRet r = e.call(0x576b10u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_MultiLobbyOptionRegistry_GetSingleton
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5e318du); CallRet r = e.call(0x575fd0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5e3194u); CallRet r = e.call(0x573410u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.r32(eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5e31a5u); CallRet r = e.call(0xb67460u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetNativeStringInteger
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x64u, (u8)ebx);
    if (zf) goto L_5e31fc;
    ecx = e.sr32(esp + 0x20u);
    goto L_5e31e9;
L_5e31b7:;
    edx = esi;
    ecx = esp + 0x28u;
    { e.retslot(esp - 4, 0x5e31c2u); CallRet r = e.call(0x5e2320u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LobbySettings_FormatOptionLabel
    edx = e.r32(esi * 4 + 0xe08908u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    e.sw8(esp + 0x6cu, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5e31d9u); CallRet r = e.call(0xb67630u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetString
    eax = e.sr32(esp + 0x2cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x64u, (u8)ebx);
    if (zf) goto L_5e31fc;
    ecx = e.sr32(esp + 0x28u);
L_5e31e9:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5e31f5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5e31fcu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_5e31fc:;
    esi = (u32)(esi + 0x1u);
    { u32 A = esi, B = (u32)(0xeu); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_5e30c7; }
    ecx = esp + 0x30u;
    e.sw32(esp + 0x64u, 0xffffffffu);
    { e.retslot(esp - 4, 0x5e3219u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.r32(0xe188a8u);
L_5e321f:;
    { e.retslot(esp - 4, 0x5e3224u); CallRet r = e.call(0x4bca50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_Game_GetEffectiveGameMode
    { u32 A = eax, B = (u32)(0x3u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) goto L_5e3262;
    eax = e.r32(0xe19570u);
    e.sw32(esp + 0x10u, eax);
    e.sw32(esp + 0xcu, 0x5u);
    { e.retslot(esp - 4, 0x5e323fu); CallRet r = e.call(0x576b10u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_MultiLobbyOptionRegistry_GetSingleton
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5e3251u); CallRet r = e.call(0x575fd0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5e3258u); CallRet r = e.call(0x573410u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.r32(eax);
    eax = (u32)(eax + eax);
    x0.u[0] = bitsf((float)(i32)(eax));
    goto L_5e326a;
L_5e3262:;
    x0 = X{{e.r32(0xce396cu), 0u, 0u, 0u}};
L_5e326a:;
    ecx = e.sr32(esp + 0x5cu);
    esi = e.sr32(esp); esp += 4;
    e.w32(0xe0cfb4u, x0.u[0]);
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x5ed5d0 BSP_HudObjectivesScreen_SetExpanded: 45 lenh exe, ret 0x4
template <int PC, class E> CallRet l_5ed5d0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u8 A = e.r8(esi + 0xcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_5ed65f;
    ecx = e.r32(esi + 0x34u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0xcu);
    e.w8(esi + 0x70u, (u8)ebx);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x60u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5ed5f0u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = e.r8(esi + 0x70u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5ed626;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x39u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5ed5ffu); CallRet r = e.call(0x4f8670u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_FrontEndScreens_SetLevel3Set
    eax = e.r32(0xe188a8u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x14u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x5ed610u); CallRet r = e.call(0x4d8b70u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_GameInputContexts_PushLevel_004d8b70
    ecx = e.r32(0xe198c4u);
    ecx = e.r32(ecx + 0xc8u);
    esp = (u32)(esp + 0x18u);
    { e.retslot(esp - 4, 0x5ed624u); CallRet r = e.call(0x5290d0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_HudCounters_HideAllA6
    goto L_5ed64a;
L_5ed626:;
    edx = e.r32(0xe198c4u);
    ecx = e.r32(edx + 0xbcu);
    { e.retslot(esp - 4, 0x5ed637u); CallRet r = e.call(0x6529e0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_5ed64a;
    ecx = e.r32(0xe198c4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5ed64au); CallRet r = e.call(0x68ab80u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_InGameInterface_CollapseOverlays
L_5ed64a:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp); esp += 4;
    if (!zf) goto L_5ed65f;
    eax = e.r32(0xe198c4u);
    ecx = e.r32(eax + 0xc8u);
    { e.retslot(esp - 4, 0x5ed65fu); CallRet r = e.call(0x529350u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_HudCounters_RestoreHiddenA6
L_5ed65f:;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x5ee440 BSP_HudObjectivesScreen_Construct: 25 lenh exe, ret 0x0
template <int PC, class E> CallRet l_5ee440(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc7585eu; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { e.retslot(esp - 4, 0x5ee45eu); CallRet r = e.call(0x4f7180u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_FrontEndScreen_Construct
    e.w32(esi + 0x8u, 0xceb0fcu);
    eax = 0u;
    e.w32(esi, 0xcf2d20u);
    e.w32(esi + 0x8u, 0xcf2d0cu);
    e.w32(esi + 0x44u, eax);
    e.w32(esi + 0x48u, eax);
    e.w32(esi + 0x4cu, eax);
    ecx = e.sr32(esp + 0x8u);
    e.w32(esi + 0x54u, eax);
    e.w32(esi + 0x58u, eax);
    e.w32(esi + 0x5cu, eax);
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x5eea00 BSP_HudObjectivesScreen_Enter: 429 lenh exe, ret 0x0
template <int PC, class E> CallRet l_5eea00(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc758e8u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x18u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ebx = 0u;
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5eea3au); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5eea58;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf2e40u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5eea55u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5eea58:;
    ecx = e.r32(esi + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5eea6bu); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x14u, eax);
    eax = e.sr32(esp + 0x14u);
    edi = (u32)(edi | 0xffffffffu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, edi);
    if (zf) goto L_5eea94;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5eea8du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5eea94u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_5eea94:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xdu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5eeaa9u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5eeac7;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf2e30u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5eeac4u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5eeac7:;
    ecx = e.r32(esi + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5eeadeu); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x18u, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, edi);
    if (zf) goto L_5eeb04;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5eeafdu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5eeb04u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_5eeb04:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x11u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5eeb19u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5eeb37;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf2e1cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5eeb34u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5eeb37:;
    ecx = e.r32(esi + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5eeb4eu); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x1cu, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, edi);
    if (zf) goto L_5eeb74;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5eeb6du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5eeb74u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_5eeb74:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5eeb89u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5eeba7;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf2e0cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5eeba4u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5eeba7:;
    ecx = e.r32(esi + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5eebbeu); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x20u, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, edi);
    if (zf) goto L_5eebe4;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5eebddu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5eebe4u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_5eebe4:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x14u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5eebf9u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5eec17;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf2df4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5eec14u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5eec17:;
    ecx = e.r32(esi + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5eec2eu); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x24u, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, edi);
    if (zf) goto L_5eec54;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5eec4du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5eec54u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_5eec54:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x13u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5eec69u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5eec87;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf2de0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5eec84u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5eec87:;
    ecx = e.r32(esi + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5eec9eu); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x2cu, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, edi);
    if (zf) goto L_5eecc4;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5eecbdu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5eecc4u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_5eecc4:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x15u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5eecd9u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5eecf7;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf2dc8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5eecf4u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5eecf7:;
    ecx = e.r32(esi + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5eed0eu); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x30u, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, edi);
    if (zf) goto L_5eed34;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5eed2du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5eed34u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_5eed34:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x18u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5eed49u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5eed67;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf2dacu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5eed64u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5eed67:;
    ecx = e.r32(esi + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5eed7eu); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x34u, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, edi);
    if (zf) goto L_5eeda4;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5eed9du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5eeda4u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_5eeda4:;
    eax = e.r32(esi + 0x34u);
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xce3804u), 0u, 0u, 0u}};
    e.w32(eax + 0x12cu, x0.u[0]);
    e.w32(eax + 0x130u, x1.u[0]);
    e.w32(eax + 0x134u, x0.u[0]);
    ecx = e.r32(esi + 0x34u);
    { u32 V = 0x696540u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5eedd7u); CallRet r = e.call(0xa9ac70u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GuiListbox_SetInputFilter
    ecx = e.r32(esi + 0x34u);
    eax = esi + 0x8u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5eede3u); CallRet r = e.call(0xa9ac40u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GuiListbox_SetListener
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1du; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5eedf8u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5eee16;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf2d8cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5eee13u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5eee16:;
    ecx = e.r32(esi + 0x34u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5eee2du); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x38u, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, edi);
    if (zf) goto L_5eee53;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5eee4cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5eee53u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_5eee53:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5eee68u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5eee86;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf2d7cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5eee83u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5eee86:;
    ecx = e.r32(esi + 0x34u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5eee9du); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x3cu, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, edi);
    if (zf) goto L_5eeec3;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5eeebcu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5eeec3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_5eeec3:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x16u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, ebx);
    e.sw32(esp + 0x24u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5eeed8u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5eeef6;
    ecx = e.sr32(esp + 0x18u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf2d64u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5eeef3u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5eeef6:;
    ecx = e.r32(esi + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, 0xau);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5eef0du); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    e.w32(esi + 0x28u, eax);
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, edi);
    if (zf) goto L_5eef33;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5eef2cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5eef33u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_5eef33:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(esi + 0x6cu, ebx);
    e.w32(esi + 0x68u, ebx);
    e.w8(esi + 0x70u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5eef44u); CallRet r = e.call(0x5ed5d0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_HudObjectivesScreen_SetExpanded
    ecx = esi;
    { e.retslot(esp - 4, 0x5eef4bu); CallRet r = e.call(0x5ee520u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_HudObjectivesScreen_RefreshRows
    ecx = e.sr32(esp + 0x24u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x5eef60 BSP_HudObjectivesScreen_Update: 375 lenh exe, ret 0x4
template <int PC, class E> CallRet l_5eef60(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x40u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0x6cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebx = 0x1u;
    if (zf) goto L_5eefcf;
    { u32 A = e.r32(esi + 0x68u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5eefc6;
    e.w32(esi + 0x68u, eax);
    edi = 0u;
    edi = edi;
L_5eef80:;
    ecx = e.r32(esi + 0x54u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_5eefba;
    eax = e.r32(esi + 0x58u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_5eefba;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_5eefa3;
    eax = e.r32(esi + 0x58u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_5eefa8;
L_5eefa3:;
    { e.retslot(esp - 4, 0x5eefa8u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_5eefa8:;
    eax = e.r32(esi + 0x54u);
    ecx = e.r32(eax + edi * 4);
    { u32 A = ecx, B = (u32)(e.r32(esi + 0x68u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_5eefb6;
    e.w32(esi + 0x60u, edi);
L_5eefb6:;
    edi = (u32)(edi + ebx);
    e.tick(); goto L_5eef80;
L_5eefba:;
    edx = e.r32(esi + 0x60u);
    ecx = e.r32(esi + 0x34u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5eefc6u); CallRet r = e.call(0xa9c7c0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiListbox_SelectIndex
L_5eefc6:;
    e.w32(esi + 0x6cu, 0x0u);
    goto L_5eefff;
L_5eefcf:;
    ecx = e.r32(0xe188a8u);
    { u32 V = 0x4bu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5eefdcu); CallRet r = e.call(0x4c43c0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_InputAction_WasPressedThisFrame
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_5eeff6;
    eax = e.r32(0xe18d1cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_5eeff6;
    ecx = e.r32(0xe18d20u);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); zf = R == 0; ecx = R; }
    if (!zf) goto L_5eefff;
L_5eeff6:;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5eefffu); CallRet r = e.call(0x5ed5d0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_HudObjectivesScreen_SetExpanded
L_5eefff:;
    ecx = e.r32(0xe188a8u);
    { u32 V = 0xc8u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5ef00fu); CallRet r = e.call(0x4c43c0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_InputAction_WasPressedThisFrame
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_5ef028;
    edx = e.r32(esi + 0x34u);
    { u8 A = e.r8(edx + 0x85u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    ecx = esi;
    eax = (eax & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5ef028u); CallRet r = e.call(0x5ed5d0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_HudObjectivesScreen_SetExpanded
L_5ef028:;
    { u8 A = e.r8(esi + 0x65u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_5ef035;
    ecx = esi;
    { e.retslot(esp - 4, 0x5ef035u); CallRet r = e.call(0x5ee520u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_HudObjectivesScreen_RefreshRows
L_5ef035:;
    { u8 A = e.r8(esi + 0x70u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5ef2a5;
    { u8 A = e.r8(esi + 0x64u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5ef152;
    ecx = e.r32(0xe188a8u);
    { u32 V = 0xc9u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5ef059u); CallRet r = e.call(0x4c43c0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_InputAction_WasPressedThisFrame
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_5ef07f;
    ecx = e.r32(esi + 0x34u);
    { e.retslot(esp - 4, 0x5ef065u); CallRet r = e.call(0xa9ac50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // 
    ecx = e.r32(esi + 0x34u);
    edi = e.r32(eax + 0x8u);
    { e.retslot(esp - 4, 0x5ef070u); CallRet r = e.call(0xa9c920u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_GuiListbox_GetSelectedIndex
    eax = (u32)(eax + ebx);
    edx = 0u;
    if (!div32(eax, edx, edi)) return e.trap(0x5ef074u);
    ecx = e.r32(esi + 0x34u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5ef07fu); CallRet r = e.call(0xa9c7c0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiListbox_SelectIndex
L_5ef07f:;
    ecx = e.r32(esi + 0x34u);
    { e.retslot(esp - 4, 0x5ef087u); CallRet r = e.call(0xa9c920u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_GuiListbox_GetSelectedIndex
    edi = eax;
    e.w32(esi + 0x60u, edi);
    ecx = e.r32(esi + 0x54u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_5ef09f;
    eax = e.r32(esi + 0x58u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_5ef0a4;
L_5ef09f:;
    { e.retslot(esp - 4, 0x5ef0a4u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_5ef0a4:;
    ecx = e.r32(esi + 0x54u);
    edx = e.r32(ecx + edi * 4);
    ecx = e.r32(esi + 0x28u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + 0xcu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5ef0b7u); CallRet r = e.call(0xabaed0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedSource
    ecx = e.r32(esi + 0x54u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.r32(esi + 0x60u);
    if (zf) goto L_5ef0cd;
    eax = e.r32(esi + 0x58u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_5ef0d2;
L_5ef0cd:;
    { e.retslot(esp - 4, 0x5ef0d2u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_5ef0d2:;
    eax = e.r32(esi + 0x54u);
    ecx = e.r32(eax + edi * 4);
    ecx = (u32)(ecx + 0xcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x28u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5ef0e5u); CallRet r = e.call(0xabaed0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedSource
    ecx = e.r32(esi + 0x44u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.r32(esi + 0x60u);
    if (zf) goto L_5ef0fb;
    eax = e.r32(esi + 0x48u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_5ef100;
L_5ef0fb:;
    { e.retslot(esp - 4, 0x5ef100u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_5ef100:;
    edx = e.r32(esi + 0x44u);
    ecx = esp + 0x3cu;
    eax = edx + edi * 4;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5ef112u); CallRet r = e.call(0xaa6750u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_GetResolvedPosition
    s0 = ld(e.rf(eax + 0x4u));
    s1 = 0.0;
    ecx = e.r32(esi + 0x3cu);
    s0 = xadd<PC>(s0, s1);
    edx = esp + 0x1cu;
    { double T = s1; s1 = s0; s0 = T; }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.rf(eax + 0x8u));
    s1 = xsub<PC>(s1, e.r64f(0xd7a210u));
    e.swf(esp + 0x14u, st32(s1));
    s0 = xadd<PC>(s0, ld(e.rf(eax)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp + 0x28u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5ef14fu); CallRet r = e.call(0xaa8240u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_SetResolvedPosition
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    goto L_5ef162;
L_5ef152:;
    ecx = e.r32(esi + 0x28u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf2e50u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5ef160u); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
L_5ef162:;
    ecx = e.r32(esi + 0x3cu);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x34u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5ef16cu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.r32(esi + 0x1cu);
    eax = esp + 0x2cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5ef179u); CallRet r = e.call(0xaa6750u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_GetResolvedPosition
    ecx = e.r32(esi + 0x1cu);
    { e.retslot(esp - 4, 0x5ef181u); CallRet r = e.call(0xaa6740u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_GuiWidget_GetSize
    s0 = ld(e.rf(eax + 0x4u));
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    ecx = esp + 0x10u;
    s0 = xadd<PC>(s0, e.r64f(0xd7a318u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x20u);
    e.sw32(esp + 0x20u, x0.u[0]);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s0 = xadd<PC>(s0, e.r64f(0xd7a258u));
    e.swf(esp + 0x1cu, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5ef1c7u); CallRet r = e.call(0xaa8240u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_SetResolvedPosition
    eax = e.r32(esi + 0x28u);
    edx = e.r32(eax + 0x108u);
    ecx = (u32)(i32)(int16_t)e.r16(edx + 0x14u);
    e.sw32(esp + 0x10u, ecx);
    edx = e.r32(eax + 0x110u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    s0 = (double)(i32)e.sr32(esp + 0x10u);
    s0 = xdiv<PC>(s0, e.r64f(0xcef1b8u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = (double)(i32)e.r32(eax + 0x110u);
    if ((sf==of)) goto L_5ef200;
    s1 = xadd<PC>(s1, ld(e.rf(0xce3978u)));
L_5ef200:;
    ecx = e.r32(esi + 0x20u);
    s0 = xmul<PC>(s0, s1);
    e.swf(esp + 0xcu, st32(s0));
    { e.retslot(esp - 4, 0x5ef20eu); CallRet r = e.call(0xaa6740u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_GuiWidget_GetSize
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0xcu));
    ecx = e.r32(esi + 0x20u);
    e.swf(esp + 0x14u, st32(s0));
    e.sw32(esp + 0x10u, x0.u[0]);
    eax = e.r32(ecx);
    eax = e.r32(eax + 0x58u);
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5ef22fu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    s0 = ld(e.srf(esp + 0x20u));
    s0 = xadd<PC>(s0, s0);
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x24u);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x34u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s0 = xadd<PC>(s0, e.r64f(0xd7a258u));
    e.swf(esp + 0x1cu, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5ef270u); CallRet r = e.call(0xaa8240u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_SetResolvedPosition
    s0 = ld(e.srf(esp + 0x2cu));
    ecx = e.r32(esi + 0x28u);
    s0 = xadd<PC>(s0, e.r64f(0xd7a2f8u));
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s0 = xsub<PC>(s0, e.r64f(0xce3dc0u));
    e.swf(esp + 0x1cu, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5ef2a5u); CallRet r = e.call(0xaa8240u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_SetResolvedPosition
L_5ef2a5:;
    edi = 0u;
L_5ef2a7:;
    ecx = e.r32(esi + 0x54u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    x0 = X{{0u, 0u, 0u, 0u}};
    if (zf) goto L_5ef433;
    eax = e.r32(esi + 0x58u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_5ef433;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_5ef2dd;
    eax = e.r32(esi + 0x58u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_5ef2ed;
L_5ef2dd:;
    { e.retslot(esp - 4, 0x5ef2e2u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    x0 = X{{0u, 0u, 0u, 0u}};
L_5ef2ed:;
    eax = e.r32(esi + 0x54u);
    ecx = e.r32(eax + edi * 4);
    { u32 A = e.r32(ecx + 0x1cu), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_5ef33d;
    x2 = X{{e.r32(0xcf2e4cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x2cu, x0.u[0]);
    edx = e.sr32(esp + 0x2cu);
    e.sw32(esp + 0x30u, x2.u[0]);
    eax = e.sr32(esp + 0x30u);
    e.sw32(esp + 0x34u, x0.u[0]);
    ecx = e.sr32(esp + 0x34u);
    e.sw32(esp + 0x38u, x1.u[0]);
    e.sw32(esp + 0x3cu, edx);
    edx = e.sr32(esp + 0x38u);
    e.sw32(esp + 0x40u, eax);
    e.sw32(esp + 0x44u, ecx);
    e.sw32(esp + 0x48u, edx);
    goto L_5ef402;
L_5ef33d:;
    ecx = e.r32(esi + 0x54u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_5ef350;
    eax = e.r32(esi + 0x58u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_5ef360;
L_5ef350:;
    { e.retslot(esp - 4, 0x5ef355u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    x0 = X{{0u, 0u, 0u, 0u}};
L_5ef360:;
    eax = e.r32(esi + 0x54u);
    ecx = e.r32(eax + edi * 4);
    { u32 A = e.r32(ecx + 0x1cu), B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_5ef3ae;
    x2 = X{{e.r32(0xcee07cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x1cu, x2.u[0]);
    edx = e.sr32(esp + 0x1cu);
    e.sw32(esp + 0x20u, x0.u[0]);
    eax = e.sr32(esp + 0x20u);
    e.sw32(esp + 0x24u, x0.u[0]);
    ecx = e.sr32(esp + 0x24u);
    e.sw32(esp + 0x28u, x1.u[0]);
    e.sw32(esp + 0x3cu, edx);
    edx = e.sr32(esp + 0x28u);
    e.sw32(esp + 0x40u, eax);
    e.sw32(esp + 0x44u, ecx);
    e.sw32(esp + 0x48u, edx);
    goto L_5ef402;
L_5ef3ae:;
    { u8 A = e.r8(0xe1962cu), B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_5ef3dc;
    e.w32(0xe1962cu, (u32)(e.r32(0xe1962cu) | ebx));
    e.w32(0xe1961cu, x1.u[0]);
    e.w32(0xe19620u, x1.u[0]);
    e.w32(0xe19624u, x1.u[0]);
    e.w32(0xe19628u, x1.u[0]);
L_5ef3dc:;
    eax = e.r32(0xe1961cu);
    ecx = e.r32(0xe19620u);
    edx = e.r32(0xe19624u);
    e.sw32(esp + 0x3cu, eax);
    eax = e.r32(0xe19628u);
    e.sw32(esp + 0x40u, ecx);
    e.sw32(esp + 0x44u, edx);
    e.sw32(esp + 0x48u, eax);
L_5ef402:;
    ecx = e.r32(esi + 0x44u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_5ef415;
    eax = e.r32(esi + 0x48u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_5ef41a;
L_5ef415:;
    { e.retslot(esp - 4, 0x5ef41au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_5ef41a:;
    ecx = e.r32(esi + 0x44u);
    ecx = e.r32(ecx + edi * 4);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x50u);
    eax = esp + 0x3cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5ef42cu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edi = (u32)(edi + ebx);
    e.tick(); goto L_5ef2a7;
L_5ef433:;
    ecx = e.r32(esi + 0x14u);
    edx = (u32)e.r8(esi + 0x70u);
    eax = e.r32(ecx);
    eax = e.r32(eax + 0x34u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5ef442u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(esi + 0x70u));
    s0 = 1.0;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x3cu);
    e.swf(esp, st32(s0));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5ef456u); CallRet r = e.call(0x6dbac0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_GuiElement_ApplyHighlightPulse
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x40u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x626c50 BSP_LuaOptionTables_ApplyDefaultStrings: 748 lenh exe, ret 0x0
template <int PC, class E> CallRet l_626c50(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x18u);
    ecx = e.r32(0xe188a8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x626c62u); CallRet r = e.call(0x4b4750u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_MissionScoring_GetCommitRecord
    ecx = e.r32(eax + 0x250u);
    edx = e.r32(0xe196d4u);
    edi = e.r32(0xe1973cu);
    esi = 0u;
    { u32 A = e.r32(eax + 0x1e4u), B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14u, ecx);
    ecx = e.r32(0xe196d0u);
    e.sw32(esp + 0x10u, eax);
    if (zf) goto L_627170;
L_626c90:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_626dd0;
    eax = edx;
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_626dd0;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_626cb9;
    eax = e.r32(0xe19740u);
    eax = (u32)(eax - edi);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_626cd0;
L_626cb9:;
    { e.retslot(esp - 4, 0x626cbeu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    edx = e.r32(0xe196d4u);
    ecx = e.r32(0xe196d0u);
    edi = e.r32(0xe1973cu);
L_626cd0:;
    eax = e.sr32(esp + 0x14u);
    { u32 A = e.r32(edi + esi * 4), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_626dc8;
    ebx = e.r32(0xe1976cu);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_626cf5;
    eax = e.r32(0xe19770u);
    eax = (u32)(eax - ebx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_626d0c;
L_626cf5:;
    { e.retslot(esp - 4, 0x626cfau); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    edx = e.r32(0xe196d4u);
    ecx = e.r32(0xe196d0u);
    ebx = e.r32(0xe1976cu);
L_626d0c:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = ebx + esi * 8;
    if (zf) goto L_626d1c;
    edx = (u32)(edx - ecx);
    { u32 A = edx; u32 R = (u32)((i32)A >> 3); edx = R; }
    { u32 A = esi, B = (u32)(edx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_626d27;
L_626d1c:;
    { e.retslot(esp - 4, 0x626d21u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    ecx = e.r32(0xe196d0u);
L_626d27:;
    ebp = e.sr32(esp + 0x10u);
    eax = ecx + esi * 8;
    ebp = (u32)(ebp + 0x204u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x626d3cu); CallRet r = e.call(0x625f50u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_StringIntMap_Subscript_00625f50
    edi = eax;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_626d66;
    ecx = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x626d4eu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_626d66;
    edx = e.r32(edi);
    eax = e.r32(ebx + 0x4u);
    ecx = e.r32(edi + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x626d63u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_626d66:;
    edi = e.r32(0xe196d0u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_626d7e;
    eax = e.r32(0xe196d4u);
    eax = (u32)(eax - edi);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_626d89;
L_626d7e:;
    { e.retslot(esp - 4, 0x626d83u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    edi = e.r32(0xe196d0u);
L_626d89:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe196fcu;
    edi = edi + esi * 8;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x626d9cu); CallRet r = e.call(0x48f930u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = eax;
    { e.retslot(esp - 4, 0x626da3u); CallRet r = e.call(0x48f230u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    { u8 A = (u8)eax; u8 R = (u8)(0u - A); cf = A != 0; eax = (eax & 0xFFFFFF00u) | (u8)(R); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = eax; u32 R = (u32)(0u - A); eax = R; }
    ebx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x626db3u); CallRet r = e.call(0x625f50u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_StringIntMap_Subscript_00625f50
    e.w32(eax + 0x8u, ebx);
    edx = e.r32(0xe196d4u);
    ecx = e.r32(0xe196d0u);
    edi = e.r32(0xe1973cu);
L_626dc8:;
    esi = (u32)(esi + 0x1u);
    e.tick(); goto L_626c90;
L_626dd0:;
    edx = e.r32(0xe196e4u);
    ecx = e.r32(0xe196e0u);
    edi = e.r32(0xe1974cu);
    esi = 0u;
L_626de4:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_626f9f;
    eax = edx;
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_626f9f;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_626e0d;
    eax = e.r32(0xe19750u);
    eax = (u32)(eax - edi);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_626e24;
L_626e0d:;
    { e.retslot(esp - 4, 0x626e12u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    edx = e.r32(0xe196e4u);
    ecx = e.r32(0xe196e0u);
    edi = e.r32(0xe1974cu);
L_626e24:;
    eax = e.sr32(esp + 0x14u);
    { u32 A = e.r32(edi + esi * 4), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_626f97;
    ebx = e.r32(0xe1977cu);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_626e49;
    eax = e.r32(0xe19780u);
    eax = (u32)(eax - ebx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_626e60;
L_626e49:;
    { e.retslot(esp - 4, 0x626e4eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    edx = e.r32(0xe196e4u);
    ecx = e.r32(0xe196e0u);
    ebx = e.r32(0xe1977cu);
L_626e60:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = ebx + esi * 8;
    if (zf) goto L_626e70;
    edx = (u32)(edx - ecx);
    { u32 A = edx; u32 R = (u32)((i32)A >> 3); edx = R; }
    { u32 A = esi, B = (u32)(edx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_626e7b;
L_626e70:;
    { e.retslot(esp - 4, 0x626e75u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    ecx = e.r32(0xe196e0u);
L_626e7b:;
    eax = ecx + esi * 8;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x210u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x626e8eu); CallRet r = e.call(0x625f50u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_StringIntMap_Subscript_00625f50
    edi = eax;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_626eb8;
    ecx = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x626ea0u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_626eb8;
    edx = e.r32(edi);
    eax = e.r32(ebx + 0x4u);
    ecx = e.r32(edi + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x626eb5u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_626eb8:;
    edi = e.r32(0xe19718u);
    { u32 A = edi, B = (u32)(e.r32(0xe1971cu)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_626ecb;
    { e.retslot(esp - 4, 0x626ecbu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_626ecb:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x24u, edi);
    e.sw32(esp + 0x28u, 0x0u);
    e.sw32(esp + 0x20u, 0xe19710u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x626ee9u); CallRet r = e.call(0x48d3b0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_BitIterator_Advance_0048D3B0
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x20u);
    if (!zf) goto L_626f01;
    { e.retslot(esp - 4, 0x626efau); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    { e.retslot(esp - 4, 0x626effu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    goto L_626f05;
L_626f01:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_626f0a;
L_626f05:;
    { e.retslot(esp - 4, 0x626f0au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_626f0a:;
    ebp = e.r32(edi + 0x8u);
    { u32 A = ebp, B = (u32)(e.r32(edi + 0xcu)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_626f17;
    { e.retslot(esp - 4, 0x626f17u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_626f17:;
    edx = ebx;
    edx = (u32)(edx - ebp);
    ebp = e.sr32(esp + 0x24u);
    { u32 A = edx; u32 R = (u32)((i32)A >> 2); edx = R; }
    { u32 A = edx; u32 R = A << 5; edx = R; }
    edx = (u32)(edx + ebp);
    { u32 A = edx, B = (u32)(e.r32(edi)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_626f30;
    { e.retslot(esp - 4, 0x626f30u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_626f30:;
    eax = 0x1u;
    ecx = ebp;
    { u32 A = eax; eax = A << (ecx & 31); }
    { u32 A = e.r32(ebx), B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = e.r32(0xe196e0u);
    ebx = (ebx & 0xFFFFFF00u) | (u8)((!zf) ? 1 : 0);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_626f56;
    ecx = e.r32(0xe196e4u);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 3); ecx = R; }
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_626f60;
L_626f56:;
    { e.retslot(esp - 4, 0x626f5bu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.r32(0xe196e0u);
L_626f60:;
    edx = e.sr32(esp + 0x10u);
    ecx = 0u;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = (ecx & 0xFFFFFF00u) | (u8)((!zf) ? 1 : 0);
    eax = eax + esi * 8;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x1cu, ecx);
    ecx = edx + 0x210u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x626f7eu); CallRet r = e.call(0x625f50u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_StringIntMap_Subscript_00625f50
    ecx = e.sr32(esp + 0x18u);
    e.w32(eax + 0x8u, ecx);
    edx = e.r32(0xe196e4u);
    ecx = e.r32(0xe196e0u);
    edi = e.r32(0xe1974cu);
L_626f97:;
    esi = (u32)(esi + 0x1u);
    e.tick(); goto L_626de4;
L_626f9f:;
    edx = e.r32(0xe196f4u);
    ecx = e.r32(0xe196f0u);
    edi = e.r32(0xe1975cu);
    esi = 0u;
L_626fb3:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_62764e;
    eax = edx;
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_62764e;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_626fdc;
    eax = e.r32(0xe19760u);
    eax = (u32)(eax - edi);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_626ff3;
L_626fdc:;
    { e.retslot(esp - 4, 0x626fe1u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    edx = e.r32(0xe196f4u);
    ecx = e.r32(0xe196f0u);
    edi = e.r32(0xe1975cu);
L_626ff3:;
    eax = e.sr32(esp + 0x14u);
    { u32 A = e.r32(edi + esi * 4), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_627166;
    ebx = e.r32(0xe1978cu);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_627018;
    eax = e.r32(0xe19790u);
    eax = (u32)(eax - ebx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_62702f;
L_627018:;
    { e.retslot(esp - 4, 0x62701du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    edx = e.r32(0xe196f4u);
    ecx = e.r32(0xe196f0u);
    ebx = e.r32(0xe1978cu);
L_62702f:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = ebx + esi * 8;
    if (zf) goto L_62703f;
    edx = (u32)(edx - ecx);
    { u32 A = edx; u32 R = (u32)((i32)A >> 3); edx = R; }
    { u32 A = esi, B = (u32)(edx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_62704a;
L_62703f:;
    { e.retslot(esp - 4, 0x627044u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    ecx = e.r32(0xe196f0u);
L_62704a:;
    eax = ecx + esi * 8;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x21cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x62705du); CallRet r = e.call(0x625f50u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_StringIntMap_Subscript_00625f50
    edi = eax;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_627087;
    ecx = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x62706fu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_627087;
    edx = e.r32(edi);
    eax = e.r32(ebx + 0x4u);
    ecx = e.r32(edi + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x627084u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_627087:;
    edi = e.r32(0xe1972cu);
    { u32 A = edi, B = (u32)(e.r32(0xe19730u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_62709a;
    { e.retslot(esp - 4, 0x62709au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_62709a:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x24u, edi);
    e.sw32(esp + 0x28u, 0x0u);
    e.sw32(esp + 0x20u, 0xe19724u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6270b8u); CallRet r = e.call(0x48d3b0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_BitIterator_Advance_0048D3B0
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x20u);
    if (!zf) goto L_6270d0;
    { e.retslot(esp - 4, 0x6270c9u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    { e.retslot(esp - 4, 0x6270ceu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    goto L_6270d4;
L_6270d0:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6270d9;
L_6270d4:;
    { e.retslot(esp - 4, 0x6270d9u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6270d9:;
    ebp = e.r32(edi + 0x8u);
    { u32 A = ebp, B = (u32)(e.r32(edi + 0xcu)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_6270e6;
    { e.retslot(esp - 4, 0x6270e6u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6270e6:;
    edx = ebx;
    edx = (u32)(edx - ebp);
    ebp = e.sr32(esp + 0x24u);
    { u32 A = edx; u32 R = (u32)((i32)A >> 2); edx = R; }
    { u32 A = edx; u32 R = A << 5; edx = R; }
    edx = (u32)(edx + ebp);
    { u32 A = edx, B = (u32)(e.r32(edi)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6270ff;
    { e.retslot(esp - 4, 0x6270ffu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6270ff:;
    eax = 0x1u;
    ecx = ebp;
    { u32 A = eax; eax = A << (ecx & 31); }
    { u32 A = e.r32(ebx), B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = e.r32(0xe196f0u);
    ebx = (ebx & 0xFFFFFF00u) | (u8)((!zf) ? 1 : 0);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_627125;
    ecx = e.r32(0xe196f4u);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 3); ecx = R; }
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_62712f;
L_627125:;
    { e.retslot(esp - 4, 0x62712au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.r32(0xe196f0u);
L_62712f:;
    edx = e.sr32(esp + 0x10u);
    ecx = 0u;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = (ecx & 0xFFFFFF00u) | (u8)((!zf) ? 1 : 0);
    eax = eax + esi * 8;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x1cu, ecx);
    ecx = edx + 0x21cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x62714du); CallRet r = e.call(0x625f50u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_StringIntMap_Subscript_00625f50
    ecx = e.sr32(esp + 0x18u);
    e.w32(eax + 0x8u, ecx);
    edx = e.r32(0xe196f4u);
    ecx = e.r32(0xe196f0u);
    edi = e.r32(0xe1975cu);
L_627166:;
    esi = (u32)(esi + 0x1u);
    e.tick(); goto L_626fb3;
L_627170:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6272b0;
    eax = edx;
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6272b0;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_627199;
    eax = e.r32(0xe19740u);
    eax = (u32)(eax - edi);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6271b0;
L_627199:;
    { e.retslot(esp - 4, 0x62719eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    edx = e.r32(0xe196d4u);
    ecx = e.r32(0xe196d0u);
    edi = e.r32(0xe1973cu);
L_6271b0:;
    eax = e.sr32(esp + 0x14u);
    { u32 A = e.r32(edi + esi * 4), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6272a8;
    ebx = e.r32(0xe1976cu);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6271d5;
    eax = e.r32(0xe19770u);
    eax = (u32)(eax - ebx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6271ec;
L_6271d5:;
    { e.retslot(esp - 4, 0x6271dau); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    edx = e.r32(0xe196d4u);
    ecx = e.r32(0xe196d0u);
    ebx = e.r32(0xe1976cu);
L_6271ec:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = ebx + esi * 8;
    if (zf) goto L_6271fc;
    edx = (u32)(edx - ecx);
    { u32 A = edx; u32 R = (u32)((i32)A >> 3); edx = R; }
    { u32 A = esi, B = (u32)(edx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_627207;
L_6271fc:;
    { e.retslot(esp - 4, 0x627201u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    ecx = e.r32(0xe196d0u);
L_627207:;
    ebp = e.sr32(esp + 0x10u);
    eax = ecx + esi * 8;
    ebp = (u32)(ebp + 0x228u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x62721cu); CallRet r = e.call(0x625f50u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_StringIntMap_Subscript_00625f50
    edi = eax;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_627246;
    ecx = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x62722eu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_627246;
    edx = e.r32(edi);
    eax = e.r32(ebx + 0x4u);
    ecx = e.r32(edi + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x627243u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_627246:;
    edi = e.r32(0xe196d0u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_62725e;
    eax = e.r32(0xe196d4u);
    eax = (u32)(eax - edi);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_627269;
L_62725e:;
    { e.retslot(esp - 4, 0x627263u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    edi = e.r32(0xe196d0u);
L_627269:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe196fcu;
    edi = edi + esi * 8;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x62727cu); CallRet r = e.call(0x48f930u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = eax;
    { e.retslot(esp - 4, 0x627283u); CallRet r = e.call(0x48f230u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    { u8 A = (u8)eax; u8 R = (u8)(0u - A); cf = A != 0; eax = (eax & 0xFFFFFF00u) | (u8)(R); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = eax; u32 R = (u32)(0u - A); eax = R; }
    ebx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x627293u); CallRet r = e.call(0x625f50u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_StringIntMap_Subscript_00625f50
    e.w32(eax + 0x8u, ebx);
    edx = e.r32(0xe196d4u);
    ecx = e.r32(0xe196d0u);
    edi = e.r32(0xe1973cu);
L_6272a8:;
    esi = (u32)(esi + 0x1u);
    e.tick(); goto L_627170;
L_6272b0:;
    edx = e.r32(0xe196e4u);
    ecx = e.r32(0xe196e0u);
    edi = e.r32(0xe1974cu);
    esi = 0u;
L_6272c4:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_62747f;
    eax = edx;
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_62747f;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6272ed;
    eax = e.r32(0xe19750u);
    eax = (u32)(eax - edi);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_627304;
L_6272ed:;
    { e.retslot(esp - 4, 0x6272f2u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    edx = e.r32(0xe196e4u);
    ecx = e.r32(0xe196e0u);
    edi = e.r32(0xe1974cu);
L_627304:;
    eax = e.sr32(esp + 0x14u);
    { u32 A = e.r32(edi + esi * 4), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_627477;
    ebx = e.r32(0xe1977cu);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_627329;
    eax = e.r32(0xe19780u);
    eax = (u32)(eax - ebx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_627340;
L_627329:;
    { e.retslot(esp - 4, 0x62732eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    edx = e.r32(0xe196e4u);
    ecx = e.r32(0xe196e0u);
    ebx = e.r32(0xe1977cu);
L_627340:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = ebx + esi * 8;
    if (zf) goto L_627350;
    edx = (u32)(edx - ecx);
    { u32 A = edx; u32 R = (u32)((i32)A >> 3); edx = R; }
    { u32 A = esi, B = (u32)(edx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_62735b;
L_627350:;
    { e.retslot(esp - 4, 0x627355u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    ecx = e.r32(0xe196e0u);
L_62735b:;
    eax = ecx + esi * 8;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x234u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x62736eu); CallRet r = e.call(0x625f50u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_StringIntMap_Subscript_00625f50
    edi = eax;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_627398;
    ecx = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x627380u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_627398;
    edx = e.r32(edi);
    eax = e.r32(ebx + 0x4u);
    ecx = e.r32(edi + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x627395u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_627398:;
    edi = e.r32(0xe19718u);
    { u32 A = edi, B = (u32)(e.r32(0xe1971cu)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_6273ab;
    { e.retslot(esp - 4, 0x6273abu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6273ab:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x24u, edi);
    e.sw32(esp + 0x28u, 0x0u);
    e.sw32(esp + 0x20u, 0xe19710u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6273c9u); CallRet r = e.call(0x48d3b0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_BitIterator_Advance_0048D3B0
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x20u);
    if (!zf) goto L_6273e1;
    { e.retslot(esp - 4, 0x6273dau); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    { e.retslot(esp - 4, 0x6273dfu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    goto L_6273e5;
L_6273e1:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6273ea;
L_6273e5:;
    { e.retslot(esp - 4, 0x6273eau); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6273ea:;
    ebp = e.r32(edi + 0x8u);
    { u32 A = ebp, B = (u32)(e.r32(edi + 0xcu)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_6273f7;
    { e.retslot(esp - 4, 0x6273f7u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6273f7:;
    edx = ebx;
    edx = (u32)(edx - ebp);
    ebp = e.sr32(esp + 0x24u);
    { u32 A = edx; u32 R = (u32)((i32)A >> 2); edx = R; }
    { u32 A = edx; u32 R = A << 5; edx = R; }
    edx = (u32)(edx + ebp);
    { u32 A = edx, B = (u32)(e.r32(edi)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_627410;
    { e.retslot(esp - 4, 0x627410u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_627410:;
    eax = 0x1u;
    ecx = ebp;
    { u32 A = eax; eax = A << (ecx & 31); }
    { u32 A = e.r32(ebx), B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = e.r32(0xe196e0u);
    ebx = (ebx & 0xFFFFFF00u) | (u8)((!zf) ? 1 : 0);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_627436;
    ecx = e.r32(0xe196e4u);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 3); ecx = R; }
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_627440;
L_627436:;
    { e.retslot(esp - 4, 0x62743bu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.r32(0xe196e0u);
L_627440:;
    edx = e.sr32(esp + 0x10u);
    ecx = 0u;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = (ecx & 0xFFFFFF00u) | (u8)((!zf) ? 1 : 0);
    eax = eax + esi * 8;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x1cu, ecx);
    ecx = edx + 0x234u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x62745eu); CallRet r = e.call(0x625f50u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_StringIntMap_Subscript_00625f50
    ecx = e.sr32(esp + 0x18u);
    e.w32(eax + 0x8u, ecx);
    edx = e.r32(0xe196e4u);
    ecx = e.r32(0xe196e0u);
    edi = e.r32(0xe1974cu);
L_627477:;
    esi = (u32)(esi + 0x1u);
    e.tick(); goto L_6272c4;
L_62747f:;
    edx = e.r32(0xe196f4u);
    ecx = e.r32(0xe196f0u);
    edi = e.r32(0xe1975cu);
    esi = 0u;
L_627493:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_62764e;
    eax = edx;
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_62764e;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6274bc;
    eax = e.r32(0xe19760u);
    eax = (u32)(eax - edi);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6274d3;
L_6274bc:;
    { e.retslot(esp - 4, 0x6274c1u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    edx = e.r32(0xe196f4u);
    ecx = e.r32(0xe196f0u);
    edi = e.r32(0xe1975cu);
L_6274d3:;
    eax = e.sr32(esp + 0x14u);
    { u32 A = e.r32(edi + esi * 4), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_627646;
    ebx = e.r32(0xe1978cu);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6274f8;
    eax = e.r32(0xe19790u);
    eax = (u32)(eax - ebx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_62750f;
L_6274f8:;
    { e.retslot(esp - 4, 0x6274fdu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    edx = e.r32(0xe196f4u);
    ecx = e.r32(0xe196f0u);
    ebx = e.r32(0xe1978cu);
L_62750f:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = ebx + esi * 8;
    if (zf) goto L_62751f;
    edx = (u32)(edx - ecx);
    { u32 A = edx; u32 R = (u32)((i32)A >> 3); edx = R; }
    { u32 A = esi, B = (u32)(edx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_62752a;
L_62751f:;
    { e.retslot(esp - 4, 0x627524u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    ecx = e.r32(0xe196f0u);
L_62752a:;
    eax = ecx + esi * 8;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x240u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x62753du); CallRet r = e.call(0x625f50u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_StringIntMap_Subscript_00625f50
    edi = eax;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_627567;
    ecx = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x62754fu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_627567;
    edx = e.r32(edi);
    eax = e.r32(ebx + 0x4u);
    ecx = e.r32(edi + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x627564u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_627567:;
    edi = e.r32(0xe1972cu);
    { u32 A = edi, B = (u32)(e.r32(0xe19730u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_62757a;
    { e.retslot(esp - 4, 0x62757au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_62757a:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x24u, edi);
    e.sw32(esp + 0x28u, 0x0u);
    e.sw32(esp + 0x20u, 0xe19724u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x627598u); CallRet r = e.call(0x48d3b0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_BitIterator_Advance_0048D3B0
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x20u);
    if (!zf) goto L_6275b0;
    { e.retslot(esp - 4, 0x6275a9u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    { e.retslot(esp - 4, 0x6275aeu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    goto L_6275b4;
L_6275b0:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6275b9;
L_6275b4:;
    { e.retslot(esp - 4, 0x6275b9u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6275b9:;
    ebp = e.r32(edi + 0x8u);
    { u32 A = ebp, B = (u32)(e.r32(edi + 0xcu)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_6275c6;
    { e.retslot(esp - 4, 0x6275c6u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6275c6:;
    edx = ebx;
    edx = (u32)(edx - ebp);
    ebp = e.sr32(esp + 0x24u);
    { u32 A = edx; u32 R = (u32)((i32)A >> 2); edx = R; }
    { u32 A = edx; u32 R = A << 5; edx = R; }
    edx = (u32)(edx + ebp);
    { u32 A = edx, B = (u32)(e.r32(edi)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6275df;
    { e.retslot(esp - 4, 0x6275dfu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6275df:;
    eax = 0x1u;
    ecx = ebp;
    { u32 A = eax; eax = A << (ecx & 31); }
    { u32 A = e.r32(ebx), B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = e.r32(0xe196f0u);
    ebx = (ebx & 0xFFFFFF00u) | (u8)((!zf) ? 1 : 0);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_627605;
    ecx = e.r32(0xe196f4u);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 3); ecx = R; }
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_62760f;
L_627605:;
    { e.retslot(esp - 4, 0x62760au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.r32(0xe196f0u);
L_62760f:;
    edx = e.sr32(esp + 0x10u);
    ecx = 0u;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = (ecx & 0xFFFFFF00u) | (u8)((!zf) ? 1 : 0);
    eax = eax + esi * 8;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x1cu, ecx);
    ecx = edx + 0x240u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x62762du); CallRet r = e.call(0x625f50u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_StringIntMap_Subscript_00625f50
    ecx = e.sr32(esp + 0x18u);
    e.w32(eax + 0x8u, ecx);
    edx = e.r32(0xe196f4u);
    ecx = e.r32(0xe196f0u);
    edi = e.r32(0xe1975cu);
L_627646:;
    esi = (u32)(esi + 0x1u);
    e.tick(); goto L_627493;
L_62764e:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x627960 BSP_MissionObjectives_RebuildLists: 2287 lenh exe, ret 0x0
template <int PC, class E> CallRet l_627960(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc78fadu; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x134u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x8u, 0x0u);
    eax = e.r32(0xe188a8u);
    ebp = 0x2u;
    { u32 A = e.r32(eax + 0x1fe4u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    if (zf) goto L_629ced;
    eax = e.r32(0xe196d4u);
    edi = e.r32(0xe196d0u);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    ebx = eax;
    if ((cf||zf)) goto L_6279c4;
    { e.retslot(esp - 4, 0x6279b9u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.r32(0xe196d4u);
    edi = e.r32(0xe196d0u);
L_6279c4:;
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    esi = 0xe196ccu;
    if ((cf||zf)) goto L_6279d2;
    { e.retslot(esp - 4, 0x6279d2u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6279d2:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = 0xe196ccu;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x6279e7u); CallRet r = e.call(0x4954f0u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // STL_CheckedNativeStringVector_EraseRange_004954f0
    eax = e.r32(0xe196e4u);
    ecx = e.r32(0xe196e0u);
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    ebx = eax;
    if ((cf||zf)) goto L_627a08;
    { e.retslot(esp - 4, 0x6279fdu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.r32(0xe196e4u);
    ecx = e.r32(0xe196e0u);
L_627a08:;
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    esi = 0xe196dcu;
    edi = ecx;
    if ((cf||zf)) goto L_627a18;
    { e.retslot(esp - 4, 0x627a18u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_627a18:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = 0xe196dcu;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x54u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x627a2du); CallRet r = e.call(0x4954f0u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // STL_CheckedNativeStringVector_EraseRange_004954f0
    eax = e.r32(0xe196f4u);
    ecx = e.r32(0xe196f0u);
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    ebx = eax;
    if ((cf||zf)) goto L_627a4e;
    { e.retslot(esp - 4, 0x627a43u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.r32(0xe196f4u);
    ecx = e.r32(0xe196f0u);
L_627a4e:;
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    esi = 0xe196ecu;
    edi = ecx;
    if ((cf||zf)) goto L_627a5e;
    { e.retslot(esp - 4, 0x627a5eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_627a5e:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = 0xe196ecu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x54u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe196ecu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x627a76u); CallRet r = e.call(0x4954f0u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // STL_CheckedNativeStringVector_EraseRange_004954f0
    ecx = 0xe196fcu;
    { e.retslot(esp - 4, 0x627a80u); CallRet r = e.call(0x5f6190u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_BitVector_Clear_005F6190
    ecx = 0xe19710u;
    { e.retslot(esp - 4, 0x627a8au); CallRet r = e.call(0x5f6190u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_BitVector_Clear_005F6190
    ecx = 0xe19724u;
    { e.retslot(esp - 4, 0x627a94u); CallRet r = e.call(0x5f6190u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_BitVector_Clear_005F6190
    eax = e.r32(0xe19740u);
    ecx = e.r32(0xe1973cu);
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    esi = eax;
    if ((cf||zf)) goto L_627ab5;
    { e.retslot(esp - 4, 0x627aaau); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.r32(0xe19740u);
    ecx = e.r32(0xe1973cu);
L_627ab5:;
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    edi = 0xe19738u;
    ebx = ecx;
    if ((cf||zf)) goto L_627ac5;
    { e.retslot(esp - 4, 0x627ac5u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_627ac5:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = 0xe19738u;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x627adau); CallRet r = e.call(0x6226f0u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // 
    eax = e.r32(0xe19750u);
    ecx = e.r32(0xe1974cu);
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    ebx = eax;
    if ((cf||zf)) goto L_627afb;
    { e.retslot(esp - 4, 0x627af0u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.r32(0xe19750u);
    ecx = e.r32(0xe1974cu);
L_627afb:;
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    esi = 0xe19748u;
    edi = ecx;
    if ((cf||zf)) goto L_627b0b;
    { e.retslot(esp - 4, 0x627b0bu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_627b0b:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = 0xe19748u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x54u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x627b20u); CallRet r = e.call(0x6226f0u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // 
    eax = e.r32(0xe19760u);
    ecx = e.r32(0xe1975cu);
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    ebx = eax;
    if ((cf||zf)) goto L_627b41;
    { e.retslot(esp - 4, 0x627b36u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.r32(0xe19760u);
    ecx = e.r32(0xe1975cu);
L_627b41:;
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    esi = 0xe19758u;
    edi = ecx;
    if ((cf||zf)) goto L_627b51;
    { e.retslot(esp - 4, 0x627b51u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_627b51:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = 0xe19758u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x54u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe19758u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x627b69u); CallRet r = e.call(0x6226f0u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // 
    eax = e.r32(0xe19770u);
    ecx = e.r32(0xe1976cu);
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    ebx = eax;
    if ((cf||zf)) goto L_627b8a;
    { e.retslot(esp - 4, 0x627b7fu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.r32(0xe19770u);
    ecx = e.r32(0xe1976cu);
L_627b8a:;
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    esi = 0xe19768u;
    edi = ecx;
    if ((cf||zf)) goto L_627b9a;
    { e.retslot(esp - 4, 0x627b9au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_627b9a:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = 0xe19768u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x627bafu); CallRet r = e.call(0x4954f0u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // STL_CheckedNativeStringVector_EraseRange_004954f0
    eax = e.r32(0xe19780u);
    ecx = e.r32(0xe1977cu);
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    ebx = eax;
    if ((cf||zf)) goto L_627bd0;
    { e.retslot(esp - 4, 0x627bc5u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.r32(0xe19780u);
    ecx = e.r32(0xe1977cu);
L_627bd0:;
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    esi = 0xe19778u;
    edi = ecx;
    if ((cf||zf)) goto L_627be0;
    { e.retslot(esp - 4, 0x627be0u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_627be0:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = 0xe19778u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x54u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x627bf5u); CallRet r = e.call(0x4954f0u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // STL_CheckedNativeStringVector_EraseRange_004954f0
    eax = e.r32(0xe19790u);
    edi = e.r32(0xe1978cu);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    ebx = eax;
    if ((cf||zf)) goto L_627c16;
    { e.retslot(esp - 4, 0x627c0bu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.r32(0xe19790u);
    edi = e.r32(0xe1978cu);
L_627c16:;
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    esi = 0xe19788u;
    if ((cf||zf)) goto L_627c24;
    { e.retslot(esp - 4, 0x627c24u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_627c24:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = 0xe19788u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x54u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe19788u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x627c3cu); CallRet r = e.call(0x4954f0u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // STL_CheckedNativeStringVector_EraseRange_004954f0
    ecx = e.r32(0xe188a8u);
    edx = esp + 0x18u;
    ecx = (u32)(ecx + 0x1a0cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x627c52u); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xcf5148u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xbcu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edi = 0x1u;
    ecx = eax;
    e.sw32(esp + 0x154u, 0x0u);
    e.sw32(esp + 0x18u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x627c7au); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    esi = 0x3u;
    ecx = eax;
    e.sw32(esp + 0x14cu, edi);
    e.sw32(esp + 0x10u, esi);
    { e.retslot(esp - 4, 0x627c91u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_627d13;
    ecx = e.r32(0xe188a8u);
    edx = esp + 0x12cu;
    ecx = (u32)(ecx + 0x1a0cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x627caeu); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xcf5148u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xd0u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw32(esp + 0x154u, ebp);
    e.sw32(esp + 0x18u, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x627cd1u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0xcf513cu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x50u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw32(esp + 0x154u, esi);
    e.sw32(esp + 0x18u, 0xfu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x627cf1u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x14cu, 0x4u);
    e.sw32(esp + 0x10u, 0x1fu);
    { e.retslot(esp - 4, 0x627d0bu); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_627d13;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
    goto L_627d15;
L_627d13:;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0u);
L_627d15:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x10u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14cu, esi);
    if (zf) goto L_627d31;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xffffffefu));
    ecx = esp + 0x4cu;
    { e.retslot(esp - 4, 0x627d31u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_627d31:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x8u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14cu, ebp);
    if (zf) goto L_627d50;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffff7u));
    ecx = esp + 0xccu;
    { e.retslot(esp - 4, 0x627d50u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_627d50:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x4u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14cu, edi);
    if (zf) goto L_627d6f;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffffbu));
    ecx = esp + 0x12cu;
    { e.retslot(esp - 4, 0x627d6fu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_627d6f:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14cu, 0x0u);
    if (zf) goto L_627d92;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffffdu));
    ecx = esp + 0xb8u;
    { e.retslot(esp - 4, 0x627d92u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_627d92:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14cu, 0xffffffffu);
    if (zf) goto L_627db2;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffffeu));
    ecx = esp + 0x18u;
    { e.retslot(esp - 4, 0x627db2u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_627db2:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_629cd4;
    ecx = e.r32(0xe188a8u);
    eax = esp + 0xb8u;
    ecx = (u32)(ecx + 0x1a0cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x627dd3u); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xcf5148u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw32(esp + 0x154u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x627defu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0xcf513cu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x11cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x154u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x627e0bu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x18u;
    e.sw8(esp + 0x14cu, 0x8u);
    { e.retslot(esp - 4, 0x627e1cu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xb8u;
    e.sw8(esp + 0x14cu, 0x9u);
    { e.retslot(esp - 4, 0x627e30u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ebx = 0u;
    e.sw32(esp + 0x34u, ebx);
    e.sw32(esp + 0x38u, ebx);
    e.sw32(esp + 0x3cu, ebx);
    { u32 V = 0xcf5134u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xa8u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x120u;
    e.sw8(esp + 0x154u, 0xau);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x627e5fu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0xa4u;
    e.sw8(esp + 0x14cu, 0xbu);
    { e.retslot(esp - 4, 0x627e73u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_628768;
    ecx = esp + 0x4cu;
    { e.retslot(esp - 4, 0x627e84u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0xe0u;
    e.sw8(esp + 0x14cu, 0xcu);
    { e.retslot(esp - 4, 0x627e98u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0xe0u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x50u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xacu;
    e.sw8(esp + 0x154u, 0xdu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x627eb9u); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    eax = esp + 0x4cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa8u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x627ecau); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_627f19;
    edi = edi;
L_627ed0:;
    ecx = esp + 0x4cu;
    { e.retslot(esp - 4, 0x627ed9u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.sw32(esp + 0x30u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x627eebu); CallRet r = e.call(0x442190u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = esp + 0xe0u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x50u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xacu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x627f04u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    ecx = esp + 0x4cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa8u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x627f15u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_627ed0; }
L_627f19:;
    eax = e.sr32(esp + 0x38u);
    esi = e.sr32(esp + 0x34u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    edi = eax;
    if ((cf||zf)) goto L_627f3d;
    { e.retslot(esp - 4, 0x627f2cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x38u);
    esi = e.sr32(esp + 0x34u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_627f3d;
    { e.retslot(esp - 4, 0x627f3du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_627f3d:;
    edx = edi;
    edx = (u32)(edx - esi);
    { u32 A = edx; u32 R = (u32)((i32)A >> 2); edx = R; }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = edi;
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x627f4eu); CallRet r = e.call(0x623170u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_IntroSortLoop_00623170
    edi = 0u;
L_627f50:;
    esi = e.sr32(esp + 0x34u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = e.sr32(esp + 0x38u);
    e.sw32(esp + 0x40u, edi);
    if (zf) goto L_6286fa;
    ecx = eax;
    ecx = (u32)(ecx - esi);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); ecx = R; }
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6286fa;
    eax = e.r32(esi + edi * 4);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xd0u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xacu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x627f8bu); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    { u32 V = 0xcf5124u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xbcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xd4u;
    e.sw8(esp + 0x154u, 0xeu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x627facu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x20u));
    ecx = eax;
    e.sw8(esp + 0x14cu, 0xfu);
    { e.retslot(esp - 4, 0x627fc0u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_627ff9;
    { u32 V = 0xcf511cu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xd4u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x627fdau); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x40u));
    ecx = eax;
    e.sw32(esp + 0x14cu, 0x10u);
    { e.retslot(esp - 4, 0x627ff1u); CallRet r = e.call(0xb66250u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetBoolean
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_627ff9;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
    goto L_627ffb;
L_627ff9:;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0u);
L_627ffb:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x40u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14cu, 0xfu);
    if (zf) goto L_62801b;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xffffffbfu));
    ecx = esp + 0x18u;
    { e.retslot(esp - 4, 0x62801bu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_62801b:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x20u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14cu, 0xeu);
    if (zf) goto L_62803e;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xffffffdfu));
    ecx = esp + 0xb8u;
    { e.retslot(esp - 4, 0x62803eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_62803e:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6286da;
    { u32 V = 0xcf5110u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xd4u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x62805cu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x14cu, 0x11u);
    { e.retslot(esp - 4, 0x62806bu); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x18u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    e.sw8(esp + 0x14cu, 0xeu);
    { e.retslot(esp - 4, 0x628081u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0xccu;
    if (zf) goto L_6280c2;
    { u32 V = 0xcf5110u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x62809bu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x14cu, 0x12u);
    { e.retslot(esp - 4, 0x6280aau); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x18u;
    ebp = eax;
    e.sw8(esp + 0x14cu, 0xeu);
    { e.retslot(esp - 4, 0x6280bdu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    goto L_6283f0;
L_6280c2:;
    { u32 V = 0xce5804u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6280d1u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x14cu, 0x13u);
    { e.retslot(esp - 4, 0x6280e0u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x18u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    e.sw8(esp + 0x14cu, 0xeu);
    { e.retslot(esp - 4, 0x6280f6u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6283db;
    { u32 V = 0xce5804u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xd4u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x628114u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x14cu, 0x14u);
    { e.retslot(esp - 4, 0x628123u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x18u;
    e.sw32(esp + 0x2cu, eax);
    e.sw8(esp + 0x14cu, 0xeu);
    { e.retslot(esp - 4, 0x628138u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ebp = 0x1au;
    e.sw32(esp + 0x14u, 0x0u);
    esi = 0x18ccu;
    edi = ebp - 0x1u;
L_62814d:;
    edx = e.r32(0xe188a8u);
    eax = e.r32(esi + edx);
    ecx = e.sr32(esp + 0x2cu);
    { u32 A = e.r32(eax + 0x28u), B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6283c2;
    { u32 V = 0xcec778u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xd4u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x628179u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x14cu, 0x15u);
    { e.retslot(esp - 4, 0x628188u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x78u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x628192u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = (u32)e.sr8(esp + 0x14u);
    eax = (eax & 0xFFFFFF00u) | (u8)((u8)((u8)eax + 0x40u));
    ecx = esp + 0x7cu;
    e.sw8(esp + 0x14cu, 0x16u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6281abu); CallRet r = e.call(0x531030u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_ConstructByte
    ecx = esp + 0x74u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x88u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x154u, 0x17u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6281c7u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe196ccu;
    e.sw8(esp + 0x150u, 0x18u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6281dau); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    eax = e.sr32(esp + 0x88u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x14cu, 0x17u);
    if (zf) goto L_628207;
    ecx = e.sr32(esp + 0x84u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x628200u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x628207u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_628207:;
    ecx = e.sr32(esp + 0x80u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x14cu, 0x16u);
    if (zf) goto L_628231;
    eax = e.sr32(esp + 0x7cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x62822au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x628231u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_628231:;
    ecx = e.sr32(esp + 0x78u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x14cu, 0x15u);
    if (zf) goto L_628258;
    eax = e.sr32(esp + 0x74u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x628251u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x628258u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_628258:;
    ecx = esp + 0x18u;
    e.sw8(esp + 0x14cu, 0xeu);
    { e.retslot(esp - 4, 0x628269u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xcf5108u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xbcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xd4u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x628282u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ebx = e.sr32(esp + 0x10u);
    ebx = (u32)(ebx | 0x80u);
    ecx = eax;
    e.sw8(esp + 0x14cu, 0x19u);
    e.sw32(esp + 0x10u, ebx);
    { e.retslot(esp - 4, 0x62829fu); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6282d9;
    { u32 V = 0xcf5108u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xd4u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6282b9u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ebx = (u32)(ebx | 0x100u);
    ecx = eax;
    e.sw32(esp + 0x14cu, ebp);
    e.sw32(esp + 0x10u, ebx);
    { e.retslot(esp - 4, 0x6282d1u); CallRet r = e.call(0xb66250u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetBoolean
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6282d9;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    goto L_6282db;
L_6282d9:;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
L_6282db:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe196fcu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6282e6u); CallRet r = e.call(0x49f2d0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = ebx, B = (u32)(0x100u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14cu, edi);
    if (zf) goto L_628308;
    ebx = (u32)(ebx & 0xfffffeffu);
    ecx = esp + 0x18u;
    e.sw32(esp + 0x10u, ebx);
    { e.retslot(esp - 4, 0x628308u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_628308:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); sf = ((R >> 7) & 1) != 0; (void)R; }
    e.sw32(esp + 0x14cu, 0xeu);
    if (!sf) goto L_62832d;
    ebx = (u32)(ebx & 0xffffff7fu);
    ecx = esp + 0xb8u;
    e.sw32(esp + 0x10u, ebx);
    { e.retslot(esp - 4, 0x62832du); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_62832d:;
    edx = e.sr32(esp + 0x14u);
    eax = esp + 0x70u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe19738u;
    e.sw32(esp + 0x74u, edx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x628344u); CallRet r = e.call(0x6257d0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 V = 0xce59b4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xd4u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x62835au); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x14cu, 0x1bu);
    { e.retslot(esp - 4, 0x628369u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x6cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x628373u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    edx = esp + 0x68u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe19768u;
    e.sw8(esp + 0x150u, 0x1cu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x62838au); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    eax = e.sr32(esp + 0x6cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x14cu, 0x1bu);
    if (zf) goto L_6283b1;
    ecx = e.sr32(esp + 0x68u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6283aau); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6283b1u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6283b1:;
    ecx = esp + 0x18u;
    e.sw8(esp + 0x14cu, 0xeu);
    { e.retslot(esp - 4, 0x6283c2u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_6283c2:;
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) + 0x1u));
    esi = (u32)(esi + 0x4u);
    { u32 A = esi, B = (u32)(0x18ecu); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_62814d; }
    goto L_6286da;
L_6283db:;
    eax = e.r32(0xe188a8u);
    ecx = e.r32(eax + 0x18ecu);
    eax = e.r32(eax + ecx * 4 + 0x18ccu);
    ebp = e.r32(eax + 0x20u);
L_6283f0:;
    edi = 0u;
    { u32 A = ebp, B = (u32)(edi); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_6286da;
    { u32 V = 0xcec778u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xd4u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x628410u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x14cu, 0x1du);
    { e.retslot(esp - 4, 0x62841fu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    esi = eax;
    e.sw32(esp + 0x60u, edi);
    e.sw32(esp + 0x64u, edi);
    edx = eax + 0x1u;
L_628430:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_628430; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x68u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x628447u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x64u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x60u);
    if (zf) goto L_628461;
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x62845eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_628461:;
    ecx = (u32)e.sr8(esp + 0x40u);
    ecx = (ecx & 0xFFFFFF00u) | (u8)((u8)((u8)ecx + 0x40u));
    e.sw8(esp + 0x14cu, 0x1eu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x62847eu); CallRet r = e.call(0x531030u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_ConstructByte
    edx = esp + 0x60u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa0u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x154u, 0x1fu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x62849au); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe196ccu;
    e.sw8(esp + 0x150u, 0x20u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6284adu); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    eax = e.sr32(esp + 0xa0u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x14cu, 0x1fu);
    if (zf) goto L_6284da;
    ecx = e.sr32(esp + 0x9cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6284d3u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6284dau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6284da:;
    ecx = e.sr32(esp + 0x98u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x14cu, 0x1eu);
    if (zf) goto L_628507;
    eax = e.sr32(esp + 0x94u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x628500u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x628507u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_628507:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x14cu, 0x1du);
    if (zf) goto L_628526;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x62851fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x628526u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_628526:;
    ecx = esp + 0x18u;
    e.sw8(esp + 0x14cu, 0xeu);
    { e.retslot(esp - 4, 0x628537u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xcf5108u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xbcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xd4u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x628550u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    esi = e.sr32(esp + 0x10u);
    esi = (u32)(esi | 0x200u);
    ecx = eax;
    e.sw8(esp + 0x14cu, 0x21u);
    e.sw32(esp + 0x10u, esi);
    { e.retslot(esp - 4, 0x62856du); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6285ab;
    { u32 V = 0xcf5108u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xd4u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x628587u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    esi = (u32)(esi | 0x400u);
    ecx = eax;
    e.sw32(esp + 0x14cu, 0x22u);
    e.sw32(esp + 0x10u, esi);
    { e.retslot(esp - 4, 0x6285a3u); CallRet r = e.call(0xb66250u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetBoolean
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6285ab;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    goto L_6285ad;
L_6285ab:;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
L_6285ad:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe196fcu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6285b8u); CallRet r = e.call(0x49f2d0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = esi, B = (u32)(0x400u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14cu, 0x21u);
    if (zf) goto L_6285de;
    esi = (u32)(esi & 0xfffffbffu);
    ecx = esp + 0x18u;
    e.sw32(esp + 0x10u, esi);
    { e.retslot(esp - 4, 0x6285deu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_6285de:;
    { u32 A = esi, B = (u32)(0x200u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14cu, 0xeu);
    if (zf) goto L_628607;
    esi = (u32)(esi & 0xfffffdffu);
    ecx = esp + 0xb8u;
    e.sw32(esp + 0x10u, esi);
    { e.retslot(esp - 4, 0x628607u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_628607:;
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe19738u;
    e.sw32(esp + 0x30u, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x62861au); CallRet r = e.call(0x6257d0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 V = 0xce59b4u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xd4u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x628630u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x14cu, 0x23u);
    { e.retslot(esp - 4, 0x62863fu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    edi = eax;
    eax = 0u;
    e.sw32(esp + 0x8cu, eax);
    e.sw32(esp + 0x90u, eax);
    eax = edi;
    ecx = eax + 0x1u;
L_628656:;
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)edx, B = (u8)((u8)edx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_628656; }
    eax = (u32)(eax - ecx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x94u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x628670u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x90u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x8cu);
    if (zf) goto L_628690;
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x62868du); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_628690:;
    ecx = esp + 0x8cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe19768u;
    e.sw8(esp + 0x150u, 0x24u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6286aau); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x14cu, 0x23u);
    if (zf) goto L_6286c9;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6286c2u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6286c9u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6286c9:;
    ecx = esp + 0x18u;
    e.sw8(esp + 0x14cu, 0xeu);
    { e.retslot(esp - 4, 0x6286dau); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_6286da:;
    ecx = esp + 0xccu;
    e.sw8(esp + 0x14cu, 0xdu);
    { e.retslot(esp - 4, 0x6286eeu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    edi = e.sr32(esp + 0x40u);
    edi = (u32)(edi + 0x1u);
    e.tick(); goto L_627f50;
L_6286fa:;
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    edi = eax;
    if ((cf||zf)) goto L_62871a;
    { e.retslot(esp - 4, 0x628705u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x38u);
    esi = e.sr32(esp + 0x34u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_62871a;
    { e.retslot(esp - 4, 0x628716u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x38u);
L_62871a:;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_628741;
    eax = (u32)(eax - edi);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    ecx = eax * 4;
    ebx = esi + ecx;
    if ((zf||sf!=of)) goto L_62873d;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x62873au); CallRet r = e.call(0xbf67a7u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memmove_s
    esp = (u32)(esp + 0x10u);
L_62873d:;
    e.sw32(esp + 0x38u, ebx);
L_628741:;
    ecx = esp + 0xe0u;
    e.sw8(esp + 0x14cu, 0xcu);
    { e.retslot(esp - 4, 0x628755u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x4cu;
    e.sw8(esp + 0x14cu, 0xbu);
    { e.retslot(esp - 4, 0x628766u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ebx = 0u;
L_628768:;
    { u32 V = 0xcf50fcu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x120u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x62877eu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa8u;
    e.sw8(esp + 0x150u, 0x25u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x628793u); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0x18u;
    e.sw8(esp + 0x14cu, 0xbu);
    { e.retslot(esp - 4, 0x6287a4u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xa4u;
    { e.retslot(esp - 4, 0x6287b0u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6291f7;
    ecx = esp + 0xe0u;
    { e.retslot(esp - 4, 0x6287c4u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x104u;
    e.sw8(esp + 0x14cu, 0x26u);
    { e.retslot(esp - 4, 0x6287d8u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    eax = esp + 0x104u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xe4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xacu;
    e.sw8(esp + 0x154u, 0x27u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6287fcu); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    edx = esp + 0xe0u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa8u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x628810u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6288b3;
    goto L_628820;
L_628820:;
    ecx = esp + 0xe0u;
    { e.retslot(esp - 4, 0x62882cu); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    edi = e.sr32(esp + 0x34u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = e.sr32(esp + 0x38u);
    e.sw32(esp + 0x2cu, eax);
    if (zf) goto L_62885b;
    edx = e.sr32(esp + 0x3cu);
    ecx = esi;
    ecx = (u32)(ecx - edi);
    edx = (u32)(edx - edi);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); ecx = R; }
    { u32 A = edx; u32 R = (u32)((i32)A >> 2); edx = R; }
    { u32 A = ecx, B = (u32)(edx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_62885b;
    e.w32(esi, eax);
    esi = (u32)(esi + 0x4u);
    e.sw32(esp + 0x38u, esi);
    goto L_62887b;
L_62885b:;
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_628864;
    { e.retslot(esp - 4, 0x628864u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_628864:;
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x34u;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x50u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x62887bu); CallRet r = e.call(0x441f30u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
L_62887b:;
    eax = esp + 0x104u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xe4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xacu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x628897u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    edx = esp + 0xe0u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa8u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6288abu); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_628820; }
L_6288b3:;
    eax = e.sr32(esp + 0x38u);
    esi = e.sr32(esp + 0x34u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    edi = eax;
    if ((cf||zf)) goto L_6288d7;
    { e.retslot(esp - 4, 0x6288c6u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x38u);
    esi = e.sr32(esp + 0x34u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_6288d7;
    { e.retslot(esp - 4, 0x6288d7u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6288d7:;
    eax = edi;
    eax = (u32)(eax - esi);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = edi;
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6288e8u); CallRet r = e.call(0x623170u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_IntroSortLoop_00623170
    edi = 0u;
L_6288ea:;
    esi = e.sr32(esp + 0x34u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = e.sr32(esp + 0x38u);
    ebp = 0x1000u;
    e.sw32(esp + 0x40u, edi);
    if (zf) goto L_629186;
    ecx = eax;
    ecx = (u32)(ecx - esi);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); ecx = R; }
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_629186;
    ecx = e.r32(esi + edi * 4);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x50u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xacu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x628927u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    { u32 V = 0xcf5124u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xbcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    e.sw8(esp + 0x154u, 0x28u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x628945u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    esi = 0x800u;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | esi));
    ecx = eax;
    e.sw8(esp + 0x14cu, 0x29u);
    { e.retslot(esp - 4, 0x62895du); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_628992;
    { u32 V = 0xcf511cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x628974u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | ebp));
    ecx = eax;
    e.sw32(esp + 0x14cu, 0x2au);
    { e.retslot(esp - 4, 0x62898au); CallRet r = e.call(0xb66250u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetBoolean
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_628992;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
    goto L_628994;
L_628992:;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0u);
L_628994:;
    { u32 A = e.sr32(esp + 0x10u), B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14cu, 0x29u);
    if (zf) goto L_6289b6;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xffffefffu));
    ecx = esp + 0x18u;
    { e.retslot(esp - 4, 0x6289b6u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_6289b6:;
    { u32 A = e.sr32(esp + 0x10u), B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14cu, 0x28u);
    if (zf) goto L_6289db;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffff7ffu));
    ecx = esp + 0xb8u;
    { e.retslot(esp - 4, 0x6289dbu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_6289db:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_629169;
    { u32 V = 0xcf5110u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6289f6u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x14cu, 0x2bu);
    { e.retslot(esp - 4, 0x628a05u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x18u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    e.sw8(esp + 0x14cu, 0x28u);
    { e.retslot(esp - 4, 0x628a1bu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_628a59;
    { u32 V = 0xcf5110u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x628a32u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x14cu, 0x2cu);
    { e.retslot(esp - 4, 0x628a41u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x18u;
    ebp = eax;
    e.sw8(esp + 0x14cu, 0x28u);
    { e.retslot(esp - 4, 0x628a54u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    goto L_628e5b;
L_628a59:;
    { u32 V = 0xce5804u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x628a6cu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x14cu, 0x2du);
    { e.retslot(esp - 4, 0x628a7bu); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x18u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    e.sw8(esp + 0x14cu, 0x28u);
    { e.retslot(esp - 4, 0x628a91u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_628e46;
    { u32 V = 0xce5804u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x628aacu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x14cu, 0x2eu);
    { e.retslot(esp - 4, 0x628abbu); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x18u;
    e.sw32(esp + 0x8cu, eax);
    e.sw8(esp + 0x14cu, 0x28u);
    { e.retslot(esp - 4, 0x628ad3u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ebp = 0u;
    ecx = 0x18ccu;
    e.sw32(esp + 0x14u, ebp);
    e.sw32(esp + 0x70u, ecx);
L_628ae2:;
    eax = e.r32(0xe188a8u);
    eax = e.r32(ecx + eax);
    edx = e.sr32(esp + 0x8cu);
    { u32 A = e.r32(eax + 0x28u), B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_628e29;
    { u32 V = 0xcec778u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x628b0du); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x14cu, 0x2fu);
    { e.retslot(esp - 4, 0x628b1cu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    esi = eax;
    e.sw32(esp + 0x7cu, ebp);
    e.sw32(esp + 0x80u, ebp);
    edx = eax + 0x1u;
L_628b30:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_628b30; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x84u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x628b4au); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x80u);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x7cu);
    if (zf) goto L_628b67;
    ecx = ebx + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x628b64u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_628b67:;
    edx = (u32)e.sr8(esp + 0x14u);
    edx = (edx & 0xFFFFFF00u) | (u8)((u8)((u8)edx + 0x40u));
    ecx = esp + 0xfcu;
    e.sw8(esp + 0x14cu, 0x30u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x628b84u); CallRet r = e.call(0x531030u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_ConstructByte
    ecx = esp + 0x7cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x98u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x154u, 0x31u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x628ba0u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe196dcu;
    e.sw8(esp + 0x150u, 0x32u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x628bb3u); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    eax = e.sr32(esp + 0x98u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x14cu, 0x31u);
    if (zf) goto L_628be0;
    ecx = e.sr32(esp + 0x94u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x628bd9u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x628be0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_628be0:;
    ecx = e.sr32(esp + 0x100u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x14cu, 0x30u);
    if (zf) goto L_628c0d;
    eax = e.sr32(esp + 0xfcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x628c06u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x628c0du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_628c0d:;
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x14cu, 0x2fu);
    if (zf) goto L_628c2c;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x628c25u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x628c2cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_628c2c:;
    ecx = esp + 0x18u;
    e.sw8(esp + 0x14cu, 0x28u);
    { e.retslot(esp - 4, 0x628c3du); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xcf5108u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xbcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x628c53u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ebx = e.sr32(esp + 0x10u);
    ebx = (u32)(ebx | 0x2000u);
    ecx = eax;
    e.sw8(esp + 0x14cu, 0x33u);
    e.sw32(esp + 0x10u, ebx);
    { e.retslot(esp - 4, 0x628c70u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_628caf;
    { u32 V = 0xcf5108u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x628c87u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ebx = (u32)(ebx | 0x4000u);
    ecx = eax;
    e.sw32(esp + 0x14cu, 0x34u);
    e.sw32(esp + 0x10u, ebx);
    { e.retslot(esp - 4, 0x628ca3u); CallRet r = e.call(0xb66250u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetBoolean
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x9cu, 0x1u);
    if (!zf) goto L_628cb7;
L_628caf:;
    e.sw8(esp + 0x9cu, 0x0u);
L_628cb7:;
    edx = e.sr32(esp + 0x9cu);
    edi = e.r32(0xe19718u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0xcu);
    { u32 A = edi, B = (u32)(e.r32(0xe1971cu)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    esi = esp;
    if ((cf||zf)) goto L_628cd7;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x628cd7u); CallRet r = e.call(0xbf6713u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_628cd7:;
    e.w32(esi + 0x4u, edi);
    e.w32(esi + 0x8u, ebp);
    e.w32(esi, 0xe19710u);
    eax = e.r32(0xe19710u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_628cf4;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x628cf4u); CallRet r = e.call(0x48d3b0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_BitIterator_Advance_0048D3B0
L_628cf4:;
    eax = esp + 0x13cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe19710u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x628d06u); CallRet r = e.call(0x49e150u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // 
    { u32 A = ebx, B = (u32)(0x4000u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14cu, 0x33u);
    if (zf) goto L_628d2c;
    ebx = (u32)(ebx & 0xffffbfffu);
    ecx = esp + 0x18u;
    e.sw32(esp + 0x10u, ebx);
    { e.retslot(esp - 4, 0x628d2cu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_628d2c:;
    { u32 A = ebx, B = (u32)(0x2000u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14cu, 0x28u);
    if (zf) goto L_628d55;
    ebx = (u32)(ebx & 0xffffdfffu);
    ecx = esp + 0xb8u;
    e.sw32(esp + 0x10u, ebx);
    { e.retslot(esp - 4, 0x628d55u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_628d55:;
    ecx = e.sr32(esp + 0x14u);
    edx = esp + 0x60u;
    e.sw32(esp + 0x60u, ecx);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe19748u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x628d6cu); CallRet r = e.call(0x6257d0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 V = 0xce59b4u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x628d7fu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x14cu, 0x35u);
    { e.retslot(esp - 4, 0x628d8eu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    edi = eax;
    e.sw32(esp + 0x84u, ebp);
    e.sw32(esp + 0x88u, ebp);
    ecx = eax + 0x1u;
L_628da1:;
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)edx, B = (u8)((u8)edx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_628da1; }
    eax = (u32)(eax - ecx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x8cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x628dbbu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x88u);
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x84u);
    if (zf) goto L_628ddb;
    ecx = ebx + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x628dd8u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_628ddb:;
    edx = esp + 0x84u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe19778u;
    e.sw8(esp + 0x150u, 0x36u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x628df5u); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x14cu, 0x35u);
    if (zf) goto L_628e14;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x628e0du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x628e14u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_628e14:;
    ecx = esp + 0x18u;
    e.sw8(esp + 0x14cu, 0x28u);
    { e.retslot(esp - 4, 0x628e25u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x70u);
L_628e29:;
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) + 0x1u));
    ecx = (u32)(ecx + 0x4u);
    { u32 A = ecx, B = (u32)(0x18ecu); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x70u, ecx);
    if ((sf!=of)) { e.tick(); goto L_628ae2; }
    goto L_629169;
L_628e46:;
    eax = e.r32(0xe188a8u);
    ecx = e.r32(eax + 0x18ecu);
    eax = e.r32(eax + ecx * 4 + 0x18ccu);
    ebp = e.r32(eax + 0x20u);
L_628e5b:;
    edi = 0u;
    { u32 A = ebp, B = (u32)(edi); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_629169;
    { u32 V = 0xcec778u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x628e78u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x14cu, 0x37u);
    { e.retslot(esp - 4, 0x628e87u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    esi = eax;
    e.sw32(esp + 0x68u, edi);
    e.sw32(esp + 0x6cu, edi);
    edx = eax + 0x1u;
L_628e94:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_628e94; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x70u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x628eabu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x6cu);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x68u);
    if (zf) goto L_628ec5;
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x628ec2u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_628ec5:;
    ecx = (u32)e.sr8(esp + 0x40u);
    ecx = (ecx & 0xFFFFFF00u) | (u8)((u8)((u8)ecx + 0x40u));
    e.sw8(esp + 0x14cu, 0x38u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x628edfu); CallRet r = e.call(0x531030u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_ConstructByte
    edx = esp + 0x68u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xf8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x154u, 0x39u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x628efbu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe196dcu;
    e.sw8(esp + 0x150u, 0x3au);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x628f0eu); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    eax = e.sr32(esp + 0xf8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x14cu, 0x39u);
    if (zf) goto L_628f3b;
    ecx = e.sr32(esp + 0xf4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x628f34u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x628f3bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_628f3b:;
    ecx = e.sr32(esp + 0x48u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x14cu, 0x38u);
    if (zf) goto L_628f62;
    eax = e.sr32(esp + 0x44u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x628f5bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x628f62u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_628f62:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x14cu, 0x37u);
    if (zf) goto L_628f81;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x628f7au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x628f81u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_628f81:;
    ecx = esp + 0x18u;
    e.sw8(esp + 0x14cu, 0x28u);
    { e.retslot(esp - 4, 0x628f92u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xcf5108u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xbcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x628fa8u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    edi = e.sr32(esp + 0x10u);
    edi = (u32)(edi | 0x8000u);
    ecx = eax;
    e.sw8(esp + 0x14cu, 0x3bu);
    e.sw32(esp + 0x10u, edi);
    { e.retslot(esp - 4, 0x628fc5u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_629001;
    { u32 V = 0xcf5108u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x628fdcu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    edi = (u32)(edi | 0x10000u);
    ecx = eax;
    e.sw32(esp + 0x14cu, 0x3cu);
    e.sw32(esp + 0x10u, edi);
    { e.retslot(esp - 4, 0x628ff8u); CallRet r = e.call(0xb66250u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetBoolean
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x1u);
    if (!zf) goto L_629006;
L_629001:;
    e.sw8(esp + 0x2cu, 0x0u);
L_629006:;
    ecx = e.sr32(esp + 0x2cu);
    ebx = e.r32(0xe19718u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0xcu);
    { u32 A = ebx, B = (u32)(e.r32(0xe1971cu)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    esi = esp;
    if ((cf||zf)) goto L_629023;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x629023u); CallRet r = e.call(0xbf6713u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_629023:;
    e.w32(esi, 0x0u);
    e.w32(esi + 0x4u, ebx);
    e.w32(esi + 0x8u, 0x0u);
    e.w32(esi, 0xe19710u);
    eax = e.r32(0xe19710u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    if ((cf||zf)) goto L_62904a;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x62904au); CallRet r = e.call(0x48d3b0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_BitIterator_Advance_0048D3B0
L_62904a:;
    edx = esp + 0xdcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe19710u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x62905cu); CallRet r = e.call(0x49e150u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // 
    { u32 A = edi, B = (u32)(0x10000u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14cu, 0x3bu);
    if (zf) goto L_629082;
    edi = (u32)(edi & 0xfffeffffu);
    ecx = esp + 0x18u;
    e.sw32(esp + 0x10u, edi);
    { e.retslot(esp - 4, 0x629082u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_629082:;
    { u32 A = edi, B = (u32)(0x8000u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14cu, 0x28u);
    if (zf) goto L_6290ab;
    edi = (u32)(edi & 0xffff7fffu);
    ecx = esp + 0xb8u;
    e.sw32(esp + 0x10u, edi);
    { e.retslot(esp - 4, 0x6290abu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_6290ab:;
    eax = esp + 0x60u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe19748u;
    e.sw32(esp + 0x64u, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6290beu); CallRet r = e.call(0x6257d0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 V = 0xce59b4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6290d1u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x14cu, 0x3du);
    { e.retslot(esp - 4, 0x6290e0u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    edi = eax;
    eax = 0u;
    e.sw32(esp + 0x74u, eax);
    e.sw32(esp + 0x78u, eax);
    eax = edi;
    ecx = eax + 0x1u;
L_6290f1:;
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)edx, B = (u8)((u8)edx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6290f1; }
    eax = (u32)(eax - ecx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x7cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x629108u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x78u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x74u);
    if (zf) goto L_629122;
    edx = ebx + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x62911fu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_629122:;
    eax = esp + 0x74u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe19778u;
    e.sw8(esp + 0x150u, 0x3eu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x629139u); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x14cu, 0x3du);
    if (zf) goto L_629158;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x629151u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x629158u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_629158:;
    ecx = esp + 0x18u;
    e.sw8(esp + 0x14cu, 0x28u);
    { e.retslot(esp - 4, 0x629169u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_629169:;
    ecx = esp + 0x4cu;
    e.sw8(esp + 0x14cu, 0x27u);
    { e.retslot(esp - 4, 0x62917au); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    edi = e.sr32(esp + 0x40u);
    edi = (u32)(edi + 0x1u);
    e.tick(); goto L_6288ea;
L_629186:;
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    edi = eax;
    if ((cf||zf)) goto L_6291a6;
    { e.retslot(esp - 4, 0x629191u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x38u);
    esi = e.sr32(esp + 0x34u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_6291a6;
    { e.retslot(esp - 4, 0x6291a2u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x38u);
L_6291a6:;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6291cd;
    eax = (u32)(eax - edi);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    ecx = eax * 4;
    ebx = ecx + esi;
    if ((zf||sf!=of)) goto L_6291c9;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x6291c6u); CallRet r = e.call(0xbf67a7u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memmove_s
    esp = (u32)(esp + 0x10u);
L_6291c9:;
    e.sw32(esp + 0x38u, ebx);
L_6291cd:;
    ecx = esp + 0x104u;
    e.sw8(esp + 0x14cu, 0x26u);
    { e.retslot(esp - 4, 0x6291e1u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xe0u;
    e.sw8(esp + 0x14cu, 0xbu);
    { e.retslot(esp - 4, 0x6291f5u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ebx = 0u;
L_6291f7:;
    { u32 V = 0xcf50f4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x120u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x62920du); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa8u;
    e.sw8(esp + 0x150u, 0x3fu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x629222u); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0x18u;
    e.sw8(esp + 0x14cu, 0xbu);
    { e.retslot(esp - 4, 0x629233u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xa4u;
    { e.retslot(esp - 4, 0x62923fu); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_629c8c;
    ecx = esp + 0xe0u;
    { e.retslot(esp - 4, 0x629253u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x104u;
    e.sw8(esp + 0x14cu, 0x40u);
    { e.retslot(esp - 4, 0x629267u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    edx = esp + 0x104u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xe4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xacu;
    e.sw8(esp + 0x154u, 0x41u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x62928bu); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    ecx = esp + 0xe0u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa8u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x62929fu); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_629345;
    goto L_6292b0;
L_6292b0:;
    ecx = esp + 0xe0u;
    { e.retslot(esp - 4, 0x6292bcu); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    edi = e.sr32(esp + 0x34u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = e.sr32(esp + 0x38u);
    e.sw32(esp + 0x60u, eax);
    if (zf) goto L_6292eb;
    edx = e.sr32(esp + 0x3cu);
    ecx = esi;
    ecx = (u32)(ecx - edi);
    edx = (u32)(edx - edi);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); ecx = R; }
    { u32 A = edx; u32 R = (u32)((i32)A >> 2); edx = R; }
    { u32 A = ecx, B = (u32)(edx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6292eb;
    e.w32(esi, eax);
    esi = (u32)(esi + 0x4u);
    e.sw32(esp + 0x38u, esi);
    goto L_62930d;
L_6292eb:;
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_6292f4;
    { e.retslot(esp - 4, 0x6292f4u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6292f4:;
    edx = esp + 0x60u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x38u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x50u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x62930du); CallRet r = e.call(0x441f30u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
L_62930d:;
    ecx = esp + 0x104u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xe4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xacu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x629329u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    eax = esp + 0xe0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa8u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x62933du); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_6292b0; }
L_629345:;
    eax = e.sr32(esp + 0x38u);
    esi = e.sr32(esp + 0x34u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    edi = eax;
    if ((cf||zf)) goto L_629369;
    { e.retslot(esp - 4, 0x629358u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x38u);
    esi = e.sr32(esp + 0x34u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_629369;
    { e.retslot(esp - 4, 0x629369u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_629369:;
    ecx = edi;
    ecx = (u32)(ecx - esi);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); ecx = R; }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = edi;
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x62937au); CallRet r = e.call(0x623170u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_IntroSortLoop_00623170
    edi = 0u;
L_62937c:;
    esi = e.sr32(esp + 0x34u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = e.sr32(esp + 0x38u);
    ebp = 0x40000u;
    e.sw32(esp + 0x40u, edi);
    if (zf) goto L_629c1b;
    ecx = eax;
    ecx = (u32)(ecx - esi);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); ecx = R; }
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_629c1b;
    edx = e.r32(esi + edi * 4);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x50u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xacu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6293b9u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    { u32 V = 0xcf5124u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xbcu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    e.sw8(esp + 0x154u, 0x42u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6293d7u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    esi = 0x20000u;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | esi));
    ecx = eax;
    e.sw8(esp + 0x14cu, 0x43u);
    { e.retslot(esp - 4, 0x6293efu); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_629424;
    { u32 V = 0xcf511cu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x629406u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | ebp));
    ecx = eax;
    e.sw32(esp + 0x14cu, 0x44u);
    { e.retslot(esp - 4, 0x62941cu); CallRet r = e.call(0xb66250u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetBoolean
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_629424;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
    goto L_629426;
L_629424:;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0u);
L_629426:;
    { u32 A = e.sr32(esp + 0x10u), B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14cu, 0x43u);
    if (zf) goto L_629448;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffbffffu));
    ecx = esp + 0x18u;
    { e.retslot(esp - 4, 0x629448u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_629448:;
    { u32 A = e.sr32(esp + 0x10u), B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14cu, 0x42u);
    if (zf) goto L_62946d;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffdffffu));
    ecx = esp + 0xb8u;
    { e.retslot(esp - 4, 0x62946du); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_62946d:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_629bfe;
    { u32 V = 0xcf5110u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x629488u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x14cu, 0x45u);
    { e.retslot(esp - 4, 0x629497u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x18u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    e.sw8(esp + 0x14cu, 0x42u);
    { e.retslot(esp - 4, 0x6294adu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6294eb;
    { u32 V = 0xcf5110u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6294c4u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x14cu, 0x46u);
    { e.retslot(esp - 4, 0x6294d3u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x18u;
    ebp = eax;
    e.sw8(esp + 0x14cu, 0x42u);
    { e.retslot(esp - 4, 0x6294e6u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    goto L_6298be;
L_6294eb:;
    { u32 V = 0xce5804u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6294feu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x14cu, 0x47u);
    { e.retslot(esp - 4, 0x62950du); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x18u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    e.sw8(esp + 0x14cu, 0x42u);
    { e.retslot(esp - 4, 0x629523u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6298a9;
    { u32 V = 0xce5804u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x62953eu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x14cu, 0x48u);
    { e.retslot(esp - 4, 0x62954du); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x18u;
    e.sw32(esp + 0x60u, eax);
    e.sw8(esp + 0x14cu, 0x42u);
    { e.retslot(esp - 4, 0x629562u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ebp = 0u;
    ecx = 0x18ccu;
    e.sw32(esp + 0x14u, ebp);
    e.sw32(esp + 0x70u, ecx);
L_629571:;
    edx = e.r32(0xe188a8u);
    eax = e.r32(ecx + edx);
    edx = e.sr32(esp + 0x60u);
    { u32 A = e.r32(eax + 0x28u), B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_62988c;
    { u32 V = 0xcec778u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x62959au); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x14cu, 0x49u);
    { e.retslot(esp - 4, 0x6295a9u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    esi = eax;
    e.sw32(esp + 0x74u, ebp);
    e.sw32(esp + 0x78u, ebp);
    edx = eax + 0x1u;
L_6295b6:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6295b6; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x7cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6295cdu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x78u);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x74u);
    if (zf) goto L_6295e7;
    ecx = ebx + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6295e4u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6295e7:;
    edx = (u32)e.sr8(esp + 0x14u);
    edx = (edx & 0xFFFFFF00u) | (u8)((u8)((u8)edx + 0x40u));
    ecx = esp + 0xf4u;
    e.sw8(esp + 0x14cu, 0x4au);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x629604u); CallRet r = e.call(0x531030u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_ConstructByte
    ecx = esp + 0x74u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x48u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x154u, 0x4bu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x62961du); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe196ecu;
    e.sw8(esp + 0x150u, 0x4cu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x629630u); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    eax = e.sr32(esp + 0x48u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x14cu, 0x4bu);
    if (zf) goto L_629657;
    ecx = e.sr32(esp + 0x44u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x629650u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x629657u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_629657:;
    ecx = e.sr32(esp + 0xf8u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x14cu, 0x4au);
    if (zf) goto L_629684;
    eax = e.sr32(esp + 0xf4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x62967du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x629684u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_629684:;
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x14cu, 0x49u);
    if (zf) goto L_6296a3;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x62969cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6296a3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6296a3:;
    ecx = esp + 0x18u;
    e.sw8(esp + 0x14cu, 0x42u);
    { e.retslot(esp - 4, 0x6296b4u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xcf5108u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xbcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6296cau); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ebx = e.sr32(esp + 0x10u);
    ebx = (u32)(ebx | 0x80000u);
    ecx = eax;
    e.sw8(esp + 0x14cu, 0x4du);
    e.sw32(esp + 0x10u, ebx);
    { e.retslot(esp - 4, 0x6296e7u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_629723;
    { u32 V = 0xcf5108u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6296feu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ebx = (u32)(ebx | 0x100000u);
    ecx = eax;
    e.sw32(esp + 0x14cu, 0x4eu);
    e.sw32(esp + 0x10u, ebx);
    { e.retslot(esp - 4, 0x62971au); CallRet r = e.call(0xb66250u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetBoolean
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x2cu, 0x1u);
    if (!zf) goto L_629728;
L_629723:;
    e.sw8(esp + 0x2cu, 0x0u);
L_629728:;
    edx = e.sr32(esp + 0x2cu);
    edi = e.r32(0xe1972cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0xcu);
    { u32 A = edi, B = (u32)(e.r32(0xe19730u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    esi = esp;
    if ((cf||zf)) goto L_629745;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x629745u); CallRet r = e.call(0xbf6713u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_629745:;
    e.w32(esi + 0x4u, edi);
    e.w32(esi + 0x8u, ebp);
    e.w32(esi, 0xe19724u);
    eax = e.r32(0xe19724u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_629762;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x629762u); CallRet r = e.call(0x48d3b0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_BitIterator_Advance_0048D3B0
L_629762:;
    eax = esp + 0xdcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe19724u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x629774u); CallRet r = e.call(0x49e150u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // 
    { u32 A = ebx, B = (u32)(0x100000u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14cu, 0x4du);
    if (zf) goto L_62979a;
    ebx = (u32)(ebx & 0xffefffffu);
    ecx = esp + 0x18u;
    e.sw32(esp + 0x10u, ebx);
    { e.retslot(esp - 4, 0x62979au); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_62979a:;
    { u32 A = ebx, B = (u32)(0x80000u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14cu, 0x42u);
    if (zf) goto L_6297c3;
    ebx = (u32)(ebx & 0xfff7ffffu);
    ecx = esp + 0xb8u;
    e.sw32(esp + 0x10u, ebx);
    { e.retslot(esp - 4, 0x6297c3u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_6297c3:;
    ecx = e.sr32(esp + 0x14u);
    edx = esp + 0x8cu;
    e.sw32(esp + 0x8cu, ecx);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe19758u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6297e0u); CallRet r = e.call(0x6257d0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 V = 0xce59b4u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6297f3u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x14cu, 0x4fu);
    { e.retslot(esp - 4, 0x629802u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    edi = eax;
    e.sw32(esp + 0x68u, ebp);
    e.sw32(esp + 0x6cu, ebp);
    ecx = eax + 0x1u;
L_629810:;
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)edx, B = (u8)((u8)edx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_629810; }
    eax = (u32)(eax - ecx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x70u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x629827u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x6cu);
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x68u);
    if (zf) goto L_629841;
    ecx = ebx + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x62983eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_629841:;
    edx = esp + 0x68u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe19788u;
    e.sw8(esp + 0x150u, 0x50u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x629858u); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x14cu, 0x4fu);
    if (zf) goto L_629877;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x629870u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x629877u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_629877:;
    ecx = esp + 0x18u;
    e.sw8(esp + 0x14cu, 0x42u);
    { e.retslot(esp - 4, 0x629888u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x70u);
L_62988c:;
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) + 0x1u));
    ecx = (u32)(ecx + 0x4u);
    { u32 A = ecx, B = (u32)(0x18ecu); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x70u, ecx);
    if ((sf!=of)) { e.tick(); goto L_629571; }
    goto L_629bfe;
L_6298a9:;
    eax = e.r32(0xe188a8u);
    ecx = e.r32(eax + 0x18ecu);
    eax = e.r32(eax + ecx * 4 + 0x18ccu);
    ebp = e.r32(eax + 0x20u);
L_6298be:;
    edi = 0u;
    { u32 A = ebp, B = (u32)(edi); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_629bfe;
    { u32 V = 0xcec778u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6298dbu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x14cu, 0x51u);
    { e.retslot(esp - 4, 0x6298eau); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    esi = eax;
    e.sw32(esp + 0x84u, edi);
    e.sw32(esp + 0x88u, edi);
    edx = eax + 0x1u;
    ecx = ecx;
L_629900:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_629900; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x8cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x62991au); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x88u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x84u);
    if (zf) goto L_62993a;
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x629937u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_62993a:;
    ecx = (u32)e.sr8(esp + 0x40u);
    ecx = (ecx & 0xFFFFFF00u) | (u8)((u8)((u8)ecx + 0x40u));
    e.sw8(esp + 0x14cu, 0x52u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x629957u); CallRet r = e.call(0x531030u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_ConstructByte
    edx = esp + 0x84u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x100u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x154u, 0x53u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x629976u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe196ecu;
    e.sw8(esp + 0x150u, 0x54u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x629989u); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    eax = e.sr32(esp + 0x100u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x14cu, 0x53u);
    if (zf) goto L_6299b6;
    ecx = e.sr32(esp + 0xfcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6299afu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6299b6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6299b6:;
    ecx = e.sr32(esp + 0x98u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x14cu, 0x52u);
    if (zf) goto L_6299e3;
    eax = e.sr32(esp + 0x94u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6299dcu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6299e3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6299e3:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x14cu, 0x51u);
    if (zf) goto L_629a02;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6299fbu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x629a02u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_629a02:;
    ecx = esp + 0x18u;
    e.sw8(esp + 0x14cu, 0x42u);
    { e.retslot(esp - 4, 0x629a13u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xcf5108u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xbcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x629a29u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    edi = e.sr32(esp + 0x10u);
    edi = (u32)(edi | 0x200000u);
    ecx = eax;
    e.sw8(esp + 0x14cu, 0x55u);
    e.sw32(esp + 0x10u, edi);
    { e.retslot(esp - 4, 0x629a46u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_629a85;
    { u32 V = 0xcf5108u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x629a5du); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    edi = (u32)(edi | 0x400000u);
    ecx = eax;
    e.sw32(esp + 0x14cu, 0x56u);
    e.sw32(esp + 0x10u, edi);
    { e.retslot(esp - 4, 0x629a79u); CallRet r = e.call(0xb66250u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetBoolean
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x9cu, 0x1u);
    if (!zf) goto L_629a8d;
L_629a85:;
    e.sw8(esp + 0x9cu, 0x0u);
L_629a8d:;
    ecx = e.sr32(esp + 0x9cu);
    ebx = e.r32(0xe1972cu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0xcu);
    { u32 A = ebx, B = (u32)(e.r32(0xe19730u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    esi = esp;
    if ((cf||zf)) goto L_629aad;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x629aadu); CallRet r = e.call(0xbf6713u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_629aad:;
    e.w32(esi, 0x0u);
    e.w32(esi + 0x4u, ebx);
    e.w32(esi + 0x8u, 0x0u);
    e.w32(esi, 0xe19724u);
    eax = e.r32(0xe19724u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    if ((cf||zf)) goto L_629ad4;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x629ad4u); CallRet r = e.call(0x48d3b0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_BitIterator_Advance_0048D3B0
L_629ad4:;
    edx = esp + 0x13cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe19724u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x629ae6u); CallRet r = e.call(0x49e150u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // 
    { u32 A = edi, B = (u32)(0x400000u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14cu, 0x55u);
    if (zf) goto L_629b0c;
    edi = (u32)(edi & 0xffbfffffu);
    ecx = esp + 0x18u;
    e.sw32(esp + 0x10u, edi);
    { e.retslot(esp - 4, 0x629b0cu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_629b0c:;
    { u32 A = edi, B = (u32)(0x200000u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14cu, 0x42u);
    if (zf) goto L_629b35;
    edi = (u32)(edi & 0xffdfffffu);
    ecx = esp + 0xb8u;
    e.sw32(esp + 0x10u, edi);
    { e.retslot(esp - 4, 0x629b35u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_629b35:;
    eax = esp + 0x60u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe19758u;
    e.sw32(esp + 0x64u, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x629b48u); CallRet r = e.call(0x6257d0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 V = 0xce59b4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x629b5bu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x14cu, 0x57u);
    { e.retslot(esp - 4, 0x629b6au); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    edi = eax;
    eax = 0u;
    e.sw32(esp + 0x7cu, eax);
    e.sw32(esp + 0x80u, eax);
    eax = edi;
    ecx = eax + 0x1u;
    edi = edi;
L_629b80:;
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)edx, B = (u8)((u8)edx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_629b80; }
    eax = (u32)(eax - ecx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x84u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x629b9au); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x80u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x7cu);
    if (zf) goto L_629bb7;
    edx = ebx + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x629bb4u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_629bb7:;
    eax = esp + 0x7cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe19788u;
    e.sw8(esp + 0x150u, 0x58u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x629bceu); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x14cu, 0x57u);
    if (zf) goto L_629bed;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x629be6u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x629bedu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_629bed:;
    ecx = esp + 0x18u;
    e.sw8(esp + 0x14cu, 0x42u);
    { e.retslot(esp - 4, 0x629bfeu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_629bfe:;
    ecx = esp + 0x4cu;
    e.sw8(esp + 0x14cu, 0x41u);
    { e.retslot(esp - 4, 0x629c0fu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    edi = e.sr32(esp + 0x40u);
    edi = (u32)(edi + 0x1u);
    e.tick(); goto L_62937c;
L_629c1b:;
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    edi = eax;
    if ((cf||zf)) goto L_629c3b;
    { e.retslot(esp - 4, 0x629c26u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x38u);
    esi = e.sr32(esp + 0x34u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_629c3b;
    { e.retslot(esp - 4, 0x629c37u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x38u);
L_629c3b:;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_629c62;
    eax = (u32)(eax - edi);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    ecx = eax * 4;
    ebx = ecx + esi;
    if ((zf||sf!=of)) goto L_629c5e;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x629c5bu); CallRet r = e.call(0xbf67a7u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memmove_s
    esp = (u32)(esp + 0x10u);
L_629c5e:;
    e.sw32(esp + 0x38u, ebx);
L_629c62:;
    ecx = esp + 0x104u;
    e.sw8(esp + 0x14cu, 0x40u);
    { e.retslot(esp - 4, 0x629c76u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xe0u;
    e.sw8(esp + 0x14cu, 0xbu);
    { e.retslot(esp - 4, 0x629c8au); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ebx = 0u;
L_629c8c:;
    ecx = esp + 0xa4u;
    e.sw8(esp + 0x14cu, 0xau);
    { e.retslot(esp - 4, 0x629ca0u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = e.sr32(esp + 0x34u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_629cb1;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x629caeu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_629cb1:;
    ecx = esp + 0x118u;
    e.sw32(esp + 0x34u, ebx);
    e.sw32(esp + 0x38u, ebx);
    e.sw32(esp + 0x3cu, ebx);
    e.sw32(esp + 0x14cu, 0xffffffffu);
    { e.retslot(esp - 4, 0x629cd4u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_629cd4:;
    eax = e.r32(0xe188a8u);
    { u32 A = e.r32(eax + 0x1fe4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_629ced;
    ecx = eax + 0x1ef0u;
    { e.retslot(esp - 4, 0x629cedu); CallRet r = e.call(0x773860u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_Session_SendGameSetupMessage
L_629ced:;
    ecx = e.sr32(esp + 0x144u);
    edi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x62bb60 STL_Map_Subscript_0062BB60: 113 lenh exe, ret 0x4
template <int PC, class E> CallRet l_62bb60(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = 0xc790d0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x2cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0x44u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ecx = e.r32(esi + 0x4u);
    eax = e.r32(ecx + 0x4u);
    ebx = 0u;
    { u8 A = e.r8(eax + 0x1du), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    if (!zf) goto L_62bba5;
    edx = e.r32(ebp);
L_62bb92:;
    { u32 A = e.r32(eax + 0xcu), B = (u32)(edx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_62bb9c;
    eax = e.r32(eax + 0x8u);
    goto L_62bba0;
L_62bb9c:;
    ecx = eax;
    eax = e.r32(eax);
L_62bba0:;
    { u8 A = e.r8(eax + 0x1du), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_62bb92; }
L_62bba5:;
    { u32 A = ecx, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = ecx;
    if (zf) goto L_62bbb8;
    eax = e.r32(ebp);
    { u32 A = eax, B = (u32)(e.r32(ecx + 0xcu)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_62bc84;
L_62bbb8:;
    ecx = esp + 0x20u;
    { e.retslot(esp - 4, 0x62bbc1u); CallRet r = e.call(0x5827f0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.sw32(esp + 0x24u, eax);
    e.w8(eax + 0x15u, 0x1u);
    eax = e.sr32(esp + 0x24u);
    e.w32(eax + 0x4u, eax);
    eax = e.sr32(esp + 0x24u);
    e.w32(eax, eax);
    eax = e.sr32(esp + 0x24u);
    e.w32(eax + 0x8u, eax);
    e.sw32(esp + 0x28u, ebx);
    ecx = e.sr32(esp + 0x4cu);
    edx = e.r32(ecx);
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.sw32(esp + 0x48u, ebx);
    e.sw32(esp + 0x30u, edx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x62bbfdu); CallRet r = e.call(0x58d4b0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0x54u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x62bc15u); CallRet r = e.call(0x62b9a0u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    esi = e.r32(eax);
    edi = e.r32(eax + 0x4u);
    eax = e.sr32(esp + 0x34u);
    edx = e.r32(eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ebp = ecx;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x28u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x58u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x62bc38u); CallRet r = e.call(0x58ad40u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // STL_MissionScalarTree_EraseRange_0058ad40
    ecx = e.sr32(esp + 0x34u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x62bc42u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    eax = e.sr32(esp + 0x28u);
    esp = (u32)(esp + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x3cu, ebx);
    e.sw32(esp + 0x40u, ebx);
    edx = e.r32(eax);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ebp = ecx;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x28u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x58u, 0xffffffffu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x62bc6fu); CallRet r = e.call(0x58ad40u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // STL_MissionScalarTree_EraseRange_0058ad40
    eax = e.sr32(esp + 0x24u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x62bc79u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x24u, ebx);
    e.sw32(esp + 0x28u, ebx);
L_62bc84:;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_62bc8d;
    { e.retslot(esp - 4, 0x62bc8du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_62bc8d:;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_62bc97;
    { e.retslot(esp - 4, 0x62bc97u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_62bc97:;
    ecx = e.sr32(esp + 0x3cu);
    eax = edi + 0x10u;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x38u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x667eb0 STL_Map_U16Int_Subscript_00667eb0: 50 lenh exe, ret 0x4
template <int PC, class E> CallRet l_667eb0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    edx = e.r32(ecx + 0x4u);
    eax = e.r32(edx + 0x4u);
    esp = (u32)(esp - 0x10u);
    { u8 A = e.r8(eax + 0x15u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0x18u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    if (!zf) goto L_667ee5;
    esi = (u32)e.r16(ebx);
L_667ed0:;
    { u16 A = e.r16(eax + 0xcu), B = (u16)((u16)esi); u16 R = (u16)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_667edb;
    eax = e.r32(eax + 0x8u);
    goto L_667edf;
L_667edb:;
    edx = eax;
    eax = e.r32(eax);
L_667edf:;
    { u8 A = e.r8(eax + 0x15u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_667ed0; }
L_667ee5:;
    { u32 A = edx, B = (u32)(e.r32(ecx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = edx;
    esi = ecx;
    if (zf) goto L_667ef7;
    eax = (eax & 0xFFFF0000u) | (u16)(e.r16(ebx));
    { u16 A = (u16)eax, B = (u16)(e.r16(edx + 0xcu)); u16 R = (u16)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_667f1d;
L_667ef7:;
    edx = (edx & 0xFFFF0000u) | (u16)(e.r16(ebx));
    eax = esp + 0xcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw16(esp + 0x14u, (u16)edx);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x20u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x667f18u); CallRet r = e.call(0x6658d0u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    esi = e.r32(eax);
    edi = e.r32(eax + 0x4u);
L_667f1d:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_667f26;
    { e.retslot(esp - 4, 0x667f26u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_667f26:;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_667f30;
    { e.retslot(esp - 4, 0x667f30u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_667f30:;
    eax = edi + 0x10u;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x66e610 STL_Map_U16Map_Subscript_0066e610: 113 lenh exe, ret 0x4
template <int PC, class E> CallRet l_66e610(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = 0xc7bd20u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x2cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0x44u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ecx = e.r32(esi + 0x4u);
    eax = e.r32(ecx + 0x4u);
    ebx = 0u;
    { u8 A = e.r8(eax + 0x1du), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    if (!zf) goto L_66e657;
    edx = (u32)e.r16(ebp);
L_66e643:;
    { u16 A = e.r16(eax + 0xcu), B = (u16)((u16)edx); u16 R = (u16)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_66e64e;
    eax = e.r32(eax + 0x8u);
    goto L_66e652;
L_66e64e:;
    ecx = eax;
    eax = e.r32(eax);
L_66e652:;
    { u8 A = e.r8(eax + 0x1du), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_66e643; }
L_66e657:;
    { u32 A = ecx, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = ecx;
    if (zf) goto L_66e66c;
    eax = (eax & 0xFFFF0000u) | (u16)(e.r16(ebp));
    { u16 A = (u16)eax, B = (u16)(e.r16(ecx + 0xcu)); u16 R = (u16)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_66e73a;
L_66e66c:;
    ecx = esp + 0x20u;
    { e.retslot(esp - 4, 0x66e675u); CallRet r = e.call(0x659df0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.sw32(esp + 0x24u, eax);
    e.w8(eax + 0x15u, 0x1u);
    eax = e.sr32(esp + 0x24u);
    e.w32(eax + 0x4u, eax);
    eax = e.sr32(esp + 0x24u);
    e.w32(eax, eax);
    eax = e.sr32(esp + 0x24u);
    e.w32(eax + 0x8u, eax);
    e.sw32(esp + 0x28u, ebx);
    ecx = e.sr32(esp + 0x4cu);
    edx = (edx & 0xFFFF0000u) | (u16)(e.r16(ecx));
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.sw32(esp + 0x48u, ebx);
    e.sw16(esp + 0x30u, (u16)edx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x66e6b3u); CallRet r = e.call(0x665340u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0x54u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x66e6cbu); CallRet r = e.call(0x66d650u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    esi = e.r32(eax);
    edi = e.r32(eax + 0x4u);
    eax = e.sr32(esp + 0x34u);
    edx = e.r32(eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ebp = ecx;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x28u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x58u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x66e6eeu); CallRet r = e.call(0x664450u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // 
    ecx = e.sr32(esp + 0x34u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x66e6f8u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    eax = e.sr32(esp + 0x28u);
    esp = (u32)(esp + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x3cu, ebx);
    e.sw32(esp + 0x40u, ebx);
    edx = e.r32(eax);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ebp = ecx;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x28u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x58u, 0xffffffffu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x66e725u); CallRet r = e.call(0x664450u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // 
    eax = e.sr32(esp + 0x24u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x66e72fu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x24u, ebx);
    e.sw32(esp + 0x28u, ebx);
L_66e73a:;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_66e743;
    { e.retslot(esp - 4, 0x66e743u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_66e743:;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_66e74d;
    { e.retslot(esp - 4, 0x66e74du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_66e74d:;
    ecx = e.sr32(esp + 0x3cu);
    eax = edi + 0x10u;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x38u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x68ee00 BSP_AwardTracker_DropMissionSeenHint: 187 lenh exe, ret 0x4
template <int PC, class E> CallRet l_68ee00(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc7e1a0u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x30u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { e.retslot(esp - 4, 0x68ee2cu); CallRet r = e.call(0x4c3020u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_PooledStringList_AllocateSentinel
    e.sw32(esp + 0x30u, eax);
    eax = 0u;
    e.sw32(esp + 0x34u, eax);
    ebx = (u32)(ebx + 0x48u);
    e.sw32(esp + 0x44u, eax);
    eax = e.r32(ebx + 0x4u);
    esi = e.r32(eax);
    e.sw32(esp + 0x10u, ebx);
    e.sw32(esp + 0x28u, esi);
    ebx = ebx;
L_68ee50:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.r32(ebx + 0x4u);
    if (zf) goto L_68ee5c;
    { e.retslot(esp - 4, 0x68ee5cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_68ee5c:;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68efc1;
    { u32 A = esi, B = (u32)(e.r32(ebx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_68ee6e;
    { e.retslot(esp - 4, 0x68ee6eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_68ee6e:;
    edi = 0u;
    esi = (u32)(esi + 0x8u);
    eax = esp + 0x1cu;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1cu, edi);
    e.sw32(esp + 0x20u, edi);
    if (zf) goto L_68eeb2;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68ee91u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x20u);
    if (zf) goto L_68eeab;
    ecx = e.sr32(esp + 0x1cu);
    edx = e.r32(esi + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68eea8u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_68eeab:;
    { u32 A = e.sr32(esp + 0x1cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_68eebd;
L_68eeb2:;
    eax = e.sr32(ebp + 0x8u);
    eax = e.r32(eax);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    goto L_68eed9;
L_68eebd:;
    eax = e.sr32(ebp + 0x8u);
    { u32 A = e.r32(eax), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_68eecc;
    eax = 0x1u;
    goto L_68eed9;
L_68eecc:;
    ecx = e.r32(eax + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68eed6u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
L_68eed9:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xfu, (!zf) ? 1 : 0);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_68eefb;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68eef4u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68eefbu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_68eefb:;
    { u8 A = e.sr8(esp + 0xfu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68efa6;
    edx = e.sr32(esp + 0x28u);
    { u32 A = edx, B = (u32)(e.r32(ebx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_68ef14;
    { e.retslot(esp - 4, 0x68ef14u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_68ef14:;
    ebx = 0u;
    eax = esp + 0x14u;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14u, ebx);
    e.sw32(esp + 0x18u, ebx);
    if (zf) goto L_68ef4f;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x68ef34u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_68ef4f;
    ecx = e.sr32(esp + 0x14u);
    edx = e.r32(esi + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68ef4cu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_68ef4f:;
    eax = e.sr32(esp + 0x30u);
    edx = e.r32(eax + 0x4u);
    edi = eax + 0x4u;
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    e.sw8(esp + 0x50u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68ef6eu); CallRet r = e.call(0x4ce6f0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeRenderResourceAliasNode_AllocateCopy
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    esi = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68ef7bu); CallRet r = e.call(0x4ce780u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeAliasList_GrowCount
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(edi, esi);
    eax = e.r32(esi + 0x4u);
    e.w32(eax, esi);
    e.sw8(esp + 0x44u, 0x0u);
    if (zf) goto L_68efa2;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68ef9bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x68efa2u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_68efa2:;
    ebx = e.sr32(esp + 0x10u);
L_68efa6:;
    esi = e.sr32(esp + 0x28u);
    { u32 A = esi, B = (u32)(e.r32(ebx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_68efb4;
    { e.retslot(esp - 4, 0x68efb4u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_68efb4:;
    ecx = e.r32(esi);
    e.sw32(esp + 0x28u, ecx);
    esi = ecx;
    e.tick(); goto L_68ee50;
L_68efc1:;
    edx = esp + 0x2cu;
    { u32 A = ebx, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_68eff9;
    esi = e.sr32(esp + 0x30u);
    eax = e.r32(esi);
    ecx = ebx;
    edi = edx;
    e.sw32(esp + 0x28u, eax);
    { e.retslot(esp - 4, 0x68efdcu); CallRet r = e.call(0x4d05e0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_PooledStringList_ClearStorage
    edx = e.sr32(esp + 0x10u);
    eax = e.r32(ebx + 0x4u);
    ecx = e.r32(eax);
    eax = e.sr32(esp + 0x28u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = edi;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0x68eff9u); CallRet r = e.call(0x4d26a0u, ecx, A, 7, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 28; }   // BSP_RenderAliasList_InsertRange
L_68eff9:;
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x44u, 0xffffffffu);
    { e.retslot(esp - 4, 0x68f00au); CallRet r = e.call(0x4d05e0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_PooledStringList_ClearStorage
    ecx = e.sr32(esp + 0x30u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x68f014u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    ecx = e.sr32(esp + 0x40u);
    esp = (u32)(esp + 0x4u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x6ad600 BSP_Game_ClearMissionLuaGlobals: 164 lenh exe, ret 0x0
template <int PC, class E> CallRet l_6ad600(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc7fbd0u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x3cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    { u32 V = 0x7u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0x1cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6ad639u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6ad657;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf8268u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6ad654u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6ad657:;
    ecx = e.r32(0xe188a8u);
    edx = esp + 0x20u;
    ecx = (u32)(ecx + 0x1a0cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x58u, edi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6ad671u); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x58u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6ad682u); CallRet r = e.call(0xb67350u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_SetNil
    ecx = esp + 0x20u;
    e.sw8(esp + 0x54u, 0x0u);
    { e.retslot(esp - 4, 0x6ad690u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = e.sr32(esp + 0x14u);
    esi = (u32)(esi | 0xffffffffu);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x54u, esi);
    if (zf) goto L_6ad6b6;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6ad6afu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6ad6b6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6ad6b6:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0x1cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6ad6cbu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6ad6e9;
    edx = e.sr32(esp + 0x10u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce7494u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6ad6e6u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6ad6e9:;
    ecx = e.r32(0xe188a8u);
    eax = esp + 0x20u;
    ebx = 0x2u;
    ecx = (u32)(ecx + 0x1a0cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x58u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6ad708u); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x58u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6ad719u); CallRet r = e.call(0xb67350u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_SetNil
    ecx = esp + 0x20u;
    e.sw8(esp + 0x54u, (u8)ebx);
    { e.retslot(esp - 4, 0x6ad726u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x54u, esi);
    if (zf) goto L_6ad749;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6ad742u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6ad749u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6ad749:;
    ebp = 0xe08df0u;
    ebx = 0x4u;
L_6ad753:;
    esi = e.sr32(ebp);
    eax = esi;
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0x1cu, edi);
    edx = eax + 0x1u;
L_6ad763:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6ad763; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6ad77au); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6ad794;
    edx = e.sr32(esp + 0x18u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6ad791u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6ad794:;
    ecx = e.r32(0xe188a8u);
    eax = esp + 0x34u;
    ecx = (u32)(ecx + 0x1a0cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x58u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6ad7aeu); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x58u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6ad7bfu); CallRet r = e.call(0xb67350u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_SetNil
    ecx = esp + 0x34u;
    e.sw8(esp + 0x54u, (u8)ebx);
    { e.retslot(esp - 4, 0x6ad7ccu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x54u, 0xffffffffu);
    if (zf) goto L_6ad7f3;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6ad7ecu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6ad7f3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6ad7f3:;
    ebp = (u32)(ebp + ebx);
    { u32 A = ebp, B = (u32)(0xe08dfcu); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_6ad753; }
    ecx = e.sr32(esp + 0x4cu);
    edi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x6addc0 BSP_MissionLoad_ResolveTableRefByStringKey: 244 lenh exe, ret 0x1c
template <int PC, class E> CallRet l_6addc0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc7fcc3u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x78u);
    eax = esp + 0x9cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x90u;
    e.sw32(esp + 0x88u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6addfcu); CallRet r = e.call(0xb68100u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByNativeString_00b68100
    ecx = esp + 0x3cu;
    e.sw8(esp + 0x80u, 0x2u);
    { e.retslot(esp - 4, 0x6ade0du); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6ade17u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x8cu, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6ade32u); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x80u, 0x5u);
    if (zf) goto L_6ade59;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6ade52u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6ade59u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6ade59:;
    ecx = e.r32(0xe188a8u);
    eax = esp + 0x28u;
    ecx = (u32)(ecx + 0x1a0cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6ade6fu); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 A = e.sr32(esp), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x80u, 0x6u);
    if (zf) goto L_6ae05c;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
L_6ade84:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6ade96u); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    eax = e.r32(eax + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6adea1;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0u);
    goto L_6adeb4;
L_6adea1:;
    { u32 V = 0xcf828cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6adeacu); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
L_6adeb4:;
    ecx = e.sr32(esp + 0x28u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6aded3;
    eax = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6adeccu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6aded3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6aded3:;
    eax = e.sr32(esp + 0x10u);
    ecx = e.sr32(esp + 0xcu);
    edx = 0u;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    edx = (edx & 0xFFFFFF00u) | (u8)((!zf) ? 1 : 0);
    edx = (u32)(edx + 0x1u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = edx;
    if (zf) goto L_6adf17;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6adf17;
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6adf17;
    eax = (u32)(eax + 0x1u);
    { u32 V = 0xcf100cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6adf02u); CallRet r = e.call(0xbf9a50u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _strcspn
    ecx = e.sr32(esp + 0x14u);
    eax = (u32)(eax + 0x1u);
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6adf17;
    { u32 A = eax, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = eax;
    if (!zf) goto L_6adf19;
L_6adf17:;
    esi = ecx;
L_6adf19:;
    eax = esi;
    eax = (u32)(eax - edi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6adf2du); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x34u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw8(esp + 0x98u, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6adf49u); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    esi = eax;
    eax = esp + 0xcu;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x8u);
    if (zf) goto L_6adf84;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6adf69u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6adf84;
    ecx = e.sr32(esp + 0xcu);
    edx = e.r32(esi + 0x4u);
    eax = e.sr32(esp + 0x10u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6adf81u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6adf84:;
    ecx = e.sr32(esp + 0x30u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x7u);
    if (zf) goto L_6adfab;
    eax = e.sr32(esp + 0x2cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6adfa4u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6adfabu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6adfab:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6adff1;
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6adfbc;
    eax = 0xe198fcu;
L_6adfbc:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6adfc2u); CallRet r = e.call(0xbfa66cu, ecx, A, 1, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    esp = (u32)(esp + 0x4u);
    eax = (u32)ftol_sse(s0);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6adfd9u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    e.sw8(esp + 0x90u, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6adfebu); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0x5cu;
    goto L_6ae01a;
L_6adff1:;
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x74u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6ae004u); CallRet r = e.call(0xb68100u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByNativeString_00b68100
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    e.sw8(esp + 0x90u, 0xau);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6ae016u); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0x70u;
L_6ae01a:;
    e.sw8(esp + 0x8cu, 0x7u);
    { e.retslot(esp - 4, 0x6ae027u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x6u);
    if (zf) goto L_6ae04e;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6ae047u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6ae04eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6ae04e:;
    { u32 A = e.sr32(esp + 0xcu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6ade84; }
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
L_6ae05c:;
    ecx = esp + 0x28u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xa0u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x90u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6ae075u); CallRet r = e.call(0xb675d0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetObject
    ecx = esp + 0x28u;
    e.sw8(esp + 0x80u, 0x5u);
    { e.retslot(esp - 4, 0x6ae086u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x80u, 0x2u);
    if (zf) goto L_6ae0ac;
    eax = e.sr32(esp);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6ae0a5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6ae0acu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6ae0ac:;
    ecx = esp + 0x3cu;
    e.sw8(esp + 0x80u, 0x1u);
    { e.retslot(esp - 4, 0x6ae0bdu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x88u;
    e.sw8(esp + 0x80u, 0x0u);
    { e.retslot(esp - 4, 0x6ae0d1u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0xa0u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x80u, 0xffffffffu);
    if (zf) goto L_6ae101;
    eax = e.sr32(esp + 0x9cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6ae0fau); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6ae101u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6ae101:;
    ecx = e.sr32(esp + 0x78u);
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x84u);
    e.ret_esp(esp + 32u); return CallRet{eax, 0.0, edx};
}

// 0x6aedc0 BSP_MissionSave_EncodeEntityRefByIntKey: 122 lenh exe, ret 0x14
template <int PC, class E> CallRet l_6aedc0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc7ff08u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x2cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    e.sw32(esp + 0x44u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6aedf3u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ecx = esp + 0x20u;
    e.sw8(esp + 0x3cu, 0x1u);
    { e.retslot(esp - 4, 0x6aee01u); CallRet r = e.call(0xb662d0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_ToUserdata
    edi = eax;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6aee7f;
    { u32 V = 0xcf8290u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6aee15u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = (u32)e.r16(edi + 0x174u);
    ecx = (u32)(u16)ecx;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x44u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6aee31u); CallRet r = e.call(0x4263b0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ConcatInt
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    e.sw8(esp + 0x44u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6aee41u); CallRet r = e.call(0xb672f0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetLStringAtIndex
    eax = e.sr32(esp + 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x3cu, 0x2u);
    if (zf) goto L_6aee65;
    ecx = e.sr32(esp + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6aee5eu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6aee65u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6aee65:;
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x3cu, 0x1u);
    if (zf) goto L_6aef32;
    eax = e.sr32(esp + 0x10u);
    goto L_6aef1f;
L_6aee7f:;
    { u32 V = 0xceb488u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xcu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6aee8du); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0xcf8290u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x40u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6aeea0u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esp + 0x8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x44u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6aeeb6u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    e.sw8(esp + 0x44u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6aeec6u); CallRet r = e.call(0xb672f0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetLStringAtIndex
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x3cu, 0x5u);
    if (zf) goto L_6aeeea;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6aeee3u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6aeeeau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6aeeea:;
    ecx = e.sr32(esp + 0x1cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x3cu, 0x4u);
    if (zf) goto L_6aef0e;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6aef07u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6aef0eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6aef0e:;
    ecx = e.sr32(esp + 0xcu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x3cu, 0x1u);
    if (zf) goto L_6aef32;
    eax = e.sr32(esp + 0x8u);
L_6aef1f:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6aef2bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6aef32u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6aef32:;
    ecx = esp + 0x20u;
    e.sw8(esp + 0x3cu, 0x0u);
    { e.retslot(esp - 4, 0x6aef40u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x44u;
    e.sw32(esp + 0x3cu, 0xffffffffu);
    { e.retslot(esp - 4, 0x6aef51u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x34u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x38u);
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
}

// 0x6aef70 BSP_MissionSave_EncodeEntityRefByNumberKey: 122 lenh exe, ret 0x18
template <int PC, class E> CallRet l_6aef70(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc7ff58u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x2cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = (u32)ftol_sse(ld(fbits(e.sr32(esp + 0x58u))));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    e.sw32(esp + 0x44u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6aefa7u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ecx = esp + 0x20u;
    e.sw8(esp + 0x3cu, 0x1u);
    { e.retslot(esp - 4, 0x6aefb5u); CallRet r = e.call(0xb662d0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_ToUserdata
    edi = eax;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6af033;
    { u32 V = 0xcf8290u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6aefc9u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = (u32)e.r16(edi + 0x174u);
    ecx = (u32)(u16)ecx;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x44u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6aefe5u); CallRet r = e.call(0x4263b0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ConcatInt
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    e.sw8(esp + 0x44u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6aeff5u); CallRet r = e.call(0xb672f0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetLStringAtIndex
    eax = e.sr32(esp + 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x3cu, 0x2u);
    if (zf) goto L_6af019;
    ecx = e.sr32(esp + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6af012u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6af019u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6af019:;
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x3cu, 0x1u);
    if (zf) goto L_6af0e6;
    eax = e.sr32(esp + 0x10u);
    goto L_6af0d3;
L_6af033:;
    { u32 V = 0xceb488u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xcu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6af041u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0xcf8290u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x40u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6af054u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esp + 0x8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x44u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6af06au); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    e.sw8(esp + 0x44u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6af07au); CallRet r = e.call(0xb672f0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetLStringAtIndex
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x3cu, 0x5u);
    if (zf) goto L_6af09e;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6af097u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6af09eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6af09e:;
    ecx = e.sr32(esp + 0x1cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x3cu, 0x4u);
    if (zf) goto L_6af0c2;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6af0bbu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6af0c2u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6af0c2:;
    ecx = e.sr32(esp + 0xcu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x3cu, 0x1u);
    if (zf) goto L_6af0e6;
    eax = e.sr32(esp + 0x8u);
L_6af0d3:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6af0dfu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6af0e6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6af0e6:;
    ecx = esp + 0x20u;
    e.sw8(esp + 0x3cu, 0x0u);
    { e.retslot(esp - 4, 0x6af0f4u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x44u;
    e.sw32(esp + 0x3cu, 0xffffffffu);
    { e.retslot(esp - 4, 0x6af105u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x34u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x38u);
    e.ret_esp(esp + 28u); return CallRet{eax, 0.0, edx};
}

// 0x6af420 BSP_MissionEntityNameMap_Rebuild: 235 lenh exe, ret 0x0
template <int PC, class E> CallRet l_6af420(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc80064u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x9cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx + 0x4u;
    ebp = 0u;
    e.sw32(esp + 0x10u, ebp);
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(eax + 0x4u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6af45cu); CallRet r = e.call(0x58b520u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_NativeStringIntTree_EraseSubtree
    eax = e.r32(esi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(esi + 0x4u);
    e.w32(esi + 0x8u, ebp);
    e.w32(eax, eax);
    eax = e.r32(esi + 0x4u);
    e.w32(eax + 0x8u, eax);
    ecx = e.r32(0xe188a8u);
    edx = esp + 0x80u;
    ecx = (u32)(ecx + 0x1a0cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6af489u); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xce7494u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x5cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x88u;
    e.sw32(esp + 0xbcu, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6af4a6u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x44u;
    e.sw8(esp + 0xb4u, 0x1u);
    { e.retslot(esp - 4, 0x6af4b7u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x30u;
    e.sw8(esp + 0xb4u, 0x2u);
    { e.retslot(esp - 4, 0x6af4c8u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x30u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x48u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    e.sw8(esp + 0xbcu, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6af4e3u); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    eax = esp + 0x44u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6af4f1u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6af712;
L_6af4f9:;
    { u32 V = 0xcf829cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x70u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6af50cu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) | 0x1u));
    ecx = eax;
    e.sw8(esp + 0xb4u, 0x4u);
    { e.retslot(esp - 4, 0x6af520u); CallRet r = e.call(0xb66250u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetBoolean
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6af559;
    { u32 V = 0xce8ed0u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x98u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6af53au); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) | 0x2u));
    ecx = eax;
    e.sw32(esp + 0xb4u, 0x5u);
    { e.retslot(esp - 4, 0x6af551u); CallRet r = e.call(0xb660a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsString
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6af559;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0u);
    goto L_6af55b;
L_6af559:;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
L_6af55b:;
    { u8 A = e.sr8(esp + 0x14u), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xb4u, 0x4u);
    if (zf) goto L_6af57e;
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) & 0xfffffffdu));
    ecx = esp + 0x94u;
    { e.retslot(esp - 4, 0x6af57eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_6af57e:;
    { u8 A = e.sr8(esp + 0x14u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xb4u, 0x3u);
    if (zf) goto L_6af59e;
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) & 0xfffffffeu));
    ecx = esp + 0x6cu;
    { e.retslot(esp - 4, 0x6af59eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_6af59e:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6af6e9;
    { u32 V = 0xce8ed0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x70u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6af5b9u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0xb4u, 0x6u);
    { e.retslot(esp - 4, 0x6af5c8u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    edi = eax;
    e.sw32(esp + 0x18u, ebp);
    e.sw32(esp + 0x1cu, ebp);
    edx = eax + 0x1u;
L_6af5d5:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6af5d5; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6af5ecu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6af606;
    ecx = e.sr32(esp + 0x18u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6af603u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6af606:;
    ecx = esp + 0x6cu;
    e.sw8(esp + 0xb4u, 0x8u);
    { e.retslot(esp - 4, 0x6af617u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ebx = e.r32(esi + 0x4u);
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6af626u); CallRet r = e.call(0x4bf370u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CaseInsensitiveStringIntMap_LowerBound
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = eax;
    e.sw32(esp + 0x24u, edi);
    if (!zf) goto L_6af635;
    { e.retslot(esp - 4, 0x6af635u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6af635:;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, esi);
    if (zf) goto L_6af66b;
    { u32 A = e.sr32(esp + 0x18u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6af64e;
    eax = e.r32(edi + 0xcu);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    goto L_6af661;
L_6af64e:;
    { u32 A = e.r32(edi + 0xcu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6af665;
    eax = e.r32(edi + 0x10u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6af65eu); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
L_6af661:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf!=of)) goto L_6af66b;
L_6af665:;
    eax = esp + 0x20u;
    goto L_6af67a;
L_6af66b:;
    ecx = e.r32(esi + 0x4u);
    e.sw32(esp + 0x2cu, ecx);
    e.sw32(esp + 0x28u, esi);
    eax = esp + 0x28u;
L_6af67a:;
    ecx = e.r32(eax);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.r32(eax + 0x4u);
    if (zf) goto L_6af687;
    { u32 A = ecx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6af68c;
L_6af687:;
    { e.retslot(esp - 4, 0x6af68cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6af68c:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ecx = esi;
    if (!zf) goto L_6af6b4;
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6af69cu); CallRet r = e.call(0x5070c0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CaseInsensitiveStringIntMap_Index
    ecx = esp + 0x44u;
    edi = eax;
    { e.retslot(esp - 4, 0x6af6a7u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6af6adu); CallRet r = e.call(0xbf8417u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    esp = (u32)(esp + 0x4u);
    e.w32(edi, eax);
    goto L_6af6c4;
L_6af6b4:;
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6af6beu); CallRet r = e.call(0x5070c0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CaseInsensitiveStringIntMap_Index
    e.w32(eax, 0xffffffffu);
L_6af6c4:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xb4u, 0x3u);
    if (zf) goto L_6af6e7;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6af6e0u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6af6e7u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6af6e7:;
    ebp = 0u;
L_6af6e9:;
    ecx = esp + 0x30u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x48u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6af6fcu); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    eax = esp + 0x44u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6af70au); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_6af4f9; }
L_6af712:;
    ecx = esp + 0x30u;
    e.sw8(esp + 0xb4u, 0x2u);
    { e.retslot(esp - 4, 0x6af723u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x44u;
    e.sw8(esp + 0xb4u, 0x1u);
    { e.retslot(esp - 4, 0x6af734u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x58u;
    e.sw8(esp + 0xb4u, 0x0u);
    { e.retslot(esp - 4, 0x6af745u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x80u;
    e.sw32(esp + 0xb4u, 0xffffffffu);
    { e.retslot(esp - 4, 0x6af75cu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0xacu);
    edi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x6af870 BSP_MissionEntityNameMap_Destruct: 24 lenh exe, ret 0x0
template <int PC, class E> CallRet l_6af870(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx + 0x4u;
    e.w32(ecx, 0xcf82bcu);
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x6af892u); CallRet r = e.call(0x58d860u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // STL_NativeStringIntTree_EraseRange
    ecx = e.r32(esi + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6af89bu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    eax = 0u;
    e.w32(esi + 0x4u, eax);
    e.w32(esi + 0x8u, eax);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x6aff90 BSP_MissionLuaFunctionNames_Destruct: 39 lenh exe, ret 0x0
template <int PC, class E> CallRet l_6aff90(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc80148u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0xcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    e.sw32(esp + 0xcu, edi);
    eax = e.r32(edi + 0x8u);
    ecx = e.r32(eax);
    esi = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    ebx = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x34u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x6affcfu); CallRet r = e.call(0x5fedc0u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // 
    ecx = e.r32(esi + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6affd8u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    ecx = e.sr32(esp + 0x1cu);
    e.w32(esi + 0x4u, ebx);
    e.w32(esi + 0x8u, ebx);
    esp = (u32)(esp + 0x4u);
    e.w32(0xe198f0u, ebx);
    e.w32(edi, 0xce3818u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x6b0020 BSP_MissionLoad_DecodeTableByStringKey: 429 lenh exe, ret 0x1c
template <int PC, class E> CallRet l_6b0020(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc801edu; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0xa4u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xd8u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xccu;
    e.sw32(esp + 0xc4u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b0063u); CallRet r = e.call(0xb68100u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByNativeString_00b68100
    { u32 V = 0xcf82ecu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xa4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x68u;
    e.sw8(esp + 0xc4u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b0081u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0xbcu, 0x3u);
    { e.retslot(esp - 4, 0x6b0090u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0xa0u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    e.sw8(esp + 0xbcu, 0x2u);
    { e.retslot(esp - 4, 0x6b00a9u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b00ff;
    ecx = esp + 0x60u;
    e.sw8(esp + 0xbcu, 0x1u);
    { e.retslot(esp - 4, 0x6b00beu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xc4u;
    e.sw8(esp + 0xbcu, 0x0u);
    { e.retslot(esp - 4, 0x6b00d2u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0xdcu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xbcu, 0xffffffffu);
    if (zf) goto L_6b0628;
    eax = e.sr32(esp + 0xd8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    goto L_6b061c;
L_6b00ff:;
    { u32 V = 0xcf82ecu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b010du); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x68u;
    e.sw8(esp + 0xc4u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b0125u); CallRet r = e.call(0xb673a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetBoolean
    eax = e.sr32(esp + 0x18u);
    edi = 0u;
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xbcu, 0x2u);
    if (zf) goto L_6b014e;
    ecx = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b0147u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b014eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b014e:;
    ecx = esp + 0x3cu;
    { e.retslot(esp - 4, 0x6b0157u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x8cu;
    e.sw8(esp + 0xbcu, 0x5u);
    { e.retslot(esp - 4, 0x6b016bu); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    e.sw32(esp + 0x30u, edi);
    e.sw32(esp + 0x34u, edi);
    e.sw32(esp + 0x38u, edi);
    e.sw32(esp + 0x20u, edi);
    e.sw32(esp + 0x24u, edi);
    e.sw32(esp + 0x28u, edi);
    e.sw32(esp + 0x54u, edi);
    e.sw32(esp + 0x58u, edi);
    e.sw32(esp + 0x5cu, edi);
    e.sw32(esp + 0x78u, edi);
    e.sw32(esp + 0x7cu, edi);
    e.sw32(esp + 0x80u, edi);
    ecx = esp + 0x8cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x40u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x68u;
    e.sw8(esp + 0xc4u, 0xau);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b01bcu); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    eax = esp + 0x3cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b01cau); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6b0329;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0xcu);
L_6b01d4:;
    ecx = esp + 0x8cu;
    { e.retslot(esp - 4, 0x6b01e0u); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b025b;
    ecx = esp + 0x3cu;
    { e.retslot(esp - 4, 0x6b01edu); CallRet r = e.call(0xb660a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsString
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x3cu;
    if (zf) goto L_6b0237;
    { e.retslot(esp - 4, 0x6b01fau); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b0204u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    e.sw8(esp + 0xc0u, 0xbu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b021au); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xbcu, 0xau);
    if (zf) goto L_6b02fd;
    eax = e.sr32(esp + 0x14u);
    goto L_6b02c4;
L_6b0237:;
    { e.retslot(esp - 4, 0x6b023cu); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b02fd;
    ecx = esp + 0x3cu;
    { e.retslot(esp - 4, 0x6b024du); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    goto L_6b02f4;
L_6b025b:;
    ecx = esp + 0x8cu;
    { e.retslot(esp - 4, 0x6b0267u); CallRet r = e.call(0xb660a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsString
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b02fd;
    ecx = esp + 0x3cu;
    { e.retslot(esp - 4, 0x6b0278u); CallRet r = e.call(0xb660a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsString
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x3cu;
    if (zf) goto L_6b02d9;
    { e.retslot(esp - 4, 0x6b0285u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x88u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b0292u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = esp + 0x84u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0xc0u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b02aau); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    ecx = e.sr32(esp + 0x88u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xbcu, 0xau);
    if (zf) goto L_6b02fd;
    eax = e.sr32(esp + 0x84u);
L_6b02c4:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b02d0u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b02d7u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    goto L_6b02fd;
L_6b02d9:;
    { e.retslot(esp - 4, 0x6b02deu); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b02fd;
    ecx = esp + 0x3cu;
    { e.retslot(esp - 4, 0x6b02ebu); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x78u;
L_6b02f4:;
    e.swf(esp + 0x14u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b02fdu); CallRet r = e.call(0x45afd0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_6b02fd:;
    edx = esp + 0x8cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x40u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x68u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b0313u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    ecx = esp + 0x3cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b0321u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_6b01d4; }
L_6b0329:;
    ebp = 0u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0xdu);
    ecx = ecx;
L_6b0330:;
    ecx = e.sr32(esp + 0x30u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b03bb;
    eax = e.sr32(esp + 0x34u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b03bb;
    esp = (u32)(esp - 0x8u);
    esi = esp;
    edi = ecx + ebp * 8;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, esp);
    e.w32(esi, 0x0u);
    e.w32(esi + 0x4u, 0x0u);
    if (zf) goto L_6b038a;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b0372u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b038a;
    eax = e.r32(esi);
    edx = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(esi + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x6b0387u); CallRet r = e.call(0xbf7680u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b038a:;
    esp = (u32)(esp - 0x14u);
    edx = esp + 0x7cu;
    ecx = esp;
    e.sw32(esp + 0x30u, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0xdcu, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b03a4u); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    e.sw8(esp + 0xd8u, 0xau);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0x6b03b1u); CallRet r = e.call(0x6b0020u, ecx, A, 7, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 28; }   // BSP_MissionLoad_DecodeTableByStringKey
    ebp = (u32)(ebp + 0x1u);
    edi = 0u;
    e.tick(); goto L_6b0330;
L_6b03bb:;
    esi = 0u;
    ecx = ecx;
L_6b03c0:;
    ecx = e.sr32(esp + 0x54u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b03f9;
    eax = e.sr32(esp + 0x58u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b03f9;
    s0 = ld(e.rf(ecx + esi * 4));
    esp = (u32)(esp - 0x18u);
    eax = esp + 0x78u;
    e.swf(esp + 0x14u, st32(s0));
    ecx = esp;
    e.sw32(esp + 0x2cu, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b03efu); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x6b03f4u); CallRet r = e.call(0x6b0be0u, ecx, A, 6, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_MissionLoad_DecodeTableByNumberKey
    esi = (u32)(esi + 0x1u);
    e.tick(); goto L_6b03c0;
L_6b03f9:;
    ebp = 0u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0xeu);
    ecx = ecx;
L_6b0400:;
    ecx = e.sr32(esp + 0x20u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b048b;
    eax = e.sr32(esp + 0x24u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b048b;
    esp = (u32)(esp - 0x8u);
    esi = esp;
    edi = ecx + ebp * 8;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1cu, esp);
    e.w32(esi, 0x0u);
    e.w32(esi + 0x4u, 0x0u);
    if (zf) goto L_6b045a;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b0442u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b045a;
    eax = e.r32(esi);
    ecx = e.r32(edi + 0x4u);
    edx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x6b0457u); CallRet r = e.call(0xbf7680u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b045a:;
    esp = (u32)(esp - 0x14u);
    eax = esp + 0x7cu;
    ecx = esp;
    e.sw32(esp + 0x2cu, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0xdcu, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b0474u); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    e.sw8(esp + 0xd8u, 0xau);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0x6b0481u); CallRet r = e.call(0x6aea00u, ecx, A, 7, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 28; }   // BSP_MissionLoad_DecodeSlotByStringKey
    ebp = (u32)(ebp + 0x1u);
    edi = 0u;
    e.tick(); goto L_6b0400;
L_6b048b:;
    esi = 0u;
    ecx = ecx;
L_6b0490:;
    ecx = e.sr32(esp + 0x78u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b04d2;
    eax = e.sr32(esp + 0x7cu);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b04c9;
    s0 = ld(e.rf(ecx + esi * 4));
    esp = (u32)(esp - 0x18u);
    edx = esp + 0x78u;
    e.swf(esp + 0x14u, st32(s0));
    ecx = esp;
    e.sw32(esp + 0x2cu, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b04bfu); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x6b04c4u); CallRet r = e.call(0x6af120u, ecx, A, 6, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_MissionLoad_DecodeSlotByNumberKey
    esi = (u32)(esi + 0x1u);
    e.tick(); goto L_6b0490;
L_6b04c9:;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b04cfu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b04d2:;
    eax = e.sr32(esp + 0x54u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x78u, edi);
    e.sw32(esp + 0x7cu, edi);
    e.sw32(esp + 0x80u, edi);
    if (zf) goto L_6b04f2;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b04efu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b04f2:;
    esi = e.sr32(esp + 0x20u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x54u, edi);
    e.sw32(esp + 0x58u, edi);
    e.sw32(esp + 0x5cu, edi);
    e.sw8(esp + 0xbcu, 0x7u);
    if (zf) goto L_6b054a;
    eax = e.sr32(esp + 0x24u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = eax;
    if (zf) goto L_6b053f;
L_6b0518:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b0534;
    ecx = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b052du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b0534u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b0534:;
    esi = (u32)(esi + 0x8u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6b0518; }
    esi = e.sr32(esp + 0x20u);
L_6b053f:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b0545u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    edi = 0u;
L_6b054a:;
    esi = e.sr32(esp + 0x30u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, edi);
    e.sw32(esp + 0x24u, edi);
    e.sw32(esp + 0x28u, edi);
    e.sw8(esp + 0xbcu, 0x6u);
    if (zf) goto L_6b05a2;
    eax = e.sr32(esp + 0x34u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = eax;
    if (zf) goto L_6b0597;
L_6b0570:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b058c;
    ecx = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b0585u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b058cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b058c:;
    esi = (u32)(esi + 0x8u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6b0570; }
    esi = e.sr32(esp + 0x30u);
L_6b0597:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b059du); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    edi = 0u;
L_6b05a2:;
    ecx = esp + 0x8cu;
    e.sw32(esp + 0x30u, edi);
    e.sw32(esp + 0x34u, edi);
    e.sw32(esp + 0x38u, edi);
    e.sw8(esp + 0xbcu, 0x5u);
    { e.retslot(esp - 4, 0x6b05c2u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x3cu;
    e.sw8(esp + 0xbcu, 0x2u);
    { e.retslot(esp - 4, 0x6b05d3u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x60u;
    e.sw8(esp + 0xbcu, 0x1u);
    { e.retslot(esp - 4, 0x6b05e4u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xc4u;
    e.sw8(esp + 0xbcu, 0x0u);
    { e.retslot(esp - 4, 0x6b05f8u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = e.sr32(esp + 0xdcu);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xbcu, 0xffffffffu);
    if (zf) goto L_6b0628;
    ecx = e.sr32(esp + 0xd8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
L_6b061c:;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b0621u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b0628u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b0628:;
    ecx = e.sr32(esp + 0xb4u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xb0u);
    e.ret_esp(esp + 32u); return CallRet{eax, 0.0, edx};
}

// 0x6b0650 BSP_MissionSave_NameTablesByIntKey: 389 lenh exe, ret 0x18
template <int PC, class E> CallRet l_6b0650(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc8028au; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x94u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = edx;
    edi = ecx;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x70u;
    ebp = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xbcu;
    e.sw32(esp + 0xb4u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b068eu); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    { u32 V = 0xcf82f0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x94u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    e.sw8(esp + 0xb4u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b06acu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0xacu, 0x2u);
    { e.retslot(esp - 4, 0x6b06bbu); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    ecx = esp + 0x90u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0xacu, 0x1u);
    { e.retslot(esp - 4, 0x6b06d1u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b0b91;
    { u8 A = e.sr8(esp + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    eax = 0xce3a0cu;
    if (!zf) goto L_6b06ed;
    eax = 0xcf828cu;
L_6b06ed:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b06f7u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0xcf100cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    e.sw8(esp + 0xb0u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b070du); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x8cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0xb4u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b0729u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x84u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0xb4u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b0745u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0xb4u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b075au); CallRet r = e.call(0x4263b0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ConcatInt
    eax = e.sr32(esp + 0x84u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0x8u);
    if (zf) goto L_6b0787;
    ecx = e.sr32(esp + 0x80u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b0780u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b0787u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b0787:;
    ecx = e.sr32(esp + 0x8cu);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0x9u);
    if (zf) goto L_6b07b4;
    eax = e.sr32(esp + 0x88u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b07adu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b07b4u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b07b4:;
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0xau);
    if (zf) goto L_6b07db;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b07d4u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b07dbu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b07db:;
    ecx = e.sr32(esp + 0x1cu);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0xbu);
    if (zf) goto L_6b0802;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b07fbu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b0802u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b0802:;
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf82f0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b0815u); CallRet r = e.call(0xb67630u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetString
    ecx = esp + 0x58u;
    { e.retslot(esp - 4, 0x6b081eu); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x90u;
    e.sw8(esp + 0xacu, 0xcu);
    { e.retslot(esp - 4, 0x6b0832u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    e.sw32(esp + 0x2cu, ebp);
    e.sw32(esp + 0x30u, ebp);
    e.sw32(esp + 0x34u, ebp);
    e.sw32(esp + 0x3cu, ebp);
    e.sw32(esp + 0x40u, ebp);
    e.sw32(esp + 0x44u, ebp);
    e.sw32(esp + 0x4cu, ebp);
    e.sw32(esp + 0x50u, ebp);
    e.sw32(esp + 0x54u, ebp);
    eax = esp + 0x90u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    e.sw8(esp + 0xb4u, 0x10u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b0874u); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    edx = esp + 0x58u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x70u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b0882u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6b0980;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x11u);
L_6b0890:;
    ecx = esp + 0x90u;
    { e.retslot(esp - 4, 0x6b089cu); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b094c;
    ecx = esp + 0x58u;
    { e.retslot(esp - 4, 0x6b08adu); CallRet r = e.call(0xb660a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsString
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x58u;
    if (zf) goto L_6b0902;
    { e.retslot(esp - 4, 0x6b08bau); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b08c4u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw8(esp + 0xb0u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b08d9u); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0x10u);
    if (zf) goto L_6b094c;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b08f9u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b0900u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    goto L_6b094c;
L_6b0902:;
    { e.retslot(esp - 4, 0x6b0907u); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x58u;
    if (zf) goto L_6b0928;
    { e.retslot(esp - 4, 0x6b0914u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    e.sw32(esp + 0x1cu, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b0926u); CallRet r = e.call(0x442190u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    goto L_6b094c;
L_6b0928:;
    { e.retslot(esp - 4, 0x6b092du); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b094c;
    ecx = esp + 0x58u;
    { e.retslot(esp - 4, 0x6b093au); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x18u, st32(s0));
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b094cu); CallRet r = e.call(0x45afd0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_6b094c:;
    eax = esp + 0x90u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b0962u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    edx = esp + 0x58u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x70u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b0970u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_6b0890; }
    goto L_6b0980;
L_6b0980:;
    edi = e.sr32(esp + 0x2cu);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b0a17;
    eax = e.sr32(esp + 0x30u);
    eax = (u32)(eax - edi);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b0a17;
    esp = (u32)(esp - 0x8u);
    esi = esp;
    edi = edi + ebp * 8;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
    e.sw32(esp + 0x20u, esp);
    e.w32(esi, 0x0u);
    e.w32(esi + 0x4u, 0x0u);
    if (zf) goto L_6b09dc;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b09c4u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b09dc;
    eax = e.r32(esi);
    ecx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x6b09d9u); CallRet r = e.call(0xbf7680u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b09dc:;
    esp = (u32)(esp - 0x14u);
    edx = esp + 0x88u;
    ecx = esp;
    e.sw32(esp + 0x2cu, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0xccu, 0x12u);
    esi = esp + 0x40u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b09feu); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    edx = (edx & 0xFFFFFF00u) | (u8)((u8)ebx);
    ecx = esi;
    e.sw8(esp + 0xc8u, 0x10u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0x6b0a0fu); CallRet r = e.call(0x6b1870u, ecx, A, 7, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 28; }   // BSP_MissionSave_NameTablesByStringKey
    ebp = (u32)(ebp + 0x1u);
    e.tick(); goto L_6b0980;
L_6b0a17:;
    esi = 0u;
L_6b0a20:;
    ecx = e.sr32(esp + 0x3cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b0a62;
    eax = e.sr32(esp + 0x40u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b0a62;
    edi = e.r32(ecx + esi * 4);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x14u);
    eax = esp + 0x84u;
    ecx = esp;
    e.sw32(esp + 0x28u, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ebp = esp + 0x3cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b0a54u); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    edx = edi;
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x6b0a5du); CallRet r = e.call(0x6b0650u, ecx, A, 6, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_MissionSave_NameTablesByIntKey
    esi = (u32)(esi + 0x1u);
    e.tick(); goto L_6b0a20;
L_6b0a62:;
    esi = 0u;
L_6b0a64:;
    ecx = e.sr32(esp + 0x4cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b0ac0;
    eax = e.sr32(esp + 0x50u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b0ab7;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6b0a88;
    { e.retslot(esp - 4, 0x6b0a84u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    ecx = e.sr32(esp + 0x4cu);
L_6b0a88:;
    s0 = ld(e.rf(ecx + esi * 4));
    esp = (u32)(esp - 0x18u);
    edx = esp + 0x84u;
    e.swf(esp + 0x14u, st32(s0));
    ecx = esp;
    e.sw32(esp + 0x28u, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edi = esp + 0x3cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b0aa9u); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    edx = (edx & 0xFFFFFF00u) | (u8)((u8)ebx);
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x6b0ab2u); CallRet r = e.call(0x6b1e40u, ecx, A, 6, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_MissionSave_NameTablesByNumberKey
    esi = (u32)(esi + 0x1u);
    e.tick(); goto L_6b0a64;
L_6b0ab7:;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b0abdu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b0ac0:;
    eax = e.sr32(esp + 0x3cu);
    ecx = 0u;
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x4cu, ecx);
    e.sw32(esp + 0x50u, ecx);
    e.sw32(esp + 0x54u, ecx);
    if (zf) goto L_6b0adf;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b0adcu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b0adf:;
    esi = e.sr32(esp + 0x2cu);
    eax = 0u;
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x3cu, eax);
    e.sw32(esp + 0x40u, eax);
    e.sw32(esp + 0x44u, eax);
    e.sw8(esp + 0xacu, 0xdu);
    if (zf) goto L_6b0b37;
    eax = e.sr32(esp + 0x30u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = eax;
    if (zf) goto L_6b0b2e;
L_6b0b07:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b0b23;
    ecx = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b0b1cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b0b23u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b0b23:;
    esi = (u32)(esi + 0x8u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6b0b07; }
    esi = e.sr32(esp + 0x2cu);
L_6b0b2e:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b0b34u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b0b37:;
    eax = 0u;
    ecx = esp + 0x90u;
    e.sw32(esp + 0x2cu, eax);
    e.sw32(esp + 0x30u, eax);
    e.sw32(esp + 0x34u, eax);
    e.sw8(esp + 0xacu, 0xcu);
    { e.retslot(esp - 4, 0x6b0b59u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x58u;
    e.sw8(esp + 0xacu, 0xbu);
    { e.retslot(esp - 4, 0x6b0b6au); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0x1u);
    if (zf) goto L_6b0b91;
    ecx = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b0b8au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b0b91u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b0b91:;
    ecx = esp + 0x6cu;
    e.sw8(esp + 0xacu, 0x0u);
    { e.retslot(esp - 4, 0x6b0ba2u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xb4u;
    e.sw32(esp + 0xacu, 0xffffffffu);
    { e.retslot(esp - 4, 0x6b0bb9u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0xa4u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xa0u);
    e.ret_esp(esp + 28u); return CallRet{eax, 0.0, edx};
}

// 0x6b0be0 BSP_MissionLoad_DecodeTableByNumberKey: 400 lenh exe, ret 0x18
template <int PC, class E> CallRet l_6b0be0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc80325u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0xa4u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = (u32)ftol_sse(ld(fbits(e.sr32(esp + 0xd8u))));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    ecx = esp + 0xccu;
    e.sw32(esp + 0xc4u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b0c23u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    { u32 V = 0xcf82ecu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xa4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x68u;
    e.sw8(esp + 0xc4u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b0c41u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0xbcu, 0x2u);
    { e.retslot(esp - 4, 0x6b0c50u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0xa0u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    e.sw8(esp + 0xbcu, 0x1u);
    { e.retslot(esp - 4, 0x6b0c69u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6b1141;
    { u32 V = 0xcf82ecu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b0c7fu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x68u;
    e.sw8(esp + 0xc4u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b0c97u); CallRet r = e.call(0xb673a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetBoolean
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xbcu, 0x1u);
    if (zf) goto L_6b0cbe;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b0cb7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b0cbeu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b0cbe:;
    ecx = esp + 0x3cu;
    { e.retslot(esp - 4, 0x6b0cc7u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x8cu;
    e.sw8(esp + 0xbcu, 0x4u);
    { e.retslot(esp - 4, 0x6b0cdbu); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    e.sw32(esp + 0x30u, edi);
    e.sw32(esp + 0x34u, edi);
    e.sw32(esp + 0x38u, edi);
    e.sw32(esp + 0x20u, edi);
    e.sw32(esp + 0x24u, edi);
    e.sw32(esp + 0x28u, edi);
    e.sw32(esp + 0x54u, edi);
    e.sw32(esp + 0x58u, edi);
    e.sw32(esp + 0x5cu, edi);
    e.sw32(esp + 0x78u, edi);
    e.sw32(esp + 0x7cu, edi);
    e.sw32(esp + 0x80u, edi);
    ecx = esp + 0x8cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x40u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x68u;
    e.sw8(esp + 0xc4u, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b0d2cu); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    eax = esp + 0x3cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b0d3au); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6b0e99;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0xbu);
L_6b0d44:;
    ecx = esp + 0x8cu;
    { e.retslot(esp - 4, 0x6b0d50u); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b0dcb;
    ecx = esp + 0x3cu;
    { e.retslot(esp - 4, 0x6b0d5du); CallRet r = e.call(0xb660a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsString
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x3cu;
    if (zf) goto L_6b0da7;
    { e.retslot(esp - 4, 0x6b0d6au); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b0d74u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    e.sw8(esp + 0xc0u, 0xau);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b0d8au); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xbcu, 0x9u);
    if (zf) goto L_6b0e6d;
    eax = e.sr32(esp + 0x14u);
    goto L_6b0e34;
L_6b0da7:;
    { e.retslot(esp - 4, 0x6b0dacu); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b0e6d;
    ecx = esp + 0x3cu;
    { e.retslot(esp - 4, 0x6b0dbdu); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    goto L_6b0e64;
L_6b0dcb:;
    ecx = esp + 0x8cu;
    { e.retslot(esp - 4, 0x6b0dd7u); CallRet r = e.call(0xb660a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsString
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b0e6d;
    ecx = esp + 0x3cu;
    { e.retslot(esp - 4, 0x6b0de8u); CallRet r = e.call(0xb660a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsString
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x3cu;
    if (zf) goto L_6b0e49;
    { e.retslot(esp - 4, 0x6b0df5u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x88u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b0e02u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = esp + 0x84u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0xc0u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b0e1au); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    ecx = e.sr32(esp + 0x88u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xbcu, 0x9u);
    if (zf) goto L_6b0e6d;
    eax = e.sr32(esp + 0x84u);
L_6b0e34:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b0e40u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b0e47u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    goto L_6b0e6d;
L_6b0e49:;
    { e.retslot(esp - 4, 0x6b0e4eu); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b0e6d;
    ecx = esp + 0x3cu;
    { e.retslot(esp - 4, 0x6b0e5bu); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x78u;
L_6b0e64:;
    e.swf(esp + 0x14u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b0e6du); CallRet r = e.call(0x45afd0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_6b0e6d:;
    edx = esp + 0x8cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x40u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x68u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b0e83u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    ecx = esp + 0x3cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b0e91u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_6b0d44; }
L_6b0e99:;
    ebp = 0u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0xcu);
    ecx = ecx;
L_6b0ea0:;
    ecx = e.sr32(esp + 0x30u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b0f27;
    eax = e.sr32(esp + 0x34u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b0f27;
    esp = (u32)(esp - 0x8u);
    esi = esp;
    edi = ecx + ebp * 8;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, esp);
    e.w32(esi, 0x0u);
    e.w32(esi + 0x4u, 0x0u);
    if (zf) goto L_6b0ef6;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b0edeu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b0ef6;
    eax = e.r32(esi);
    edx = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(esi + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x6b0ef3u); CallRet r = e.call(0xbf7680u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b0ef6:;
    esp = (u32)(esp - 0x14u);
    edx = esp + 0x7cu;
    ecx = esp;
    e.sw32(esp + 0x30u, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0xdcu, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b0f10u); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    e.sw8(esp + 0xd8u, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0x6b0f1du); CallRet r = e.call(0x6b0020u, ecx, A, 7, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 28; }   // BSP_MissionLoad_DecodeTableByStringKey
    ebp = (u32)(ebp + 0x1u);
    edi = 0u;
    e.tick(); goto L_6b0ea0;
L_6b0f27:;
    esi = 0u;
L_6b0f30:;
    ecx = e.sr32(esp + 0x54u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b0f69;
    eax = e.sr32(esp + 0x58u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b0f69;
    s0 = ld(e.rf(ecx + esi * 4));
    esp = (u32)(esp - 0x18u);
    eax = esp + 0x78u;
    e.swf(esp + 0x14u, st32(s0));
    ecx = esp;
    e.sw32(esp + 0x2cu, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b0f5fu); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x6b0f64u); CallRet r = e.call(0x6b0be0u, ecx, A, 6, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_MissionLoad_DecodeTableByNumberKey
    esi = (u32)(esi + 0x1u);
    e.tick(); goto L_6b0f30;
L_6b0f69:;
    ebp = 0u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0xdu);
    ecx = ecx;
L_6b0f70:;
    ecx = e.sr32(esp + 0x20u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b0ff7;
    eax = e.sr32(esp + 0x24u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b0ff7;
    esp = (u32)(esp - 0x8u);
    esi = esp;
    edi = ecx + ebp * 8;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1cu, esp);
    e.w32(esi, 0x0u);
    e.w32(esi + 0x4u, 0x0u);
    if (zf) goto L_6b0fc6;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b0faeu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b0fc6;
    eax = e.r32(esi);
    ecx = e.r32(edi + 0x4u);
    edx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x6b0fc3u); CallRet r = e.call(0xbf7680u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b0fc6:;
    esp = (u32)(esp - 0x14u);
    eax = esp + 0x7cu;
    ecx = esp;
    e.sw32(esp + 0x2cu, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0xdcu, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b0fe0u); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    e.sw8(esp + 0xd8u, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0x6b0fedu); CallRet r = e.call(0x6aea00u, ecx, A, 7, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 28; }   // BSP_MissionLoad_DecodeSlotByStringKey
    ebp = (u32)(ebp + 0x1u);
    edi = 0u;
    e.tick(); goto L_6b0f70;
L_6b0ff7:;
    esi = 0u;
L_6b1000:;
    ecx = e.sr32(esp + 0x78u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b1042;
    eax = e.sr32(esp + 0x7cu);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b1039;
    s0 = ld(e.rf(ecx + esi * 4));
    esp = (u32)(esp - 0x18u);
    edx = esp + 0x78u;
    e.swf(esp + 0x14u, st32(s0));
    ecx = esp;
    e.sw32(esp + 0x2cu, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b102fu); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x6b1034u); CallRet r = e.call(0x6af120u, ecx, A, 6, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_MissionLoad_DecodeSlotByNumberKey
    esi = (u32)(esi + 0x1u);
    e.tick(); goto L_6b1000;
L_6b1039:;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b103fu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b1042:;
    eax = e.sr32(esp + 0x54u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x78u, edi);
    e.sw32(esp + 0x7cu, edi);
    e.sw32(esp + 0x80u, edi);
    if (zf) goto L_6b1062;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b105fu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b1062:;
    esi = e.sr32(esp + 0x20u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x54u, edi);
    e.sw32(esp + 0x58u, edi);
    e.sw32(esp + 0x5cu, edi);
    e.sw8(esp + 0xbcu, 0x6u);
    if (zf) goto L_6b10b8;
    eax = e.sr32(esp + 0x24u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = eax;
    if (zf) goto L_6b10af;
L_6b1088:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b10a4;
    ecx = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b109du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b10a4u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b10a4:;
    esi = (u32)(esi + 0x8u);
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6b1088; }
    esi = e.sr32(esp + 0x20u);
L_6b10af:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b10b5u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b10b8:;
    esi = e.sr32(esp + 0x30u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, edi);
    e.sw32(esp + 0x24u, edi);
    e.sw32(esp + 0x28u, edi);
    e.sw8(esp + 0xbcu, 0x5u);
    if (zf) goto L_6b1110;
    eax = e.sr32(esp + 0x34u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = eax;
    if (zf) goto L_6b1107;
    edi = edi;
L_6b10e0:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b10fc;
    ecx = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b10f5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b10fcu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b10fc:;
    esi = (u32)(esi + 0x8u);
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6b10e0; }
    esi = e.sr32(esp + 0x30u);
L_6b1107:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b110du); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b1110:;
    ecx = esp + 0x8cu;
    e.sw32(esp + 0x30u, edi);
    e.sw32(esp + 0x34u, edi);
    e.sw32(esp + 0x38u, edi);
    e.sw8(esp + 0xbcu, 0x4u);
    { e.retslot(esp - 4, 0x6b1130u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x3cu;
    e.sw8(esp + 0xbcu, 0x1u);
    { e.retslot(esp - 4, 0x6b1141u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_6b1141:;
    ecx = esp + 0x60u;
    e.sw8(esp + 0xbcu, 0x0u);
    { e.retslot(esp - 4, 0x6b1152u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xc4u;
    e.sw32(esp + 0xbcu, 0xffffffffu);
    { e.retslot(esp - 4, 0x6b1169u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0xb4u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xb0u);
    e.ret_esp(esp + 28u); return CallRet{eax, 0.0, edx};
}

// 0x6b1190 BSP_MissionSave_StripTableNames: 234 lenh exe, ret 0x14
template <int PC, class E> CallRet l_6b1190(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc80368u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x58u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x78u, ebx);
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b11c7u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b11e5;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf82f0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b11e2u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b11e5:;
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x7cu;
    e.sw8(esp + 0x74u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b11f8u); CallRet r = e.call(0xb67350u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_SetNil
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x70u, (u8)ebx);
    if (zf) goto L_6b121b;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b1214u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b121bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b121b:;
    ecx = esp + 0x40u;
    { e.retslot(esp - 4, 0x6b1224u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x54u;
    e.sw8(esp + 0x70u, 0x2u);
    { e.retslot(esp - 4, 0x6b1232u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    e.sw32(esp + 0x24u, ebx);
    e.sw32(esp + 0x28u, ebx);
    e.sw32(esp + 0x2cu, ebx);
    e.sw32(esp + 0x34u, ebx);
    e.sw32(esp + 0x38u, ebx);
    e.sw32(esp + 0x3cu, ebx);
    eax = esp + 0x54u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x44u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x80u;
    e.sw8(esp + 0x78u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b1265u); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    edx = esp + 0x40u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x7cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b1273u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6b1366;
    goto L_6b1280;
L_6b1280:;
    ecx = esp + 0x54u;
    { e.retslot(esp - 4, 0x6b1289u); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b133a;
    ecx = esp + 0x40u;
    { e.retslot(esp - 4, 0x6b129au); CallRet r = e.call(0xb660a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsString
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x40u;
    if (zf) goto L_6b1316;
    { e.retslot(esp - 4, 0x6b12a7u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebp = eax;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    edx = eax + 0x1u;
L_6b12b4:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6b12b4; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b12cbu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x1cu);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x18u);
    if (zf) goto L_6b12e5;
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b12e2u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b12e5:;
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw8(esp + 0x74u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b12f8u); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x70u, 0x5u);
    if (zf) goto L_6b133a;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b130du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b1314u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    goto L_6b133a;
L_6b1316:;
    { e.retslot(esp - 4, 0x6b131bu); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b133a;
    ecx = esp + 0x40u;
    { e.retslot(esp - 4, 0x6b1328u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x10u, st32(s0));
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b133au); CallRet r = e.call(0x45afd0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_6b133a:;
    eax = esp + 0x54u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x44u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x80u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b1350u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    edx = esp + 0x40u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x7cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b135eu); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_6b1280; }
L_6b1366:;
    esi = 0u;
L_6b1368:;
    ecx = e.sr32(esp + 0x24u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b13a1;
    eax = e.sr32(esp + 0x28u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b13a1;
    esp = (u32)(esp - 0x14u);
    eax = ecx + esi * 8;
    ecx = esp;
    e.sw32(esp + 0x24u, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x94u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b1397u); CallRet r = e.call(0xb68100u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByNativeString_00b68100
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x6b139cu); CallRet r = e.call(0x6b1190u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_MissionSave_StripTableNames
    esi = (u32)(esi + 0x1u);
    e.tick(); goto L_6b1368;
L_6b13a1:;
    esi = 0u;
L_6b13a3:;
    ecx = e.sr32(esp + 0x34u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b13e7;
    eax = e.sr32(esp + 0x38u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b13de;
    edx = (u32)ftol_sse(ld(fbits(e.r32(ecx + esi * 4))));
    esp = (u32)(esp - 0x14u);
    eax = esp;
    e.sw32(esp + 0x24u, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x94u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b13d4u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x6b13d9u); CallRet r = e.call(0x6b1190u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_MissionSave_StripTableNames
    esi = (u32)(esi + 0x1u);
    e.tick(); goto L_6b13a3;
L_6b13de:;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b13e4u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b13e7:;
    esi = e.sr32(esp + 0x24u);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, ebx);
    e.sw32(esp + 0x38u, ebx);
    e.sw32(esp + 0x3cu, ebx);
    e.sw8(esp + 0x70u, 0x3u);
    if (zf) goto L_6b1440;
    eax = e.sr32(esp + 0x28u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = eax;
    if (zf) goto L_6b1437;
    ebx = ebx;
L_6b1410:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b142c;
    ecx = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b1425u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b142cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b142c:;
    esi = (u32)(esi + 0x8u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6b1410; }
    esi = e.sr32(esp + 0x24u);
L_6b1437:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b143du); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b1440:;
    ecx = esp + 0x54u;
    e.sw32(esp + 0x24u, ebx);
    e.sw32(esp + 0x28u, ebx);
    e.sw32(esp + 0x2cu, ebx);
    e.sw8(esp + 0x70u, 0x2u);
    { e.retslot(esp - 4, 0x6b145au); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x40u;
    e.sw8(esp + 0x70u, (u8)ebx);
    { e.retslot(esp - 4, 0x6b1467u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x78u;
    e.sw32(esp + 0x70u, 0xffffffffu);
    { e.retslot(esp - 4, 0x6b1478u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x68u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x64u);
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
}

// 0x6b1490 BSP_MissionLoad_StripVisitMarks: 219 lenh exe, ret 0x14
template <int PC, class E> CallRet l_6b1490(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc803c0u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x6cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf82ecu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x6cu;
    ebp = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x94u;
    e.sw32(esp + 0x8cu, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b14cbu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x84u, 0x1u);
    { e.retslot(esp - 4, 0x6b14dau); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    ecx = esp + 0x68u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0x84u, 0x0u);
    { e.retslot(esp - 4, 0x6b14edu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6b177e;
    { u32 V = 0xcf82ecu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b1503u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x90u;
    e.sw8(esp + 0x88u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b151cu); CallRet r = e.call(0xb67350u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_SetNil
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x84u, (u8)ebx);
    if (zf) goto L_6b1542;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b153bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b1542u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b1542:;
    ecx = esp + 0x40u;
    { e.retslot(esp - 4, 0x6b154bu); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x54u;
    e.sw8(esp + 0x84u, 0x3u);
    { e.retslot(esp - 4, 0x6b155cu); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    e.sw32(esp + 0x24u, ebp);
    e.sw32(esp + 0x28u, ebp);
    e.sw32(esp + 0x2cu, ebp);
    e.sw32(esp + 0x34u, ebp);
    e.sw32(esp + 0x38u, ebp);
    e.sw32(esp + 0x3cu, ebp);
    edx = esp + 0x54u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x44u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x6u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x94u;
    e.sw8(esp + 0x8cu, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b1593u); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    ecx = esp + 0x40u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x90u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b15a4u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6b1672;
L_6b15b0:;
    ecx = esp + 0x54u;
    { e.retslot(esp - 4, 0x6b15b9u); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b1643;
    ecx = esp + 0x40u;
    { e.retslot(esp - 4, 0x6b15cau); CallRet r = e.call(0xb660a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsString
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x40u;
    if (zf) goto L_6b161f;
    { e.retslot(esp - 4, 0x6b15d7u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b15e1u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw8(esp + 0x88u, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b15f7u); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    ecx = e.sr32(esp + 0x1cu);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x84u, (u8)ebx);
    if (zf) goto L_6b1643;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b1616u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b161du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    goto L_6b1643;
L_6b161f:;
    { e.retslot(esp - 4, 0x6b1624u); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b1643;
    ecx = esp + 0x40u;
    { e.retslot(esp - 4, 0x6b1631u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x10u, st32(s0));
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b1643u); CallRet r = e.call(0x45afd0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_6b1643:;
    ecx = esp + 0x54u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x44u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x94u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b1659u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    eax = esp + 0x40u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x90u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b166au); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_6b15b0; }
L_6b1672:;
    esi = 0u;
L_6b1674:;
    ecx = e.sr32(esp + 0x24u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b16ad;
    eax = e.sr32(esp + 0x28u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b16ad;
    esp = (u32)(esp - 0x14u);
    eax = ecx + esi * 8;
    ecx = esp;
    e.sw32(esp + 0x24u, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa8u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b16a3u); CallRet r = e.call(0xb68100u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByNativeString_00b68100
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x6b16a8u); CallRet r = e.call(0x6b1490u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_MissionLoad_StripVisitMarks
    esi = (u32)(esi + 0x1u);
    e.tick(); goto L_6b1674;
L_6b16ad:;
    esi = 0u;
L_6b16b0:;
    ecx = e.sr32(esp + 0x34u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b16f4;
    eax = e.sr32(esp + 0x38u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b16eb;
    edx = (u32)ftol_sse(ld(fbits(e.r32(ecx + esi * 4))));
    esp = (u32)(esp - 0x14u);
    eax = esp;
    e.sw32(esp + 0x24u, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa8u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b16e1u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x6b16e6u); CallRet r = e.call(0x6b1490u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_MissionLoad_StripVisitMarks
    esi = (u32)(esi + 0x1u);
    e.tick(); goto L_6b16b0;
L_6b16eb:;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b16f1u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b16f4:;
    esi = e.sr32(esp + 0x24u);
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, ebp);
    e.sw32(esp + 0x38u, ebp);
    e.sw32(esp + 0x3cu, ebp);
    e.sw8(esp + 0x84u, 0x4u);
    if (zf) goto L_6b1750;
    eax = e.sr32(esp + 0x28u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = eax;
    if (zf) goto L_6b1747;
    ebx = ebx;
L_6b1720:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b173c;
    ecx = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b1735u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b173cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b173c:;
    esi = (u32)(esi + 0x8u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6b1720; }
    esi = e.sr32(esp + 0x24u);
L_6b1747:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b174du); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b1750:;
    ecx = esp + 0x54u;
    e.sw32(esp + 0x24u, ebp);
    e.sw32(esp + 0x28u, ebp);
    e.sw32(esp + 0x2cu, ebp);
    e.sw8(esp + 0x84u, 0x3u);
    { e.retslot(esp - 4, 0x6b176du); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x40u;
    e.sw8(esp + 0x84u, 0x0u);
    { e.retslot(esp - 4, 0x6b177eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_6b177e:;
    ecx = esp + 0x8cu;
    e.sw32(esp + 0x84u, 0xffffffffu);
    { e.retslot(esp - 4, 0x6b1795u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x7cu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x78u);
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
}

// 0x6b1e40 BSP_MissionSave_NameTablesByNumberKey: 391 lenh exe, ret 0x18
template <int PC, class E> CallRet l_6b1e40(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc8051au; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x98u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x10u, (u8)edx);
    edi = ecx;
    eax = (u32)ftol_sse(ld(fbits(e.sr32(esp + 0xccu))));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    esi = 0u;
    ecx = esp + 0xc0u;
    e.sw32(esp + 0xb8u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b1e89u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    { u32 V = 0xcf82f0u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x98u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x78u;
    e.sw8(esp + 0xb8u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b1ea7u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0xb0u, 0x2u);
    { e.retslot(esp - 4, 0x6b1eb6u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    ecx = esp + 0x94u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0xb0u, 0x1u);
    { e.retslot(esp - 4, 0x6b1eccu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b238e;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    eax = 0xce3a0cu;
    if (!zf) goto L_6b1ee5;
    eax = 0xcf828cu;
L_6b1ee5:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b1eefu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0xcf100cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw8(esp + 0xb4u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b1f05u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x88u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0xb8u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b1f21u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x90u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0xb8u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b1f3du); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    s0 = ld(e.srf(esp + 0xccu));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x28u;
    e.swf(esp, st32(s0));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0xb8u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b1f5cu); CallRet r = e.call(0x6af2b0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ConcatFloat
    eax = e.sr32(esp + 0x90u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xb0u, 0x8u);
    if (zf) goto L_6b1f89;
    ecx = e.sr32(esp + 0x8cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b1f82u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b1f89u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b1f89:;
    ecx = e.sr32(esp + 0x88u);
    { u32 A = ecx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xb0u, 0x9u);
    if (zf) goto L_6b1fb6;
    eax = e.sr32(esp + 0x84u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b1fafu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b1fb6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b1fb6:;
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xb0u, 0xau);
    if (zf) goto L_6b1fdd;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b1fd6u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b1fddu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b1fdd:;
    ecx = e.sr32(esp + 0x20u);
    { u32 A = ecx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xb0u, 0xbu);
    if (zf) goto L_6b2004;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b1ffdu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b2004u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b2004:;
    eax = esp + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf82f0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x78u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b2017u); CallRet r = e.call(0xb67630u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetString
    ecx = esp + 0x5cu;
    { e.retslot(esp - 4, 0x6b2020u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x94u;
    e.sw8(esp + 0xb0u, 0xcu);
    { e.retslot(esp - 4, 0x6b2034u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    e.sw32(esp + 0x30u, esi);
    e.sw32(esp + 0x34u, esi);
    e.sw32(esp + 0x38u, esi);
    e.sw32(esp + 0x40u, esi);
    e.sw32(esp + 0x44u, esi);
    e.sw32(esp + 0x48u, esi);
    e.sw32(esp + 0x50u, esi);
    e.sw32(esp + 0x54u, esi);
    e.sw32(esp + 0x58u, esi);
    ecx = esp + 0x94u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x60u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x78u;
    e.sw8(esp + 0xb8u, 0x10u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b2076u); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    eax = esp + 0x5cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b2084u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6b2178;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x11u);
    edi = edi;
L_6b2090:;
    ecx = esp + 0x94u;
    { e.retslot(esp - 4, 0x6b209cu); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b214c;
    ecx = esp + 0x5cu;
    { e.retslot(esp - 4, 0x6b20adu); CallRet r = e.call(0xb660a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsString
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x5cu;
    if (zf) goto L_6b2102;
    { e.retslot(esp - 4, 0x6b20bau); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b20c4u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    e.sw8(esp + 0xb4u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b20d9u); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xb0u, 0x10u);
    if (zf) goto L_6b214c;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b20f9u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b2100u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    goto L_6b214c;
L_6b2102:;
    { e.retslot(esp - 4, 0x6b2107u); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x5cu;
    if (zf) goto L_6b2128;
    { e.retslot(esp - 4, 0x6b2114u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    e.sw32(esp + 0x20u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b2126u); CallRet r = e.call(0x442190u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    goto L_6b214c;
L_6b2128:;
    { e.retslot(esp - 4, 0x6b212du); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b214c;
    ecx = esp + 0x5cu;
    { e.retslot(esp - 4, 0x6b213au); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x1cu, st32(s0));
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x50u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b214cu); CallRet r = e.call(0x45afd0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_6b214c:;
    ecx = esp + 0x94u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x60u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x78u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b2162u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    eax = esp + 0x5cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b2170u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_6b2090; }
L_6b2178:;
    ebp = 0u;
    ebx = ebx;
L_6b2180:;
    edi = e.sr32(esp + 0x30u);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b2220;
    eax = e.sr32(esp + 0x34u);
    eax = (u32)(eax - edi);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b2220;
    esp = (u32)(esp - 0x8u);
    esi = esp;
    edi = edi + ebp * 8;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
    e.sw32(esp + 0x24u, esp);
    e.w32(esi, 0x0u);
    e.w32(esi + 0x4u, 0x0u);
    if (zf) goto L_6b21e0;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b21c8u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b21e0;
    eax = e.r32(esi);
    ecx = e.r32(edi + 0x4u);
    edx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x6b21ddu); CallRet r = e.call(0xbf7680u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b21e0:;
    esp = (u32)(esp - 0x14u);
    eax = esp + 0x8cu;
    ecx = esp;
    e.sw32(esp + 0x30u, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0xd0u, 0x12u);
    esi = esp + 0x44u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b2202u); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    edx = (edx & 0xFFFFFF00u) | (u8)((u8)ebx);
    ecx = esi;
    e.sw8(esp + 0xccu, 0x10u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0x6b2213u); CallRet r = e.call(0x6b1870u, ecx, A, 7, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 28; }   // BSP_MissionSave_NameTablesByStringKey
    ebp = (u32)(ebp + 0x1u);
    esi = 0u;
    e.tick(); goto L_6b2180;
L_6b2220:;
    ecx = e.sr32(esp + 0x40u);
    ebx = 0u;
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b2263;
    eax = e.sr32(esp + 0x44u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b2263;
    edi = e.r32(ecx + esi * 4);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x14u);
    edx = esp + 0x88u;
    ecx = esp;
    e.sw32(esp + 0x2cu, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ebp = esp + 0x40u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b2255u); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    edx = edi;
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x6b225eu); CallRet r = e.call(0x6b0650u, ecx, A, 6, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_MissionSave_NameTablesByIntKey
    esi = (u32)(esi + 0x1u);
    e.tick(); goto L_6b2220;
L_6b2263:;
    esi = 0u;
L_6b2265:;
    ecx = e.sr32(esp + 0x50u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b22c3;
    eax = e.sr32(esp + 0x54u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b22ba;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6b2289;
    { e.retslot(esp - 4, 0x6b2285u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    ecx = e.sr32(esp + 0x50u);
L_6b2289:;
    s0 = ld(e.rf(ecx + esi * 4));
    esp = (u32)(esp - 0x18u);
    eax = esp + 0x88u;
    e.swf(esp + 0x14u, st32(s0));
    ecx = esp;
    e.sw32(esp + 0x2cu, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edi = esp + 0x40u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b22aau); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    edx = (edx & 0xFFFFFF00u) | (u8)((u8)ebx);
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x6b22b3u); CallRet r = e.call(0x6b1e40u, ecx, A, 6, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_MissionSave_NameTablesByNumberKey
    esi = (u32)(esi + 0x1u);
    ebx = 0u;
    e.tick(); goto L_6b2265;
L_6b22ba:;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b22c0u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b22c3:;
    eax = e.sr32(esp + 0x40u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x50u, ebx);
    e.sw32(esp + 0x54u, ebx);
    e.sw32(esp + 0x58u, ebx);
    if (zf) goto L_6b22e0;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b22ddu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b22e0:;
    esi = e.sr32(esp + 0x30u);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x40u, ebx);
    e.sw32(esp + 0x44u, ebx);
    e.sw32(esp + 0x48u, ebx);
    e.sw8(esp + 0xb0u, 0xdu);
    if (zf) goto L_6b2336;
    eax = e.sr32(esp + 0x34u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = eax;
    if (zf) goto L_6b232d;
L_6b2306:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b2322;
    ecx = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b231bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b2322u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b2322:;
    esi = (u32)(esi + 0x8u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6b2306; }
    esi = e.sr32(esp + 0x30u);
L_6b232d:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b2333u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b2336:;
    ecx = esp + 0x94u;
    e.sw32(esp + 0x30u, ebx);
    e.sw32(esp + 0x34u, ebx);
    e.sw32(esp + 0x38u, ebx);
    e.sw8(esp + 0xb0u, 0xcu);
    { e.retslot(esp - 4, 0x6b2356u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x5cu;
    e.sw8(esp + 0xb0u, 0xbu);
    { e.retslot(esp - 4, 0x6b2367u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xb0u, 0x1u);
    if (zf) goto L_6b238e;
    ecx = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b2387u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b238eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b238e:;
    ecx = esp + 0x70u;
    e.sw8(esp + 0xb0u, 0x0u);
    { e.retslot(esp - 4, 0x6b239fu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xb8u;
    e.sw32(esp + 0xb0u, 0xffffffffu);
    { e.retslot(esp - 4, 0x6b23b6u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0xa8u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xa4u);
    e.ret_esp(esp + 28u); return CallRet{eax, 0.0, edx};
}

// 0x6b23e0 BSP_MissionLoad_DecodeLuaState: 716 lenh exe, ret 0x0
template <int PC, class E> CallRet l_6b23e0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc80600u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x8cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    e.sw32(esp + 0x10u, ebx);
    ecx = e.r32(0xe188a8u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x5cu;
    ecx = (u32)(ecx + 0x1a0cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b2421u); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf82f0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    e.sw32(esp + 0xacu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b243bu); CallRet r = e.call(0xb66790u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetCString
    ecx = esp + 0x70u;
    { e.retslot(esp - 4, 0x6b2444u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x84u;
    e.sw8(esp + 0xa4u, 0x1u);
    { e.retslot(esp - 4, 0x6b2458u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    e.sw32(esp + 0x2cu, ebx);
    e.sw32(esp + 0x30u, ebx);
    e.sw32(esp + 0x34u, ebx);
    e.sw32(esp + 0x44u, ebx);
    e.sw32(esp + 0x48u, ebx);
    e.sw32(esp + 0x4cu, ebx);
    ecx = esp + 0x84u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x74u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    e.sw8(esp + 0xacu, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b248eu); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    eax = esp + 0x70u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b249cu); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6b25d2;
L_6b24a4:;
    ecx = esp + 0x84u;
    { e.retslot(esp - 4, 0x6b24b0u); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b2514;
    ecx = esp + 0x70u;
    { e.retslot(esp - 4, 0x6b24bdu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebp = eax;
    e.sw32(esp + 0x20u, ebx);
    e.sw32(esp + 0x24u, ebx);
    edx = eax + 0x1u;
    ebx = ebx;
L_6b24d0:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6b24d0; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b24e7u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x24u);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x20u);
    if (zf) goto L_6b2501;
    ecx = edi + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b24feu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b2501:;
    edx = esp + 0x20u;
    e.sw8(esp + 0xa4u, 0x5u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    goto L_6b2582;
L_6b2514:;
    ecx = esp + 0x84u;
    { e.retslot(esp - 4, 0x6b2520u); CallRet r = e.call(0xb660a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsString
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b25a6;
    ecx = esp + 0x70u;
    { e.retslot(esp - 4, 0x6b2531u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebp = eax;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    edx = eax + 0x1u;
    edi = edi;
L_6b2540:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6b2540; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b2557u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x1cu);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x18u);
    if (zf) goto L_6b2571;
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b256eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b2571:;
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0xa8u, 0x6u);
    ecx = esp + 0x44u;
L_6b2582:;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b2587u); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xa4u, 0x4u);
    if (zf) goto L_6b25a6;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b259fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b25a6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b25a6:;
    edx = esp + 0x84u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x74u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b25bcu); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    ecx = esp + 0x70u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b25cau); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_6b24a4; }
L_6b25d2:;
    ecx = e.sr32(esp + 0x2cu);
    ebp = 0u;
L_6b25d8:;
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b28d7;
    eax = e.sr32(esp + 0x30u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b28d7;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    e.sw32(esp + 0x5cu, ebx);
    e.sw32(esp + 0x60u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b2606u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x58u);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x54u);
    if (zf) goto L_6b2624;
    edx = edi + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce74a0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b2621u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b2624:;
    ecx = e.sr32(esp + 0x2cu);
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) | 0x1u));
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xa4u, 0x7u);
    if (zf) goto L_6b2646;
    eax = e.sr32(esp + 0x30u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6b264f;
L_6b2646:;
    { e.retslot(esp - 4, 0x6b264bu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    ecx = e.sr32(esp + 0x2cu);
L_6b264f:;
    { u32 A = e.r32(ecx + ebp * 8), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6b265c;
    eax = edi;
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    goto L_6b2672;
L_6b265c:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b267a;
    eax = e.r32(ecx + ebp * 8 + 0x4u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b266bu); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    ecx = e.sr32(esp + 0x34u);
    esp = (u32)(esp + 0x8u);
L_6b2672:;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b279b;
L_6b267a:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    e.sw32(esp + 0x28u, ebx);
    e.sw32(esp + 0x2cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b268fu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.sr32(esp + 0x24u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b26af;
    ecx = e.sr32(esp + 0x20u);
    edx = e.sr32(esp + 0x24u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf82f4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b26acu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b26af:;
    ecx = e.sr32(esp + 0x2cu);
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) | 0x2u));
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xa4u, 0x8u);
    if (zf) goto L_6b26d4;
    eax = e.sr32(esp + 0x30u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6b26dd;
L_6b26d4:;
    { e.retslot(esp - 4, 0x6b26d9u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    ecx = e.sr32(esp + 0x2cu);
L_6b26dd:;
    { u32 A = e.r32(ecx + ebp * 8), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6b26ec;
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    goto L_6b2708;
L_6b26ec:;
    { u32 A = e.sr32(esp + 0x20u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b2710;
    eax = e.sr32(esp + 0x24u);
    ecx = e.r32(ecx + ebp * 8 + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b2701u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    ecx = e.sr32(esp + 0x34u);
    esp = (u32)(esp + 0x8u);
L_6b2708:;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b279b;
L_6b2710:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, ebx);
    e.sw32(esp + 0x24u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b2725u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.sr32(esp + 0x1cu), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b2745;
    edx = e.sr32(esp + 0x18u);
    eax = e.sr32(esp + 0x1cu);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf8250u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b2742u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b2745:;
    ecx = e.sr32(esp + 0x2cu);
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) | 0x4u));
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b275f;
    eax = e.sr32(esp + 0x30u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6b2768;
L_6b275f:;
    { e.retslot(esp - 4, 0x6b2764u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    ecx = e.sr32(esp + 0x2cu);
L_6b2768:;
    { u32 A = e.r32(ecx + ebp * 8), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6b2777;
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    goto L_6b2793;
L_6b2777:;
    { u32 A = e.sr32(esp + 0x18u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b2797;
    edx = e.sr32(esp + 0x1cu);
    eax = e.r32(ecx + ebp * 8 + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b278cu); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    ecx = e.sr32(esp + 0x34u);
    esp = (u32)(esp + 0x8u);
L_6b2793:;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b279b;
L_6b2797:;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
    goto L_6b279d;
L_6b279b:;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0u);
L_6b279d:;
    { u8 A = e.sr8(esp + 0x14u), B = (u8)(0x4u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b27cf;
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) & 0xfffffffbu));
    { u32 A = e.sr32(esp + 0x1cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b27cf;
    eax = e.sr32(esp + 0x18u);
    ecx = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b27c4u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b27cbu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    ecx = e.sr32(esp + 0x2cu);
L_6b27cf:;
    { u8 A = e.sr8(esp + 0x14u), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xa4u, 0x7u);
    if (zf) goto L_6b280c;
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) & 0xfffffffdu));
    { u32 A = e.sr32(esp + 0x24u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b280c;
    eax = e.sr32(esp + 0x20u);
    edx = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b2801u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b2808u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    ecx = e.sr32(esp + 0x2cu);
L_6b280c:;
    { u8 A = e.sr8(esp + 0x14u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xa4u, 0x4u);
    if (zf) goto L_6b283e;
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) & 0xfffffffeu));
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b283e;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b2833u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b283au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    ecx = e.sr32(esp + 0x2cu);
L_6b283e:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b28cd;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b2857;
    eax = e.sr32(esp + 0x30u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6b2860;
L_6b2857:;
    { e.retslot(esp - 4, 0x6b285cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    ecx = e.sr32(esp + 0x2cu);
L_6b2860:;
    esp = (u32)(esp - 0x8u);
    esi = esp;
    edi = ecx + ebp * 8;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x40u, esp);
    e.w32(esi, 0x0u);
    e.w32(esi + 0x4u, 0x0u);
    if (zf) goto L_6b28a1;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b2889u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b28a1;
    eax = e.r32(esi);
    ecx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x6b289eu); CallRet r = e.call(0xbf7680u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b28a1:;
    esp = (u32)(esp - 0x14u);
    edx = esp + 0x78u;
    ecx = esp;
    e.sw32(esp + 0x6cu, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0xc4u, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b28bcu); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    e.sw8(esp + 0xc0u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0x6b28c9u); CallRet r = e.call(0x6b0020u, ecx, A, 7, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 28; }   // BSP_MissionLoad_DecodeTableByStringKey
    ecx = e.sr32(esp + 0x2cu);
L_6b28cd:;
    ebp = (u32)(ebp + 0x1u);
    ebx = 0u;
    e.tick(); goto L_6b25d8;
L_6b28d7:;
    ebp = 0u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0xau);
    goto L_6b28e0;
L_6b28e0:;
    ecx = e.sr32(esp + 0x44u);
    edi = 0u;
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b2967;
    eax = e.sr32(esp + 0x48u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b2967;
    esp = (u32)(esp - 0x8u);
    esi = esp;
    edi = ecx + ebp * 8;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x58u, esp);
    e.w32(esi, 0x0u);
    e.w32(esi + 0x4u, 0x0u);
    if (zf) goto L_6b2938;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b2920u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b2938;
    eax = e.r32(esi);
    ecx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x6b2935u); CallRet r = e.call(0xbf7680u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b2938:;
    esp = (u32)(esp - 0x14u);
    edx = esp + 0x78u;
    ecx = esp;
    e.sw32(esp + 0x54u, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0xc4u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b2952u); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    e.sw8(esp + 0xc0u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0x6b295fu); CallRet r = e.call(0x6aea00u, ecx, A, 7, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 28; }   // BSP_MissionLoad_DecodeSlotByStringKey
    ebp = (u32)(ebp + 0x1u);
    e.tick(); goto L_6b28e0;
L_6b2967:;
    ecx = e.sr32(esp + 0x2cu);
    ebp = 0u;
    ecx = ecx;
L_6b2970:;
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b2c12;
    eax = e.sr32(esp + 0x30u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b2c12;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    e.sw32(esp + 0x40u, edi);
    e.sw32(esp + 0x44u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b299eu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x3cu);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x38u);
    if (zf) goto L_6b29bc;
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce74a0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b29b9u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b29bc:;
    ecx = e.sr32(esp + 0x2cu);
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) | 0x8u));
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xa4u, 0xbu);
    if (zf) goto L_6b29de;
    eax = e.sr32(esp + 0x30u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6b29e7;
L_6b29de:;
    { e.retslot(esp - 4, 0x6b29e3u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    ecx = e.sr32(esp + 0x2cu);
L_6b29e7:;
    { u32 A = e.r32(ecx + ebp * 8), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6b29f4;
    eax = ebx;
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    goto L_6b2a0a;
L_6b29f4:;
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b2a12;
    ecx = e.r32(ecx + ebp * 8 + 0x4u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b2a03u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    ecx = e.sr32(esp + 0x34u);
    esp = (u32)(esp + 0x8u);
L_6b2a0a:;
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b2b27;
L_6b2a12:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, edi);
    e.sw32(esp + 0x24u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b2a27u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebx = e.sr32(esp + 0x1cu);
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b2a45;
    edx = e.sr32(esp + 0x18u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf82f4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b2a42u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b2a45:;
    ecx = e.sr32(esp + 0x2cu);
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) | 0x10u));
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xa4u, 0xcu);
    if (zf) goto L_6b2a6a;
    eax = e.sr32(esp + 0x30u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6b2a73;
L_6b2a6a:;
    { e.retslot(esp - 4, 0x6b2a6fu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    ecx = e.sr32(esp + 0x2cu);
L_6b2a73:;
    { u32 A = e.r32(ecx + ebp * 8), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6b2a82;
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    goto L_6b2a9a;
L_6b2a82:;
    { u32 A = e.sr32(esp + 0x18u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b2aa2;
    eax = e.r32(ecx + ebp * 8 + 0x4u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b2a93u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    ecx = e.sr32(esp + 0x34u);
    esp = (u32)(esp + 0x8u);
L_6b2a9a:;
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b2b27;
L_6b2aa2:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    e.sw32(esp + 0x28u, edi);
    e.sw32(esp + 0x2cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b2ab7u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebx = e.sr32(esp + 0x24u);
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b2ad5;
    ecx = e.sr32(esp + 0x20u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf8250u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b2ad2u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b2ad5:;
    ecx = e.sr32(esp + 0x2cu);
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) | 0x20u));
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b2aef;
    eax = e.sr32(esp + 0x30u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6b2af8;
L_6b2aef:;
    { e.retslot(esp - 4, 0x6b2af4u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    ecx = e.sr32(esp + 0x2cu);
L_6b2af8:;
    { u32 A = e.r32(ecx + ebp * 8), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6b2b07;
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    goto L_6b2b1f;
L_6b2b07:;
    { u32 A = e.sr32(esp + 0x20u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b2b23;
    edx = e.r32(ecx + ebp * 8 + 0x4u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b2b18u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    ecx = e.sr32(esp + 0x34u);
    esp = (u32)(esp + 0x8u);
L_6b2b1f:;
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b2b27;
L_6b2b23:;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
    goto L_6b2b29;
L_6b2b27:;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0u);
L_6b2b29:;
    { u8 A = e.sr8(esp + 0x14u), B = (u8)(0x20u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b2b5a;
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) & 0xffffffdfu));
    { u32 A = e.sr32(esp + 0x24u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b2b5a;
    eax = e.sr32(esp + 0x20u);
    eax = (u32)(eax + 0x1u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.sr32(esp + 0x2cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b2b4fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b2b56u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    ecx = e.sr32(esp + 0x2cu);
L_6b2b5a:;
    { u8 A = e.sr8(esp + 0x14u), B = (u8)(0x10u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xa4u, 0xbu);
    if (zf) goto L_6b2b96;
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) & 0xffffffefu));
    { u32 A = e.sr32(esp + 0x1cu), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b2b96;
    eax = e.sr32(esp + 0x18u);
    ecx = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b2b8bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b2b92u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    ecx = e.sr32(esp + 0x2cu);
L_6b2b96:;
    { u8 A = e.sr8(esp + 0x14u), B = (u8)(0x8u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xa4u, 0x4u);
    if (zf) goto L_6b2bcc;
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) & 0xfffffff7u));
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b2bcc;
    edx = e.sr32(esp + 0x38u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b2bc1u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b2bc8u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    ecx = e.sr32(esp + 0x2cu);
L_6b2bcc:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b2c0a;
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b2be1;
    eax = e.sr32(esp + 0x30u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6b2bea;
L_6b2be1:;
    { e.retslot(esp - 4, 0x6b2be6u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    ecx = e.sr32(esp + 0x2cu);
L_6b2bea:;
    esp = (u32)(esp - 0x14u);
    eax = ecx + ebp * 8;
    ecx = esp;
    e.sw32(esp + 0x64u, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x78u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b2c01u); CallRet r = e.call(0xb68100u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByNativeString_00b68100
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x6b2c06u); CallRet r = e.call(0x6b1490u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_MissionLoad_StripVisitMarks
    ecx = e.sr32(esp + 0x2cu);
L_6b2c0a:;
    ebp = (u32)(ebp + 0x1u);
    e.tick(); goto L_6b2970;
L_6b2c12:;
    esi = e.sr32(esp + 0x44u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xa4u, 0x3u);
    if (zf) goto L_6b2c66;
    eax = e.sr32(esp + 0x48u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = eax;
    if (zf) goto L_6b2c57;
L_6b2c30:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b2c4c;
    ecx = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b2c45u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b2c4cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b2c4c:;
    esi = (u32)(esi + 0x8u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6b2c30; }
    esi = e.sr32(esp + 0x44u);
L_6b2c57:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b2c5du); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    ecx = e.sr32(esp + 0x30u);
    esp = (u32)(esp + 0x4u);
    edi = 0u;
L_6b2c66:;
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, edi);
    e.sw32(esp + 0x48u, edi);
    e.sw32(esp + 0x4cu, edi);
    e.sw8(esp + 0xa4u, 0x2u);
    if (zf) goto L_6b2cba;
    edi = e.sr32(esp + 0x30u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = ecx;
    if (zf) goto L_6b2caf;
L_6b2c88:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b2ca4;
    ecx = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b2c9du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b2ca4u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b2ca4:;
    esi = (u32)(esi + 0x8u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6b2c88; }
    ecx = e.sr32(esp + 0x2cu);
L_6b2caf:;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b2cb5u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    edi = 0u;
L_6b2cba:;
    ecx = esp + 0x84u;
    e.sw32(esp + 0x2cu, edi);
    e.sw32(esp + 0x30u, edi);
    e.sw32(esp + 0x34u, edi);
    e.sw8(esp + 0xa4u, 0x1u);
    { e.retslot(esp - 4, 0x6b2cdau); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x70u;
    e.sw8(esp + 0xa4u, 0x0u);
    { e.retslot(esp - 4, 0x6b2cebu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x5cu;
    e.sw32(esp + 0xa4u, 0xffffffffu);
    { e.retslot(esp - 4, 0x6b2cffu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x9cu);
    edi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x6b2fc0 BSP_MissionSave_EncodeFunctionRefByNumberKey: 86 lenh exe, ret 0x18
template <int PC, class E> CallRet l_6b2fc0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc806a0u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x24u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = (u32)ftol_sse(ld(fbits(e.sr32(esp + 0x50u))));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x44u;
    e.sw32(esp + 0x3cu, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b2ff7u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ecx = esp + 0x18u;
    e.sw8(esp + 0x34u, 0x1u);
    { e.retslot(esp - 4, 0x6b3005u); CallRet r = e.call(0xb662e0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_Lua_ToPointerThunk
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    e.sw32(esp + 0x58u, eax);
    e.sw32(esp + 0x10u, 0x0u);
    e.sw32(esp + 0x14u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b3026u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0xcu);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b3044;
    ecx = e.sr32(esp + 0x8u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf8294u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b3041u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b3044:;
    e.sw8(esp + 0x34u, 0x2u);
    { e.retslot(esp - 4, 0x6b304eu); CallRet r = e.call(0x6b17b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_MissionLuaFunctionNames_Get
    edx = esp + 0x50u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax + 0x4u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b305bu); CallRet r = e.call(0x5ff5d0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b306au); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x44u;
    e.sw8(esp + 0x3cu, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b307au); CallRet r = e.call(0xb672f0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetLStringAtIndex
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x34u, 0x2u);
    if (zf) goto L_6b309e;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b3097u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b309eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b309e:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x34u, 0x1u);
    if (zf) goto L_6b30be;
    eax = e.sr32(esp + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b30b7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b30beu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b30be:;
    ecx = esp + 0x18u;
    e.sw8(esp + 0x34u, 0x0u);
    { e.retslot(esp - 4, 0x6b30ccu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x3cu;
    e.sw32(esp + 0x34u, 0xffffffffu);
    { e.retslot(esp - 4, 0x6b30ddu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x2cu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x30u);
    e.ret_esp(esp + 28u); return CallRet{eax, 0.0, edx};
}

// 0x6b3fd0 BSP_MissionSave_EncodeTableByStringKey: 861 lenh exe, ret 0x20
template <int PC, class E> CallRet l_6b3fd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc80970u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x10cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x24u, (u8)edx);
    edi = ecx;
    esi = 0u;
    e.sw32(esp + 0x14u, ebx);
    eax = esp + 0x140u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x134u;
    e.sw32(esp + 0x12cu, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b4021u); CallRet r = e.call(0xb68100u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByNativeString_00b68100
    { u8 A = e.sr8(esp + 0x148u), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x124u, 0x2u);
    if (!zf) goto L_6b4069;
    { u32 V = 0xcf82f0u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x104u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b4048u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ebx = 0x1u;
    ecx = eax;
    e.sw8(esp + 0x124u, 0x3u);
    e.sw32(esp + 0x14u, ebx);
    { e.retslot(esp - 4, 0x6b4060u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x13u, 0x0u);
    if (zf) goto L_6b406e;
L_6b4069:;
    e.sw8(esp + 0x13u, 0x1u);
L_6b406e:;
    { u8 A = (u8)ebx, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x124u, 0x2u);
    if (zf) goto L_6b408a;
    ecx = esp + 0x100u;
    { e.retslot(esp - 4, 0x6b408au); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_6b408a:;
    { u8 A = e.sr8(esp + 0x13u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b4b8c;
    { u8 A = e.sr8(esp + 0x24u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    eax = 0xce3a0cu;
    if (!zf) goto L_6b40a6;
    eax = 0xcf828cu;
L_6b40a6:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b40b0u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0xcf100cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0x128u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b40c6u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x94u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x12cu, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b40e2u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x9cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x12cu, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b40feu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = esp + 0x140u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x12cu, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b411au); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    eax = e.sr32(esp + 0x9cu);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x124u, 0x9u);
    if (zf) goto L_6b4147;
    ecx = e.sr32(esp + 0x98u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b4140u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b4147u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b4147:;
    ecx = e.sr32(esp + 0x94u);
    { u32 A = ecx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x124u, 0xau);
    if (zf) goto L_6b4174;
    eax = e.sr32(esp + 0x90u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b416du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b4174u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b4174:;
    ecx = e.sr32(esp + 0x20u);
    { u32 A = ecx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x124u, 0xbu);
    if (zf) goto L_6b419b;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b4194u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b419bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b419b:;
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x124u, 0xcu);
    if (zf) goto L_6b41c2;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b41bbu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b41c2u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b41c2:;
    edx = esp + 0x58u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf82f0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b41d5u); CallRet r = e.call(0xb67630u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetString
    ecx = esp + 0x28u;
    { e.retslot(esp - 4, 0x6b41deu); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x100u;
    e.sw8(esp + 0x124u, 0xdu);
    { e.retslot(esp - 4, 0x6b41f2u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    e.sw32(esp + 0x74u, esi);
    e.sw32(esp + 0x78u, esi);
    e.sw32(esp + 0x7cu, esi);
    e.sw32(esp + 0x64u, esi);
    e.sw32(esp + 0x68u, esi);
    e.sw32(esp + 0x6cu, esi);
    e.sw32(esp + 0x84u, esi);
    e.sw32(esp + 0x88u, esi);
    e.sw32(esp + 0x8cu, esi);
    e.sw32(esp + 0xc4u, esi);
    e.sw32(esp + 0xc8u, esi);
    e.sw32(esp + 0xccu, esi);
    e.sw32(esp + 0xb4u, esi);
    e.sw32(esp + 0xb8u, esi);
    e.sw32(esp + 0xbcu, esi);
    e.sw32(esp + 0xa4u, esi);
    e.sw32(esp + 0xa8u, esi);
    e.sw32(esp + 0xacu, esi);
    e.sw32(esp + 0xd4u, esi);
    e.sw32(esp + 0xd8u, esi);
    e.sw32(esp + 0xdcu, esi);
    e.sw32(esp + 0xe4u, esi);
    e.sw32(esp + 0xe8u, esi);
    e.sw32(esp + 0xecu, esi);
    e.sw32(esp + 0xf4u, esi);
    e.sw32(esp + 0xf8u, esi);
    e.sw32(esp + 0xfcu, esi);
    eax = esp + 0x100u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    e.sw8(esp + 0x12cu, 0x17u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b42bbu); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    edx = esp + 0x28u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b42c9u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6b453a;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1au);
L_6b42d3:;
    ecx = esp + 0x100u;
    { e.retslot(esp - 4, 0x6b42dfu); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b4388;
    ecx = esp + 0x28u;
    { e.retslot(esp - 4, 0x6b42f0u); CallRet r = e.call(0xb660a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsString
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x28u;
    if (zf) goto L_6b433a;
    { e.retslot(esp - 4, 0x6b42fdu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b4307u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    e.sw8(esp + 0x128u, 0x18u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b431du); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    ecx = e.sr32(esp + 0x20u);
    { u32 A = ecx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x124u, 0x17u);
    if (zf) goto L_6b450e;
    eax = e.sr32(esp + 0x1cu);
    goto L_6b44a9;
L_6b433a:;
    { e.retslot(esp - 4, 0x6b433fu); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x28u;
    if (zf) goto L_6b4366;
    { e.retslot(esp - 4, 0x6b434cu); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xc4u;
    e.sw32(esp + 0x18u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b4361u); CallRet r = e.call(0x442190u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    goto L_6b450e;
L_6b4366:;
    { e.retslot(esp - 4, 0x6b436bu); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b450e;
    ecx = esp + 0x28u;
    { e.retslot(esp - 4, 0x6b437cu); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    ecx = esp + 0xd0u;
    goto L_6b4500;
L_6b4388:;
    ecx = esp + 0x100u;
    { e.retslot(esp - 4, 0x6b4394u); CallRet r = e.call(0xb66160u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsLightUserdata
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b4449;
    ecx = esp + 0x28u;
    { e.retslot(esp - 4, 0x6b43a5u); CallRet r = e.call(0xb660a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsString
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x28u;
    if (zf) goto L_6b43fb;
    { e.retslot(esp - 4, 0x6b43b2u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x118u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b43bfu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = esp + 0x114u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    e.sw8(esp + 0x128u, 0x19u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b43d8u); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    ecx = e.sr32(esp + 0x118u);
    { u32 A = ecx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x124u, 0x17u);
    if (zf) goto L_6b450e;
    eax = e.sr32(esp + 0x114u);
    goto L_6b44a9;
L_6b43fb:;
    { e.retslot(esp - 4, 0x6b4400u); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x28u;
    if (zf) goto L_6b4427;
    { e.retslot(esp - 4, 0x6b440du); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb4u;
    e.sw32(esp + 0x18u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b4422u); CallRet r = e.call(0x442190u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    goto L_6b450e;
L_6b4427:;
    { e.retslot(esp - 4, 0x6b442cu); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b450e;
    ecx = esp + 0x28u;
    { e.retslot(esp - 4, 0x6b443du); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    ecx = esp + 0xe0u;
    goto L_6b4500;
L_6b4449:;
    ecx = esp + 0x100u;
    { e.retslot(esp - 4, 0x6b4455u); CallRet r = e.call(0xb66200u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsFunction
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b450e;
    ecx = esp + 0x28u;
    { e.retslot(esp - 4, 0x6b4466u); CallRet r = e.call(0xb660a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsString
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x28u;
    if (zf) goto L_6b44be;
    { e.retslot(esp - 4, 0x6b4473u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b447du); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = esp + 0x3cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x84u;
    e.sw8(esp + 0x128u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b4495u); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    ecx = e.sr32(esp + 0x40u);
    { u32 A = ecx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x124u, 0x17u);
    if (zf) goto L_6b450e;
    eax = e.sr32(esp + 0x3cu);
L_6b44a9:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b44b5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b44bcu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    goto L_6b450e;
L_6b44be:;
    { e.retslot(esp - 4, 0x6b44c3u); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x28u;
    if (zf) goto L_6b44e7;
    { e.retslot(esp - 4, 0x6b44d0u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa4u;
    e.sw32(esp + 0x18u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b44e5u); CallRet r = e.call(0x442190u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    goto L_6b450e;
L_6b44e7:;
    { e.retslot(esp - 4, 0x6b44ecu); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b450e;
    ecx = esp + 0x28u;
    { e.retslot(esp - 4, 0x6b44f9u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    ecx = esp + 0xf0u;
L_6b4500:;
    edx = esp + 0x14u;
    e.swf(esp + 0x14u, st32(s0));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b450eu); CallRet r = e.call(0x45afd0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_6b450e:;
    eax = esp + 0x100u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b4524u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    edx = esp + 0x28u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b4532u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_6b42d3; }
L_6b453a:;
    ebp = 0u;
L_6b4540:;
    edi = e.sr32(esp + 0x74u);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b45e0;
    eax = e.sr32(esp + 0x78u);
    eax = (u32)(eax - edi);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b45e0;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    esi = esp;
    edi = edi + ebp * 8;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
    e.sw32(esp + 0x20u, esp);
    e.w32(esi, 0x0u);
    e.w32(esi + 0x4u, 0x0u);
    if (zf) goto L_6b45a1;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b4589u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b45a1;
    eax = e.r32(esi);
    ecx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x6b459eu); CallRet r = e.call(0xbf7680u, ecx, A, 6, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b45a1:;
    esp = (u32)(esp - 0x14u);
    edx = esp + 0x64u;
    ecx = esp;
    e.sw32(esp + 0x3cu, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x148u, 0x1bu);
    esi = esp + 0x7cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b45c0u); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    edx = (edx & 0xFFFFFF00u) | (u8)((u8)ebx);
    ecx = esi;
    e.sw8(esp + 0x144u, 0x17u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x6b45d1u); CallRet r = e.call(0x6b3fd0u, ecx, A, 8, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_MissionSave_EncodeTableByStringKey
    ebp = (u32)(ebp + 0x1u);
    esi = 0u;
    e.tick(); goto L_6b4540;
L_6b45e0:;
    ecx = e.sr32(esp + 0xc4u);
    edi = 0u;
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b4627;
    eax = e.sr32(esp + 0xc8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b4627;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(ecx + esi * 4);
    esp = (u32)(esp - 0x14u);
    eax = esp + 0x60u;
    ecx = esp;
    e.sw32(esp + 0x38u, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ebp = esp + 0x78u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b4619u); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    edx = edi;
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0x6b4622u); CallRet r = e.call(0x6b3130u, ecx, A, 7, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 28; }   // BSP_MissionSave_EncodeTableByIntKey
    esi = (u32)(esi + 0x1u);
    e.tick(); goto L_6b45e0;
L_6b4627:;
    esi = 0u;
L_6b4630:;
    ecx = e.sr32(esp + 0xd4u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b468c;
    eax = e.sr32(esp + 0xd8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b468c;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    if (cf) goto L_6b465e;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b4657u); CallRet r = e.call(0xbf6713u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    ecx = e.sr32(esp + 0xd8u);
L_6b465e:;
    s0 = ld(e.rf(ecx + esi * 4));
    esp = (u32)(esp - 0x18u);
    edx = esp + 0x60u;
    e.swf(esp + 0x14u, st32(s0));
    ecx = esp;
    e.sw32(esp + 0x38u, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edi = esp + 0x78u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b467cu); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    edx = (edx & 0xFFFFFF00u) | (u8)((u8)ebx);
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0x6b4685u); CallRet r = e.call(0x6b4cb0u, ecx, A, 7, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 28; }   // BSP_MissionSave_EncodeTableByNumberKey
    esi = (u32)(esi + 0x1u);
    edi = 0u;
    e.tick(); goto L_6b4630;
L_6b468c:;
    ebp = 0u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1cu);
L_6b4690:;
    ecx = e.sr32(esp + 0x64u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b471b;
    eax = e.sr32(esp + 0x68u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b471b;
    esp = (u32)(esp - 0x8u);
    esi = esp;
    edi = ecx + ebp * 8;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, esp);
    e.w32(esi, 0x0u);
    e.w32(esi + 0x4u, 0x0u);
    if (zf) goto L_6b46ea;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b46d2u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b46ea;
    eax = e.r32(esi);
    ecx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x6b46e7u); CallRet r = e.call(0xbf7680u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b46ea:;
    esp = (u32)(esp - 0x14u);
    edx = esp + 0x60u;
    ecx = esp;
    e.sw32(esp + 0x30u, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x144u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b4704u); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    e.sw8(esp + 0x140u, 0x17u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0x6b4711u); CallRet r = e.call(0x6aebf0u, ecx, A, 7, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 28; }   // BSP_MissionSave_EncodeEntityRefByStringKey
    ebp = (u32)(ebp + 0x1u);
    edi = 0u;
    e.tick(); goto L_6b4690;
L_6b471b:;
    esi = 0u;
    ecx = ecx;
L_6b4720:;
    ecx = e.sr32(esp + 0xb4u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b475f;
    eax = e.sr32(esp + 0xb8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b475f;
    edi = e.r32(ecx + esi * 4);
    esp = (u32)(esp - 0x14u);
    eax = esp + 0x58u;
    ecx = esp;
    e.sw32(esp + 0x30u, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    if (ecx == esp + 4) {
        const u32 source_object = e.sr32(esp);
    ecx = edi;
        CallRet inplace = e.call_inplace(source_object, esp + 4, 0x6b4751u, 0x6b4758u, 0x6aedc0u, ecx, 0u); eax = inplace.eax; edx = inplace.edx;
        esp += 24;
    } else {
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b4751u); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x6b4758u); CallRet r = e.call(0x6aedc0u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }
    }   // BSP_MissionSave_EncodeEntityRefByIntKey
    esi = (u32)(esi + 0x1u);
    edi = 0u;
    e.tick(); goto L_6b4720;
L_6b475f:;
    esi = 0u;
L_6b4761:;
    ecx = e.sr32(esp + 0xe4u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b47a0;
    eax = e.sr32(esp + 0xe8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b47a0;
    s0 = ld(e.rf(ecx + esi * 4));
    esp = (u32)(esp - 0x18u);
    edx = esp + 0x5cu;
    e.swf(esp + 0x14u, st32(s0));
    ecx = esp;
    e.sw32(esp + 0x34u, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b4796u); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x6b479bu); CallRet r = e.call(0x6aef70u, ecx, A, 6, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_MissionSave_EncodeEntityRefByNumberKey
    esi = (u32)(esi + 0x1u);
    e.tick(); goto L_6b4761;
L_6b47a0:;
    ebp = 0u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1du);
    goto L_6b47b0;
L_6b47b0:;
    ecx = e.sr32(esp + 0x84u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b4841;
    eax = e.sr32(esp + 0x88u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b4841;
    esp = (u32)(esp - 0x8u);
    esi = esp;
    edi = ecx + ebp * 8;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, esp);
    e.w32(esi, 0x0u);
    e.w32(esi + 0x4u, 0x0u);
    if (zf) goto L_6b4810;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b47f8u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b4810;
    eax = e.r32(esi);
    ecx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x6b480du); CallRet r = e.call(0xbf7680u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b4810:;
    esp = (u32)(esp - 0x14u);
    edx = esp + 0x60u;
    ecx = esp;
    e.sw32(esp + 0x30u, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x144u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b482au); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    e.sw8(esp + 0x140u, 0x17u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0x6b4837u); CallRet r = e.call(0x6b2d30u, ecx, A, 7, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 28; }   // BSP_MissionSave_EncodeFunctionRefByStringKey
    ebp = (u32)(ebp + 0x1u);
    edi = 0u;
    e.tick(); goto L_6b47b0;
L_6b4841:;
    esi = 0u;
L_6b4843:;
    ecx = e.sr32(esp + 0xa4u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b4882;
    eax = e.sr32(esp + 0xa8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b4882;
    edi = e.r32(ecx + esi * 4);
    esp = (u32)(esp - 0x14u);
    eax = esp + 0x58u;
    ecx = esp;
    e.sw32(esp + 0x30u, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    if (ecx == esp + 4) {
        const u32 source_object = e.sr32(esp);
    ecx = edi;
        CallRet inplace = e.call_inplace(source_object, esp + 4, 0x6b4874u, 0x6b487bu, 0x6b2e90u, ecx, 0u); eax = inplace.eax; edx = inplace.edx;
        esp += 24;
    } else {
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b4874u); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x6b487bu); CallRet r = e.call(0x6b2e90u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }
    }   // BSP_MissionSave_EncodeFunctionRefByIntKey
    esi = (u32)(esi + 0x1u);
    edi = 0u;
    e.tick(); goto L_6b4843;
L_6b4882:;
    esi = 0u;
L_6b4884:;
    ecx = e.sr32(esp + 0xf4u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b48cc;
    eax = e.sr32(esp + 0xf8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b48c3;
    s0 = ld(e.rf(ecx + esi * 4));
    esp = (u32)(esp - 0x18u);
    edx = esp + 0x5cu;
    e.swf(esp + 0x14u, st32(s0));
    ecx = esp;
    e.sw32(esp + 0x34u, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b48b9u); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x6b48beu); CallRet r = e.call(0x6b2fc0u, ecx, A, 6, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_MissionSave_EncodeFunctionRefByNumberKey
    esi = (u32)(esi + 0x1u);
    e.tick(); goto L_6b4884;
L_6b48c3:;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b48c9u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b48cc:;
    eax = e.sr32(esp + 0xe4u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xf4u, edi);
    e.sw32(esp + 0xf8u, edi);
    e.sw32(esp + 0xfcu, edi);
    if (zf) goto L_6b48f5;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b48f2u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b48f5:;
    eax = e.sr32(esp + 0xd4u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xe4u, edi);
    e.sw32(esp + 0xe8u, edi);
    e.sw32(esp + 0xecu, edi);
    if (zf) goto L_6b491e;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b491bu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b491e:;
    eax = e.sr32(esp + 0xa4u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xd4u, edi);
    e.sw32(esp + 0xd8u, edi);
    e.sw32(esp + 0xdcu, edi);
    if (zf) goto L_6b4947;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b4944u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b4947:;
    eax = e.sr32(esp + 0xb4u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xa4u, edi);
    e.sw32(esp + 0xa8u, edi);
    e.sw32(esp + 0xacu, edi);
    if (zf) goto L_6b4970;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b496du); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b4970:;
    eax = e.sr32(esp + 0xc4u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xb4u, edi);
    e.sw32(esp + 0xb8u, edi);
    e.sw32(esp + 0xbcu, edi);
    if (zf) goto L_6b4999;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b4996u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b4999:;
    esi = e.sr32(esp + 0x84u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xc4u, edi);
    e.sw32(esp + 0xc8u, edi);
    e.sw32(esp + 0xccu, edi);
    e.sw8(esp + 0x124u, 0x10u);
    if (zf) goto L_6b4a05;
    eax = e.sr32(esp + 0x88u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = eax;
    if (zf) goto L_6b49fa;
    edi = edi;
L_6b49d0:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b49ec;
    ecx = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b49e5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b49ecu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b49ec:;
    esi = (u32)(esi + 0x8u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6b49d0; }
    esi = e.sr32(esp + 0x84u);
L_6b49fa:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b4a00u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    edi = 0u;
L_6b4a05:;
    esi = e.sr32(esp + 0x64u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x84u, edi);
    e.sw32(esp + 0x88u, edi);
    e.sw32(esp + 0x8cu, edi);
    e.sw8(esp + 0x124u, 0xfu);
    if (zf) goto L_6b4a66;
    eax = e.sr32(esp + 0x68u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = eax;
    if (zf) goto L_6b4a5b;
L_6b4a34:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b4a50;
    ecx = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b4a49u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b4a50u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b4a50:;
    esi = (u32)(esi + 0x8u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6b4a34; }
    esi = e.sr32(esp + 0x64u);
L_6b4a5b:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b4a61u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    edi = 0u;
L_6b4a66:;
    esi = e.sr32(esp + 0x74u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x64u, edi);
    e.sw32(esp + 0x68u, edi);
    e.sw32(esp + 0x6cu, edi);
    e.sw8(esp + 0x124u, 0xeu);
    if (zf) goto L_6b4ac2;
    eax = e.sr32(esp + 0x78u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = eax;
    if (zf) goto L_6b4ab7;
L_6b4a90:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b4aac;
    ecx = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b4aa5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b4aacu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b4aac:;
    esi = (u32)(esi + 0x8u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6b4a90; }
    esi = e.sr32(esp + 0x74u);
L_6b4ab7:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b4abdu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    edi = 0u;
L_6b4ac2:;
    ecx = esp + 0x100u;
    e.sw32(esp + 0x74u, edi);
    e.sw32(esp + 0x78u, edi);
    e.sw32(esp + 0x7cu, edi);
    e.sw8(esp + 0x124u, 0xdu);
    { e.retslot(esp - 4, 0x6b4ae2u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x28u;
    e.sw8(esp + 0x124u, 0xcu);
    { e.retslot(esp - 4, 0x6b4af3u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = e.sr32(esp + 0x5cu);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x124u, 0x2u);
    if (zf) goto L_6b4b1a;
    ecx = e.sr32(esp + 0x58u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b4b13u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b4b1au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b4b1a:;
    esi = 0u;
L_6b4b1c:;
    ecx = esp + 0x44u;
    e.sw8(esp + 0x124u, 0x1u);
    { e.retslot(esp - 4, 0x6b4b2du); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x12cu;
    e.sw8(esp + 0x124u, 0x0u);
    { e.retslot(esp - 4, 0x6b4b41u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x144u);
    { u32 A = ecx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x124u, 0xffffffffu);
    if (zf) goto L_6b4b71;
    eax = e.sr32(esp + 0x140u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b4b6au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b4b71u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b4b71:;
    ecx = e.sr32(esp + 0x11cu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x118u);
    e.ret_esp(esp + 36u); return CallRet{eax, 0.0, edx};
L_6b4b8c:;
    { u32 V = 0xcf82f0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x104u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b4ba2u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x124u, 0x1eu);
    { e.retslot(esp - 4, 0x6b4bb1u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b4bbbu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0xcf8298u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x9cu;
    e.sw8(esp + 0x128u, 0x1fu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b4bd4u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esp + 0x3cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x94u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x20u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x12cu, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b4bf1u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x144u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x134u;
    e.sw8(esp + 0x12cu, 0x21u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b4c0eu); CallRet r = e.call(0xb674c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetStringField
    eax = e.sr32(esp + 0x94u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x124u, (u8)ebx);
    if (zf) goto L_6b4c3a;
    ecx = e.sr32(esp + 0x90u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b4c33u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b4c3au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b4c3a:;
    ecx = e.sr32(esp + 0x9cu);
    { u32 A = ecx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x124u, 0x1fu);
    if (zf) goto L_6b4c67;
    eax = e.sr32(esp + 0x98u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b4c60u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b4c67u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b4c67:;
    ecx = e.sr32(esp + 0x40u);
    { u32 A = ecx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x124u, 0x1eu);
    if (zf) goto L_6b4c8e;
    eax = e.sr32(esp + 0x3cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b4c87u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b4c8eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b4c8e:;
    ecx = esp + 0x100u;
    e.sw8(esp + 0x124u, 0x2u);
    { e.retslot(esp - 4, 0x6b4ca2u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    e.tick(); goto L_6b4b1c;
}

// 0x6b4cb0 BSP_MissionSave_EncodeTableByNumberKey: 846 lenh exe, ret 0x1c
template <int PC, class E> CallRet l_6b4cb0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc80ab8u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x10cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x24u, (u8)edx);
    edi = ecx;
    ebp = 0u;
    e.sw32(esp + 0x14u, ebx);
    esi = (u32)ftol_sse(ld(fbits(e.sr32(esp + 0x140u))));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x48u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x134u;
    e.sw32(esp + 0x12cu, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b4cffu); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    { u8 A = e.sr8(esp + 0x144u), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x124u, 0x1u);
    if (!zf) goto L_6b4d47;
    { u32 V = 0xcf82f0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x104u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b4d26u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ebx = 0x1u;
    ecx = eax;
    e.sw8(esp + 0x124u, 0x2u);
    e.sw32(esp + 0x14u, ebx);
    { e.retslot(esp - 4, 0x6b4d3eu); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x13u, 0x0u);
    if (zf) goto L_6b4d4c;
L_6b4d47:;
    e.sw8(esp + 0x13u, 0x1u);
L_6b4d4c:;
    { u8 A = (u8)ebx, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x124u, 0x1u);
    if (zf) goto L_6b4d68;
    ecx = esp + 0x100u;
    { e.retslot(esp - 4, 0x6b4d68u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_6b4d68:;
    { u8 A = e.sr8(esp + 0x13u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b5803;
    { u8 A = e.sr8(esp + 0x24u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    eax = 0xce3a0cu;
    if (!zf) goto L_6b4d84;
    eax = 0xcf828cu;
L_6b4d84:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b4d8eu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0xcf100cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0x128u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b4da4u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x94u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x12cu, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b4dc0u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x9cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x12cu, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b4ddcu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    s0 = ld(e.srf(esp + 0x140u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    e.swf(esp, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x12cu, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b4dfbu); CallRet r = e.call(0x6af2b0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ConcatFloat
    eax = e.sr32(esp + 0x9cu);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x124u, 0x8u);
    if (zf) goto L_6b4e28;
    ecx = e.sr32(esp + 0x98u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b4e21u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b4e28u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b4e28:;
    ecx = e.sr32(esp + 0x94u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x124u, 0x9u);
    if (zf) goto L_6b4e55;
    eax = e.sr32(esp + 0x90u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b4e4eu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b4e55u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b4e55:;
    ecx = e.sr32(esp + 0x20u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x124u, 0xau);
    if (zf) goto L_6b4e7c;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b4e75u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b4e7cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b4e7c:;
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x124u, 0xbu);
    if (zf) goto L_6b4ea3;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b4e9cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b4ea3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b4ea3:;
    edx = esp + 0x58u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf82f0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b4eb6u); CallRet r = e.call(0xb67630u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetString
    ecx = esp + 0x28u;
    { e.retslot(esp - 4, 0x6b4ebfu); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x100u;
    e.sw8(esp + 0x124u, 0xcu);
    { e.retslot(esp - 4, 0x6b4ed3u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    e.sw32(esp + 0x74u, ebp);
    e.sw32(esp + 0x78u, ebp);
    e.sw32(esp + 0x7cu, ebp);
    e.sw32(esp + 0x64u, ebp);
    e.sw32(esp + 0x68u, ebp);
    e.sw32(esp + 0x6cu, ebp);
    e.sw32(esp + 0x84u, ebp);
    e.sw32(esp + 0x88u, ebp);
    e.sw32(esp + 0x8cu, ebp);
    e.sw32(esp + 0xc4u, ebp);
    e.sw32(esp + 0xc8u, ebp);
    e.sw32(esp + 0xccu, ebp);
    e.sw32(esp + 0xb4u, ebp);
    e.sw32(esp + 0xb8u, ebp);
    e.sw32(esp + 0xbcu, ebp);
    e.sw32(esp + 0xa4u, ebp);
    e.sw32(esp + 0xa8u, ebp);
    e.sw32(esp + 0xacu, ebp);
    e.sw32(esp + 0xd4u, ebp);
    e.sw32(esp + 0xd8u, ebp);
    e.sw32(esp + 0xdcu, ebp);
    e.sw32(esp + 0xe4u, ebp);
    e.sw32(esp + 0xe8u, ebp);
    e.sw32(esp + 0xecu, ebp);
    e.sw32(esp + 0xf4u, ebp);
    e.sw32(esp + 0xf8u, ebp);
    e.sw32(esp + 0xfcu, ebp);
    eax = esp + 0x100u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    e.sw8(esp + 0x12cu, 0x16u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b4f9cu); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    edx = esp + 0x28u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b4faau); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6b5220;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x19u);
L_6b4fb4:;
    ecx = esp + 0x100u;
    { e.retslot(esp - 4, 0x6b4fc0u); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b5069;
    ecx = esp + 0x28u;
    { e.retslot(esp - 4, 0x6b4fd1u); CallRet r = e.call(0xb660a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsString
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x28u;
    if (zf) goto L_6b501b;
    { e.retslot(esp - 4, 0x6b4fdeu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b4fe8u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    e.sw8(esp + 0x128u, 0x17u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b4ffeu); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    ecx = e.sr32(esp + 0x20u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x124u, 0x16u);
    if (zf) goto L_6b51ef;
    eax = e.sr32(esp + 0x1cu);
    goto L_6b518a;
L_6b501b:;
    { e.retslot(esp - 4, 0x6b5020u); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x28u;
    if (zf) goto L_6b5047;
    { e.retslot(esp - 4, 0x6b502du); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xc4u;
    e.sw32(esp + 0x18u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b5042u); CallRet r = e.call(0x442190u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    goto L_6b51ef;
L_6b5047:;
    { e.retslot(esp - 4, 0x6b504cu); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b51ef;
    ecx = esp + 0x28u;
    { e.retslot(esp - 4, 0x6b505du); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    ecx = esp + 0xd0u;
    goto L_6b51e1;
L_6b5069:;
    ecx = esp + 0x100u;
    { e.retslot(esp - 4, 0x6b5075u); CallRet r = e.call(0xb66160u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsLightUserdata
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b512a;
    ecx = esp + 0x28u;
    { e.retslot(esp - 4, 0x6b5086u); CallRet r = e.call(0xb660a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsString
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x28u;
    if (zf) goto L_6b50dc;
    { e.retslot(esp - 4, 0x6b5093u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x118u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b50a0u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = esp + 0x114u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    e.sw8(esp + 0x128u, 0x18u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b50b9u); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    ecx = e.sr32(esp + 0x118u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x124u, 0x16u);
    if (zf) goto L_6b51ef;
    eax = e.sr32(esp + 0x114u);
    goto L_6b518a;
L_6b50dc:;
    { e.retslot(esp - 4, 0x6b50e1u); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x28u;
    if (zf) goto L_6b5108;
    { e.retslot(esp - 4, 0x6b50eeu); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb4u;
    e.sw32(esp + 0x18u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b5103u); CallRet r = e.call(0x442190u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    goto L_6b51ef;
L_6b5108:;
    { e.retslot(esp - 4, 0x6b510du); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b51ef;
    ecx = esp + 0x28u;
    { e.retslot(esp - 4, 0x6b511eu); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    ecx = esp + 0xe0u;
    goto L_6b51e1;
L_6b512a:;
    ecx = esp + 0x100u;
    { e.retslot(esp - 4, 0x6b5136u); CallRet r = e.call(0xb66200u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsFunction
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b51ef;
    ecx = esp + 0x28u;
    { e.retslot(esp - 4, 0x6b5147u); CallRet r = e.call(0xb660a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsString
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x28u;
    if (zf) goto L_6b519f;
    { e.retslot(esp - 4, 0x6b5154u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b515eu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = esp + 0x3cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x84u;
    e.sw8(esp + 0x128u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b5176u); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    ecx = e.sr32(esp + 0x40u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x124u, 0x16u);
    if (zf) goto L_6b51ef;
    eax = e.sr32(esp + 0x3cu);
L_6b518a:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b5196u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b519du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    goto L_6b51ef;
L_6b519f:;
    { e.retslot(esp - 4, 0x6b51a4u); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x28u;
    if (zf) goto L_6b51c8;
    { e.retslot(esp - 4, 0x6b51b1u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa4u;
    e.sw32(esp + 0x18u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b51c6u); CallRet r = e.call(0x442190u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    goto L_6b51ef;
L_6b51c8:;
    { e.retslot(esp - 4, 0x6b51cdu); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b51ef;
    ecx = esp + 0x28u;
    { e.retslot(esp - 4, 0x6b51dau); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    ecx = esp + 0xf0u;
L_6b51e1:;
    edx = esp + 0x14u;
    e.swf(esp + 0x14u, st32(s0));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b51efu); CallRet r = e.call(0x45afd0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_6b51ef:;
    eax = esp + 0x100u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b5205u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    edx = esp + 0x28u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b5213u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_6b4fb4; }
    goto L_6b5220;
L_6b5220:;
    edi = e.sr32(esp + 0x74u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b52b6;
    eax = e.sr32(esp + 0x78u);
    eax = (u32)(eax - edi);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b52b6;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    esi = esp;
    edi = edi + ebp * 8;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
    e.sw32(esp + 0x20u, esp);
    e.w32(esi, 0x0u);
    e.w32(esi + 0x4u, 0x0u);
    if (zf) goto L_6b527e;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b5266u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b527e;
    eax = e.r32(esi);
    ecx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x6b527bu); CallRet r = e.call(0xbf7680u, ecx, A, 6, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b527e:;
    esp = (u32)(esp - 0x14u);
    edx = esp + 0x64u;
    ecx = esp;
    e.sw32(esp + 0x3cu, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x148u, 0x1au);
    esi = esp + 0x7cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b529du); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    edx = (edx & 0xFFFFFF00u) | (u8)((u8)ebx);
    ecx = esi;
    e.sw8(esp + 0x144u, 0x16u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x6b52aeu); CallRet r = e.call(0x6b3fd0u, ecx, A, 8, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_MissionSave_EncodeTableByStringKey
    ebp = (u32)(ebp + 0x1u);
    e.tick(); goto L_6b5220;
L_6b52b6:;
    esi = 0u;
    goto L_6b52c0;
L_6b52c0:;
    ecx = e.sr32(esp + 0xc4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b5307;
    eax = e.sr32(esp + 0xc8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b5307;
    edi = e.r32(ecx + esi * 4);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x14u);
    eax = esp + 0x60u;
    ecx = esp;
    e.sw32(esp + 0x38u, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ebp = esp + 0x78u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b52f9u); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    edx = edi;
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0x6b5302u); CallRet r = e.call(0x6b3130u, ecx, A, 7, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 28; }   // BSP_MissionSave_EncodeTableByIntKey
    esi = (u32)(esi + 0x1u);
    e.tick(); goto L_6b52c0;
L_6b5307:;
    esi = 0u;
L_6b5310:;
    ecx = e.sr32(esp + 0xd4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b536b;
    eax = e.sr32(esp + 0xd8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b536b;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    if (cf) goto L_6b533f;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b5338u); CallRet r = e.call(0xbf6713u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    ecx = e.sr32(esp + 0xd8u);
L_6b533f:;
    s0 = ld(e.rf(ecx + esi * 4));
    esp = (u32)(esp - 0x18u);
    edx = esp + 0x60u;
    e.swf(esp + 0x14u, st32(s0));
    ecx = esp;
    e.sw32(esp + 0x38u, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edi = esp + 0x78u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b535du); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    edx = (edx & 0xFFFFFF00u) | (u8)((u8)ebx);
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0x6b5366u); CallRet r = e.call(0x6b4cb0u, ecx, A, 7, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 28; }   // BSP_MissionSave_EncodeTableByNumberKey
    esi = (u32)(esi + 0x1u);
    e.tick(); goto L_6b5310;
L_6b536b:;
    ebp = 0u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1bu);
L_6b5370:;
    ecx = e.sr32(esp + 0x64u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b53f5;
    eax = e.sr32(esp + 0x68u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b53f5;
    esp = (u32)(esp - 0x8u);
    esi = esp;
    edi = ecx + ebp * 8;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, esp);
    e.w32(esi, 0x0u);
    e.w32(esi + 0x4u, 0x0u);
    if (zf) goto L_6b53c6;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b53aeu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b53c6;
    eax = e.r32(esi);
    ecx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x6b53c3u); CallRet r = e.call(0xbf7680u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b53c6:;
    esp = (u32)(esp - 0x14u);
    edx = esp + 0x60u;
    ecx = esp;
    e.sw32(esp + 0x30u, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x144u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b53e0u); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    e.sw8(esp + 0x140u, 0x16u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0x6b53edu); CallRet r = e.call(0x6aebf0u, ecx, A, 7, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 28; }   // BSP_MissionSave_EncodeEntityRefByStringKey
    ebp = (u32)(ebp + 0x1u);
    e.tick(); goto L_6b5370;
L_6b53f5:;
    esi = 0u;
    goto L_6b5400;
L_6b5400:;
    ecx = e.sr32(esp + 0xb4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b543d;
    eax = e.sr32(esp + 0xb8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b543d;
    edi = e.r32(ecx + esi * 4);
    esp = (u32)(esp - 0x14u);
    eax = esp + 0x58u;
    ecx = esp;
    e.sw32(esp + 0x30u, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    if (ecx == esp + 4) {
        const u32 source_object = e.sr32(esp);
    ecx = edi;
        CallRet inplace = e.call_inplace(source_object, esp + 4, 0x6b5431u, 0x6b5438u, 0x6aedc0u, ecx, 0u); eax = inplace.eax; edx = inplace.edx;
        esp += 24;
    } else {
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b5431u); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x6b5438u); CallRet r = e.call(0x6aedc0u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }
    }   // BSP_MissionSave_EncodeEntityRefByIntKey
    esi = (u32)(esi + 0x1u);
    e.tick(); goto L_6b5400;
L_6b543d:;
    esi = 0u;
L_6b5440:;
    ecx = e.sr32(esp + 0xe4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b547f;
    eax = e.sr32(esp + 0xe8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b547f;
    s0 = ld(e.rf(ecx + esi * 4));
    esp = (u32)(esp - 0x18u);
    edx = esp + 0x5cu;
    e.swf(esp + 0x14u, st32(s0));
    ecx = esp;
    e.sw32(esp + 0x34u, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b5475u); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x6b547au); CallRet r = e.call(0x6aef70u, ecx, A, 6, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_MissionSave_EncodeEntityRefByNumberKey
    esi = (u32)(esi + 0x1u);
    e.tick(); goto L_6b5440;
L_6b547f:;
    ebp = 0u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1cu);
L_6b5483:;
    ecx = e.sr32(esp + 0x84u);
    edi = 0u;
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b5514;
    eax = e.sr32(esp + 0x88u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b5514;
    esp = (u32)(esp - 0x8u);
    esi = esp;
    edi = ecx + ebp * 8;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, esp);
    e.w32(esi, 0x0u);
    e.w32(esi + 0x4u, 0x0u);
    if (zf) goto L_6b54e5;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b54cdu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b54e5;
    eax = e.r32(esi);
    ecx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x6b54e2u); CallRet r = e.call(0xbf7680u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b54e5:;
    esp = (u32)(esp - 0x14u);
    edx = esp + 0x60u;
    ecx = esp;
    e.sw32(esp + 0x30u, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x144u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b54ffu); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    e.sw8(esp + 0x140u, 0x16u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0x6b550cu); CallRet r = e.call(0x6b2d30u, ecx, A, 7, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 28; }   // BSP_MissionSave_EncodeFunctionRefByStringKey
    ebp = (u32)(ebp + 0x1u);
    e.tick(); goto L_6b5483;
L_6b5514:;
    esi = 0u;
    goto L_6b5520;
L_6b5520:;
    ecx = e.sr32(esp + 0xa4u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b555f;
    eax = e.sr32(esp + 0xa8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b555f;
    edi = e.r32(ecx + esi * 4);
    esp = (u32)(esp - 0x14u);
    eax = esp + 0x58u;
    ecx = esp;
    e.sw32(esp + 0x30u, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    if (ecx == esp + 4) {
        const u32 source_object = e.sr32(esp);
    ecx = edi;
        CallRet inplace = e.call_inplace(source_object, esp + 4, 0x6b5551u, 0x6b5558u, 0x6b2e90u, ecx, 0u); eax = inplace.eax; edx = inplace.edx;
        esp += 24;
    } else {
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b5551u); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x6b5558u); CallRet r = e.call(0x6b2e90u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }
    }   // BSP_MissionSave_EncodeFunctionRefByIntKey
    esi = (u32)(esi + 0x1u);
    edi = 0u;
    e.tick(); goto L_6b5520;
L_6b555f:;
    esi = 0u;
L_6b5561:;
    ecx = e.sr32(esp + 0xf4u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b55a9;
    eax = e.sr32(esp + 0xf8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b55a0;
    s0 = ld(e.rf(ecx + esi * 4));
    esp = (u32)(esp - 0x18u);
    edx = esp + 0x5cu;
    e.swf(esp + 0x14u, st32(s0));
    ecx = esp;
    e.sw32(esp + 0x34u, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b5596u); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x6b559bu); CallRet r = e.call(0x6b2fc0u, ecx, A, 6, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_MissionSave_EncodeFunctionRefByNumberKey
    esi = (u32)(esi + 0x1u);
    e.tick(); goto L_6b5561;
L_6b55a0:;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b55a6u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b55a9:;
    eax = e.sr32(esp + 0xe4u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xf4u, edi);
    e.sw32(esp + 0xf8u, edi);
    e.sw32(esp + 0xfcu, edi);
    if (zf) goto L_6b55d2;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b55cfu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b55d2:;
    eax = e.sr32(esp + 0xd4u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xe4u, edi);
    e.sw32(esp + 0xe8u, edi);
    e.sw32(esp + 0xecu, edi);
    if (zf) goto L_6b55fb;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b55f8u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b55fb:;
    eax = e.sr32(esp + 0xa4u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xd4u, edi);
    e.sw32(esp + 0xd8u, edi);
    e.sw32(esp + 0xdcu, edi);
    if (zf) goto L_6b5624;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b5621u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b5624:;
    eax = e.sr32(esp + 0xb4u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xa4u, edi);
    e.sw32(esp + 0xa8u, edi);
    e.sw32(esp + 0xacu, edi);
    if (zf) goto L_6b564d;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b564au); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b564d:;
    eax = e.sr32(esp + 0xc4u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xb4u, edi);
    e.sw32(esp + 0xb8u, edi);
    e.sw32(esp + 0xbcu, edi);
    if (zf) goto L_6b5676;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b5673u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b5676:;
    esi = e.sr32(esp + 0x84u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xc4u, edi);
    e.sw32(esp + 0xc8u, edi);
    e.sw32(esp + 0xccu, edi);
    e.sw8(esp + 0x124u, 0xfu);
    if (zf) goto L_6b56e5;
    eax = e.sr32(esp + 0x88u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = eax;
    if (zf) goto L_6b56da;
    goto L_6b56b0;
L_6b56b0:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b56cc;
    ecx = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b56c5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b56ccu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b56cc:;
    esi = (u32)(esi + 0x8u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6b56b0; }
    esi = e.sr32(esp + 0x84u);
L_6b56da:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b56e0u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    edi = 0u;
L_6b56e5:;
    esi = e.sr32(esp + 0x64u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x84u, edi);
    e.sw32(esp + 0x88u, edi);
    e.sw32(esp + 0x8cu, edi);
    e.sw8(esp + 0x124u, 0xeu);
    if (zf) goto L_6b5746;
    eax = e.sr32(esp + 0x68u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = eax;
    if (zf) goto L_6b573b;
L_6b5714:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b5730;
    ecx = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b5729u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b5730u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b5730:;
    esi = (u32)(esi + 0x8u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6b5714; }
    esi = e.sr32(esp + 0x64u);
L_6b573b:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b5741u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    edi = 0u;
L_6b5746:;
    esi = e.sr32(esp + 0x74u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x64u, edi);
    e.sw32(esp + 0x68u, edi);
    e.sw32(esp + 0x6cu, edi);
    e.sw8(esp + 0x124u, 0xdu);
    if (zf) goto L_6b57a2;
    eax = e.sr32(esp + 0x78u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = eax;
    if (zf) goto L_6b5797;
L_6b5770:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b578c;
    ecx = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b5785u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b578cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b578c:;
    esi = (u32)(esi + 0x8u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6b5770; }
    esi = e.sr32(esp + 0x74u);
L_6b5797:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b579du); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    edi = 0u;
L_6b57a2:;
    ecx = esp + 0x100u;
    e.sw32(esp + 0x74u, edi);
    e.sw32(esp + 0x78u, edi);
    e.sw32(esp + 0x7cu, edi);
    e.sw8(esp + 0x124u, 0xcu);
    { e.retslot(esp - 4, 0x6b57c2u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x28u;
    e.sw8(esp + 0x124u, 0xbu);
    { e.retslot(esp - 4, 0x6b57d3u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = e.sr32(esp + 0x5cu);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x124u, 0x1u);
    if (zf) goto L_6b5912;
    ecx = e.sr32(esp + 0x58u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b57f7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b57feu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    goto L_6b5912;
L_6b5803:;
    { u32 V = 0xcf82f0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x104u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b5819u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x124u, 0x1du);
    { e.retslot(esp - 4, 0x6b5828u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b5832u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0xcf8298u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x9cu;
    e.sw8(esp + 0x128u, 0x1eu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b584bu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esp + 0x3cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x94u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1fu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x12cu, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b5868u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x134u;
    e.sw8(esp + 0x12cu, 0x20u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b587eu); CallRet r = e.call(0xb672f0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetLStringAtIndex
    eax = e.sr32(esp + 0x94u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x124u, (u8)ebx);
    if (zf) goto L_6b58aa;
    ecx = e.sr32(esp + 0x90u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b58a3u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b58aau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b58aa:;
    ecx = e.sr32(esp + 0x9cu);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x124u, 0x1eu);
    if (zf) goto L_6b58d7;
    eax = e.sr32(esp + 0x98u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b58d0u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b58d7u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b58d7:;
    ecx = e.sr32(esp + 0x40u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x124u, 0x1du);
    if (zf) goto L_6b58fe;
    eax = e.sr32(esp + 0x3cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b58f7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b58feu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b58fe:;
    ecx = esp + 0x100u;
    e.sw8(esp + 0x124u, 0x1u);
    { e.retslot(esp - 4, 0x6b5912u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_6b5912:;
    ecx = esp + 0x44u;
    e.sw8(esp + 0x124u, 0x0u);
    { e.retslot(esp - 4, 0x6b5923u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x12cu;
    e.sw32(esp + 0x124u, 0xffffffffu);
    { e.retslot(esp - 4, 0x6b593au); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x11cu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x118u);
    e.ret_esp(esp + 32u); return CallRet{eax, 0.0, edx};
}

// 0x6b5bf0 BSP_MissionSave_EncodeTableByCStringKey: 860 lenh exe, ret 0x1c
template <int PC, class E> CallRet l_6b5bf0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc80c53u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x108u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = edx;
    edi = ecx;
    ebp = 0u;
    e.sw32(esp + 0x14u, ebx);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x4cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x130u;
    e.sw32(esp + 0x128u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b5c34u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u8 A = e.sr8(esp + 0x140u), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x120u, 0x1u);
    if (!zf) goto L_6b5c7c;
    { u32 V = 0xcf82f0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x108u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x50u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b5c5bu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ebx = 0x1u;
    ecx = eax;
    e.sw8(esp + 0x120u, 0x2u);
    e.sw32(esp + 0x14u, ebx);
    { e.retslot(esp - 4, 0x6b5c73u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x13u, 0x0u);
    if (zf) goto L_6b5c81;
L_6b5c7c:;
    e.sw8(esp + 0x13u, 0x1u);
L_6b5c81:;
    { u8 A = (u8)ebx, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x120u, 0x1u);
    if (zf) goto L_6b5c9d;
    ecx = esp + 0x104u;
    { e.retslot(esp - 4, 0x6b5c9du); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_6b5c9d:;
    { u8 A = e.sr8(esp + 0x13u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b6766;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b5cb2u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u8 A = e.sr8(esp + 0x13cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x120u, 0x3u);
    eax = 0xce3a0cu;
    if (!zf) goto L_6b5cce;
    eax = 0xcf828cu;
L_6b5cce:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b5cd8u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0xcf100cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0x124u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b5ceeu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xa0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x128u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b5d0au); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x98u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x128u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b5d26u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = esp + 0x38u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x60u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x128u, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b5d3fu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    eax = e.sr32(esp + 0x98u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x120u, 0x9u);
    if (zf) goto L_6b5d6c;
    ecx = e.sr32(esp + 0x94u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b5d65u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b5d6cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b5d6c:;
    ecx = e.sr32(esp + 0xa0u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x120u, 0xau);
    if (zf) goto L_6b5d99;
    eax = e.sr32(esp + 0x9cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b5d92u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b5d99u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b5d99:;
    ecx = e.sr32(esp + 0x20u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x120u, 0xbu);
    if (zf) goto L_6b5dc0;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b5db9u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b5dc0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b5dc0:;
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x120u, 0xcu);
    if (zf) goto L_6b5de7;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b5de0u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b5de7u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b5de7:;
    ecx = e.sr32(esp + 0x3cu);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x120u, 0xdu);
    if (zf) goto L_6b5e0e;
    eax = e.sr32(esp + 0x38u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b5e07u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b5e0eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b5e0e:;
    eax = esp + 0x5cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf82f0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x50u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b5e21u); CallRet r = e.call(0xb67630u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetString
    ecx = esp + 0x24u;
    { e.retslot(esp - 4, 0x6b5e2au); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x104u;
    e.sw8(esp + 0x120u, 0xeu);
    { e.retslot(esp - 4, 0x6b5e3eu); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    e.sw32(esp + 0x78u, ebp);
    e.sw32(esp + 0x7cu, ebp);
    e.sw32(esp + 0x80u, ebp);
    e.sw32(esp + 0x68u, ebp);
    e.sw32(esp + 0x6cu, ebp);
    e.sw32(esp + 0x70u, ebp);
    e.sw32(esp + 0x88u, ebp);
    e.sw32(esp + 0x8cu, ebp);
    e.sw32(esp + 0x90u, ebp);
    e.sw32(esp + 0xb8u, ebp);
    e.sw32(esp + 0xbcu, ebp);
    e.sw32(esp + 0xc0u, ebp);
    e.sw32(esp + 0xa8u, ebp);
    e.sw32(esp + 0xacu, ebp);
    e.sw32(esp + 0xb0u, ebp);
    e.sw32(esp + 0xd8u, ebp);
    e.sw32(esp + 0xdcu, ebp);
    e.sw32(esp + 0xe0u, ebp);
    e.sw32(esp + 0xe8u, ebp);
    e.sw32(esp + 0xecu, ebp);
    e.sw32(esp + 0xf0u, ebp);
    e.sw32(esp + 0xc8u, ebp);
    e.sw32(esp + 0xccu, ebp);
    e.sw32(esp + 0xd0u, ebp);
    e.sw32(esp + 0xf8u, ebp);
    e.sw32(esp + 0xfcu, ebp);
    e.sw32(esp + 0x100u, ebp);
    ecx = esp + 0x104u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x28u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x50u;
    e.sw8(esp + 0x128u, 0x18u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b5f0au); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    eax = esp + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b5f18u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6b6180;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1bu);
L_6b5f22:;
    ecx = esp + 0x104u;
    { e.retslot(esp - 4, 0x6b5f2eu); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b5fd7;
    ecx = esp + 0x24u;
    { e.retslot(esp - 4, 0x6b5f3fu); CallRet r = e.call(0xb660a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsString
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x24u;
    if (zf) goto L_6b5f89;
    { e.retslot(esp - 4, 0x6b5f4cu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b5f56u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esp + 0x38u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x78u;
    e.sw8(esp + 0x124u, 0x19u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b5f6cu); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    ecx = e.sr32(esp + 0x3cu);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x120u, 0x18u);
    if (zf) goto L_6b6151;
    eax = e.sr32(esp + 0x38u);
    goto L_6b60ec;
L_6b5f89:;
    { e.retslot(esp - 4, 0x6b5f8eu); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x24u;
    if (zf) goto L_6b5fb5;
    { e.retslot(esp - 4, 0x6b5f9bu); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb8u;
    e.sw32(esp + 0x18u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b5fb0u); CallRet r = e.call(0x442190u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    goto L_6b6151;
L_6b5fb5:;
    { e.retslot(esp - 4, 0x6b5fbau); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b6151;
    ecx = esp + 0x24u;
    { e.retslot(esp - 4, 0x6b5fcbu); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    ecx = esp + 0xe4u;
    goto L_6b6143;
L_6b5fd7:;
    ecx = esp + 0x104u;
    { e.retslot(esp - 4, 0x6b5fe3u); CallRet r = e.call(0xb66160u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsLightUserdata
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b608c;
    ecx = esp + 0x24u;
    { e.retslot(esp - 4, 0x6b5ff4u); CallRet r = e.call(0xb660a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsString
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x24u;
    if (zf) goto L_6b603e;
    { e.retslot(esp - 4, 0x6b6001u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b600bu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x68u;
    e.sw8(esp + 0x124u, 0x1au);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b6021u); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    ecx = e.sr32(esp + 0x20u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x120u, 0x18u);
    if (zf) goto L_6b6151;
    eax = e.sr32(esp + 0x1cu);
    goto L_6b60ec;
L_6b603e:;
    { e.retslot(esp - 4, 0x6b6043u); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x24u;
    if (zf) goto L_6b606a;
    { e.retslot(esp - 4, 0x6b6050u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa8u;
    e.sw32(esp + 0x18u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b6065u); CallRet r = e.call(0x442190u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    goto L_6b6151;
L_6b606a:;
    { e.retslot(esp - 4, 0x6b606fu); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b6151;
    ecx = esp + 0x24u;
    { e.retslot(esp - 4, 0x6b6080u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    ecx = esp + 0xc4u;
    goto L_6b6143;
L_6b608c:;
    ecx = esp + 0x104u;
    { e.retslot(esp - 4, 0x6b6098u); CallRet r = e.call(0xb66200u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsFunction
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b6151;
    ecx = esp + 0x24u;
    { e.retslot(esp - 4, 0x6b60a9u); CallRet r = e.call(0xb660a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsString
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x24u;
    if (zf) goto L_6b6101;
    { e.retslot(esp - 4, 0x6b60b6u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x44u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b60c0u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esp + 0x40u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x88u;
    e.sw8(esp + 0x124u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b60d8u); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    ecx = e.sr32(esp + 0x44u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x120u, 0x18u);
    if (zf) goto L_6b6151;
    eax = e.sr32(esp + 0x40u);
L_6b60ec:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b60f8u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b60ffu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    goto L_6b6151;
L_6b6101:;
    { e.retslot(esp - 4, 0x6b6106u); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x24u;
    if (zf) goto L_6b612a;
    { e.retslot(esp - 4, 0x6b6113u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xd8u;
    e.sw32(esp + 0x18u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b6128u); CallRet r = e.call(0x442190u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    goto L_6b6151;
L_6b612a:;
    { e.retslot(esp - 4, 0x6b612fu); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b6151;
    ecx = esp + 0x24u;
    { e.retslot(esp - 4, 0x6b613cu); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    ecx = esp + 0xf4u;
L_6b6143:;
    eax = esp + 0x14u;
    e.swf(esp + 0x14u, st32(s0));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b6151u); CallRet r = e.call(0x45afd0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_6b6151:;
    ecx = esp + 0x104u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x28u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x50u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b6167u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    eax = esp + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b6175u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_6b5f22; }
    ecx = ecx;
L_6b6180:;
    edi = e.sr32(esp + 0x78u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b621d;
    eax = e.sr32(esp + 0x7cu);
    eax = (u32)(eax - edi);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b621d;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    esi = esp;
    edi = edi + ebp * 8;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
    e.sw32(esp + 0x20u, esp);
    e.w32(esi, 0x0u);
    e.w32(esi + 0x4u, 0x0u);
    if (zf) goto L_6b61e2;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b61cau); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b61e2;
    eax = e.r32(esi);
    ecx = e.r32(edi + 0x4u);
    edx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x6b61dfu); CallRet r = e.call(0xbf7680u, ecx, A, 6, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b61e2:;
    esp = (u32)(esp - 0x14u);
    eax = esp + 0x68u;
    ecx = esp;
    e.sw32(esp + 0x3cu, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x144u, 0x1cu);
    esi = esp + 0x80u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b6204u); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    edx = (edx & 0xFFFFFF00u) | (u8)((u8)ebx);
    ecx = esi;
    e.sw8(esp + 0x140u, 0x18u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x6b6215u); CallRet r = e.call(0x6b3fd0u, ecx, A, 8, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_MissionSave_EncodeTableByStringKey
    ebp = (u32)(ebp + 0x1u);
    e.tick(); goto L_6b6180;
L_6b621d:;
    esi = 0u;
L_6b6220:;
    ecx = e.sr32(esp + 0xb8u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b6267;
    eax = e.sr32(esp + 0xbcu);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b6267;
    edi = e.r32(ecx + esi * 4);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x14u);
    edx = esp + 0x64u;
    ecx = esp;
    e.sw32(esp + 0x38u, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ebp = esp + 0x7cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b6259u); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    edx = edi;
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0x6b6262u); CallRet r = e.call(0x6b3130u, ecx, A, 7, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 28; }   // BSP_MissionSave_EncodeTableByIntKey
    esi = (u32)(esi + 0x1u);
    e.tick(); goto L_6b6220;
L_6b6267:;
    esi = 0u;
L_6b6270:;
    ecx = e.sr32(esp + 0xe8u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b62cb;
    eax = e.sr32(esp + 0xecu);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b62cb;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    if (cf) goto L_6b629f;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b6298u); CallRet r = e.call(0xbf6713u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    ecx = e.sr32(esp + 0xecu);
L_6b629f:;
    s0 = ld(e.rf(ecx + esi * 4));
    esp = (u32)(esp - 0x18u);
    eax = esp + 0x64u;
    e.swf(esp + 0x14u, st32(s0));
    ecx = esp;
    e.sw32(esp + 0x38u, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edi = esp + 0x7cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b62bdu); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    edx = (edx & 0xFFFFFF00u) | (u8)((u8)ebx);
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0x6b62c6u); CallRet r = e.call(0x6b4cb0u, ecx, A, 7, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 28; }   // BSP_MissionSave_EncodeTableByNumberKey
    esi = (u32)(esi + 0x1u);
    e.tick(); goto L_6b6270;
L_6b62cb:;
    ebp = 0u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1du);
L_6b62d0:;
    ecx = e.sr32(esp + 0x68u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b6355;
    eax = e.sr32(esp + 0x6cu);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b6355;
    esp = (u32)(esp - 0x8u);
    esi = esp;
    edi = ecx + ebp * 8;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, esp);
    e.w32(esi, 0x0u);
    e.w32(esi + 0x4u, 0x0u);
    if (zf) goto L_6b6326;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b630eu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b6326;
    eax = e.r32(esi);
    ecx = e.r32(edi + 0x4u);
    edx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x6b6323u); CallRet r = e.call(0xbf7680u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b6326:;
    esp = (u32)(esp - 0x14u);
    eax = esp + 0x64u;
    ecx = esp;
    e.sw32(esp + 0x30u, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x140u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b6340u); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    e.sw8(esp + 0x13cu, 0x18u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0x6b634du); CallRet r = e.call(0x6aebf0u, ecx, A, 7, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 28; }   // BSP_MissionSave_EncodeEntityRefByStringKey
    ebp = (u32)(ebp + 0x1u);
    e.tick(); goto L_6b62d0;
L_6b6355:;
    esi = 0u;
    goto L_6b6360;
L_6b6360:;
    ecx = e.sr32(esp + 0xa8u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b639d;
    eax = e.sr32(esp + 0xacu);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b639d;
    edi = e.r32(ecx + esi * 4);
    esp = (u32)(esp - 0x14u);
    edx = esp + 0x5cu;
    ecx = esp;
    e.sw32(esp + 0x30u, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    if (ecx == esp + 4) {
        const u32 source_object = e.sr32(esp);
    ecx = edi;
        CallRet inplace = e.call_inplace(source_object, esp + 4, 0x6b6391u, 0x6b6398u, 0x6aedc0u, ecx, 0u); eax = inplace.eax; edx = inplace.edx;
        esp += 24;
    } else {
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b6391u); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x6b6398u); CallRet r = e.call(0x6aedc0u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }
    }   // BSP_MissionSave_EncodeEntityRefByIntKey
    esi = (u32)(esi + 0x1u);
    e.tick(); goto L_6b6360;
L_6b639d:;
    esi = 0u;
L_6b63a0:;
    ecx = e.sr32(esp + 0xc8u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b63df;
    eax = e.sr32(esp + 0xccu);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b63df;
    s0 = ld(e.rf(ecx + esi * 4));
    esp = (u32)(esp - 0x18u);
    eax = esp + 0x60u;
    e.swf(esp + 0x14u, st32(s0));
    ecx = esp;
    e.sw32(esp + 0x34u, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b63d5u); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x6b63dau); CallRet r = e.call(0x6aef70u, ecx, A, 6, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_MissionSave_EncodeEntityRefByNumberKey
    esi = (u32)(esi + 0x1u);
    e.tick(); goto L_6b63a0;
L_6b63df:;
    ebp = 0u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1eu);
L_6b63e3:;
    ecx = e.sr32(esp + 0x88u);
    edi = 0u;
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b6474;
    eax = e.sr32(esp + 0x8cu);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b6474;
    esp = (u32)(esp - 0x8u);
    esi = esp;
    edi = ecx + ebp * 8;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, esp);
    e.w32(esi, 0x0u);
    e.w32(esi + 0x4u, 0x0u);
    if (zf) goto L_6b6445;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b642du); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b6445;
    eax = e.r32(esi);
    ecx = e.r32(edi + 0x4u);
    edx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x6b6442u); CallRet r = e.call(0xbf7680u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b6445:;
    esp = (u32)(esp - 0x14u);
    eax = esp + 0x64u;
    ecx = esp;
    e.sw32(esp + 0x30u, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x140u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b645fu); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    e.sw8(esp + 0x13cu, 0x18u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0x6b646cu); CallRet r = e.call(0x6b2d30u, ecx, A, 7, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 28; }   // BSP_MissionSave_EncodeFunctionRefByStringKey
    ebp = (u32)(ebp + 0x1u);
    e.tick(); goto L_6b63e3;
L_6b6474:;
    esi = 0u;
    goto L_6b6480;
L_6b6480:;
    ecx = e.sr32(esp + 0xd8u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b64bf;
    eax = e.sr32(esp + 0xdcu);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b64bf;
    edi = e.r32(ecx + esi * 4);
    esp = (u32)(esp - 0x14u);
    edx = esp + 0x5cu;
    ecx = esp;
    e.sw32(esp + 0x30u, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    if (ecx == esp + 4) {
        const u32 source_object = e.sr32(esp);
    ecx = edi;
        CallRet inplace = e.call_inplace(source_object, esp + 4, 0x6b64b1u, 0x6b64b8u, 0x6b2e90u, ecx, 0u); eax = inplace.eax; edx = inplace.edx;
        esp += 24;
    } else {
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b64b1u); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x6b64b8u); CallRet r = e.call(0x6b2e90u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }
    }   // BSP_MissionSave_EncodeFunctionRefByIntKey
    esi = (u32)(esi + 0x1u);
    edi = 0u;
    e.tick(); goto L_6b6480;
L_6b64bf:;
    esi = 0u;
L_6b64c1:;
    ecx = e.sr32(esp + 0xf8u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b6509;
    eax = e.sr32(esp + 0xfcu);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b6500;
    s0 = ld(e.rf(ecx + esi * 4));
    esp = (u32)(esp - 0x18u);
    eax = esp + 0x60u;
    e.swf(esp + 0x14u, st32(s0));
    ecx = esp;
    e.sw32(esp + 0x34u, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b64f6u); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x6b64fbu); CallRet r = e.call(0x6b2fc0u, ecx, A, 6, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_MissionSave_EncodeFunctionRefByNumberKey
    esi = (u32)(esi + 0x1u);
    e.tick(); goto L_6b64c1;
L_6b6500:;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b6506u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b6509:;
    eax = e.sr32(esp + 0xc8u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xf8u, edi);
    e.sw32(esp + 0xfcu, edi);
    e.sw32(esp + 0x100u, edi);
    if (zf) goto L_6b6532;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b652fu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b6532:;
    eax = e.sr32(esp + 0xe8u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xc8u, edi);
    e.sw32(esp + 0xccu, edi);
    e.sw32(esp + 0xd0u, edi);
    if (zf) goto L_6b655b;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b6558u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b655b:;
    eax = e.sr32(esp + 0xd8u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xe8u, edi);
    e.sw32(esp + 0xecu, edi);
    e.sw32(esp + 0xf0u, edi);
    if (zf) goto L_6b6584;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b6581u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b6584:;
    eax = e.sr32(esp + 0xa8u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xd8u, edi);
    e.sw32(esp + 0xdcu, edi);
    e.sw32(esp + 0xe0u, edi);
    if (zf) goto L_6b65ad;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b65aau); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b65ad:;
    eax = e.sr32(esp + 0xb8u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xa8u, edi);
    e.sw32(esp + 0xacu, edi);
    e.sw32(esp + 0xb0u, edi);
    if (zf) goto L_6b65d6;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b65d3u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6b65d6:;
    esi = e.sr32(esp + 0x88u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xb8u, edi);
    e.sw32(esp + 0xbcu, edi);
    e.sw32(esp + 0xc0u, edi);
    e.sw8(esp + 0x120u, 0x11u);
    if (zf) goto L_6b6645;
    eax = e.sr32(esp + 0x8cu);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = eax;
    if (zf) goto L_6b663a;
    goto L_6b6610;
L_6b6610:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b662c;
    ecx = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b6625u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b662cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b662c:;
    esi = (u32)(esi + 0x8u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6b6610; }
    esi = e.sr32(esp + 0x88u);
L_6b663a:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b6640u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    edi = 0u;
L_6b6645:;
    esi = e.sr32(esp + 0x68u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x88u, edi);
    e.sw32(esp + 0x8cu, edi);
    e.sw32(esp + 0x90u, edi);
    e.sw8(esp + 0x120u, 0x10u);
    if (zf) goto L_6b66a6;
    eax = e.sr32(esp + 0x6cu);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = eax;
    if (zf) goto L_6b669b;
L_6b6674:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b6690;
    ecx = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b6689u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b6690u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b6690:;
    esi = (u32)(esi + 0x8u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6b6674; }
    esi = e.sr32(esp + 0x68u);
L_6b669b:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b66a1u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    edi = 0u;
L_6b66a6:;
    esi = e.sr32(esp + 0x78u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x68u, edi);
    e.sw32(esp + 0x6cu, edi);
    e.sw32(esp + 0x70u, edi);
    e.sw8(esp + 0x120u, 0xfu);
    if (zf) goto L_6b6702;
    eax = e.sr32(esp + 0x7cu);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = eax;
    if (zf) goto L_6b66f7;
L_6b66d0:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b66ec;
    ecx = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b66e5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b66ecu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b66ec:;
    esi = (u32)(esi + 0x8u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6b66d0; }
    esi = e.sr32(esp + 0x78u);
L_6b66f7:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b66fdu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    edi = 0u;
L_6b6702:;
    ecx = esp + 0x104u;
    e.sw32(esp + 0x78u, edi);
    e.sw32(esp + 0x7cu, edi);
    e.sw32(esp + 0x80u, edi);
    e.sw8(esp + 0x120u, 0xeu);
    { e.retslot(esp - 4, 0x6b6725u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x24u;
    e.sw8(esp + 0x120u, 0xdu);
    { e.retslot(esp - 4, 0x6b6736u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = e.sr32(esp + 0x60u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x120u, 0x1u);
    if (zf) goto L_6b6875;
    ecx = e.sr32(esp + 0x5cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b675au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b6761u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    goto L_6b6875;
L_6b6766:;
    { u32 V = 0xcf82f0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x108u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x50u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b677cu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x120u, 0x1fu);
    { e.retslot(esp - 4, 0x6b678bu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x44u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b6795u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0xcf8298u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    e.sw8(esp + 0x124u, 0x20u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b67aeu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    edx = esp + 0x40u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa0u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x21u);
    ecx = eax;
    e.sw8(esp + 0x128u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b67cbu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x130u;
    e.sw8(esp + 0x128u, 0x22u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b67e1u); CallRet r = e.call(0xb67630u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetString
    eax = e.sr32(esp + 0xa0u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x120u, (u8)ebx);
    if (zf) goto L_6b680d;
    ecx = e.sr32(esp + 0x9cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b6806u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b680du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b680d:;
    ecx = e.sr32(esp + 0x98u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x120u, 0x20u);
    if (zf) goto L_6b683a;
    eax = e.sr32(esp + 0x94u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b6833u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b683au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b683a:;
    ecx = e.sr32(esp + 0x44u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x120u, 0x1fu);
    if (zf) goto L_6b6861;
    eax = e.sr32(esp + 0x40u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b685au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b6861u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b6861:;
    ecx = esp + 0x104u;
    e.sw8(esp + 0x120u, 0x1u);
    { e.retslot(esp - 4, 0x6b6875u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_6b6875:;
    ecx = esp + 0x48u;
    e.sw8(esp + 0x120u, 0x0u);
    { e.retslot(esp - 4, 0x6b6886u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x128u;
    e.sw32(esp + 0x120u, 0xffffffffu);
    { e.retslot(esp - 4, 0x6b689du); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x118u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x114u);
    e.ret_esp(esp + 32u); return CallRet{eax, 0.0, edx};
}

// 0x6b68c0 BSP_MissionSave_EncodeLuaState: 1061 lenh exe, ret 0x0
template <int PC, class E> CallRet l_6b68c0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc80da5u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0xccu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    e.sw32(esp + 0x10u, ebx);
    ecx = e.r32(0xe188a8u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x88u;
    ecx = (u32)(ecx + 0x1a0cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b6904u); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf82f0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x90u;
    e.sw32(esp + 0xecu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b6921u); CallRet r = e.call(0xb66790u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetCString
    ecx = esp + 0x74u;
    { e.retslot(esp - 4, 0x6b692au); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x9cu;
    e.sw8(esp + 0xe4u, 0x1u);
    { e.retslot(esp - 4, 0x6b693eu); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    e.sw32(esp + 0x48u, ebx);
    e.sw32(esp + 0x4cu, ebx);
    e.sw32(esp + 0x50u, ebx);
    ecx = esp + 0x9cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x78u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x90u;
    e.sw8(esp + 0xecu, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b696bu); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    eax = esp + 0x74u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x8cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b697cu); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6b6a48;
L_6b6984:;
    ecx = esp + 0x9cu;
    { e.retslot(esp - 4, 0x6b6990u); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b6a16;
    ecx = esp + 0x74u;
    { e.retslot(esp - 4, 0x6b69a1u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebp = eax;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    edx = eax + 0x1u;
    edi = edi;
L_6b69b0:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6b69b0; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b69c7u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x1cu);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x18u);
    if (zf) goto L_6b69e1;
    ecx = edi + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b69deu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b69e1:;
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    e.sw8(esp + 0xe8u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b69f7u); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xe4u, 0x3u);
    if (zf) goto L_6b6a16;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b6a0fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b6a16u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b6a16:;
    eax = esp + 0x9cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x78u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x90u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b6a2fu); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    edx = esp + 0x74u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x8cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b6a40u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_6b6984; }
L_6b6a48:;
    esi = 0u;
    e.sw32(esp + 0x20u, esi);
L_6b6a4e:;
    ecx = e.sr32(esp + 0x48u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x28u);
    if (zf) goto L_6b6e0c;
    eax = e.sr32(esp + 0x4cu);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b6e0c;
    esi = ecx + esi * 8;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.sw32(esp + 0x6cu, esi);
    e.sw32(esp + 0x34u, ebx);
    e.sw32(esp + 0x38u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b6a8bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x30u);
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b6aa9;
    eax = e.sr32(esp + 0x2cu);
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce7494u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b6aa6u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b6aa9:;
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) | 0x1u));
    { u32 A = e.r32(esi), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xe4u, 0x5u);
    if (!zf) goto L_6b6ac4;
    eax = e.sr32(esp + 0x2cu);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    goto L_6b6ad7;
L_6b6ac4:;
    { u32 A = e.sr32(esp + 0x2cu), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b6adf;
    ecx = e.r32(esi + 0x4u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b6ad4u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
L_6b6ad7:;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b6bb1;
L_6b6adf:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x44u;
    e.sw32(esp + 0x44u, ebx);
    e.sw32(esp + 0x48u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b6af4u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.sr32(esp + 0x40u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b6b14;
    edx = e.sr32(esp + 0x3cu);
    eax = e.sr32(esp + 0x40u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce74a0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b6b11u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b6b14:;
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) | 0x2u));
    { u32 A = e.r32(esi), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xe4u, 0x6u);
    if (!zf) goto L_6b6b32;
    eax = e.sr32(esp + 0x3cu);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    goto L_6b6b49;
L_6b6b32:;
    { u32 A = e.sr32(esp + 0x3cu), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b6b4d;
    ecx = e.sr32(esp + 0x40u);
    edx = e.r32(esi + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b6b46u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
L_6b6b49:;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b6bb1;
L_6b6b4d:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x2cu, ebx);
    e.sw32(esp + 0x30u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b6b62u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x28u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b6b80;
    eax = e.sr32(esp + 0x24u);
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf82f4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b6b7du); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b6b80:;
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) | 0x4u));
    { u32 A = e.r32(esi), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6b6b93;
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    goto L_6b6ba6;
L_6b6b93:;
    { u32 A = e.sr32(esp + 0x24u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b6baa;
    ecx = e.r32(esi + 0x4u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b6ba3u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
L_6b6ba6:;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b6bb1;
L_6b6baa:;
    e.sw8(esp + 0x13u, 0x1u);
    goto L_6b6bb6;
L_6b6bb1:;
    e.sw8(esp + 0x13u, 0x0u);
L_6b6bb6:;
    { u8 A = e.sr8(esp + 0x14u), B = (u8)(0x4u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b6bdd;
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) & 0xfffffffbu));
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b6bdd;
    eax = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b6bd6u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b6bddu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b6bdd:;
    { u8 A = e.sr8(esp + 0x14u), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xe4u, 0x5u);
    if (zf) goto L_6b6c15;
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) & 0xfffffffdu));
    { u32 A = e.sr32(esp + 0x40u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b6c15;
    eax = e.sr32(esp + 0x3cu);
    edx = e.sr32(esp + 0x40u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b6c0eu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b6c15u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b6c15:;
    { u8 A = e.sr8(esp + 0x14u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xe4u, 0x3u);
    if (zf) goto L_6b6c47;
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) & 0xfffffffeu));
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b6c47;
    eax = e.sr32(esp + 0x2cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b6c40u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b6c47u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b6c47:;
    { u8 A = e.sr8(esp + 0x13u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b6dfc;
    e.sw8(esp + 0x13u, 0x1u);
    ebx = 0xe08df0u;
L_6b6c60:;
    eax = 0u;
    { u32 A = ebx, B = (u32)(0xe08dfcu); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_6b6d16;
    edi = e.r32(ebx);
    e.sw32(esp + 0x34u, eax);
    e.sw32(esp + 0x38u, eax);
    eax = edi;
    edx = eax + 0x1u;
    ecx = ecx;
L_6b6c80:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6b6c80; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b6c97u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x38u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x34u);
    if (zf) goto L_6b6cb1;
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b6caeu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b6cb1:;
    eax = e.sr32(esp + 0x64u);
    { u32 A = e.r32(eax), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6b6cc2;
    eax = ebp;
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    goto L_6b6cd8;
L_6b6cc2:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6b6ccb;
    eax = ebp + 0x1u;
    goto L_6b6cd8;
L_6b6ccb:;
    ecx = e.r32(eax + 0x4u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b6cd5u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
L_6b6cd8:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edx = (edx & 0xFFFFFF00u) | (u8)((!zf) ? 1 : 0);
    e.sw8(esp + 0x13u, (u8)(e.sr8(esp + 0x13u) & (u8)edx));
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b6cf8;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b6cf1u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b6cf8u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b6cf8:;
    ebx = (u32)(ebx + 0x4u);
    { u8 A = e.sr8(esp + 0x13u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6b6c60; }
    e.sw32(esp + 0x20u, (u32)(e.sr32(esp + 0x20u) + 0x1u));
    esi = e.sr32(esp + 0x20u);
    ebx = 0u;
    e.tick(); goto L_6b6a4e;
L_6b6d16:;
    { u8 A = e.sr8(esp + 0x13u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b6dfc;
    esi = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b6d37u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b6d55;
    eax = e.sr32(esp + 0x18u);
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b6d52u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b6d55:;
    ebp = e.sr32(esp + 0x64u);
    esp = (u32)(esp - 0x8u);
    esi = esp;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xecu, 0x7u);
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
    e.sw32(esp + 0x70u, esp);
    e.w32(esi, 0x0u);
    e.w32(esi + 0x4u, 0x0u);
    if (zf) goto L_6b6da3;
    eax = e.sr32(ebp);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b6d8au); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.sr32(ebp), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b6da3;
    eax = e.r32(esi);
    ecx = e.sr32(ebp + 0x4u);
    edx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x6b6da0u); CallRet r = e.call(0xbf7680u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b6da3:;
    esp = (u32)(esp - 0x14u);
    eax = esp + 0xa4u;
    ecx = esp;
    e.sw32(esp + 0x80u, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x104u, 0x8u);
    esi = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b6dc8u); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    edx = (edx & 0xFFFFFF00u) | (u8)((u8)ebx);
    ecx = esi;
    e.sw8(esp + 0x100u, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0x6b6dd9u); CallRet r = e.call(0x6b1870u, ecx, A, 7, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 28; }   // BSP_MissionSave_NameTablesByStringKey
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xe4u, 0x3u);
    if (zf) goto L_6b6dfc;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b6df5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b6dfcu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b6dfc:;
    e.sw32(esp + 0x20u, (u32)(e.sr32(esp + 0x20u) + 0x1u));
    esi = e.sr32(esp + 0x20u);
    ebx = 0u;
    e.tick(); goto L_6b6a4e;
L_6b6e0c:;
    e.sw32(esp + 0x58u, ebx);
    e.sw32(esp + 0x5cu, ebx);
    e.sw32(esp + 0x60u, ebx);
    { u32 V = 0xce7494u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xb4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x90u;
    e.sw8(esp + 0xecu, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b6e39u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    eax = esp + 0x9cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x78u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb8u;
    e.sw8(esp + 0xecu, 0xau);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b6e5au); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    edx = esp + 0x74u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb4u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b6e6bu); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6b6f28;
L_6b6e73:;
    ecx = esp + 0x74u;
    { e.retslot(esp - 4, 0x6b6e7cu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebp = eax;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    edx = eax + 0x1u;
L_6b6e90:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6b6e90; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b6ea7u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x1cu);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x18u);
    if (zf) goto L_6b6ec1;
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b6ebeu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b6ec1:;
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    e.sw8(esp + 0xe8u, 0xbu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b6ed7u); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xe4u, 0xau);
    if (zf) goto L_6b6ef6;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b6eefu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b6ef6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b6ef6:;
    edx = esp + 0x9cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x78u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb8u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b6f0fu); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    ecx = esp + 0x74u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb4u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b6f20u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_6b6e73; }
L_6b6f28:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = 0u;
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.sw32(esp + 0x34u, esi);
    e.sw32(esp + 0x38u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b6f3fu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x30u);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x2cu);
    if (zf) goto L_6b6f5d;
    edx = ebx + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce7494u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b6f5au); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b6f5d:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebp = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0xecu, 0xcu);
    e.sw32(esp + 0x20u, ebp);
    e.sw32(esp + 0x24u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b6f7cu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x1cu);
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_6b6f9a;
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf100cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b6f97u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b6f9a:;
    eax = 0u;
    e.sw32(esp + 0x34u, eax);
    e.sw32(esp + 0x38u, eax);
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x40u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    e.sw8(esp + 0xecu, 0xeu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b6fbfu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x70u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0xecu, 0xfu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b6fd8u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = e.sr32(esp + 0x40u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xe4u, 0x11u);
    if (zf) goto L_6b6fff;
    eax = e.sr32(esp + 0x3cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b6ff8u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b6fffu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b6fff:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xe4u, 0x13u);
    if (zf) goto L_6b701e;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b7017u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b701eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b701e:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xe4u, 0x14u);
    if (zf) goto L_6b703d;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b7036u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b703du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b703d:;
    eax = e.sr32(esp + 0x70u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6b704a;
    eax = 0xe198fcu;
L_6b704a:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf82f0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb8u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b705cu); CallRet r = e.call(0xb66790u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetCString
    ebx = 0u;
    edi = 0u;
L_6b7060:;
    ecx = e.sr32(esp + 0x58u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edx = e.sr32(esp + 0x5cu);
    if (zf) goto L_6b71e7;
    eax = edx;
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b71e7;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, ebx);
    e.sw32(esp + 0x24u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b7094u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b70b2;
    eax = e.sr32(esp + 0x18u);
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf100cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b70afu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b70b2:;
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x30u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    e.sw8(esp + 0xecu, 0x15u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b70cdu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    esi = eax;
    eax = e.sr32(esp + 0x58u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xe4u, 0x16u);
    if (zf) goto L_6b70ec;
    ecx = e.sr32(esp + 0x5cu);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 3); ecx = R; }
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6b70f5;
L_6b70ec:;
    { e.retslot(esp - 4, 0x6b70f1u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x58u);
L_6b70f5:;
    eax = eax + edi * 8;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x38u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b7105u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    esi = eax;
    eax = e.sr32(esp + 0x58u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xe4u, 0x17u);
    if (zf) goto L_6b7124;
    ecx = e.sr32(esp + 0x5cu);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 3); ecx = R; }
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6b712d;
L_6b7124:;
    { e.retslot(esp - 4, 0x6b7129u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x58u);
L_6b712d:;
    eax = eax + edi * 8;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xc8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb8u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b7145u); CallRet r = e.call(0xb68100u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByNativeString_00b68100
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf82f0u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0xecu, 0x18u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b715au); CallRet r = e.call(0xb67630u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetString
    ecx = esp + 0xc4u;
    e.sw8(esp + 0xe4u, 0x17u);
    { e.retslot(esp - 4, 0x6b716eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = e.sr32(esp + 0x38u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xe4u, 0x16u);
    if (zf) goto L_6b7195;
    ecx = e.sr32(esp + 0x34u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b718eu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b7195u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b7195:;
    ecx = e.sr32(esp + 0x30u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xe4u, 0x15u);
    if (zf) goto L_6b71bc;
    eax = e.sr32(esp + 0x2cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b71b5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b71bcu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b71bc:;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xe4u, 0x14u);
    if (zf) goto L_6b71df;
    edx = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b71d8u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b71dfu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b71df:;
    edi = (u32)(edi + 0x1u);
    e.tick(); goto L_6b7060;
L_6b71e7:;
    ebp = 0u;
L_6b71f0:;
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b7297;
    edx = (u32)(edx - ecx);
    eax = edx;
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b7297;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    esi = esp;
    edi = ecx + ebp * 8;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
    e.sw32(esp + 0x74u, esp);
    e.w32(esi, 0x0u);
    e.w32(esi + 0x4u, 0x0u);
    if (zf) goto L_6b724c;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b7234u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b724c;
    eax = e.r32(esi);
    ecx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x6b7249u); CallRet r = e.call(0xbf7680u, ecx, A, 6, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b724c:;
    esp = (u32)(esp - 0x14u);
    edx = esp + 0xd0u;
    ecx = esp;
    e.sw32(esp + 0x84u, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x108u, 0x19u);
    esi = esp + 0x90u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b7274u); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    edx = (edx & 0xFFFFFF00u) | (u8)((u8)ebx);
    ecx = esi;
    e.sw8(esp + 0x104u, 0x14u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x6b7285u); CallRet r = e.call(0x6b3fd0u, ecx, A, 8, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_MissionSave_EncodeTableByStringKey
    edx = e.sr32(esp + 0x5cu);
    ecx = e.sr32(esp + 0x58u);
    ebp = (u32)(ebp + 0x1u);
    ebx = 0u;
    e.tick(); goto L_6b71f0;
L_6b7297:;
    ebx = 0xe08df0u;
L_6b72a0:;
    eax = e.r32(ebx);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xc8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x90u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b72b7u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0xe4u, 0x1au);
    { e.retslot(esp - 4, 0x6b72c6u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0xc4u;
    e.sw8(esp + 0x13u, (zf) ? 1 : 0);
    e.sw8(esp + 0xe4u, 0x14u);
    { e.retslot(esp - 4, 0x6b72e1u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = e.sr8(esp + 0x13u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b7377;
    edi = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, edi);
    e.sw32(esp + 0x24u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b7302u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x1cu);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b7320;
    edx = e.sr32(esp + 0x18u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b731du); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b7320:;
    edi = e.r32(ebx);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x14u);
    eax = esp + 0xa4u;
    ecx = esp;
    e.sw32(esp + 0x84u, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x104u, 0x1bu);
    ebp = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b734bu); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    edx = edi;
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0x6b7354u); CallRet r = e.call(0x6b5bf0u, ecx, A, 7, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 28; }   // BSP_MissionSave_EncodeTableByCStringKey
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xe4u, 0x14u);
    if (zf) goto L_6b7377;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b7370u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b7377u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b7377:;
    ebx = (u32)(ebx + 0x4u);
    { u32 A = ebx, B = (u32)(0xe08dfcu); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_6b72a0; }
    ecx = e.sr32(esp + 0x48u);
    ebp = e.sr32(esp + 0x28u);
    edi = 0u;
    ebx = 0u;
    e.sw32(esp + 0x20u, ebx);
L_6b7396:;
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b75cb;
    eax = e.sr32(esp + 0x4cu);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6b75cb;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    e.sw32(esp + 0x3cu, edi);
    e.sw32(esp + 0x40u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b73c6u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x38u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x34u);
    if (zf) goto L_6b73e4;
    ecx = edi + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce74a0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b73e1u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b73e4:;
    ecx = e.sr32(esp + 0x48u);
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) | 0x8u));
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xe4u, 0x1cu);
    if (zf) goto L_6b7406;
    eax = e.sr32(esp + 0x4cu);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6b740f;
L_6b7406:;
    { e.retslot(esp - 4, 0x6b740bu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    ecx = e.sr32(esp + 0x48u);
L_6b740f:;
    { u32 A = e.r32(ecx + ebx * 8), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6b741d;
    eax = edi;
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    goto L_6b7433;
L_6b741d:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b743b;
    edx = e.r32(ecx + ebx * 8 + 0x4u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b742cu); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    ecx = e.sr32(esp + 0x50u);
    esp = (u32)(esp + 0x8u);
L_6b7433:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b74c4;
L_6b743b:;
    eax = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x2cu, eax);
    e.sw32(esp + 0x30u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b7452u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x28u);
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b7470;
    eax = e.sr32(esp + 0x24u);
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf82f4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b746du); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6b7470:;
    ecx = e.sr32(esp + 0x48u);
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) | 0x10u));
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b748a;
    eax = e.sr32(esp + 0x4cu);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6b7493;
L_6b748a:;
    { e.retslot(esp - 4, 0x6b748fu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    ecx = e.sr32(esp + 0x48u);
L_6b7493:;
    { u32 A = e.r32(ecx + ebx * 8), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6b74a3;
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    goto L_6b74bc;
L_6b74a3:;
    { u32 A = e.sr32(esp + 0x24u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6b74c0;
    ecx = e.r32(ecx + ebx * 8 + 0x4u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b74b5u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    ecx = e.sr32(esp + 0x50u);
    esp = (u32)(esp + 0x8u);
L_6b74bc:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b74c4;
L_6b74c0:;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
    goto L_6b74c6;
L_6b74c4:;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0u);
L_6b74c6:;
    { u8 A = e.sr8(esp + 0x14u), B = (u8)(0x10u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b74f1;
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) & 0xffffffefu));
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b74f1;
    eax = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b74e6u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b74edu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    ecx = e.sr32(esp + 0x48u);
L_6b74f1:;
    { u8 A = e.sr8(esp + 0x14u), B = (u8)(0x8u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xe4u, 0x14u);
    if (zf) goto L_6b7523;
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) & 0xfffffff7u));
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b7523;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b7518u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b751fu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    ecx = e.sr32(esp + 0x48u);
L_6b7523:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b75bb;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b753e;
    eax = e.sr32(esp + 0x4cu);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = e.sr32(esp + 0x20u), B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6b7547;
L_6b753e:;
    { e.retslot(esp - 4, 0x6b7543u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    ecx = e.sr32(esp + 0x48u);
L_6b7547:;
    edx = e.sr32(esp + 0x20u);
    ecx = ecx + edx * 8;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xc8u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x90u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6b7563u); CallRet r = e.call(0xb68100u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByNativeString_00b68100
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa0u;
    e.sw8(esp + 0xe8u, 0x1du);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b7578u); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0xc4u;
    e.sw8(esp + 0xe4u, 0x14u);
    { e.retslot(esp - 4, 0x6b758cu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x9cu;
    { e.retslot(esp - 4, 0x6b7598u); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b75b7;
    esp = (u32)(esp - 0x14u);
    edx = esp + 0xb0u;
    ecx = esp;
    e.sw32(esp + 0x7cu, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    if (ecx == esp + 4) {
        const u32 source_object = e.sr32(esp);
        CallRet inplace = e.call_inplace(source_object, esp + 4, 0x6b75b2u, 0x6b75b7u, 0x6b1190u, ecx, 0u); eax = inplace.eax; edx = inplace.edx;
        esp += 24;
    } else {
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b75b2u); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x6b75b7u); CallRet r = e.call(0x6b1190u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }
    }   // BSP_MissionSave_StripTableNames
L_6b75b7:;
    ecx = e.sr32(esp + 0x48u);
L_6b75bb:;
    e.sw32(esp + 0x20u, (u32)(e.sr32(esp + 0x20u) + 0x1u));
    ebx = e.sr32(esp + 0x20u);
    edi = 0u;
    e.tick(); goto L_6b7396;
L_6b75cb:;
    ecx = e.sr32(esp + 0x70u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xe4u, 0xau);
    if (zf) goto L_6b75f2;
    eax = e.sr32(esp + 0x6cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b75ebu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b75f2u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b75f2:;
    ecx = esp + 0xb0u;
    e.sw8(esp + 0xe4u, 0x9u);
    { e.retslot(esp - 4, 0x6b7606u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    esi = e.sr32(esp + 0x58u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xe4u, 0x3u);
    if (zf) goto L_6b7652;
    eax = e.sr32(esp + 0x5cu);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = eax;
    if (zf) goto L_6b7647;
L_6b7620:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b763c;
    ecx = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b7635u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b763cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b763c:;
    esi = (u32)(esi + 0x8u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6b7620; }
    esi = e.sr32(esp + 0x58u);
L_6b7647:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b764du); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    edi = 0u;
L_6b7652:;
    esi = e.sr32(esp + 0x48u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x58u, edi);
    e.sw32(esp + 0x5cu, edi);
    e.sw32(esp + 0x60u, edi);
    e.sw8(esp + 0xe4u, 0x2u);
    if (zf) goto L_6b76aa;
    eax = e.sr32(esp + 0x4cu);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = eax;
    if (zf) goto L_6b769f;
L_6b7678:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6b7694;
    ecx = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b768du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6b7694u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_6b7694:;
    esi = (u32)(esi + 0x8u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6b7678; }
    esi = e.sr32(esp + 0x48u);
L_6b769f:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b76a5u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    edi = 0u;
L_6b76aa:;
    ecx = esp + 0x9cu;
    e.sw32(esp + 0x48u, edi);
    e.sw32(esp + 0x4cu, edi);
    e.sw32(esp + 0x50u, edi);
    e.sw8(esp + 0xe4u, 0x1u);
    { e.retslot(esp - 4, 0x6b76cau); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x74u;
    e.sw8(esp + 0xe4u, 0x0u);
    { e.retslot(esp - 4, 0x6b76dbu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x88u;
    e.sw32(esp + 0xe4u, 0xffffffffu);
    { e.retslot(esp - 4, 0x6b76f2u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0xdcu);
    edi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x6b8000 BSP_LuaStack_ToBoolean: 6 lenh exe, ret 0x4
template <int PC, class E> CallRet l_6b8000(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    edx = e.sr32(esp + 0x4u);
    ecx = e.r32(ecx + 0x4u);
    { e.retslot(esp - 4, 0x6b800cu); CallRet r = e.call(0xa677e0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)((!zf) ? 1 : 0);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x6b8120 BSP_LuaMachine_PushString: 4 lenh exe, ret 0x4
template <int PC, class E> CallRet l_6b8120(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    edx = e.sr32(esp + 0x4u);
    ecx = e.r32(ecx + 0x4u);
    { e.retslot(esp - 4, 0x6b812cu); CallRet r = e.call(0xa67a50u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x6b8470 BSP_LuaMachine_GetTable: 4 lenh exe, ret 0x4
template <int PC, class E> CallRet l_6b8470(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    edx = e.sr32(esp + 0x4u);
    ecx = e.r32(ecx + 0x4u);
    { e.retslot(esp - 4, 0x6b847cu); CallRet r = e.call(0xa67c20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x6b8740 BSP_LuaMachine_Construct: 37 lenh exe, ret 0x0
template <int PC, class E> CallRet l_6b8740(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.w32(esi, 0xcf8394u);
    { e.retslot(esp - 4, 0x6b874fu); CallRet r = e.call(0xa6a260u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    edx = 0x6b8720u;
    ecx = eax;
    e.w32(esi + 0x4u, eax);
    { e.retslot(esp - 4, 0x6b875eu); CallRet r = e.call(0xa67390u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // 
    ecx = e.r32(esi + 0x4u);
    { u32 V = 0x64u; esp -= 4; e.sw32(esp, V); }
    edx = 0x6u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b876du); CallRet r = e.call(0xa68280u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // lua_gc
    edx = e.r32(0xcf8354u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = 0xcf8350u;
    if (zf) goto L_6b87ad;
L_6b8780:;
    ecx = e.r32(esi + 0x4u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b878au); CallRet r = e.call(0xa67b20u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = e.r32(edi);
    ecx = e.r32(esi + 0x4u);
    { e.retslot(esp - 4, 0x6b8794u); CallRet r = e.call(0xa67a50u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(esi + 0x4u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    edx = 0x1u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6b87a3u); CallRet r = e.call(0xa68090u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = e.r32(edi + 0xcu);
    edi = (u32)(edi + 0x8u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6b8780; }
L_6b87ad:;
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    e.w8(esi + 0x8u, 0x1u);
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x6c19d0 BSP_AirOpsBlock_DeclareLuaProperties: 777 lenh exe, ret 0x4
template <int PC, class E> CallRet l_6c19d0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = 0xc81178u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x20u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x3cu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    { u32 A = e.r32(edi + 0x18u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6c1aa0;
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xcf87b4u);
    eax = e.r32(esi);
    edx = e.r32(eax + 0x4u);
    ecx = esi;
    e.sw32(esp + 0x48u, esp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6c1a1bu); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    eax = e.r32(edi + 0x14u);
    ebx = e.r32(eax);
    ebp = edi + 0x10u;
    e.sw32(esp + 0x40u, 0x0u);
    goto L_6c1a30;
L_6c1a30:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = e.r32(ebp + 0x4u);
    e.sw32(esp + 0x1cu, eax);
    if (zf) goto L_6c1a40;
    { e.retslot(esp - 4, 0x6c1a40u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6c1a40:;
    { u32 A = ebx, B = (u32)(e.sr32(esp + 0x1cu)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6c1a97;
    { u32 A = ebx, B = (u32)(e.r32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6c1a50;
    { e.retslot(esp - 4, 0x6c1a50u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6c1a50:;
    ecx = e.r32(ebx + 0x8u);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax + 0x4u, ecx);
    ecx = e.sr32(esp + 0x48u);
    e.w32(eax, 0x1u);
    e.sw32(esp + 0x18u, esp);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax + 0x4u, ecx);
    e.w32(eax, 0x1u);
    edx = e.r32(esi);
    eax = e.r32(edx + 0xcu);
    ecx = esi;
    e.sw32(esp + 0x20u, esp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x6c1a84u); CallRet r = e.call(eax, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    { u32 A = ebx, B = (u32)(e.r32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6c1a8e;
    { e.retslot(esp - 4, 0x6c1a8eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6c1a8e:;
    ebx = e.r32(ebx);
    e.sw32(esp + 0x40u, (u32)(e.sr32(esp + 0x40u) + 0x1u));
    e.tick(); goto L_6c1a30;
L_6c1a97:;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x8u);
    ecx = esi;
    { e.retslot(esp - 4, 0x6c1aa0u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_6c1aa0:;
    ebx = e.r32(edi + 0x4u);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x40u, ebx);
    e.sw32(esp + 0x18u, 0xce37fcu);
    e.sw32(esp + 0x1cu, ebx);
    if (zf) goto L_6c1ac2;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6c1abeu); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(ebx + 0x18u, (u32)(e.r32(ebx + 0x18u) + 0x1u));
L_6c1ac2:;
    { u32 A = e.r32(edi + 0x9cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x38u, 0x0u);
    if (zf) goto L_6c1bc0;
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xcf87a0u);
    edx = e.r32(esi);
    eax = e.r32(edx + 0x4u);
    ecx = esi;
    e.sw32(esp + 0x18u, esp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6c1af6u); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ebp = e.r32(edi + 0x98u);
    eax = e.r32(edi + 0x9cu);
    ecx = eax + eax * 4;
    edx = ebp;
    eax = edx + ecx * 4;
    ebx = 0u;
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6c1bb3;
L_6c1b14:;
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x1u);
    e.w32(eax + 0x4u, ebx);
    edx = e.r32(esi);
    eax = e.r32(edx + 0x4u);
    ecx = esi;
    e.sw32(esp + 0x18u, esp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6c1b2fu); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = e.r32(ebp);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax + 0x4u, ecx);
    e.w32(eax, 0x4u);
    edx = e.r32(esi);
    e.sw32(esp + 0x18u, esp);
    eax = 0xcf8794u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0xcu);
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x6c1b56u); CallRet r = e.call(eax, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    ecx = e.r32(ebp + 0x8u);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax + 0x4u, ecx);
    e.w32(eax, 0x1u);
    e.sw32(esp + 0x18u, esp);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xcf8788u);
    edx = e.r32(esi);
    eax = e.r32(edx + 0xcu);
    ecx = esi;
    e.sw32(esp + 0x20u, esp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x6c1b8au); CallRet r = e.call(eax, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    edx = e.r32(esi);
    eax = e.r32(edx + 0x8u);
    ecx = esi;
    { e.retslot(esp - 4, 0x6c1b93u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    eax = e.r32(edi + 0x9cu);
    edx = e.r32(edi + 0x98u);
    ecx = eax + eax * 4;
    ebp = (u32)(ebp + 0x14u);
    eax = edx + ecx * 4;
    ebx = (u32)(ebx + 0x1u);
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6c1b14; }
L_6c1bb3:;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x8u);
    ecx = esi;
    { e.retslot(esp - 4, 0x6c1bbcu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ebx = e.sr32(esp + 0x40u);
L_6c1bc0:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6c1bcf;
    e.w32(ebx + 0x18u, (u32)(e.r32(ebx + 0x18u) + 0xffffffffu));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6c1bcfu); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_6c1bcf:;
    ebx = e.r32(edi + 0x8u);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, ebx);
    e.sw32(esp + 0x18u, 0xce37fcu);
    e.sw32(esp + 0x1cu, ebx);
    if (zf) goto L_6c1bf1;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6c1bedu); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(ebx + 0x18u, (u32)(e.r32(ebx + 0x18u) + 0x1u));
L_6c1bf1:;
    eax = e.r32(edi + 0xa8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x38u, 0x1u);
    if (zf) goto L_6c1f15;
    ecx = e.r32(edi + 0xacu);
    ecx = (u32)(ecx - eax);
    eax = 0x66666667u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 3); edx = R; }
    ecx = edx;
    { u32 A = ecx; u32 R = A >> 31; ecx = R; }
    { u32 A = ecx, B = (u32)(edx); u32 R = (u32)(A + B); zf = R == 0; ecx = R; (void)R; }
    if (zf) goto L_6c1f15;
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xcf8778u);
    edx = e.r32(esi);
    eax = e.r32(edx + 0x4u);
    ecx = esi;
    e.sw32(esp + 0x48u, esp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6c1c45u); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ebx = 0u;
    ebp = 0u;
L_6c1c50:;
    eax = e.r32(edi + 0xa8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6c1f08;
    ecx = e.r32(edi + 0xacu);
    ecx = (u32)(ecx - eax);
    eax = 0x66666667u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 3); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6c1f08;
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x1u);
    e.w32(eax + 0x4u, ebx);
    edx = e.r32(esi);
    eax = e.r32(edx + 0x4u);
    ecx = esi;
    e.sw32(esp + 0x48u, esp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6c1c9au); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    eax = e.r32(edi + 0xa8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6c1cc1;
    ecx = e.r32(edi + 0xacu);
    ecx = (u32)(ecx - eax);
    eax = 0x66666667u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 3); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6c1cc6;
L_6c1cc1:;
    { e.retslot(esp - 4, 0x6c1cc6u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6c1cc6:;
    eax = e.r32(edi + 0xa8u);
    esp = (u32)(esp - 0x8u);
    eax = (u32)(eax + ebp);
    eax = e.r32(eax);
    ecx = esp;
    e.w32(ecx + 0x4u, eax);
    e.sw32(esp + 0x48u, esp);
    eax = 0xcf8770u;
    edx = 0u;
    e.w32(ecx, 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(esi);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.r32(eax + 0xcu);
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x6c1cf4u); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    eax = e.r32(edi + 0xa8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6c1d1b;
    ecx = e.r32(edi + 0xacu);
    ecx = (u32)(ecx - eax);
    eax = 0x66666667u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 3); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6c1d20;
L_6c1d1b:;
    { e.retslot(esp - 4, 0x6c1d20u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6c1d20:;
    eax = e.r32(edi + 0xa8u);
    x0 = X{{e.r32(eax + ebp + 0x4u), 0u, 0u, 0u}};
    eax = (u32)(eax + ebp);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.sw32(esp + 0x48u, esp);
    e.w32(eax, 0x2u);
    e.w32(eax + 0x4u, x0.u[0]);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xcf8764u);
    eax = e.r32(esi);
    edx = e.r32(eax + 0xcu);
    ecx = esi;
    e.sw32(esp + 0x50u, esp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x6c1d61u); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    eax = e.r32(edi + 0xa8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6c1d88;
    ecx = e.r32(edi + 0xacu);
    ecx = (u32)(ecx - eax);
    eax = 0x66666667u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 3); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6c1d8d;
L_6c1d88:;
    { e.retslot(esp - 4, 0x6c1d8du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6c1d8d:;
    eax = e.r32(edi + 0xa8u);
    x0 = X{{e.r32(eax + ebp + 0x8u), 0u, 0u, 0u}};
    eax = (u32)(eax + ebp);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.sw32(esp + 0x48u, esp);
    e.w32(eax, 0x2u);
    e.w32(eax + 0x4u, x0.u[0]);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xcf8758u);
    eax = e.r32(esi);
    edx = e.r32(eax + 0xcu);
    ecx = esi;
    e.sw32(esp + 0x50u, esp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x6c1dceu); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    eax = e.r32(edi + 0xa8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6c1df5;
    ecx = e.r32(edi + 0xacu);
    ecx = (u32)(ecx - eax);
    eax = 0x66666667u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 3); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6c1dfa;
L_6c1df5:;
    { e.retslot(esp - 4, 0x6c1dfau); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6c1dfa:;
    eax = e.r32(edi + 0xa8u);
    eax = (u32)(eax + ebp);
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(eax + 0xdu));
    esp = (u32)(esp - 0x8u);
    ecx = esp;
    e.w8(ecx + 0x4u, (u8)eax);
    e.sw32(esp + 0x48u, esp);
    esp = (u32)(esp - 0x8u);
    e.w32(ecx, 0x3u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xcf874cu);
    eax = e.r32(esi);
    edx = e.r32(eax + 0xcu);
    ecx = esi;
    e.sw32(esp + 0x50u, esp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x6c1e36u); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    eax = e.r32(edi + 0xa8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6c1e5d;
    ecx = e.r32(edi + 0xacu);
    ecx = (u32)(ecx - eax);
    eax = 0x66666667u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 3); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6c1e62;
L_6c1e5d:;
    { e.retslot(esp - 4, 0x6c1e62u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6c1e62:;
    eax = e.r32(edi + 0xa8u);
    eax = (u32)(eax + ebp);
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(eax + 0xcu));
    esp = (u32)(esp - 0x8u);
    ecx = esp;
    e.w8(ecx + 0x4u, (u8)eax);
    e.sw32(esp + 0x48u, esp);
    esp = (u32)(esp - 0x8u);
    e.w32(ecx, 0x3u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xcf8744u);
    eax = e.r32(esi);
    edx = e.r32(eax + 0xcu);
    ecx = esi;
    e.sw32(esp + 0x50u, esp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x6c1e9eu); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    eax = e.r32(edi + 0xa8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6c1ec5;
    ecx = e.r32(edi + 0xacu);
    ecx = (u32)(ecx - eax);
    eax = 0x66666667u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 3); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6c1eca;
L_6c1ec5:;
    { e.retslot(esp - 4, 0x6c1ecau); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6c1eca:;
    eax = e.r32(edi + 0xa8u);
    edx = e.r32(eax + ebp + 0x10u);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x1u);
    e.w32(eax + 0x4u, edx);
    edx = e.r32(esi);
    eax = 0xce7324u;
    ecx = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0xcu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x6c1ef4u); CallRet r = e.call(eax, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    edx = e.r32(esi);
    eax = e.r32(edx + 0x8u);
    ecx = esi;
    { e.retslot(esp - 4, 0x6c1efdu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ebx = (u32)(ebx + 0x1u);
    ebp = (u32)(ebp + 0x14u);
    e.tick(); goto L_6c1c50;
L_6c1f08:;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x8u);
    ecx = esi;
    { e.retslot(esp - 4, 0x6c1f11u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ebx = e.sr32(esp + 0x10u);
L_6c1f15:;
    eax = (u32)(eax | 0xffffffffu);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x38u, eax);
    if (zf) goto L_6c1f2a;
    e.w32(ebx + 0x18u, (u32)(e.r32(ebx + 0x18u) + eax));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6c1f2au); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_6c1f2a:;
    ecx = e.r32(edi + 0x38u);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.sw32(esp + 0x48u, esp);
    edx = 0u;
    ebx = 0xcf8730u;
    e.w32(eax + 0x4u, ecx);
    e.w32(eax, 0x4u);
    eax = e.r32(esi);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.r32(eax + 0xcu);
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x6c1f51u); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    ecx = e.r32(edi + 0x58u);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax + 0x4u, ecx);
    e.sw32(esp + 0x48u, esp);
    e.w32(eax, 0x1u);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xcf8720u);
    eax = e.r32(esi);
    edx = e.r32(eax + 0xcu);
    ecx = esi;
    e.sw32(esp + 0x50u, esp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x6c1f85u); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(edi + 0x1cu));
    e.sw8(esp + 0x14u, (u8)eax);
    eax = esp + 0x18u;
    ebx = 0x3u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    e.sw32(esp + 0x1cu, ebx);
    e.sw8(esp + 0x20u, 0x0u);
    e.sw32(esp + 0x14u, ebx);
    ebp = 0u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6c1faeu); CallRet r = e.call(0xbd5680u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TaggedValue_Equals
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6c1fcc;
    eax = e.sr32(esp + 0x14u);
    ecx = e.sr32(esp + 0x10u);
    edx = e.r32(esi);
    edx = e.r32(edx + 0xcu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = 0xcf8710u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x6c1fccu); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
L_6c1fcc:;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(edi + 0x1du));
    e.sw8(esp + 0x14u, (u8)eax);
    eax = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x10u, ebx);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    e.sw8(esp + 0x20u, 0x0u);
    ebx = 0u;
    ebp = 0xcf8700u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6c1ff5u); CallRet r = e.call(0xbd5680u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TaggedValue_Equals
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6c200e;
    eax = e.sr32(esp + 0x14u);
    ecx = e.sr32(esp + 0x10u);
    edx = e.r32(esi);
    edx = e.r32(edx + 0xcu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x6c200eu); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
L_6c200e:;
    ecx = e.r32(edi + 0x20u);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax + 0x4u, ecx);
    e.sw32(esp + 0x48u, esp);
    e.w32(eax, 0x1u);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, ebx);
    e.w32(eax + 0x4u, 0xcf86f0u);
    eax = e.r32(esi);
    edx = e.r32(eax + 0xcu);
    ecx = esi;
    e.sw32(esp + 0x50u, esp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x6c203eu); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    ebx = e.r32(edi + 0xcu);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x40u, ebx);
    e.sw32(esp + 0x18u, 0xce37fcu);
    e.sw32(esp + 0x1cu, ebx);
    if (zf) goto L_6c2060;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6c205cu); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(ebx + 0x18u, (u32)(e.r32(ebx + 0x18u) + 0x1u));
L_6c2060:;
    { u32 A = e.r32(edi + 0x50u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x38u, 0x2u);
    if (zf) goto L_6c2218;
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xcf86e8u);
    eax = e.r32(esi);
    edx = e.r32(eax + 0x4u);
    ecx = esi;
    e.sw32(esp + 0x18u, esp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6c2091u); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    eax = e.r32(edi + 0x50u);
    ebp = e.r32(edi + 0x4cu);
    eax = eax * 0x58u;
    eax = (u32)(eax + ebp);
    ebx = 0u;
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6c220b;
    e.sw32(esp + 0x24u, 0xcf8794u);
    e.sw32(esp + 0x2cu, 0xce7324u);
    goto L_6c20c0;
L_6c20c0:;
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x1u);
    e.w32(eax + 0x4u, ebx);
    edx = e.r32(esi);
    eax = e.r32(edx + 0x4u);
    ecx = esi;
    e.sw32(esp + 0x18u, esp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6c20dbu); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = e.r32(ebp + 0x4u);
    { e.retslot(esp - 4, 0x6c20e3u); CallRet r = e.call(0x95b9c0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_VehicleClass_GetRegistryId
    esp = (u32)(esp - 0x8u);
    ecx = esp;
    e.w32(ecx + 0x4u, eax);
    e.sw32(esp + 0x18u, esp);
    esp = (u32)(esp - 0x8u);
    e.w32(ecx, 0x1u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xcf86e0u);
    edx = e.r32(esi);
    eax = e.r32(edx + 0xcu);
    ecx = esi;
    e.sw32(esp + 0x20u, esp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x6c2114u); CallRet r = e.call(eax, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    ecx = e.r32(ebp + 0x8u);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax + 0x4u, ecx);
    e.w32(eax, 0x1u);
    e.sw32(esp + 0x18u, esp);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xcf86d8u);
    edx = e.r32(esi);
    eax = e.r32(edx + 0xcu);
    ecx = esi;
    e.sw32(esp + 0x20u, esp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x6c2148u); CallRet r = e.call(eax, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    ecx = e.r32(ebp + 0x10u);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax + 0x4u, ecx);
    e.w32(eax, 0x1u);
    e.sw32(esp + 0x18u, esp);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xcf86ccu);
    edx = e.r32(esi);
    eax = e.r32(edx + 0xcu);
    ecx = esi;
    e.sw32(esp + 0x20u, esp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x6c217cu); CallRet r = e.call(eax, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    ecx = e.r32(ebp + 0x28u);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax + 0x4u, ecx);
    e.w32(eax, 0x4u);
    eax = e.sr32(esp + 0x2cu);
    edx = e.r32(esi);
    edx = e.r32(edx + 0xcu);
    e.sw32(esp + 0x18u, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x6c21a2u); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    ecx = e.r32(ebp + 0x4cu);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax + 0x4u, ecx);
    e.w32(eax, 0x4u);
    edx = e.r32(esi);
    eax = 0xcf86c0u;
    e.sw32(esp + 0x18u, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    eax = e.r32(edx + 0xcu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x6c21c9u); CallRet r = e.call(eax, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    ecx = e.r32(ebp + 0x2cu);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax + 0x4u, ecx);
    e.w32(eax, 0x1u);
    eax = e.sr32(esp + 0x34u);
    edx = e.r32(esi);
    edx = e.r32(edx + 0xcu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x6c21ebu); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    eax = e.r32(esi);
    edx = e.r32(eax + 0x8u);
    ecx = esi;
    { e.retslot(esp - 4, 0x6c21f4u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    eax = e.r32(edi + 0x50u);
    eax = eax * 0x58u;
    eax = (u32)(eax + e.r32(edi + 0x4cu));
    ebp = (u32)(ebp + 0x58u);
    ebx = (u32)(ebx + 0x1u);
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6c20c0; }
L_6c220b:;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x8u);
    ecx = esi;
    { e.retslot(esp - 4, 0x6c2214u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ebx = e.sr32(esp + 0x40u);
L_6c2218:;
    eax = (u32)(eax | 0xffffffffu);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x38u, eax);
    if (zf) goto L_6c222d;
    e.w32(ebx + 0x18u, (u32)(e.r32(ebx + 0x18u) + eax));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6c222du); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_6c222d:;
    { u32 A = e.r32(edi + 0x48u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6c2385;
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xcf86b8u);
    edx = e.r32(esi);
    eax = e.r32(edx + 0x4u);
    ecx = esi;
    e.sw32(esp + 0x48u, esp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6c2256u); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    eax = e.r32(edi + 0x44u);
    ebp = e.r32(eax);
    ebx = edi + 0x40u;
    e.sw32(esp + 0x40u, 0x0u);
L_6c2266:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ecx = e.r32(ebx + 0x4u);
    e.sw32(esp + 0x2cu, ecx);
    if (zf) goto L_6c2276;
    { e.retslot(esp - 4, 0x6c2276u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6c2276:;
    { u32 A = ebp, B = (u32)(e.sr32(esp + 0x2cu)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ecx = esi;
    if (zf) goto L_6c237e;
    edx = e.sr32(esp + 0x40u);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax + 0x4u, edx);
    e.w32(eax, 0x1u);
    eax = e.r32(esi);
    edx = e.r32(eax + 0x4u);
    e.sw32(esp + 0x18u, esp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6c229fu); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    { u32 A = ebp, B = (u32)(e.r32(ebx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6c22a9;
    { e.retslot(esp - 4, 0x6c22a9u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6c22a9:;
    ecx = e.r32(ebp + 0x8u);
    { e.retslot(esp - 4, 0x6c22b1u); CallRet r = e.call(0x95b9c0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_VehicleClass_GetRegistryId
    esp = (u32)(esp - 0x8u);
    ecx = esp;
    e.w32(ecx + 0x4u, eax);
    e.sw32(esp + 0x18u, esp);
    esp = (u32)(esp - 0x8u);
    e.w32(ecx, 0x1u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xcf86e0u);
    eax = e.r32(esi);
    edx = e.r32(eax + 0xcu);
    ecx = esi;
    e.sw32(esp + 0x20u, esp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x6c22e2u); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    { u32 A = ebp, B = (u32)(e.r32(ebx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6c22ec;
    { e.retslot(esp - 4, 0x6c22ecu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6c22ec:;
    ecx = e.r32(ebp + 0xcu);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax + 0x4u, ecx);
    e.sw32(esp + 0x18u, esp);
    e.w32(eax, 0x1u);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xcf86d8u);
    eax = e.r32(esi);
    edx = e.r32(eax + 0xcu);
    ecx = esi;
    e.sw32(esp + 0x20u, esp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x6c2320u); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    { u32 A = ebp, B = (u32)(e.r32(ebx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6c232a;
    { e.retslot(esp - 4, 0x6c232au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6c232a:;
    ecx = e.r32(ebp + 0x10u);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax + 0x4u, ecx);
    e.sw32(esp + 0x18u, esp);
    e.w32(eax, 0x1u);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xcf86acu);
    eax = e.r32(esi);
    edx = e.r32(eax + 0xcu);
    ecx = esi;
    e.sw32(esp + 0x20u, esp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x6c235eu); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    eax = e.r32(esi);
    edx = e.r32(eax + 0x8u);
    ecx = esi;
    { e.retslot(esp - 4, 0x6c2367u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    { u32 A = ebp, B = (u32)(e.r32(ebx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6c2371;
    { e.retslot(esp - 4, 0x6c2371u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6c2371:;
    ebp = e.r32(ebp);
    e.sw32(esp + 0x40u, (u32)(e.sr32(esp + 0x40u) + 0x1u));
    e.tick(); goto L_6c2266;
L_6c237e:;
    eax = e.r32(esi);
    edx = e.r32(eax + 0x8u);
    { e.retslot(esp - 4, 0x6c2385u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_6c2385:;
    edx = e.r32(esi);
    edi = e.r32(edi + 0x3cu);
    ecx = 0xce5890u;
    eax = 0u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x4u);
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6c239au); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    edx = e.r32(edi);
    eax = e.r32(edx + 0x10u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6c23a4u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = e.r32(esi);
    eax = e.r32(edx + 0x8u);
    ecx = esi;
    { e.retslot(esp - 4, 0x6c23adu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ecx = e.sr32(esp + 0x30u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x2cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x6d0b80 BSP_RunwayClass_ReadLuaFields: 42 lenh exe, ret 0x4
template <int PC, class E> CallRet l_6d0b80(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc81c70u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x28u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x40u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6d0ba6u); CallRet r = e.call(0x960230u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_VehicleClass_ReadLuaFields
    { u32 V = 0xcf8ae8u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6d0bb7u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x38u, 0x0u);
    { e.retslot(esp - 4, 0x6d0bc6u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.wf(esi + 0x138u, st32(s0));
    ecx = esp + 0x8u;
    e.sw32(esp + 0x38u, 0xffffffffu);
    { e.retslot(esp - 4, 0x6d0bddu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xcf8ad8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6d0beeu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x38u, 0x1u);
    { e.retslot(esp - 4, 0x6d0bfdu); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.wf(esi + 0x13cu, st32(s0));
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x38u, 0xffffffffu);
    { e.retslot(esp - 4, 0x6d0c14u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x30u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x34u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x6edfc0 BSP_MissionLuaVariantMap_InitHead_006edfc0: 14 lenh exe, ret 0x0
template <int PC, class E> CallRet l_6edfc0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { e.retslot(esp - 4, 0x6edfc8u); CallRet r = e.call(0x6edea0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_MissionLuaVariant_AllocateLinkRecord
    e.w32(esi + 0x4u, eax);
    e.w8(eax + 0x31u, 0x1u);
    eax = e.r32(esi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(esi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(esi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(esi + 0x8u, 0x0u);
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x6ee4e0 BSP_LuaVariantMap_InsertUnique: 95 lenh exe, ret 0x8
template <int PC, class E> CallRet l_6ee4e0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0xcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0x18u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebp = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(ebp + 0x4u);
    esi = e.r32(edi + 0x4u);
    { u8 A = e.r8(esi + 0x31u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    e.sw8(esp + 0x10u, (u8)eax);
    if (!zf) goto L_6ee522;
L_6ee500:;
    eax = esi + 0xcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    edi = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6ee50du); CallRet r = e.call(0x884460u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // lua_key_less_00884460
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x10u, (u8)eax);
    if (zf) goto L_6ee519;
    esi = e.r32(esi);
    goto L_6ee51c;
L_6ee519:;
    esi = e.r32(esi + 0x8u);
L_6ee51c:;
    { u8 A = e.r8(esi + 0x31u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_6ee500; }
L_6ee522:;
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    esi = edi;
    e.sw32(esp + 0x18u, esi);
    e.sw32(esp + 0x14u, ebp);
    if (zf) goto L_6ee572;
    ecx = e.r32(ebp + 0x4u);
    { u32 A = edi, B = (u32)(e.r32(ecx)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6ee565;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x6ee547u); CallRet r = e.call(0x6ee2e0u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    edi = e.sr32(esp); esp += 4;
    ecx = eax;
    edx = e.r32(ecx);
    eax = e.sr32(esp + 0x1cu);
    ecx = e.r32(ecx + 0x4u);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.w32(eax + 0x4u, ecx);
    e.w8(eax + 0x8u, 0x1u);
    e.w32(eax, edx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
L_6ee565:;
    ecx = esp + 0x14u;
    { e.retslot(esp - 4, 0x6ee56eu); CallRet r = e.call(0x6edd80u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_MissionLuaVariant_RetreatPair
    esi = e.sr32(esp + 0x18u);
L_6ee572:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0xcu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6ee57bu); CallRet r = e.call(0x884460u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // lua_key_less_00884460
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6ee5b0;
    edx = e.sr32(esp + 0x10u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x6ee592u); CallRet r = e.call(0x6ee2e0u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    edi = e.sr32(esp); esp += 4;
    ecx = eax;
    edx = e.r32(ecx);
    eax = e.sr32(esp + 0x1cu);
    ecx = e.r32(ecx + 0x4u);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.w32(eax + 0x4u, ecx);
    e.w8(eax + 0x8u, 0x1u);
    e.w32(eax, edx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
L_6ee5b0:;
    eax = e.sr32(esp + 0x20u);
    edx = e.sr32(esp + 0x14u);
    edi = e.sr32(esp); esp += 4;
    e.w32(eax + 0x4u, esi);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.w8(eax + 0x8u, 0x0u);
    e.w32(eax, edx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x700330 BSP_LuaObject_ReadNumberField_00700330: 29 lenh exe, ret 0x14
template <int PC, class E> CallRet l_700330(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc83cd0u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x14u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = edx;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x8u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    e.sw32(esp + 0x28u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x700362u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x20u, 0x1u);
    { e.retslot(esp - 4, 0x70036eu); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.wf(esi, st32(s0));
    ecx = esp + 0x4u;
    e.sw8(esp + 0x20u, 0x0u);
    { e.retslot(esp - 4, 0x70037eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x28u;
    e.sw32(esp + 0x20u, 0xffffffffu);
    { e.retslot(esp - 4, 0x70038fu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x18u);
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x20u);
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
}

}  // namespace lua_lift
