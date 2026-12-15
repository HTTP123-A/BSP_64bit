#pragma once
// SINH TU DONG boi tools\fxlift.py - khong sua tay
#include "ll_lift.h"
namespace lua_lift {

// 0x8ade00 BSP_Lua_MW_AddMatrixInterpolator: 140 lenh exe, ret 0x0
template <int PC, class E> CallRet l_8ade00(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc9d2d0u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x534u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebp = ecx;
    ebx = 0u;
    { u32 V = 0x23u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ade38u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x14u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8ade66;
    esi = e.sr32(esp + 0x10u);
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd13840u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8ade53u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8ade5fu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8ade66u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8ade66:;
    { u8 A = e.r8(0xf88224u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_8adebb;
    e.w32(0xf88224u, (u32)(e.r32(0xf88224u) | 0x1u));
    { u32 V = 0xd11294u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    e.sw32(esp + 0x550u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8ade8bu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(0xf88220u, ebx);
    if (zf) goto L_8adeb0;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8adea9u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8adeb0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8adeb0:;
    e.sw32(esp + 0x54cu, 0xffffffffu);
L_8adebb:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x80u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8adec8u); CallRet r = e.call(0xb66c00u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_ConstructBorrowed
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x80u;
    e.sw32(esp + 0x550u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8adee4u); CallRet r = e.call(0xb679b0u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_OpenCallFrame
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0x554u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8adefcu); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    esi = eax;
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x44u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0x554u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8adf16u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    edi = eax;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x30u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0x554u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8adf30u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ebp = eax;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x6cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0x554u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8adf49u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ebx = eax;
    ecx = esi;
    e.sw8(esp + 0x54cu, 0x6u);
    { e.retslot(esp - 4, 0x8adf5au); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    esp = (u32)(esp - 0x10u);
    edx = edi;
    e.swf(esp + 0xcu, st32(s0));
    ecx = esp;
    e.sw32(esp + 0x20u, esp);
    { e.retslot(esp - 4, 0x8adf6eu); CallRet r = e.call(0x888760u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_ReadVector3
    esp = (u32)(esp - 0xcu);
    edx = ebp;
    ecx = esp;
    e.sw32(esp + 0x2cu, esp);
    { e.retslot(esp - 4, 0x8adf7eu); CallRet r = e.call(0x888760u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_ReadVector3
    ecx = ebx;
    { e.retslot(esp - 4, 0x8adf85u); CallRet r = e.call(0x888aa0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ObjectHandle_FromLuaTable
    edx = e.r32(0xe188a8u);
    ecx = e.r32(edx + 0x19ccu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x8adf97u); CallRet r = e.call(0x905080u, ecx, A, 8, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_World_AddMatrixInterpolator
    ecx = esp + 0x68u;
    e.sw8(esp + 0x54cu, 0x5u);
    { e.retslot(esp - 4, 0x8adfa8u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x54cu, 0x4u);
    { e.retslot(esp - 4, 0x8adfb9u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x40u;
    e.sw8(esp + 0x54cu, 0x3u);
    { e.retslot(esp - 4, 0x8adfcau); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x54u;
    e.sw8(esp + 0x54cu, 0x2u);
    { e.retslot(esp - 4, 0x8adfdbu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x18u;
    { e.retslot(esp - 4, 0x8adfe4u); CallRet r = e.call(0xb66400u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_ResultCount
    ecx = esp + 0x18u;
    esi = eax;
    e.sw8(esp + 0x54cu, 0x1u);
    { e.retslot(esp - 4, 0x8adff7u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    e.sw32(esp + 0x54cu, 0xffffffffu);
    ecx = esp + 0x7cu;
    { e.retslot(esp - 4, 0x8ae00bu); CallRet r = e.call(0xb669a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Close_00b669a0
    ecx = e.sr32(esp + 0x544u);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x540u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x8aecd0 BSP_LuaNative_GetClosestBorderZone: 220 lenh exe, ret 0x0
template <int PC, class E> CallRet l_8aecd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc9d500u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x540u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
    ebp = 0u;
    { u32 V = 0x22u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x1cu, ebp);
    e.sw32(esp + 0x20u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8aed08u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x18u);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8aed36;
    esi = e.sr32(esp + 0x14u);
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd13944u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8aed23u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8aed2fu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8aed36u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8aed36:;
    edi = (u32)(edi | 0xffffffffu);
    { u8 A = e.r8(0xf88264u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_8aed8a;
    e.w32(0xf88264u, (u32)(e.r32(0xf88264u) | 0x1u));
    { u32 V = 0xd11294u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x55cu, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8aed5eu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(0xf88260u, ebp);
    if (zf) goto L_8aed83;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8aed7cu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8aed83u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8aed83:;
    e.sw32(esp + 0x558u, edi);
L_8aed8a:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x8cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8aed97u); CallRet r = e.call(0xb66c00u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_ConstructBorrowed
    eax = esp + 0x4cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x8cu;
    e.sw32(esp + 0x55cu, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8aedb3u); CallRet r = e.call(0xb679b0u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_OpenCallFrame
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ebx = 0x2u;
    ecx = esp + 0x54u;
    e.sw8(esp + 0x560u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8aedceu); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    edx = eax;
    ecx = esp + 0x40u;
    e.sw8(esp + 0x558u, 0x3u);
    { e.retslot(esp - 4, 0x8aede1u); CallRet r = e.call(0x888760u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_ReadVector3
    ecx = esp + 0x60u;
    e.sw8(esp + 0x558u, (u8)ebx);
    { e.retslot(esp - 4, 0x8aedf1u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    x0 = X{{e.r32(0xce397cu), 0u, 0u, 0u}};
    ecx = esp + 0x4cu;
    e.sw32(esp + 0x28u, x0.u[0]);
    { e.retslot(esp - 4, 0x8aee08u); CallRet r = e.call(0xb663f0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_NativeTaggedB6_ReadDword0C_00b663f0
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_8aee79;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x64u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8aee1cu); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x558u, 0x4u);
    { e.retslot(esp - 4, 0x8aee2bu); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    ecx = esp + 0x60u;
    e.sw8(esp + 0x13u, (u8)eax);
    e.sw8(esp + 0x558u, (u8)ebx);
    { e.retslot(esp - 4, 0x8aee3fu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = e.sr8(esp + 0x13u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8aee79;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x64u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8aee56u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x558u, 0x5u);
    { e.retslot(esp - 4, 0x8aee65u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x28u, st32(s0));
    ecx = esp + 0x60u;
    e.sw8(esp + 0x558u, (u8)ebx);
    { e.retslot(esp - 4, 0x8aee79u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_8aee79:;
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(0xe188a8u);
    edx = esp + 0x38u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x4cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x8aee94u); CallRet r = e.call(0x4c7730u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_World_FindClosestBorderZone
    s0 = ld(e.srf(esp + 0x34u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x40u)));
    x0 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x30u, st32(s0));
    if ((cf||zf)) goto L_8aef5b;
    ecx = esp + 0x40u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(0xe188a8u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8aeecfu); CallRet r = e.call(0x71c4f0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Game_PointOutsideMapBounds
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_8aef5b;
    s0 = ld(e.srf(esp + 0x2cu));
    s1 = ld(e.srf(esp + 0x30u));
    s2 = s0;
    s0 = xmul<PC>(s0, s2);
    s2 = 0.0;
    s2 = xmul<PC>(s2, s2);
    s0 = xadd<PC>(s0, s2);
    s1 = xmul<PC>(s1, s1);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x14u, st32(s0));
    s0 = 1.0;
    s1 = ld(e.srf(esp + 0x14u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_8aef5b;
    x0 = X{{e.sr32(esp + 0x2cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x1cu, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x20u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x30u), 0u, 0u, 0u}};
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x24u, x0.u[0]);
    { e.retslot(esp - 4, 0x8aef27u); CallRet r = e.call(0x42b2f0u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector3_LengthFloatThreshold
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = xdiv<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    s1 = ld(e.srf(esp + 0x14u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x1cu, st32(s1));
    s1 = e.r64f(0xd7a258u);
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x20u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x30u)));
    goto L_8aef7b;
L_8aef5b:;
    s0 = ld(e.srf(esp + 0x1cu));
    s1 = ld(e.srf(esp + 0x28u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x1cu, st32(s1));
    s1 = ld(e.srf(esp + 0x20u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x20u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x24u)));
L_8aef7b:;
    e.swf(esp + 0x24u, st32(s0));
    edx = esp + 0x74u;
    s0 = ld(e.srf(esp + 0x34u));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x20u)));
    ecx = esp + 0x50u;
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x3cu)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x40u)));
    e.swf(esp + 0x40u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8aefb1u); CallRet r = e.call(0xb67930u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_NewTable
    edx = esp + 0x34u;
    ecx = esp + 0x74u;
    e.sw8(esp + 0x558u, 0x6u);
    { e.retslot(esp - 4, 0x8aefc6u); CallRet r = e.call(0x88ba30u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_SetVector3Fields
    ecx = esp + 0x4cu;
    { e.retslot(esp - 4, 0x8aefcfu); CallRet r = e.call(0xb66400u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_ResultCount
    ecx = esp + 0x74u;
    esi = eax;
    e.sw8(esp + 0x558u, (u8)ebx);
    { e.retslot(esp - 4, 0x8aefe1u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x4cu;
    e.sw8(esp + 0x558u, 0x1u);
    { e.retslot(esp - 4, 0x8aeff2u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x88u;
    e.sw32(esp + 0x558u, edi);
    { e.retslot(esp - 4, 0x8af005u); CallRet r = e.call(0xb669a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Close_00b669a0
    ecx = e.sr32(esp + 0x550u);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x54cu);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x8b2320 BSP_Lua_SetSimplifiedReconMultiplier: 99 lenh exe, ret 0x0
template <int PC, class E> CallRet l_8b2320(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc9dbdfu; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x4f8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
    ebp = 0u;
    { u32 V = 0x2au; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebp);
    e.sw32(esp + 0x1cu, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8b2358u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x14u);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8b2386;
    esi = e.sr32(esp + 0x10u);
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd13cc0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8b2373u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8b237fu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8b2386u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8b2386:;
    edi = (u32)(edi | 0xffffffffu);
    { u8 A = e.r8(0xf88334u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_8b23da;
    e.w32(0xf88334u, (u32)(e.r32(0xf88334u) | 0x1u));
    { u32 V = 0xd11294u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    e.sw32(esp + 0x514u, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8b23aeu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(0xf88330u, ebp);
    if (zf) goto L_8b23d3;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8b23ccu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8b23d3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8b23d3:;
    e.sw32(esp + 0x510u, edi);
L_8b23da:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x44u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8b23e4u); CallRet r = e.call(0xb66c00u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_ConstructBorrowed
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x44u;
    e.sw32(esp + 0x514u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8b23fdu); CallRet r = e.call(0xb679b0u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_OpenCallFrame
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x2u);
    ecx = esp + 0x20u;
    e.sw8(esp + 0x518u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8b2415u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x510u, 0x3u);
    { e.retslot(esp - 4, 0x8b2424u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x10u, st32(s0));
    edx = e.r32(0xe188a8u);
    s0 = ld(e.srf(esp + 0x10u));
    eax = e.r32(edx + 0x21c4u);
    ecx = esp + 0x2cu;
    e.wf(eax + 0x74u, st32(s0));
    e.sw8(esp + 0x510u, (u8)ebx);
    { e.retslot(esp - 4, 0x8b244bu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x18u;
    { e.retslot(esp - 4, 0x8b2454u); CallRet r = e.call(0xb66400u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_ResultCount
    ecx = esp + 0x18u;
    esi = eax;
    e.sw8(esp + 0x510u, 0x1u);
    { e.retslot(esp - 4, 0x8b2467u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x40u;
    e.sw32(esp + 0x510u, edi);
    { e.retslot(esp - 4, 0x8b2477u); CallRet r = e.call(0xb669a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Close_00b669a0
    ecx = e.sr32(esp + 0x508u);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x504u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x8b60c0 BSP_LuaBinding_MovCam_SetSecondaryTarget: 345 lenh exe, ret 0x0
template <int PC, class E> CallRet l_8b60c0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0;
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc9e7f2u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x530u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    e.sw32(esp + 0x28u, esi);
    { u32 V = 0x27u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw32(esp + 0x24u, esi);
    e.sw32(esp + 0x28u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8b60fcu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebx = e.sr32(esp + 0x20u);
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8b612a;
    ebp = e.sr32(esp + 0x1cu);
    ebp = (u32)(ebp + 0x1u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd13f44u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8b6117u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8b6123u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8b612au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8b612a:;
    { u8 A = e.r8(0xf883bcu), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_8b617f;
    e.w32(0xf883bcu, (u32)(e.r32(0xf883bcu) | 0x1u));
    { u32 V = 0xd11294u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x54cu, esi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8b614fu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.sr32(esp + 0x20u);
    { u32 A = ecx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(0xf883b8u, esi);
    if (zf) goto L_8b6174;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8b616du); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8b6174u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8b6174:;
    e.sw32(esp + 0x548u, 0xffffffffu);
L_8b617f:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x7cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8b6189u); CallRet r = e.call(0xb66c00u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_ConstructBorrowed
    eax = esp + 0x44u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x7cu;
    e.sw32(esp + 0x54cu, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8b61a2u); CallRet r = e.call(0xb679b0u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_OpenCallFrame
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    e.sw8(esp + 0x550u, 0x2u);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8b61bdu); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x548u, 0x3u);
    { e.retslot(esp - 4, 0x8b61ccu); CallRet r = e.call(0x8889c0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaValue_IsEntityHandle
    ecx = esp + 0x28u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0x548u, 0x2u);
    { e.retslot(esp - 4, 0x8b61dfu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8b6216;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x68u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8b61f2u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x548u, 0x4u);
    { e.retslot(esp - 4, 0x8b6201u); CallRet r = e.call(0x888aa0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ObjectHandle_FromLuaTable
    ecx = esp + 0x64u;
    e.sw32(esp + 0x1cu, eax);
    e.sw8(esp + 0x548u, 0x2u);
    { e.retslot(esp - 4, 0x8b6216u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_8b6216:;
    ecx = esp + 0x44u;
    e.sw8(esp + 0x3cu, 0x1u);
    { e.retslot(esp - 4, 0x8b6224u); CallRet r = e.call(0xb663f0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_NativeTaggedB6_ReadDword0C_00b663f0
    ebp = 0x2u;
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_8b625f;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x2cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8b623du); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ebx = 0x1u;
    ecx = eax;
    e.sw8(esp + 0x548u, 0x5u);
    e.sw32(esp + 0x24u, ebx);
    { e.retslot(esp - 4, 0x8b6255u); CallRet r = e.call(0xb66000u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsBoolean
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8b6263;
    e.sw8(esp + 0x13u, (u8)ebx);
    goto L_8b6268;
L_8b625f:;
    ebx = e.sr32(esp + 0x24u);
L_8b6263:;
    e.sw8(esp + 0x13u, 0x0u);
L_8b6268:;
    { u8 A = (u8)ebx, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x548u, ebp);
    if (zf) goto L_8b6280;
    ecx = esp + 0x28u;
    ebx = (u32)(ebx & 0xfffffffeu);
    { e.retslot(esp - 4, 0x8b6280u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_8b6280:;
    { u8 A = e.sr8(esp + 0x13u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8b62bb;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8b6297u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x548u, 0x6u);
    { e.retslot(esp - 4, 0x8b62a6u); CallRet r = e.call(0xb66250u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetBoolean
    ecx = esp + 0x28u;
    e.sw8(esp + 0x3cu, (u8)eax);
    e.sw8(esp + 0x548u, 0x2u);
    { e.retslot(esp - 4, 0x8b62bbu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_8b62bb:;
    x0 = X{{0u, 0u, 0u, 0u}};
    ecx = esp + 0x44u;
    e.sw32(esp + 0x40u, x0.u[0]);
    { e.retslot(esp - 4, 0x8b62cdu); CallRet r = e.call(0xb663f0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_NativeTaggedB6_ReadDword0C_00b663f0
    { u32 A = eax, B = (u32)(0x3u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_8b62ff;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x2cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8b62e1u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ebx = (u32)(ebx | ebp);
    ecx = eax;
    e.sw8(esp + 0x548u, 0x7u);
    e.sw32(esp + 0x24u, ebx);
    { e.retslot(esp - 4, 0x8b62f6u); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x13u, 0x1u);
    if (!zf) goto L_8b6304;
L_8b62ff:;
    e.sw8(esp + 0x13u, 0x0u);
L_8b6304:;
    { u8 A = (u8)ebx, B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x548u, ebp);
    if (zf) goto L_8b631c;
    ecx = esp + 0x28u;
    ebx = (u32)(ebx & 0xfffffffdu);
    { e.retslot(esp - 4, 0x8b631cu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_8b631c:;
    { u8 A = e.sr8(esp + 0x13u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8b6356;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x2cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8b6332u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x548u, 0x8u);
    { e.retslot(esp - 4, 0x8b6341u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x40u, st32(s0));
    ecx = esp + 0x28u;
    e.sw8(esp + 0x548u, 0x2u);
    { e.retslot(esp - 4, 0x8b6356u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_8b6356:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x1cu, esi);
    e.sw32(esp + 0x20u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8b636au); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8b6388;
    ecx = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8b6385u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_8b6388:;
    ecx = esp + 0x44u;
    e.sw8(esp + 0x548u, 0x9u);
    { e.retslot(esp - 4, 0x8b6399u); CallRet r = e.call(0xb663f0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_NativeTaggedB6_ReadDword0C_00b663f0
    { u32 A = eax, B = (u32)(0x4u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_8b63cd;
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x2cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8b63aeu); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ebx = (u32)(ebx | 0x4u);
    ecx = eax;
    e.sw8(esp + 0x548u, 0xau);
    e.sw32(esp + 0x24u, ebx);
    { e.retslot(esp - 4, 0x8b63c4u); CallRet r = e.call(0xb660a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsString
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x13u, 0x1u);
    if (!zf) goto L_8b63d2;
L_8b63cd:;
    e.sw8(esp + 0x13u, 0x0u);
L_8b63d2:;
    { u8 A = (u8)ebx, B = (u8)(0x4u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x548u, 0x9u);
    if (zf) goto L_8b63eb;
    ecx = esp + 0x28u;
    { e.retslot(esp - 4, 0x8b63ebu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_8b63eb:;
    { u8 A = e.sr8(esp + 0x13u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8b6462;
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x2cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8b6402u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x548u, 0xbu);
    { e.retslot(esp - 4, 0x8b6411u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebx = eax;
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8b642d;
    edx = eax + 0x1u;
    ebx = ebx;
L_8b6420:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_8b6420; }
    eax = (u32)(eax - edx);
    goto L_8b642f;
L_8b642d:;
    eax = 0u;
L_8b642f:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8b643au); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8b6451;
    ecx = e.sr32(esp + 0x14u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8b644eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_8b6451:;
    ecx = esp + 0x28u;
    e.sw8(esp + 0x548u, 0x9u);
    { e.retslot(esp - 4, 0x8b6462u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_8b6462:;
    ecx = esp + 0x44u;
    ebp = 0u;
    { e.retslot(esp - 4, 0x8b646du); CallRet r = e.call(0xb663f0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_NativeTaggedB6_ReadDword0C_00b663f0
    { u32 A = eax, B = (u32)(0x5u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_8b650f;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8b6480u); CallRet r = e.call(0x6b7e30u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaStateHolder_Construct
    edx = esp + 0x58u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x54cu, 0xcu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8b6496u); CallRet r = e.call(0x8875f0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaScriptOverrideList_Construct
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.sw8(esp + 0x554u, 0xdu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8b64adu); CallRet r = e.call(0x887370u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // result_sink_collect_range_00887370
    { u32 V = 0xcu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8b64b4u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8b64c7;
    e.w32(eax, esi);
    e.w32(eax + 0x4u, esi);
    e.w32(eax + 0x8u, esi);
    ebp = eax;
    goto L_8b64c9;
L_8b64c7:;
    ebp = 0u;
L_8b64c9:;
    { u32 A = e.sr32(esp + 0x34u), B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_8b64ed;
    edi = 0u;
L_8b64d1:;
    eax = e.sr32(esp + 0x30u);
    eax = (u32)(eax + edi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8b64dfu); CallRet r = e.call(0x6edf00u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaVariantVector_PushBack
    esi = (u32)(esi + 0x1u);
    edi = (u32)(edi + 0x14u);
    { u32 A = esi, B = (u32)(e.sr32(esp + 0x34u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_8b64d1; }
    esi = 0u;
L_8b64ed:;
    ecx = esp + 0x28u;
    e.sw8(esp + 0x548u, 0xcu);
    { e.retslot(esp - 4, 0x8b64feu); CallRet r = e.call(0x887670u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaVariantVector_Tidy_00887670
    ecx = esp + 0x58u;
    e.sw8(esp + 0x548u, 0x9u);
    { e.retslot(esp - 4, 0x8b650fu); CallRet r = e.call(0x6b7e50u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaStateHolder_Destruct
L_8b650f:;
    s0 = ld(e.srf(esp + 0x40u));
    edx = e.sr32(esp + 0x3cu);
    eax = e.sr32(esp + 0x1cu);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(0xe198c4u);
    e.swf(esp, st32(s0));
    ecx = e.r32(ecx + 0x98u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8b6538u); CallRet r = e.call(0x5cd160u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_MovCam_EnsureTarget
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x8b653fu); CallRet r = e.call(0x79d870u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_MovCam_SetSecondaryTarget
    ecx = esp + 0x44u;
    { e.retslot(esp - 4, 0x8b6548u); CallRet r = e.call(0xb66400u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_ResultCount
    ebx = eax;
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x548u, 0x2u);
    if (zf) goto L_8b6571;
    ecx = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8b656au); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8b6571u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8b6571:;
    ecx = esp + 0x44u;
    e.sw8(esp + 0x548u, 0x1u);
    { e.retslot(esp - 4, 0x8b6582u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x78u;
    e.sw32(esp + 0x548u, 0xffffffffu);
    { e.retslot(esp - 4, 0x8b6596u); CallRet r = e.call(0xb669a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Close_00b669a0
    ecx = e.sr32(esp + 0x540u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    eax = ebx;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x53cu);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x8b9190 BSP_LuaScoring_SetMissionScore: 146 lenh exe, ret 0x0
template <int PC, class E> CallRet l_8b9190(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc9f010u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x514u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
    ebp = 0u;
    { u32 V = 0x25u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebp);
    e.sw32(esp + 0x1cu, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8b91c8u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x14u);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8b91f6;
    esi = e.sr32(esp + 0x10u);
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd14368u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8b91e3u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8b91efu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8b91f6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8b91f6:;
    { u8 A = e.r8(0xf88494u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_8b924b;
    e.w32(0xf88494u, (u32)(e.r32(0xf88494u) | 0x1u));
    { u32 V = 0xd11294u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    e.sw32(esp + 0x530u, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8b921bu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(0xf88490u, ebp);
    if (zf) goto L_8b9240;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8b9239u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8b9240u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8b9240:;
    e.sw32(esp + 0x52cu, 0xffffffffu);
L_8b924b:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8b9255u); CallRet r = e.call(0xb66c00u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_ConstructBorrowed
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    e.sw32(esp + 0x530u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8b926eu); CallRet r = e.call(0xb679b0u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_OpenCallFrame
    eax = e.r32(0xe188a8u);
    edi = e.r32(eax + 0x18ecu);
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x2u);
    esi = 0u;
    { u32 A = e.r32(eax + 0x1fe4u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x52cu, (u8)ebx);
    if (zf) goto L_8b92c1;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8b929bu); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x52cu, 0x3u);
    { e.retslot(esp - 4, 0x8b92aau); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x34u;
    edi = eax;
    e.sw8(esp + 0x52cu, (u8)ebx);
    { e.retslot(esp - 4, 0x8b92bcu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    esi = 0x1u;
L_8b92c1:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x38u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8b92d0u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x52cu, 0x4u);
    { e.retslot(esp - 4, 0x8b92dfu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8b92e9u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esp + 0x34u;
    e.sw8(esp + 0x52cu, 0x6u);
    { e.retslot(esp - 4, 0x8b92fau); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x4cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8b930cu); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x52cu, 0x7u);
    { e.retslot(esp - 4, 0x8b931bu); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x48u;
    esi = eax;
    e.sw8(esp + 0x52cu, 0x6u);
    { e.retslot(esp - 4, 0x8b932eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    edx = e.r32(0xe188a8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(edx + 0x21a0u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8b9346u); CallRet r = e.call(0x9103f0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_MissionScoring_SetSlotMissionScore
    ecx = esp + 0x20u;
    { e.retslot(esp - 4, 0x8b934fu); CallRet r = e.call(0xb66400u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_ResultCount
    esi = eax;
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x52cu, (u8)ebx);
    if (zf) goto L_8b9377;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8b9370u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8b9377u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8b9377:;
    ecx = esp + 0x20u;
    e.sw8(esp + 0x52cu, 0x1u);
    { e.retslot(esp - 4, 0x8b9388u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x5cu;
    e.sw32(esp + 0x52cu, 0xffffffffu);
    { e.retslot(esp - 4, 0x8b939cu); CallRet r = e.call(0xb669a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Close_00b669a0
    ecx = e.sr32(esp + 0x524u);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x520u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x8b93c0 BSP_LuaScoring_GetMissionScore: 136 lenh exe, ret 0x0
template <int PC, class E> CallRet l_8b93c0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc9f065u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x500u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
    ebp = 0u;
    { u32 V = 0x25u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebp);
    e.sw32(esp + 0x1cu, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8b93f8u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x14u);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8b9426;
    esi = e.sr32(esp + 0x10u);
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd14390u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8b9413u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8b941fu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8b9426u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8b9426:;
    edi = (u32)(edi | 0xffffffffu);
    { u8 A = e.r8(0xf8849cu), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_8b947a;
    e.w32(0xf8849cu, (u32)(e.r32(0xf8849cu) | 0x1u));
    { u32 V = 0xd11294u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    e.sw32(esp + 0x51cu, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8b944eu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(0xf88498u, ebp);
    if (zf) goto L_8b9473;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8b946cu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8b9473u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8b9473:;
    e.sw32(esp + 0x518u, edi);
L_8b947a:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8b9484u); CallRet r = e.call(0xb66c00u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_ConstructBorrowed
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    e.sw32(esp + 0x51cu, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8b949du); CallRet r = e.call(0xb679b0u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_OpenCallFrame
    ecx = e.r32(0xe188a8u);
    esi = e.r32(ecx + 0x18ecu);
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x2u);
    eax = 0u;
    { u32 A = e.r32(ecx + 0x1fe4u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x518u, (u8)ebx);
    if (zf) goto L_8b94f1;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8b94cbu); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x518u, 0x3u);
    { e.retslot(esp - 4, 0x8b94dau); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x34u;
    esi = eax;
    e.sw8(esp + 0x518u, (u8)ebx);
    { e.retslot(esp - 4, 0x8b94ecu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = 0x1u;
L_8b94f1:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x38u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8b9500u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x518u, 0x4u);
    { e.retslot(esp - 4, 0x8b950fu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8b9519u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esp + 0x34u;
    e.sw8(esp + 0x518u, 0x6u);
    { e.retslot(esp - 4, 0x8b952au); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.r32(0xe188a8u);
    ecx = e.r32(ecx + 0x21a0u);
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8b9541u); CallRet r = e.call(0x90c790u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_MissionScoring_GetSlotMissionScore
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8b954bu); CallRet r = e.call(0xb664b0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_PushInteger
    ecx = esp + 0x20u;
    { e.retslot(esp - 4, 0x8b9554u); CallRet r = e.call(0xb66400u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_ResultCount
    esi = eax;
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x518u, (u8)ebx);
    if (zf) goto L_8b957c;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8b9575u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8b957cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8b957c:;
    ecx = esp + 0x20u;
    e.sw8(esp + 0x518u, 0x1u);
    { e.retslot(esp - 4, 0x8b958du); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x48u;
    e.sw32(esp + 0x518u, edi);
    { e.retslot(esp - 4, 0x8b959du); CallRet r = e.call(0xb669a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Close_00b669a0
    ecx = e.sr32(esp + 0x510u);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x50cu);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x8c9f80 BSP_LuaGui_FindWidgetFromStringArg: 33 lenh exe, ret 0x0
template <int PC, class E> CallRet l_8c9f80(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca1a68u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8c9f9eu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x8u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8c9fa8u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esp + 0x4u;
    e.sw32(esp + 0x14u, 0x0u);
    { e.retslot(esp - 4, 0x8c9fb9u); CallRet r = e.call(0x8c8c20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_GuiManager_FindWidgetByDottedPath
    esi = eax;
    eax = e.sr32(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14u, 0xffffffffu);
    if (zf) goto L_8c9fe2;
    ecx = e.sr32(esp + 0x4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8c9fdbu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8c9fe2u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8c9fe2:;
    ecx = e.sr32(esp + 0xcu);
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x8cd440 BSP_LuaObjectives_Add: 621 lenh exe, ret 0x0
template <int PC, class E> CallRet l_8cd440(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca2150u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x584u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebp = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
    e.sw32(esp + 0x1cu, ebp);
    { u32 V = 0x1cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    e.sw32(esp + 0x54u, ebp);
    e.sw32(esp + 0x58u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cd482u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x50u);
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8cd4b0;
    edi = e.sr32(esp + 0x4cu);
    edi = (u32)(edi + 0x1u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd15684u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8cd49du); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8cd4a9u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8cd4b0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8cd4b0:;
    { u8 A = e.r8(0xf88898u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_8cd505;
    e.w32(0xf88898u, (u32)(e.r32(0xf88898u) | 0x1u));
    { u32 V = 0xd11294u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x50u;
    e.sw32(esp + 0x5a0u, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8cd4d5u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.sr32(esp + 0x50u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(0xf88894u, ebp);
    if (zf) goto L_8cd4fa;
    eax = e.sr32(esp + 0x4cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8cd4f3u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8cd4fau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8cd4fa:;
    e.sw32(esp + 0x59cu, 0xffffffffu);
L_8cd505:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xccu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8cd512u); CallRet r = e.call(0xb66c00u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_ConstructBorrowed
    eax = esp + 0x54u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xccu;
    e.sw32(esp + 0x5a0u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8cd52eu); CallRet r = e.call(0xb679b0u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_OpenCallFrame
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    e.sw8(esp + 0x5a4u, 0x2u);
    e.sw32(esp + 0x24u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cd549u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x59cu, 0x3u);
    { e.retslot(esp - 4, 0x8cd558u); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    ecx = esp + 0x20u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0x59cu, 0x2u);
    { e.retslot(esp - 4, 0x8cd56bu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8cd5d6;
    esi = 0x18ccu;
L_8cd574:;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x24u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cd584u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = e.r32(0xe188a8u);
    ecx = e.r32(esi + ecx);
    edi = e.r32(ecx + 0x28u);
    ecx = eax;
    e.sw8(esp + 0x59cu, 0x4u);
    { e.retslot(esp - 4, 0x8cd59fu); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ecx = esp + 0x20u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    e.sw8(esp + 0x59cu, 0x2u);
    { e.retslot(esp - 4, 0x8cd5b5u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8cd5c6;
    edx = 0x1u;
    ecx = ebp;
    { u32 A = edx; edx = A << (ecx & 31); }
    e.sw32(esp + 0x1cu, (u32)(e.sr32(esp + 0x1cu) | edx));
L_8cd5c6:;
    esi = (u32)(esi + 0x4u);
    ebp = (u32)(ebp + 0x1u);
    { u32 A = esi, B = (u32)(0x18ecu); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_8cd574; }
    ebp = 0u;
L_8cd5d6:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cd5e6u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x59cu, 0x5u);
    { e.retslot(esp - 4, 0x8cd5f5u); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    ecx = esp + 0x20u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0x59cu, 0x2u);
    { e.retslot(esp - 4, 0x8cd608u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8cd64c;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cd61cu); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x59cu, 0x6u);
    { e.retslot(esp - 4, 0x8cd62bu); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = eax;
    edx = 0x1u;
    { u32 A = edx; edx = A << (ecx & 31); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0x59cu, 0x2u);
    eax = (u32)(u16)edx;
    e.sw32(esp + 0x1cu, eax);
    { e.retslot(esp - 4, 0x8cd64cu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_8cd64c:;
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cd65fu); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x59cu, 0x7u);
    { e.retslot(esp - 4, 0x8cd66eu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    esi = eax;
    e.sw32(esp + 0x34u, ebp);
    e.sw32(esp + 0x38u, ebp);
    edx = eax + 0x1u;
    goto L_8cd680;
L_8cd680:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_8cd680; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cd697u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x38u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8cd6b1;
    edx = e.sr32(esp + 0x34u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8cd6aeu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_8cd6b1:;
    ecx = esp + 0xa0u;
    e.sw8(esp + 0x59cu, 0x9u);
    { e.retslot(esp - 4, 0x8cd6c5u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xb8u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cd6d8u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x59cu, 0xau);
    { e.retslot(esp - 4, 0x8cd6e7u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    esi = eax;
    e.sw32(esp + 0x68u, ebp);
    e.sw32(esp + 0x6cu, ebp);
    edx = eax + 0x1u;
L_8cd6f4:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_8cd6f4; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x70u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cd70bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x6cu);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8cd725;
    ecx = e.sr32(esp + 0x68u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8cd722u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_8cd725:;
    ecx = esp + 0xb4u;
    e.sw8(esp + 0x59cu, 0xcu);
    { e.retslot(esp - 4, 0x8cd739u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x24u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cd749u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x59cu, 0xdu);
    esi = 0x5u;
    { e.retslot(esp - 4, 0x8cd75du); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    esp = (u32)(esp - 0x8u);
    edi = esp;
    e.w32(edi, ebp);
    e.w32(edi + 0x4u, ebp);
    ebx = eax;
    e.sw32(esp + 0x78u, esp);
    ebp = eax + 0x1u;
L_8cd770:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_8cd770; }
    eax = (u32)(eax - ebp);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cd785u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.r32(edi + 0x4u);
    ebp = 0u;
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8cd79e;
    edi = e.r32(edi);
    edi = (u32)(edi + 0x1u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x8cd79bu); CallRet r = e.call(0xbf7680u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_8cd79e:;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cd7a3u); CallRet r = e.call(0x8dbf40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ObjectiveKind_FromName
    ecx = esp + 0x20u;
    e.sw32(esp + 0x70u, eax);
    e.sw8(esp + 0x59cu, 0xcu);
    { e.retslot(esp - 4, 0x8cd7b8u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x54u;
    e.sw8(esp + 0x74u, 0x0u);
    { e.retslot(esp - 4, 0x8cd7c6u); CallRet r = e.call(0xb663f0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_NativeTaggedB6_ReadDword0C_00b663f0
    { u32 A = eax, B = (u32)(0x5u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_8cd7fb;
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cd7dbu); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x59cu, 0xeu);
    e.sw32(esp + 0x18u, 0x1u);
    { e.retslot(esp - 4, 0x8cd7f2u); CallRet r = e.call(0xb66000u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsBoolean
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x17u, 0x1u);
    if (!zf) goto L_8cd800;
L_8cd7fb:;
    e.sw8(esp + 0x17u, 0x0u);
L_8cd800:;
    ebx = e.sr32(esp + 0x18u);
    { u8 A = (u8)ebx, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x59cu, 0xcu);
    if (zf) goto L_8cd820;
    ecx = esp + 0x20u;
    ebx = (u32)(ebx & 0xfffffffeu);
    { e.retslot(esp - 4, 0x8cd820u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_8cd820:;
    { u8 A = e.sr8(esp + 0x17u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8cd860;
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cd837u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x59cu, 0xfu);
    esi = 0x6u;
    { e.retslot(esp - 4, 0x8cd84bu); CallRet r = e.call(0xb66250u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetBoolean
    ecx = esp + 0x20u;
    e.sw8(esp + 0x74u, (u8)eax);
    e.sw8(esp + 0x59cu, 0xcu);
    { e.retslot(esp - 4, 0x8cd860u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_8cd860:;
    e.sw32(esp + 0x40u, ebp);
    e.sw32(esp + 0x44u, ebp);
    e.sw32(esp + 0x48u, ebp);
    ecx = esp + 0x54u;
    e.sw8(esp + 0x59cu, 0x10u);
    { e.retslot(esp - 4, 0x8cd87du); CallRet r = e.call(0xb663f0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_NativeTaggedB6_ReadDword0C_00b663f0
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_8cdadc;
    edi = 0x12u;
    ebx = ebx;
L_8cd890:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x90u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cd8a2u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ebx = (u32)(ebx | 0x2u);
    ecx = eax;
    e.sw8(esp + 0x59cu, 0x11u);
    e.sw32(esp + 0x18u, ebx);
    { e.retslot(esp - 4, 0x8cd8b8u); CallRet r = e.call(0x8889c0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaValue_IsEntityHandle
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_8cd8e9;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cd8cbu); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ebx = (u32)(ebx | 0x4u);
    ecx = eax;
    e.sw32(esp + 0x59cu, edi);
    e.sw32(esp + 0x18u, ebx);
    { e.retslot(esp - 4, 0x8cd8e0u); CallRet r = e.call(0x88b840u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsVector3Table_0088b840
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x17u, 0x0u);
    if (zf) goto L_8cd8ee;
L_8cd8e9:;
    e.sw8(esp + 0x17u, 0x1u);
L_8cd8ee:;
    { u8 A = (u8)ebx, B = (u8)(0x4u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x59cu, 0x11u);
    if (zf) goto L_8cd90e;
    ebx = (u32)(ebx & 0xfffffffbu);
    ecx = esp + 0x20u;
    e.sw32(esp + 0x18u, ebx);
    { e.retslot(esp - 4, 0x8cd90eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_8cd90e:;
    { u8 A = (u8)ebx, B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x59cu, 0x10u);
    if (zf) goto L_8cd931;
    ebx = (u32)(ebx & 0xfffffffdu);
    ecx = esp + 0x8cu;
    e.sw32(esp + 0x18u, ebx);
    { e.retslot(esp - 4, 0x8cd931u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_8cd931:;
    { u8 A = e.sr8(esp + 0x17u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8cd96f;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cd947u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    e.sw8(esp + 0x5a0u, 0x13u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8cd959u); CallRet r = e.call(0x442220u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObjectVector_PushBack
    ecx = esp + 0x20u;
    e.sw8(esp + 0x59cu, 0x10u);
    { e.retslot(esp - 4, 0x8cd96au); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    goto L_8cdac8;
L_8cd96f:;
    ecx = esp + 0x78u;
    { e.retslot(esp - 4, 0x8cd978u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x8cu;
    e.sw8(esp + 0x59cu, 0x14u);
    { e.retslot(esp - 4, 0x8cd98cu); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x24u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    e.sw8(esp + 0x5a4u, 0x15u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cd9a3u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = esp + 0x8cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x7cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x5a4u, 0x16u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cd9bfu); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    ecx = esp + 0x20u;
    e.sw8(esp + 0x59cu, 0x15u);
    { e.retslot(esp - 4, 0x8cd9d0u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cd9dfu); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = esp + 0x78u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x5a0u, 0x18u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8cd9f3u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x20u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    e.sw8(esp + 0x59cu, 0x15u);
    { e.retslot(esp - 4, 0x8cda09u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8cda9f;
L_8cda11:;
    edx = esp + 0x8cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8cda22u); CallRet r = e.call(0x442220u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObjectVector_PushBack
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cda31u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = esp + 0x8cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x7cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x5a4u, 0x17u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cda4du); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    ecx = esp + 0x20u;
    e.sw8(esp + 0x59cu, 0x15u);
    { e.retslot(esp - 4, 0x8cda5eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cda6du); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = esp + 0x78u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x5a0u, 0x18u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8cda81u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x20u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    e.sw8(esp + 0x59cu, 0x15u);
    { e.retslot(esp - 4, 0x8cda97u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_8cda11; }
L_8cda9f:;
    ecx = esp + 0x8cu;
    e.sw8(esp + 0x59cu, 0x14u);
    { e.retslot(esp - 4, 0x8cdab3u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x78u;
    e.sw8(esp + 0x59cu, 0x10u);
    { e.retslot(esp - 4, 0x8cdac4u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ebx = e.sr32(esp + 0x18u);
L_8cdac8:;
    ecx = esp + 0x54u;
    esi = (u32)(esi + 0x1u);
    { e.retslot(esp - 4, 0x8cdad4u); CallRet r = e.call(0xb663f0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_NativeTaggedB6_ReadDword0C_00b663f0
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_8cd890; }
L_8cdadc:;
    edx = (u32)e.sr16(esp + 0x1cu);
    ecx = 0u;
    e.sw32(esp + 0x18u, ecx);
    e.sw32(esp + 0x1cu, edx);
    ebp = 0x21a4u;
L_8cdaf0:;
    eax = 0x1u;
    { u32 A = eax; eax = A << (ecx & 31); }
    ecx = e.sr32(esp + 0x1cu);
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8cdc66;
    edx = e.r32(0xe188a8u);
    ecx = e.r32(edx + ebp);
    eax = e.sr32(esp + 0x74u);
    edx = e.sr32(esp + 0x70u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x70u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x40u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x8cdb25u); CallRet r = e.call(0x8e1f80u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_ObjectiveSet_Add
    edi = 0u;
    ebx = 0u;
L_8cdb30:;
    esi = e.sr32(esp + 0x40u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8cdc66;
    ecx = e.sr32(esp + 0x44u);
    ecx = (u32)(ecx - esi);
    eax = 0x66666667u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 3); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_8cdc66;
    ecx = esi + ebx;
    { e.retslot(esp - 4, 0x8cdb63u); CallRet r = e.call(0x8889c0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaValue_IsEntityHandle
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    esi = e.sr32(esp + 0x40u);
    if (zf) goto L_8cdbe6;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8cdb8a;
    ecx = e.sr32(esp + 0x44u);
    ecx = (u32)(ecx - esi);
    eax = 0x66666667u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 3); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_8cdb93;
L_8cdb8a:;
    { e.retslot(esp - 4, 0x8cdb8fu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    esi = e.sr32(esp + 0x40u);
L_8cdb93:;
    { u32 V = 0xcfad08u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x24u;
    ecx = esi + ebx;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cdba5u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x59cu, 0x19u);
    { e.retslot(esp - 4, 0x8cdbb4u); CallRet r = e.call(0xb662d0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_ToUserdata
    ecx = esp + 0x20u;
    esi = eax;
    e.sw8(esp + 0x59cu, 0x10u);
    { e.retslot(esp - 4, 0x8cdbc7u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    edx = e.r32(0xe188a8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(edx + ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cdbdbu); CallRet r = e.call(0x8df9b0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ObjectiveSet_AddUnitExpandingGroups
    edi = (u32)(edi + 0x1u);
    ebx = (u32)(ebx + 0x14u);
    e.tick(); goto L_8cdb30;
L_8cdbe6:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8cdc05;
    ecx = e.sr32(esp + 0x44u);
    ecx = (u32)(ecx - esi);
    eax = 0x66666667u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 3); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_8cdc0e;
L_8cdc05:;
    { e.retslot(esp - 4, 0x8cdc0au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    esi = e.sr32(esp + 0x40u);
L_8cdc0e:;
    edx = esi + ebx;
    ecx = esp + 0x78u;
    { e.retslot(esp - 4, 0x8cdc1au); CallRet r = e.call(0x888760u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_ReadVector3
    x0 = X{{e.sr32(esp + 0x78u), 0u, 0u, 0u}};
    esp = (u32)(esp - 0xcu);
    eax = esp;
    e.w32(eax, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x88u), 0u, 0u, 0u}};
    e.w32(eax + 0x4u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x8cu), 0u, 0u, 0u}};
    e.w32(eax + 0x8u, x0.u[0]);
    eax = e.r32(0xe188a8u);
    ecx = e.r32(eax + ebp);
    edx = esp + 0x40u;
    e.sw32(esp + 0x58u, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x8cdc5bu); CallRet r = e.call(0x8df5d0u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_ObjectiveSet_AddPositionToNamedObjective
    edi = (u32)(edi + 0x1u);
    ebx = (u32)(ebx + 0x14u);
    e.tick(); goto L_8cdb30;
L_8cdc66:;
    ecx = e.sr32(esp + 0x18u);
    ecx = (u32)(ecx + 0x1u);
    ebp = (u32)(ebp + 0x4u);
    { u32 A = ebp, B = (u32)(0x21c4u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x18u, ecx);
    if ((sf!=of)) { e.tick(); goto L_8cdaf0; }
    ecx = esp + 0x54u;
    { e.retslot(esp - 4, 0x8cdc89u); CallRet r = e.call(0xb66400u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_ResultCount
    esi = e.sr32(esp + 0x40u);
    ebx = 0u;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = eax;
    e.sw8(esp + 0x59cu, 0xcu);
    if (zf) goto L_8cdcc0;
    edi = e.sr32(esp + 0x44u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8cdcb7;
L_8cdca5:;
    ecx = esi;
    { e.retslot(esp - 4, 0x8cdcacu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    esi = (u32)(esi + 0x14u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_8cdca5; }
    esi = e.sr32(esp + 0x40u);
L_8cdcb7:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8cdcbdu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_8cdcc0:;
    ecx = e.sr32(esp + 0x6cu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x40u, ebx);
    e.sw32(esp + 0x44u, ebx);
    e.sw32(esp + 0x48u, ebx);
    e.sw8(esp + 0x59cu, 0x9u);
    if (zf) goto L_8cdcf3;
    eax = e.sr32(esp + 0x68u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8cdcecu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8cdcf3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8cdcf3:;
    ecx = e.sr32(esp + 0x38u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x59cu, 0x2u);
    if (zf) goto L_8cdd1a;
    eax = e.sr32(esp + 0x34u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8cdd13u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8cdd1au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8cdd1a:;
    ecx = esp + 0x54u;
    e.sw8(esp + 0x59cu, 0x1u);
    { e.retslot(esp - 4, 0x8cdd2bu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xc8u;
    e.sw32(esp + 0x59cu, 0xffffffffu);
    { e.retslot(esp - 4, 0x8cdd42u); CallRet r = e.call(0xb669a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Close_00b669a0
    ecx = e.sr32(esp + 0x594u);
    edi = e.sr32(esp); esp += 4;
    eax = ebp;
    e.fs_w32(0u, ecx);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x8cdd60 BSP_LuaObjectives_AddUnit: 517 lenh exe, ret 0x0
template <int PC, class E> CallRet l_8cdd60(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca229bu; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x55cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebp = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
    e.sw32(esp + 0x18u, ebp);
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.sw32(esp + 0x34u, ebp);
    e.sw32(esp + 0x38u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cdda2u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x30u);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8cddd0;
    esi = e.sr32(esp + 0x2cu);
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd156a4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8cddbdu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8cddc9u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8cddd0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8cddd0:;
    { u8 A = e.r8(0xf888a0u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_8cde25;
    e.w32(0xf888a0u, (u32)(e.r32(0xf888a0u) | 0x1u));
    { u32 V = 0xd11294u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    e.sw32(esp + 0x578u, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8cddf5u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.sr32(esp + 0x30u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(0xf8889cu, ebp);
    if (zf) goto L_8cde1a;
    eax = e.sr32(esp + 0x2cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8cde13u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8cde1au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8cde1a:;
    e.sw32(esp + 0x574u, 0xffffffffu);
L_8cde25:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa4u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8cde32u); CallRet r = e.call(0xb66c00u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_ConstructBorrowed
    eax = esp + 0x50u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa4u;
    e.sw32(esp + 0x578u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8cde4eu); CallRet r = e.call(0xb679b0u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_OpenCallFrame
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    e.sw8(esp + 0x57cu, 0x2u);
    e.sw32(esp + 0x20u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cde69u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x574u, 0x3u);
    { e.retslot(esp - 4, 0x8cde78u); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    ecx = esp + 0x3cu;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0x574u, 0x2u);
    { e.retslot(esp - 4, 0x8cde8bu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8cdef6;
    esi = 0x18ccu;
L_8cde94:;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x40u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cdea4u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = e.r32(0xe188a8u);
    ecx = e.r32(esi + ecx);
    edi = e.r32(ecx + 0x28u);
    ecx = eax;
    e.sw8(esp + 0x574u, 0x4u);
    { e.retslot(esp - 4, 0x8cdebfu); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ecx = esp + 0x3cu;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    e.sw8(esp + 0x574u, 0x2u);
    { e.retslot(esp - 4, 0x8cded5u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8cdee6;
    edx = 0x1u;
    ecx = ebp;
    { u32 A = edx; edx = A << (ecx & 31); }
    e.sw32(esp + 0x18u, (u32)(e.sr32(esp + 0x18u) | edx));
L_8cdee6:;
    esi = (u32)(esi + 0x4u);
    ebp = (u32)(ebp + 0x1u);
    { u32 A = esi, B = (u32)(0x18ecu); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_8cde94; }
    ebp = 0u;
L_8cdef6:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x7cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cdf06u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ebx = 0x1u;
    ecx = eax;
    e.sw8(esp + 0x574u, 0x5u);
    e.sw32(esp + 0x14u, ebx);
    { e.retslot(esp - 4, 0x8cdf1eu); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8cdf72;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cdf31u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw32(esp + 0x574u, 0x6u);
    e.sw32(esp + 0x14u, 0x3u);
    { e.retslot(esp - 4, 0x8cdf4bu); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    edx = e.r32(0xe188a8u);
    eax = e.r32(edx + eax * 4 + 0x18ccu);
    { u8 A = e.r8(eax + 0x8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8cdf6e;
    { u8 A = e.r8(eax + 0x9u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_8cdf6e;
    e.sw8(esp + 0x13u, (u8)ebx);
    ebx = e.sr32(esp + 0x14u);
    goto L_8cdf77;
L_8cdf6e:;
    ebx = e.sr32(esp + 0x14u);
L_8cdf72:;
    e.sw8(esp + 0x13u, 0x0u);
L_8cdf77:;
    { u8 A = (u8)ebx, B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x574u, 0x5u);
    if (zf) goto L_8cdf97;
    ebx = (u32)(ebx & 0xfffffffdu);
    ecx = esp + 0x3cu;
    e.sw32(esp + 0x14u, ebx);
    { e.retslot(esp - 4, 0x8cdf97u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_8cdf97:;
    { u8 A = (u8)ebx, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x574u, 0x2u);
    if (zf) goto L_8cdfb3;
    ecx = esp + 0x78u;
    ebx = (u32)(ebx & 0xfffffffeu);
    { e.retslot(esp - 4, 0x8cdfb3u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_8cdfb3:;
    { u8 A = e.sr8(esp + 0x13u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8cdffa;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x40u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cdfcau); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x574u, 0x7u);
    { e.retslot(esp - 4, 0x8cdfd9u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = eax;
    edx = 0x1u;
    { u32 A = edx; edx = A << (ecx & 31); }
    ecx = esp + 0x3cu;
    e.sw8(esp + 0x574u, 0x2u);
    eax = (u32)(u16)edx;
    e.sw32(esp + 0x18u, eax);
    { e.retslot(esp - 4, 0x8cdffau); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_8cdffa:;
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x90u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ce00du); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x574u, 0x8u);
    { e.retslot(esp - 4, 0x8ce01cu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    esi = eax;
    e.sw32(esp + 0x34u, ebp);
    e.sw32(esp + 0x38u, ebp);
    edx = eax + 0x1u;
L_8ce030:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_8ce030; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ce047u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x38u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8ce061;
    edx = e.sr32(esp + 0x34u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8ce05eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_8ce061:;
    ecx = esp + 0x8cu;
    e.sw8(esp + 0x574u, 0xau);
    { e.retslot(esp - 4, 0x8ce075u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    esi = 0x3u;
    e.sw32(esp + 0x20u, ebp);
    e.sw32(esp + 0x24u, ebp);
    e.sw32(esp + 0x28u, ebp);
    ecx = esp + 0x50u;
    e.sw8(esp + 0x574u, 0xbu);
    { e.retslot(esp - 4, 0x8ce097u); CallRet r = e.call(0xb663f0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_NativeTaggedB6_ReadDword0C_00b663f0
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_8ce2d9;
    edi = esi + 0xau;
L_8ce0a2:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x7cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ce0b1u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ebx = (u32)(ebx | 0x4u);
    ecx = eax;
    e.sw8(esp + 0x574u, 0xcu);
    e.sw32(esp + 0x14u, ebx);
    { e.retslot(esp - 4, 0x8ce0c7u); CallRet r = e.call(0x8889c0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaValue_IsEntityHandle
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_8ce0f8;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ce0dau); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ebx = (u32)(ebx | 0x8u);
    ecx = eax;
    e.sw32(esp + 0x574u, edi);
    e.sw32(esp + 0x14u, ebx);
    { e.retslot(esp - 4, 0x8ce0efu); CallRet r = e.call(0x88b840u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsVector3Table_0088b840
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x13u, 0x0u);
    if (zf) goto L_8ce0fd;
L_8ce0f8:;
    e.sw8(esp + 0x13u, 0x1u);
L_8ce0fd:;
    { u8 A = (u8)ebx, B = (u8)(0x8u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x574u, 0xcu);
    if (zf) goto L_8ce11d;
    ebx = (u32)(ebx & 0xfffffff7u);
    ecx = esp + 0x3cu;
    e.sw32(esp + 0x14u, ebx);
    { e.retslot(esp - 4, 0x8ce11du); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_8ce11d:;
    { u8 A = (u8)ebx, B = (u8)(0x4u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x574u, 0xbu);
    if (zf) goto L_8ce13d;
    ebx = (u32)(ebx & 0xfffffffbu);
    ecx = esp + 0x78u;
    e.sw32(esp + 0x14u, ebx);
    { e.retslot(esp - 4, 0x8ce13du); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_8ce13d:;
    { u8 A = e.sr8(esp + 0x13u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8ce17b;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x40u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ce153u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0x578u, 0xeu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8ce165u); CallRet r = e.call(0x442220u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObjectVector_PushBack
    ecx = esp + 0x3cu;
    e.sw8(esp + 0x574u, 0xbu);
    { e.retslot(esp - 4, 0x8ce176u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    goto L_8ce2c5;
L_8ce17b:;
    ecx = esp + 0x64u;
    { e.retslot(esp - 4, 0x8ce184u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x78u;
    e.sw8(esp + 0x574u, 0xfu);
    { e.retslot(esp - 4, 0x8ce195u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x40u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    e.sw8(esp + 0x57cu, 0x10u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ce1acu); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = esp + 0x78u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x68u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x57cu, 0x11u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ce1c5u); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    ecx = esp + 0x3cu;
    e.sw8(esp + 0x574u, 0x10u);
    { e.retslot(esp - 4, 0x8ce1d6u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x40u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ce1e5u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = esp + 0x64u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x578u, 0x13u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8ce1f9u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x3cu;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    e.sw8(esp + 0x574u, 0x10u);
    { e.retslot(esp - 4, 0x8ce20fu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8ce29f;
L_8ce217:;
    edx = esp + 0x78u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8ce225u); CallRet r = e.call(0x442220u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObjectVector_PushBack
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x40u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ce234u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = esp + 0x78u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x68u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x57cu, 0x12u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ce24du); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    ecx = esp + 0x3cu;
    e.sw8(esp + 0x574u, 0x10u);
    { e.retslot(esp - 4, 0x8ce25eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x40u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ce26du); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = esp + 0x64u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x578u, 0x13u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8ce281u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x3cu;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    e.sw8(esp + 0x574u, 0x10u);
    { e.retslot(esp - 4, 0x8ce297u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_8ce217; }
L_8ce29f:;
    ecx = esp + 0x78u;
    e.sw8(esp + 0x574u, 0xfu);
    { e.retslot(esp - 4, 0x8ce2b0u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x64u;
    e.sw8(esp + 0x574u, 0xbu);
    { e.retslot(esp - 4, 0x8ce2c1u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ebx = e.sr32(esp + 0x14u);
L_8ce2c5:;
    ecx = esp + 0x50u;
    esi = (u32)(esi + 0x1u);
    { e.retslot(esp - 4, 0x8ce2d1u); CallRet r = e.call(0xb663f0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_NativeTaggedB6_ReadDword0C_00b663f0
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_8ce0a2; }
L_8ce2d9:;
    edx = (u32)e.sr16(esp + 0x18u);
    esi = e.sr32(esp + 0x20u);
    ecx = 0u;
    e.sw32(esp + 0x14u, ecx);
    e.sw32(esp + 0x18u, edx);
    ebp = 0x21a4u;
L_8ce2f1:;
    eax = 0x1u;
    { u32 A = eax; eax = A << (ecx & 31); }
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8ce441;
    edi = 0u;
    ebx = 0u;
L_8ce308:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8ce441;
    ecx = e.sr32(esp + 0x24u);
    ecx = (u32)(ecx - esi);
    eax = 0x66666667u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 3); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_8ce441;
    ecx = esi + ebx;
    { e.retslot(esp - 4, 0x8ce337u); CallRet r = e.call(0x8889c0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaValue_IsEntityHandle
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    esi = e.sr32(esp + 0x20u);
    if (zf) goto L_8ce3c2;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8ce362;
    ecx = e.sr32(esp + 0x24u);
    ecx = (u32)(ecx - esi);
    eax = 0x66666667u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 3); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_8ce36b;
L_8ce362:;
    { e.retslot(esp - 4, 0x8ce367u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    esi = e.sr32(esp + 0x20u);
L_8ce36b:;
    { u32 V = 0xcfad08u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x40u;
    ecx = esi + ebx;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ce37du); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x574u, 0x14u);
    { e.retslot(esp - 4, 0x8ce38cu); CallRet r = e.call(0xb662d0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_ToUserdata
    ecx = esp + 0x3cu;
    esi = eax;
    e.sw8(esp + 0x574u, 0xbu);
    { e.retslot(esp - 4, 0x8ce39fu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.r32(0xe188a8u);
    ecx = e.r32(ecx + ebp);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x38u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ce3b3u); CallRet r = e.call(0x8df9b0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ObjectiveSet_AddUnitExpandingGroups
    esi = e.sr32(esp + 0x20u);
    edi = (u32)(edi + 0x1u);
    ebx = (u32)(ebx + 0x14u);
    e.tick(); goto L_8ce308;
L_8ce3c2:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8ce3e1;
    ecx = e.sr32(esp + 0x24u);
    ecx = (u32)(ecx - esi);
    eax = 0x66666667u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 3); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_8ce3ea;
L_8ce3e1:;
    { e.retslot(esp - 4, 0x8ce3e6u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    esi = e.sr32(esp + 0x20u);
L_8ce3ea:;
    edx = esi + ebx;
    ecx = esp + 0x64u;
    { e.retslot(esp - 4, 0x8ce3f6u); CallRet r = e.call(0x888760u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_ReadVector3
    x0 = X{{e.sr32(esp + 0x64u), 0u, 0u, 0u}};
    esp = (u32)(esp - 0xcu);
    eax = esp;
    e.w32(eax, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x74u), 0u, 0u, 0u}};
    e.w32(eax + 0x4u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x78u), 0u, 0u, 0u}};
    e.w32(eax + 0x8u, x0.u[0]);
    edx = e.r32(0xe188a8u);
    ecx = e.r32(edx + ebp);
    eax = esp + 0x40u;
    e.sw32(esp + 0x38u, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x8ce432u); CallRet r = e.call(0x8df5d0u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_ObjectiveSet_AddPositionToNamedObjective
    esi = e.sr32(esp + 0x20u);
    edi = (u32)(edi + 0x1u);
    ebx = (u32)(ebx + 0x14u);
    e.tick(); goto L_8ce308;
L_8ce441:;
    ecx = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + 0x1u);
    ebp = (u32)(ebp + 0x4u);
    { u32 A = ebp, B = (u32)(0x21c4u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x14u, ecx);
    if ((sf!=of)) { e.tick(); goto L_8ce2f1; }
    ecx = esp + 0x50u;
    { e.retslot(esp - 4, 0x8ce464u); CallRet r = e.call(0xb66400u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_ResultCount
    esi = e.sr32(esp + 0x20u);
    ebp = 0u;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = eax;
    e.sw8(esp + 0x574u, 0xau);
    if (zf) goto L_8ce49b;
    edi = e.sr32(esp + 0x24u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8ce492;
L_8ce480:;
    ecx = esi;
    { e.retslot(esp - 4, 0x8ce487u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    esi = (u32)(esi + 0x14u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_8ce480; }
    esi = e.sr32(esp + 0x20u);
L_8ce492:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8ce498u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_8ce49b:;
    ecx = e.sr32(esp + 0x38u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, ebp);
    e.sw32(esp + 0x24u, ebp);
    e.sw32(esp + 0x28u, ebp);
    e.sw8(esp + 0x574u, 0x2u);
    if (zf) goto L_8ce4ce;
    eax = e.sr32(esp + 0x34u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8ce4c7u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8ce4ceu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8ce4ce:;
    ecx = esp + 0x50u;
    e.sw8(esp + 0x574u, 0x1u);
    { e.retslot(esp - 4, 0x8ce4dfu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xa0u;
    e.sw32(esp + 0x574u, 0xffffffffu);
    { e.retslot(esp - 4, 0x8ce4f6u); CallRet r = e.call(0xb669a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Close_00b669a0
    ecx = e.sr32(esp + 0x56cu);
    edi = e.sr32(esp); esp += 4;
    eax = ebx;
    e.fs_w32(0u, ecx);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x8ce510 BSP_LuaObjectives_RemoveUnit: 517 lenh exe, ret 0x0
template <int PC, class E> CallRet l_8ce510(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca23ebu; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x55cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebp = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
    e.sw32(esp + 0x18u, ebp);
    { u32 V = 0x23u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.sw32(esp + 0x34u, ebp);
    e.sw32(esp + 0x38u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ce552u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x30u);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8ce580;
    esi = e.sr32(esp + 0x2cu);
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd156c8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8ce56du); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8ce579u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8ce580u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8ce580:;
    { u8 A = e.r8(0xf888a8u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_8ce5d5;
    e.w32(0xf888a8u, (u32)(e.r32(0xf888a8u) | 0x1u));
    { u32 V = 0xd11294u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    e.sw32(esp + 0x578u, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8ce5a5u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.sr32(esp + 0x30u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(0xf888a4u, ebp);
    if (zf) goto L_8ce5ca;
    eax = e.sr32(esp + 0x2cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8ce5c3u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8ce5cau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8ce5ca:;
    e.sw32(esp + 0x574u, 0xffffffffu);
L_8ce5d5:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa4u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8ce5e2u); CallRet r = e.call(0xb66c00u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_ConstructBorrowed
    eax = esp + 0x50u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa4u;
    e.sw32(esp + 0x578u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8ce5feu); CallRet r = e.call(0xb679b0u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_OpenCallFrame
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    e.sw8(esp + 0x57cu, 0x2u);
    e.sw32(esp + 0x20u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ce619u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x574u, 0x3u);
    { e.retslot(esp - 4, 0x8ce628u); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    ecx = esp + 0x3cu;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0x574u, 0x2u);
    { e.retslot(esp - 4, 0x8ce63bu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8ce6a6;
    esi = 0x18ccu;
L_8ce644:;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x40u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ce654u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = e.r32(0xe188a8u);
    ecx = e.r32(esi + ecx);
    edi = e.r32(ecx + 0x28u);
    ecx = eax;
    e.sw8(esp + 0x574u, 0x4u);
    { e.retslot(esp - 4, 0x8ce66fu); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ecx = esp + 0x3cu;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    e.sw8(esp + 0x574u, 0x2u);
    { e.retslot(esp - 4, 0x8ce685u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8ce696;
    edx = 0x1u;
    ecx = ebp;
    { u32 A = edx; edx = A << (ecx & 31); }
    e.sw32(esp + 0x18u, (u32)(e.sr32(esp + 0x18u) | edx));
L_8ce696:;
    esi = (u32)(esi + 0x4u);
    ebp = (u32)(ebp + 0x1u);
    { u32 A = esi, B = (u32)(0x18ecu); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_8ce644; }
    ebp = 0u;
L_8ce6a6:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x7cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ce6b6u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ebx = 0x1u;
    ecx = eax;
    e.sw8(esp + 0x574u, 0x5u);
    e.sw32(esp + 0x14u, ebx);
    { e.retslot(esp - 4, 0x8ce6ceu); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8ce722;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ce6e1u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw32(esp + 0x574u, 0x6u);
    e.sw32(esp + 0x14u, 0x3u);
    { e.retslot(esp - 4, 0x8ce6fbu); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    edx = e.r32(0xe188a8u);
    eax = e.r32(edx + eax * 4 + 0x18ccu);
    { u8 A = e.r8(eax + 0x8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8ce71e;
    { u8 A = e.r8(eax + 0x9u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_8ce71e;
    e.sw8(esp + 0x13u, (u8)ebx);
    ebx = e.sr32(esp + 0x14u);
    goto L_8ce727;
L_8ce71e:;
    ebx = e.sr32(esp + 0x14u);
L_8ce722:;
    e.sw8(esp + 0x13u, 0x0u);
L_8ce727:;
    { u8 A = (u8)ebx, B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x574u, 0x5u);
    if (zf) goto L_8ce747;
    ebx = (u32)(ebx & 0xfffffffdu);
    ecx = esp + 0x3cu;
    e.sw32(esp + 0x14u, ebx);
    { e.retslot(esp - 4, 0x8ce747u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_8ce747:;
    { u8 A = (u8)ebx, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x574u, 0x2u);
    if (zf) goto L_8ce763;
    ecx = esp + 0x78u;
    ebx = (u32)(ebx & 0xfffffffeu);
    { e.retslot(esp - 4, 0x8ce763u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_8ce763:;
    { u8 A = e.sr8(esp + 0x13u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8ce7aa;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x40u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ce77au); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x574u, 0x7u);
    { e.retslot(esp - 4, 0x8ce789u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = eax;
    edx = 0x1u;
    { u32 A = edx; edx = A << (ecx & 31); }
    ecx = esp + 0x3cu;
    e.sw8(esp + 0x574u, 0x2u);
    eax = (u32)(u16)edx;
    e.sw32(esp + 0x18u, eax);
    { e.retslot(esp - 4, 0x8ce7aau); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_8ce7aa:;
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x90u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ce7bdu); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x574u, 0x8u);
    { e.retslot(esp - 4, 0x8ce7ccu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    esi = eax;
    e.sw32(esp + 0x34u, ebp);
    e.sw32(esp + 0x38u, ebp);
    edx = eax + 0x1u;
L_8ce7e0:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_8ce7e0; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ce7f7u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x38u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8ce811;
    edx = e.sr32(esp + 0x34u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8ce80eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_8ce811:;
    ecx = esp + 0x8cu;
    e.sw8(esp + 0x574u, 0xau);
    { e.retslot(esp - 4, 0x8ce825u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    esi = 0x3u;
    e.sw32(esp + 0x20u, ebp);
    e.sw32(esp + 0x24u, ebp);
    e.sw32(esp + 0x28u, ebp);
    ecx = esp + 0x50u;
    e.sw8(esp + 0x574u, 0xbu);
    { e.retslot(esp - 4, 0x8ce847u); CallRet r = e.call(0xb663f0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_NativeTaggedB6_ReadDword0C_00b663f0
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_8cea89;
    edi = esi + 0xau;
L_8ce852:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x7cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ce861u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ebx = (u32)(ebx | 0x4u);
    ecx = eax;
    e.sw8(esp + 0x574u, 0xcu);
    e.sw32(esp + 0x14u, ebx);
    { e.retslot(esp - 4, 0x8ce877u); CallRet r = e.call(0x8889c0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaValue_IsEntityHandle
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_8ce8a8;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ce88au); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ebx = (u32)(ebx | 0x8u);
    ecx = eax;
    e.sw32(esp + 0x574u, edi);
    e.sw32(esp + 0x14u, ebx);
    { e.retslot(esp - 4, 0x8ce89fu); CallRet r = e.call(0x88b840u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsVector3Table_0088b840
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x13u, 0x0u);
    if (zf) goto L_8ce8ad;
L_8ce8a8:;
    e.sw8(esp + 0x13u, 0x1u);
L_8ce8ad:;
    { u8 A = (u8)ebx, B = (u8)(0x8u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x574u, 0xcu);
    if (zf) goto L_8ce8cd;
    ebx = (u32)(ebx & 0xfffffff7u);
    ecx = esp + 0x3cu;
    e.sw32(esp + 0x14u, ebx);
    { e.retslot(esp - 4, 0x8ce8cdu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_8ce8cd:;
    { u8 A = (u8)ebx, B = (u8)(0x4u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x574u, 0xbu);
    if (zf) goto L_8ce8ed;
    ebx = (u32)(ebx & 0xfffffffbu);
    ecx = esp + 0x78u;
    e.sw32(esp + 0x14u, ebx);
    { e.retslot(esp - 4, 0x8ce8edu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_8ce8ed:;
    { u8 A = e.sr8(esp + 0x13u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8ce92b;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x40u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ce903u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0x578u, 0xeu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8ce915u); CallRet r = e.call(0x442220u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObjectVector_PushBack
    ecx = esp + 0x3cu;
    e.sw8(esp + 0x574u, 0xbu);
    { e.retslot(esp - 4, 0x8ce926u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    goto L_8cea75;
L_8ce92b:;
    ecx = esp + 0x64u;
    { e.retslot(esp - 4, 0x8ce934u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x78u;
    e.sw8(esp + 0x574u, 0xfu);
    { e.retslot(esp - 4, 0x8ce945u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x40u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    e.sw8(esp + 0x57cu, 0x10u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ce95cu); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = esp + 0x78u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x68u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x57cu, 0x11u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ce975u); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    ecx = esp + 0x3cu;
    e.sw8(esp + 0x574u, 0x10u);
    { e.retslot(esp - 4, 0x8ce986u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x40u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ce995u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = esp + 0x64u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x578u, 0x13u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8ce9a9u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x3cu;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    e.sw8(esp + 0x574u, 0x10u);
    { e.retslot(esp - 4, 0x8ce9bfu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8cea4f;
L_8ce9c7:;
    edx = esp + 0x78u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8ce9d5u); CallRet r = e.call(0x442220u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObjectVector_PushBack
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x40u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ce9e4u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = esp + 0x78u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x68u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x57cu, 0x12u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ce9fdu); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    ecx = esp + 0x3cu;
    e.sw8(esp + 0x574u, 0x10u);
    { e.retslot(esp - 4, 0x8cea0eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x40u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cea1du); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = esp + 0x64u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x578u, 0x13u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8cea31u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x3cu;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    e.sw8(esp + 0x574u, 0x10u);
    { e.retslot(esp - 4, 0x8cea47u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_8ce9c7; }
L_8cea4f:;
    ecx = esp + 0x78u;
    e.sw8(esp + 0x574u, 0xfu);
    { e.retslot(esp - 4, 0x8cea60u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x64u;
    e.sw8(esp + 0x574u, 0xbu);
    { e.retslot(esp - 4, 0x8cea71u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ebx = e.sr32(esp + 0x14u);
L_8cea75:;
    ecx = esp + 0x50u;
    esi = (u32)(esi + 0x1u);
    { e.retslot(esp - 4, 0x8cea81u); CallRet r = e.call(0xb663f0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_NativeTaggedB6_ReadDword0C_00b663f0
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_8ce852; }
L_8cea89:;
    edx = (u32)e.sr16(esp + 0x18u);
    esi = e.sr32(esp + 0x20u);
    ecx = 0u;
    e.sw32(esp + 0x14u, ecx);
    e.sw32(esp + 0x18u, edx);
    ebp = 0x21a4u;
L_8ceaa1:;
    eax = 0x1u;
    { u32 A = eax; eax = A << (ecx & 31); }
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8cebf1;
    edi = 0u;
    ebx = 0u;
L_8ceab8:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8cebf1;
    ecx = e.sr32(esp + 0x24u);
    ecx = (u32)(ecx - esi);
    eax = 0x66666667u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 3); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_8cebf1;
    ecx = esi + ebx;
    { e.retslot(esp - 4, 0x8ceae7u); CallRet r = e.call(0x8889c0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaValue_IsEntityHandle
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    esi = e.sr32(esp + 0x20u);
    if (zf) goto L_8ceb72;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8ceb12;
    ecx = e.sr32(esp + 0x24u);
    ecx = (u32)(ecx - esi);
    eax = 0x66666667u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 3); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_8ceb1b;
L_8ceb12:;
    { e.retslot(esp - 4, 0x8ceb17u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    esi = e.sr32(esp + 0x20u);
L_8ceb1b:;
    { u32 V = 0xcfad08u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x40u;
    ecx = esi + ebx;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ceb2du); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x574u, 0x14u);
    { e.retslot(esp - 4, 0x8ceb3cu); CallRet r = e.call(0xb662d0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_ToUserdata
    ecx = esp + 0x3cu;
    esi = eax;
    e.sw8(esp + 0x574u, 0xbu);
    { e.retslot(esp - 4, 0x8ceb4fu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.r32(0xe188a8u);
    ecx = e.r32(ecx + ebp);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x38u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ceb63u); CallRet r = e.call(0x8dfc00u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ObjectiveSet_RemoveUnitExpandingGroups
    esi = e.sr32(esp + 0x20u);
    edi = (u32)(edi + 0x1u);
    ebx = (u32)(ebx + 0x14u);
    e.tick(); goto L_8ceab8;
L_8ceb72:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8ceb91;
    ecx = e.sr32(esp + 0x24u);
    ecx = (u32)(ecx - esi);
    eax = 0x66666667u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 3); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_8ceb9a;
L_8ceb91:;
    { e.retslot(esp - 4, 0x8ceb96u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    esi = e.sr32(esp + 0x20u);
L_8ceb9a:;
    edx = esi + ebx;
    ecx = esp + 0x64u;
    { e.retslot(esp - 4, 0x8ceba6u); CallRet r = e.call(0x888760u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_ReadVector3
    x0 = X{{e.sr32(esp + 0x64u), 0u, 0u, 0u}};
    esp = (u32)(esp - 0xcu);
    eax = esp;
    e.w32(eax, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x74u), 0u, 0u, 0u}};
    e.w32(eax + 0x4u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x78u), 0u, 0u, 0u}};
    e.w32(eax + 0x8u, x0.u[0]);
    edx = e.r32(0xe188a8u);
    ecx = e.r32(edx + ebp);
    eax = esp + 0x40u;
    e.sw32(esp + 0x38u, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x8cebe2u); CallRet r = e.call(0x8ddd30u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_ObjectiveSet_RemovePositionFromNamedObjective
    esi = e.sr32(esp + 0x20u);
    edi = (u32)(edi + 0x1u);
    ebx = (u32)(ebx + 0x14u);
    e.tick(); goto L_8ceab8;
L_8cebf1:;
    ecx = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + 0x1u);
    ebp = (u32)(ebp + 0x4u);
    { u32 A = ebp, B = (u32)(0x21c4u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x14u, ecx);
    if ((sf!=of)) { e.tick(); goto L_8ceaa1; }
    ecx = esp + 0x50u;
    { e.retslot(esp - 4, 0x8cec14u); CallRet r = e.call(0xb66400u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_ResultCount
    esi = e.sr32(esp + 0x20u);
    ebp = 0u;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = eax;
    e.sw8(esp + 0x574u, 0xau);
    if (zf) goto L_8cec4b;
    edi = e.sr32(esp + 0x24u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8cec42;
L_8cec30:;
    ecx = esi;
    { e.retslot(esp - 4, 0x8cec37u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    esi = (u32)(esi + 0x14u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_8cec30; }
    esi = e.sr32(esp + 0x20u);
L_8cec42:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8cec48u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_8cec4b:;
    ecx = e.sr32(esp + 0x38u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, ebp);
    e.sw32(esp + 0x24u, ebp);
    e.sw32(esp + 0x28u, ebp);
    e.sw8(esp + 0x574u, 0x2u);
    if (zf) goto L_8cec7e;
    eax = e.sr32(esp + 0x34u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8cec77u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8cec7eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8cec7e:;
    ecx = esp + 0x50u;
    e.sw8(esp + 0x574u, 0x1u);
    { e.retslot(esp - 4, 0x8cec8fu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xa0u;
    e.sw32(esp + 0x574u, 0xffffffffu);
    { e.retslot(esp - 4, 0x8ceca6u); CallRet r = e.call(0xb669a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Close_00b669a0
    ecx = e.sr32(esp + 0x56cu);
    edi = e.sr32(esp); esp += 4;
    eax = ebx;
    e.fs_w32(0u, ecx);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x8cefc0 BSP_LuaBinding_GetPayload: 259 lenh exe, ret 0x0
template <int PC, class E> CallRet l_8cefc0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca24c6u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x534u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
    ebp = 0u;
    { u32 V = 0x18u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x1cu, ebp);
    e.sw32(esp + 0x20u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ceffeu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x18u);
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8cf02c;
    edi = e.sr32(esp + 0x14u);
    edi = (u32)(edi + 0x1u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd15708u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8cf019u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8cf025u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8cf02cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8cf02c:;
    { u8 A = e.r8(0xf888b8u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_8cf081;
    e.w32(0xf888b8u, (u32)(e.r32(0xf888b8u) | 0x1u));
    { u32 V = 0xd11294u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x550u, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8cf051u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(0xf888b4u, ebp);
    if (zf) goto L_8cf076;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8cf06fu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8cf076u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8cf076:;
    e.sw32(esp + 0x54cu, 0xffffffffu);
L_8cf081:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x7cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8cf08bu); CallRet r = e.call(0xb66c00u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_ConstructBorrowed
    eax = esp + 0x34u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x7cu;
    e.sw32(esp + 0x550u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8cf0a4u); CallRet r = e.call(0xb679b0u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_OpenCallFrame
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x2u);
    ecx = esp + 0x3cu;
    e.sw8(esp + 0x554u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cf0bcu); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x54cu, 0x3u);
    { e.retslot(esp - 4, 0x8cf0cbu); CallRet r = e.call(0x888aa0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ObjectHandle_FromLuaTable
    esi = eax;
    ecx = esp + 0x48u;
    e.sw32(esp + 0x14u, esi);
    e.sw8(esp + 0x54cu, (u8)ebx);
    { e.retslot(esp - 4, 0x8cf0e1u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    e.sw32(esp + 0x20u, ebp);
    e.sw32(esp + 0x24u, ebp);
    e.sw32(esp + 0x28u, ebp);
    edx = e.r32(esi);
    eax = e.r32(edx + 0x5cu);
    { u32 V = 0x18u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0x550u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8cf100u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8cf144;
    edi = 0u;
    { u32 A = e.r32(esi + 0x3ccu), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_8cf152;
    ebp = esi + 0x3d0u;
L_8cf114:;
    { u32 A = edi, B = (u32)(0x4u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) goto L_8cf11e;
    eax = e.sr32(ebp);
    goto L_8cf120;
L_8cf11e:;
    eax = 0u;
L_8cf120:;
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x18u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8cf132u); CallRet r = e.call(0x4323d0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PointerVector_PushBack
    edi = (u32)(edi + 0x1u);
    ebp = (u32)(ebp + 0x4u);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x3ccu)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_8cf114; }
    ebp = 0u;
    goto L_8cf152;
L_8cf144:;
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8cf152u); CallRet r = e.call(0x4323d0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PointerVector_PushBack
L_8cf152:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x4cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cf162u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x54cu, 0x5u);
    { e.retslot(esp - 4, 0x8cf171u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x48u;
    e.sw32(esp + 0x14u, eax);
    e.sw8(esp + 0x54cu, 0x4u);
    { e.retslot(esp - 4, 0x8cf186u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    goto L_8cf190;
L_8cf190:;
    edx = e.sr32(esp + 0x20u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8cf2dc;
    esi = e.sr32(esp + 0x24u);
    eax = esi;
    eax = (u32)(eax - edx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_8cf2dc;
    ebx = e.r32(edx + ebp * 4);
    edi = e.r32(ebx + 0x48u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, edi);
    if (zf) goto L_8cf218;
    goto L_8cf1c4;
L_8cf1c0:;
    edx = e.sr32(esp + 0x20u);
L_8cf1c4:;
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8cf1e9;
    ecx = e.sr32(esp + 0x28u);
    eax = esi;
    eax = (u32)(eax - edx);
    ecx = (u32)(ecx - edx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); ecx = R; }
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_8cf1e9;
    eax = esi;
    e.w32(esi, edi);
    esi = eax + 0x4u;
    e.sw32(esp + 0x24u, esi);
    goto L_8cf20d;
L_8cf1e9:;
    { u32 A = edx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_8cf1f2;
    { e.retslot(esp - 4, 0x8cf1f2u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_8cf1f2:;
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x68u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x8cf209u); CallRet r = e.call(0x4322d0u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    esi = e.sr32(esp + 0x24u);
L_8cf20d:;
    edi = e.r32(edi + 0x44u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, edi);
    if (!zf) { e.tick(); goto L_8cf1c0; }
L_8cf218:;
    eax = e.r32(ebx);
    edx = e.r32(eax + 0x5cu);
    { u32 V = 0x2au; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8cf223u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8cf236;
    eax = e.sr32(esp + 0x14u);
    eax = (u32)(eax - 0x1u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x14u, eax);
    if ((zf||sf!=of)) goto L_8cf23e;
L_8cf236:;
    ebp = (u32)(ebp + 0x1u);
    e.tick(); goto L_8cf190;
L_8cf23e:;
    eax = (u32)e.r16(ebx + 0x174u);
    eax = (u32)(u16)eax;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8cf252u); CallRet r = e.call(0x4260b0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_FromInt
    esi = eax;
    { u32 V = 0xce7494u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x68u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    e.sw8(esp + 0x554u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cf26fu); CallRet r = e.call(0xb67910u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByLiteral
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x4cu;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x7u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x554u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8cf285u); CallRet r = e.call(0xb678e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByNativeString
    ecx = eax;
    e.sw8(esp + 0x54cu, 0x8u);
    { e.retslot(esp - 4, 0x8cf294u); CallRet r = e.call(0xb663d0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_PushValue
    ecx = esp + 0x48u;
    e.sw8(esp + 0x54cu, (u8)ebx);
    { e.retslot(esp - 4, 0x8cf2a4u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x64u;
    e.sw8(esp + 0x54cu, 0x6u);
    { e.retslot(esp - 4, 0x8cf2b5u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = e.sr32(esp + 0x30u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x54cu, 0x4u);
    if (zf) goto L_8cf2dc;
    ecx = e.sr32(esp + 0x2cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8cf2d5u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8cf2dcu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8cf2dc:;
    ecx = esp + 0x34u;
    { e.retslot(esp - 4, 0x8cf2e5u); CallRet r = e.call(0xb66400u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_ResultCount
    esi = eax;
    eax = e.sr32(esp + 0x20u);
    edi = 0u;
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8cf2fa;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8cf2f7u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_8cf2fa:;
    ecx = esp + 0x34u;
    e.sw32(esp + 0x20u, edi);
    e.sw32(esp + 0x24u, edi);
    e.sw32(esp + 0x28u, edi);
    e.sw8(esp + 0x54cu, 0x1u);
    { e.retslot(esp - 4, 0x8cf317u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x78u;
    e.sw32(esp + 0x54cu, 0xffffffffu);
    { e.retslot(esp - 4, 0x8cf32bu); CallRet r = e.call(0xb669a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Close_00b669a0
    ecx = e.sr32(esp + 0x544u);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    e.fs_w32(0u, ecx);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x8da130 BSP_Objective_IsActive: 4 lenh exe, ret 0x0
template <int PC, class E> CallRet l_8da130(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 A = e.r32(ecx + 0x1cu), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x8da140 BSP_Objective_IsShownInHud: 7 lenh exe, ret 0x0
template <int PC, class E> CallRet l_8da140(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 A = e.r32(ecx + 0x18u), B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = 0x1u;
    if (!zf) goto L_8da152;
    { u32 A = e.r32(ecx + 0x1cu), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8da152;
    eax = 0u;
L_8da152:;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x8da170 BSP_objective_forward_slot04_008da170: 3 lenh exe, ret 0x0
template <int PC, class E> CallRet l_8da170(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(ecx);
    eax = e.r32(eax + 0x4u);
    { e.ret_esp(esp + 4u); return e.call(eax, ecx, nullptr, 0, RET_EAX, edx); }   // jmp 
}

// 0x8dacd0 BSP_ObjectiveEntry_IsRevealedToLocalSide_Provisional: 26 lenh exe, ret 0x0
template <int PC, class E> CallRet l_8dacd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    ecx = e.r32(ecx);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8dad1f;
    edx = e.r32(0xe188a8u);
    eax = e.r32(edx + 0x18ecu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf!=of)) goto L_8dad1c;
    { u32 A = eax, B = (u32)(0x7u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_8dad1c;
    eax = e.r32(edx + eax * 4 + 0x18ccu);
    edx = e.r32(eax + 0x28u);
    edx = edx * 0x34u;
    { u8 A = e.r8(edx + ecx + 0x1f8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    eax = edx + ecx + 0x1e8u;
    if (zf) goto L_8dad0e;
    eax = e.r32(eax + 0x8u);
    goto L_8dad11;
L_8dad0e:;
    eax = e.r32(eax + 0x4u);
L_8dad11:;
    { u32 A = eax, B = (u32)(0x2u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_8dad1c;
    eax = 0x1u;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_8dad1c:;
    eax = 0u;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_8dad1f:;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x8dad30 BSP_ObjectiveEntry_GetPosition: 21 lenh exe, ret 0x4
template <int PC, class E> CallRet l_8dad30(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(ecx);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8dad4e;
    edx = e.r32(eax);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x8u);
    ecx = eax;
    eax = e.r32(edx + 0xc4u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8dad48u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_8dad4e:;
    s0 = ld(e.rf(ecx + 0x4u));
    eax = e.sr32(esp + 0x4u);
    e.wf(eax, st32(s0));
    s0 = ld(e.rf(ecx + 0x8u));
    e.wf(eax + 0x4u, st32(s0));
    s0 = ld(e.rf(ecx + 0xcu));
    e.wf(eax + 0x8u, st32(s0));
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x8dbf40 BSP_ObjectiveKind_FromName: 75 lenh exe, ret 0x8
template <int PC, class E> CallRet l_8dbf40(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.fs_r32(0u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca33f8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x20u);
    ebx = e.sr32(esp + 0x1cu);
    edi = 0u;
L_8dbf62:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = e.r32(edi * 4 + 0xe0c948u);
    if (!zf) goto L_8dbfb6;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8dbf81;
    edx = eax + 0x1u;
L_8dbf74:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_8dbf74; }
    { u32 A = eax, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; eax = R; (void)R; }
    if (!zf) goto L_8dbfd3;
L_8dbf81:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14u, 0xffffffffu);
    if (zf) goto L_8dbfa0;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebx = (u32)(ebx + 0x1u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8dbf99u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8dbfa0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8dbfa0:;
    eax = edi;
    ecx = e.sr32(esp + 0xcu);
    e.fs_w32(0u, ecx);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
L_8dbfb6:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_8dbfc0;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_8dbf81; }
    goto L_8dbfd3;
L_8dbfc0:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8dbfc7u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_8dbf81; }
L_8dbfd3:;
    edi = (u32)(edi + 0x1u);
    { u32 A = edi, B = (u32)(0x6u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_8dbf62; }
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14u, 0xffffffffu);
    if (zf) goto L_8dbffa;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebx = (u32)(ebx + 0x1u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8dbff3u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8dbffau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8dbffa:;
    ecx = e.sr32(esp + 0xcu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    eax = 0x6u;
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x8dd5c0 BSP_Objective_Construct: 78 lenh exe, ret 0x10
template <int PC, class E> CallRet l_8dd5c0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca3581u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = esi + 0x4u;
    eax = 0u;
    e.w32(esi, 0xd16038u);
    e.sw32(esp + 0x10u, esi);
    e.w32(edi, eax);
    e.w32(edi + 0x4u, eax);
    ebx = esi + 0xcu;
    e.sw32(esp + 0x1cu, eax);
    e.w32(ebx, eax);
    e.w32(ebx + 0x4u, eax);
    ebp = esi + 0x20u;
    ecx = ebp;
    e.sw8(esp + 0x1cu, 0x1u);
    { e.retslot(esp - 4, 0x8dd60bu); CallRet r = e.call(0x8db4f0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_PointerList_AllocateSentinel_008db4f0
    e.w32(ebp + 0x4u, eax);
    e.w32(ebp + 0x8u, 0x0u);
    ebp = e.sr32(esp + 0x24u);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1cu, 0x2u);
    if (zf) goto L_8dd648;
    eax = e.r32(ebp);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8dd62fu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebp), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8dd648;
    ecx = e.r32(edi);
    edx = e.r32(ebp + 0x4u);
    eax = e.r32(edi + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8dd645u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_8dd648:;
    edi = e.sr32(esp + 0x28u);
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8dd674;
    ecx = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8dd65cu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8dd674;
    edx = e.r32(ebx);
    eax = e.r32(edi + 0x4u);
    ecx = e.r32(ebx + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8dd671u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_8dd674:;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.sr8(esp + 0x30u));
    edx = e.sr32(esp + 0x2cu);
    ecx = e.sr32(esp + 0x14u);
    e.w8(esi + 0x14u, (u8)eax);
    edi = e.sr32(esp); esp += 4;
    e.w32(esi + 0x18u, edx);
    e.w32(esi + 0x1cu, 0x0u);
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0x8ddbe0 BSP_ObjectiveSync_DescribeObjectives: 117 lenh exe, ret 0x4
template <int PC, class E> CallRet l_8ddbe0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x14u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x24u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xd160ecu);
    eax = e.r32(esi);
    edx = e.r32(eax + 0x4u);
    ebx = ecx;
    ecx = esi;
    e.sw32(esp + 0x18u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ddc0cu); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    eax = e.r32(ebx + 0x1cu);
    ebp = ebx + 0x18u;
    ebx = e.r32(eax);
    edi = 0u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x14u, ebp);
    edi = edi;
L_8ddc20:;
    eax = e.sr32(esp + 0x10u);
    ecx = e.r32(eax + 0x1cu);
    eax = (u32)(eax + 0x18u);
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, ecx);
    if (zf) goto L_8ddc36;
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8ddc3b;
L_8ddc36:;
    { e.retslot(esp - 4, 0x8ddc3bu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_8ddc3b:;
    { u32 A = ebx, B = (u32)(e.sr32(esp + 0x20u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8ddc8f;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_8ddc4a;
    { e.retslot(esp - 4, 0x8ddc4au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_8ddc4a:;
    { u32 A = ebx, B = (u32)(e.r32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_8ddc54;
    { e.retslot(esp - 4, 0x8ddc54u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_8ddc54:;
    edx = e.r32(ebx + 0xcu);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.sw32(esp + 0x30u, esp);
    e.w32(eax, 0x4u);
    e.w32(eax + 0x4u, edx);
    edx = e.r32(esi);
    eax = e.r32(edx + 0xcu);
    ecx = 0x1u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x8ddc79u); CallRet r = e.call(eax, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    ecx = esp + 0x14u;
    { e.retslot(esp - 4, 0x8ddc82u); CallRet r = e.call(0x8da530u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ebx = e.sr32(esp + 0x18u);
    ebp = e.sr32(esp + 0x14u);
    edi = (u32)(edi + 0x1u);
    e.tick(); goto L_8ddc20;
L_8ddc8f:;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x8u);
    ecx = esi;
    { e.retslot(esp - 4, 0x8ddc98u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xd160dcu);
    edx = e.r32(esi);
    eax = e.r32(edx + 0x4u);
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ddcb3u); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ebx = e.sr32(esp + 0x10u);
    ecx = e.r32(ebx + 0x28u);
    edi = e.r32(ecx);
    ebx = (u32)(ebx + 0x24u);
    e.sw32(esp + 0x28u, 0x0u);
L_8ddcc7:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.r32(ebx + 0x4u);
    if (zf) goto L_8ddcd3;
    { e.retslot(esp - 4, 0x8ddcd3u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_8ddcd3:;
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8ddd1c;
    { u32 A = edi, B = (u32)(e.r32(ebx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_8ddce1;
    { e.retslot(esp - 4, 0x8ddce1u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_8ddce1:;
    ecx = e.sr32(esp + 0x28u);
    edx = e.r32(esi);
    edx = e.r32(edx + 0x4u);
    ebp = e.r32(edi + 0x8u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ddcf8u); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8ddd00u); CallRet r = e.call(0x8dc210u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_MapPingEntry_DescribeProperties
    eax = e.r32(esi);
    edx = e.r32(eax + 0x8u);
    ecx = esi;
    { e.retslot(esp - 4, 0x8ddd09u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    { u32 A = edi, B = (u32)(e.r32(ebx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_8ddd13;
    { e.retslot(esp - 4, 0x8ddd13u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_8ddd13:;
    edi = e.r32(edi);
    e.sw32(esp + 0x28u, (u32)(e.sr32(esp + 0x28u) + 0x1u));
    e.tick(); goto L_8ddcc7;
L_8ddd1c:;
    eax = e.r32(esi);
    edx = e.r32(eax + 0x8u);
    ecx = esi;
    { e.retslot(esp - 4, 0x8ddd25u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x8ddd30 BSP_ObjectiveSet_RemovePositionFromNamedObjective: 137 lenh exe, ret 0x10
template <int PC, class E> CallRet l_8ddd30(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = 0xca36b0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    eax = e.r32(0xe188a8u);
    esp = (u32)(esp - 0x34u);
    { u32 A = e.r32(eax + 0x1fe4u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0x48u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    if (!zf) goto L_8dddb8;
    ecx = e.r32(esi + 0x14u);
    eax = e.r32(eax + ecx * 4 + 0x18ccu);
    { u32 A = e.r32(eax + 0x50u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8dddb8;
    edx = esp + 0x58u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ddd7fu); CallRet r = e.call(0x8dd970u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SessionMessage60_ConstructObjRemovePosition
    ecx = e.r32(0xe188a8u);
    edx = e.r32(esi + 0x14u);
    edx = e.r32(ecx + edx * 4 + 0x18ccu);
    edx = e.r32(edx + 0x50u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1ef0u);
    e.sw32(esp + 0x54u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ddda7u); CallRet r = e.call(0x770b50u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Session_SendMessageToNonlocalPeer
    ecx = esp + 0x18u;
    e.sw32(esp + 0x4cu, 0xffffffffu);
    { e.retslot(esp - 4, 0x8dddb8u); CallRet r = e.call(0x8dce40u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SessionMessage60_Destroy
L_8dddb8:;
    eax = e.r32(esi + 0x28u);
    ebp = esi + 0x24u;
    esi = e.r32(eax);
L_8dddc0:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.r32(ebp + 0x4u);
    if (zf) goto L_8dddcc;
    { e.retslot(esp - 4, 0x8dddccu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_8dddcc:;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8ddee8;
    { u32 A = esi, B = (u32)(e.r32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_8dddde;
    { e.retslot(esp - 4, 0x8ddddeu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_8dddde:;
    eax = e.r32(esi + 0x8u);
    edx = e.r32(eax + 0x4u);
    ecx = e.r32(ebx);
    eax = (u32)(eax + 0x4u);
    { u32 A = edx, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_8dde1b;
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_8dddf9;
    { u32 A = ecx; u32 R = (u32)(0u - A); cf = A != 0; ecx = R; }
    ecx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    eax = ecx;
    goto L_8dde12;
L_8dddf9:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_8dde02;
    eax = ecx + 0x1u;
    goto L_8dde12;
L_8dde02:;
    ecx = e.r32(ebx + 0x4u);
    edx = e.r32(eax + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8dde0fu); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
L_8dde12:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_8dde29;
L_8dde1b:;
    { u32 A = esi, B = (u32)(e.r32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_8dde25;
    { e.retslot(esp - 4, 0x8dde25u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_8dde25:;
    esi = e.r32(esi);
    e.tick(); goto L_8dddc0;
L_8dde29:;
    { u32 A = esi, B = (u32)(e.r32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_8dde33;
    { e.retslot(esp - 4, 0x8dde33u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_8dde33:;
    ecx = e.r32(esi + 0x8u);
    eax = esp + 0x58u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8dde40u); CallRet r = e.call(0x8dc500u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Objective_RemovePositionEntries
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, 0x0u);
    e.sw32(esp + 0x1cu, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8dde5du); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8dde7b;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd16100u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8dde78u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_8dde7b:;
    x0 = X{{e.sr32(esp + 0x58u), 0u, 0u, 0u}};
    esp = (u32)(esp - 0xcu);
    eax = esp;
    e.w32(eax, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x68u), 0u, 0u, 0u}};
    e.w32(eax + 0x4u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x6cu), 0u, 0u, 0u}};
    e.w32(eax + 0x8u, x0.u[0]);
    eax = e.r32(0xe188a8u);
    ecx = e.r32(eax + 0x21d4u);
    edx = esp + 0x1cu;
    e.sw32(esp + 0x60u, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x5cu, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x8ddec1u); CallRet r = e.call(0x6de4c0u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_MarkerManager_ClearPositionMarker
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x4cu, 0xffffffffu);
    if (zf) goto L_8ddee8;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8ddee1u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8ddee8u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8ddee8:;
    ecx = e.sr32(esp + 0x44u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x40u);
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0x8df000 BSP_ObjectiveSync_ReadObjectives: 151 lenh exe, ret 0x4
template <int PC, class E> CallRet l_8df000(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca37ebu; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x14u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x30u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xd160ecu);
    eax = e.r32(esi);
    edx = e.r32(eax + 0x4u);
    edi = ecx;
    ecx = esi;
    e.sw32(esp + 0x1cu, edi);
    e.sw32(esp + 0x18u, esp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8df045u); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ebp = 0u;
    goto L_8df050;
L_8df050:;
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x1u);
    e.w32(eax + 0x4u, ebp);
    eax = e.r32(esi);
    edx = e.r32(eax + 0x14u);
    ecx = esi;
    e.sw32(esp + 0x18u, esp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8df06bu); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8df0ca;
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.sw32(esp + 0x18u, esp);
    edx = esp + 0x3cu;
    e.w32(eax + 0x4u, edx);
    ecx = 0x1u;
    e.w32(eax, 0x4u);
    eax = e.r32(esi);
    edx = e.r32(eax + 0x10u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x8df095u); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    ebx = e.sr32(esp + 0x34u);
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8df0afu); CallRet r = e.call(0x8de6a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // STL_SetPtr_Insert_008de6a0
    edx = edi;
    ecx = ebx;
    { e.retslot(esp - 4, 0x8df0b8u); CallRet r = e.call(0x694af0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_Observer_IsPairRegistered
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_8df0c5;
    edx = edi;
    ecx = ebx;
    { e.retslot(esp - 4, 0x8df0c5u); CallRet r = e.call(0x694a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_Observer_RegisterPair
L_8df0c5:;
    ebp = (u32)(ebp + 0x1u);
    e.tick(); goto L_8df050;
L_8df0ca:;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x8u);
    ecx = esi;
    { e.retslot(esp - 4, 0x8df0d3u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xd160dcu);
    edx = e.r32(esi);
    eax = e.r32(edx + 0x4u);
    ecx = esi;
    e.sw32(esp + 0x3cu, esp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8df0f2u); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ebx = 0u;
    e.sw32(esp + 0x34u, ebx);
    goto L_8df100;
L_8df100:;
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x1u);
    e.w32(eax + 0x4u, ebx);
    edx = e.r32(esi);
    eax = e.r32(edx + 0x14u);
    ecx = esi;
    e.sw32(esp + 0x18u, esp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8df11bu); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esi;
    if (zf) goto L_8df1b5;
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x1u);
    e.w32(eax + 0x4u, ebx);
    edx = e.r32(esi);
    eax = e.r32(edx + 0x4u);
    e.sw32(esp + 0x18u, esp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8df13eu); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    { u32 V = 0x2cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8df145u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, 0x0u);
    if (zf) goto L_8df162;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8df160u); CallRet r = e.call(0x8dec10u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SessionMessage55Entry_ReadProperties
    goto L_8df164;
L_8df162:;
    eax = 0u;
L_8df164:;
    ebp = e.r32(edi + 0x28u);
    edx = e.r32(ebp + 0x4u);
    edi = (u32)(edi + 0x24u);
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x38u, 0xffffffffu);
    e.sw32(esp + 0x1cu, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8df187u); CallRet r = e.call(0x8db6a0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // STL_List_BuyNode4_008DB6A0
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    ebx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8df192u); CallRet r = e.call(0x8de2a0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_List_CheckedSizeAdd_008de2a0
    e.w32(ebp + 0x4u, ebx);
    eax = e.r32(ebx + 0x4u);
    e.w32(eax, ebx);
    edx = e.r32(esi);
    eax = e.r32(edx + 0x8u);
    ecx = esi;
    { e.retslot(esp - 4, 0x8df1a3u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.sw32(esp + 0x34u, (u32)(e.sr32(esp + 0x34u) + 0x1u));
    edi = e.sr32(esp + 0x14u);
    ebx = e.sr32(esp + 0x34u);
    e.tick(); goto L_8df100;
L_8df1b5:;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x8u);
    { e.retslot(esp - 4, 0x8df1bcu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ecx = e.sr32(esp + 0x24u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x20u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x8dfe50 BSP_Objective_ClearUnitMarkersAndEmpty: 165 lenh exe, ret 0x4
template <int PC, class E> CallRet l_8dfe50(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca38f8u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x28u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0x40u);
    { u32 A = e.r32(ebp + 0x18u), B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x14u, ecx);
    if (zf) goto L_8e0048;
    ebx = 0u;
    e.sw32(esp + 0x2cu, ebx);
    e.sw32(esp + 0x30u, ebx);
    e.sw32(esp + 0x34u, ebx);
    eax = e.r32(ebp + 0x24u);
    esi = e.r32(eax);
    ebp = (u32)(ebp + 0x20u);
    e.sw32(esp + 0x40u, ebx);
L_8dfe98:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.r32(ebp + 0x4u);
    if (zf) goto L_8dfea4;
    { e.retslot(esp - 4, 0x8dfea4u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_8dfea4:;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8e000b;
    { u32 A = esi, B = (u32)(e.r32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_8dfeb6;
    { e.retslot(esp - 4, 0x8dfeb6u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_8dfeb6:;
    eax = e.r32(esi + 0x8u);
    { u32 A = e.r32(eax), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8dff60;
    { u32 A = esi, B = (u32)(e.r32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_8dfecb;
    { e.retslot(esp - 4, 0x8dfecbu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_8dfecb:;
    ecx = e.r32(esi + 0x8u);
    edx = e.r32(ecx);
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x14u, edx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8dfee2u); CallRet r = e.call(0x647c20u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_PointerVector_PushBack_00647c20
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, ebx);
    e.sw32(esp + 0x24u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8dfef7u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8dff15;
    ecx = e.sr32(esp + 0x18u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd16100u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8dff12u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_8dff15:;
    { u32 A = esi, B = (u32)(e.r32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x40u, 0x1u);
    if (!zf) goto L_8dff24;
    { e.retslot(esp - 4, 0x8dff24u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_8dff24:;
    edx = e.r32(esi + 0x8u);
    eax = e.r32(edx);
    edx = e.r32(0xe188a8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(edx + 0x21d4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8dff40u); CallRet r = e.call(0x6de3f0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_MarkerManager_DropUnitMarker
    ecx = e.sr32(esp + 0x1cu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x40u, (u8)ebx);
    if (zf) goto L_8dfffa;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    goto L_8dffee;
L_8dff60:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    e.sw32(esp + 0x28u, ebx);
    e.sw32(esp + 0x2cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8dff75u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8dff93;
    ecx = e.sr32(esp + 0x20u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd16100u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8dff90u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_8dff93:;
    { u32 A = esi, B = (u32)(e.r32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x40u, 0x2u);
    if (!zf) goto L_8dffa2;
    { e.retslot(esp - 4, 0x8dffa2u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_8dffa2:;
    eax = e.r32(esi + 0x8u);
    s0 = ld(e.rf(eax + 0x4u));
    eax = (u32)(eax + 0x4u);
    esp = (u32)(esp - 0xcu);
    ecx = esp;
    e.wf(ecx, st32(s0));
    edx = esp + 0x2cu;
    s0 = ld(e.rf(eax + 0x4u));
    e.sw32(esp + 0x1cu, esp);
    e.wf(ecx + 0x4u, st32(s0));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(ecx + 0x8u, st32(s0));
    eax = e.r32(0xe188a8u);
    ecx = e.r32(eax + 0x21d4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x8dffd7u); CallRet r = e.call(0x6de4c0u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_MarkerManager_ClearPositionMarker
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x40u, (u8)ebx);
    if (zf) goto L_8dfffa;
    ecx = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
L_8dffee:;
    { e.retslot(esp - 4, 0x8dfff3u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8dfffau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8dfffa:;
    { u32 A = esi, B = (u32)(e.r32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_8e0004;
    { e.retslot(esp - 4, 0x8e0004u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_8e0004:;
    esi = e.r32(esi);
    e.tick(); goto L_8dfe98;
L_8e000b:;
    esi = 0u;
    ecx = ecx;
L_8e0010:;
    ecx = e.sr32(esp + 0x2cu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8e0048;
    eax = e.sr32(esp + 0x30u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_8e003f;
    ecx = e.r32(ecx + esi * 4);
    edx = e.sr32(esp + 0x48u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x18u);
    edx = (u32)(edx + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8e003au); CallRet r = e.call(0x8dfc00u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ObjectiveSet_RemoveUnitExpandingGroups
    esi = (u32)(esi + 0x1u);
    e.tick(); goto L_8e0010;
L_8e003f:;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8e0045u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_8e0048:;
    ecx = e.sr32(esp + 0x38u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x34u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x8e0060 BSP_ObjectiveSync_ApplyObjAddEntity: 19 lenh exe, ret 0x4
template <int PC, class E> CallRet l_8e0060(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    edx = e.sr32(esp + 0x4u);
    eax = (u32)e.r16(edx + 0x20u);
    eax = (u32)(u16)eax;
    { u32 A = eax, B = (u32)(e.r32(0xf89a10u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    if ((sf==of)) goto L_8e0082;
    eax = (u32)(eax - e.r32(0xf89a0cu));
    esi = e.r32(0xf89a54u);
    goto L_8e008e;
L_8e0082:;
    eax = (u32)(eax - e.r32(0xf89a60u));
    esi = e.r32(0xf89aa8u);
L_8e008e:;
    { u32 A = eax; u32 R = A << 4; eax = R; }
    eax = e.r32(eax + esi + 0xcu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + 0x18u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8e009fu); CallRet r = e.call(0x8df9b0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ObjectiveSet_AddUnitExpandingGroups
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x8e1720 BSP_ObjectiveSet_SendCreateSnapshotToPeer: 24 lenh exe, ret 0x4
template <int PC, class E> CallRet l_8e1720(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca3ac8u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x34u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8e1742u); CallRet r = e.call(0x8e1380u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SessionMessage55_ConstructObjCreateSnapshot
    ecx = e.sr32(esp + 0x44u);
    ecx = e.r32(ecx + 0x50u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(0xe188a8u);
    ecx = (u32)(ecx + 0x1ef0u);
    e.sw32(esp + 0x44u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8e1764u); CallRet r = e.call(0x770b50u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Session_SendMessageToNonlocalPeer
    ecx = esp;
    e.sw32(esp + 0x3cu, 0xffffffffu);
    { e.retslot(esp - 4, 0x8e1774u); CallRet r = e.call(0x8e1480u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SessionMessage55_Destroy
    ecx = e.sr32(esp + 0x34u);
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x40u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x8e1f80 BSP_ObjectiveSet_Add: 102 lenh exe, ret 0x10
template <int PC, class E> CallRet l_8e1f80(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca3ba3u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x34u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x2cu; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8e1fa3u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x8u, eax);
    ecx = 0u;
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, ecx);
    if (zf) goto L_8e1fd7;
    ecx = e.sr32(esp + 0x58u);
    edx = e.sr32(esp + 0x54u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x54u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(esp + 0x54u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x8e1fcfu); CallRet r = e.call(0x8dd5c0u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Objective_Construct
    esi = eax;
    e.sw32(esp + 0x54u, esi);
    goto L_8e1fdd;
L_8e1fd7:;
    e.sw32(esp + 0x54u, ecx);
    esi = ecx;
L_8e1fdd:;
    eax = e.r32(0xe188a8u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebp = (u32)(ebp | 0xffffffffu);
    edi = 0x1u;
    { u32 A = e.r32(eax + 0x1fe4u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x4cu, ebp);
    if (!zf) goto L_8e2043;
    ecx = e.r32(ebx + 0x14u);
    eax = e.r32(eax + ecx * 4 + 0x18ccu);
    { u32 A = e.r32(eax + 0x50u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8e2043;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8e2012u); CallRet r = e.call(0x8dd6a0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SessionMessage56_ConstructObjAdd
    ecx = e.r32(0xe188a8u);
    edx = e.r32(ebx + 0x14u);
    edx = e.r32(ecx + edx * 4 + 0x18ccu);
    edx = e.r32(edx + 0x50u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1ef0u);
    e.sw32(esp + 0x54u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8e2036u); CallRet r = e.call(0x770b50u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Session_SendMessageToNonlocalPeer
    ecx = esp + 0x14u;
    e.sw32(esp + 0x4cu, ebp);
    { e.retslot(esp - 4, 0x8e2043u); CallRet r = e.call(0x8dc7a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SessionMessage56_Destroy
L_8e2043:;
    edi = e.r32(ebx + 0x28u);
    ecx = e.r32(edi + 0x4u);
    e.sw32(esp + 0x58u, esi);
    esi = ebx + 0x24u;
    eax = esp + 0x58u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8e205eu); CallRet r = e.call(0x8db6a0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // STL_List_BuyNode4_008DB6A0
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    ebp = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8e2069u); CallRet r = e.call(0x8de2a0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_List_CheckedSizeAdd_008de2a0
    { u8 A = e.sr8(esp + 0x60u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.w32(edi + 0x4u, ebp);
    edx = e.r32(ebp + 0x4u);
    edi = e.sr32(esp); esp += 4;
    e.w32(edx, ebp);
    ebp = e.sr32(esp); esp += 4;
    if (!zf) goto L_8e20a6;
    eax = e.sr32(esp + 0x54u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8e2086u); CallRet r = e.call(0x8e1b90u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ObjectiveSet_AnnounceAddedToLocalParty
    ecx = e.r32(0xe198c4u);
    edx = e.r32(ecx + 0x60u);
    esi = e.sr32(esp); esp += 4;
    e.w8(edx + 0x65u, 0x0u);
    ebx = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp + 0x34u);
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x40u);
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
L_8e20a6:;
    eax = e.r32(0xe198c4u);
    ecx = e.r32(eax + 0x60u);
    e.w8(ecx + 0x65u, 0x0u);
    ecx = e.sr32(esp + 0x3cu);
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x40u);
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0x8e9fd0 BSP_PowerUpManager_PrepareFromLua: 61 lenh exe, ret 0x4
template <int PC, class E> CallRet l_8e9fd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca40f0u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x64u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x1cu, ebx);
    e.sw32(esp + 0x20u, ebx);
    e.sw32(esp + 0x24u, ebx);
    e.sw32(esp + 0x28u, 0xffffffffu);
    { e.retslot(esp - 4, 0x8ea008u); CallRet r = e.call(0x8e58c0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_List_BuyHeadNode_008E58C0
    e.sw32(esp + 0x30u, eax);
    e.sw32(esp + 0x34u, ebx);
    eax = e.sr32(esp + 0x78u);
    esp = (u32)(esp - 0x14u);
    ecx = esp;
    e.sw32(esp + 0x18u, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x88u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8ea02au); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x8ea033u); CallRet r = e.call(0x4425c0u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_LuaReader_Construct
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0x74u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8ea042u); CallRet r = e.call(0x8e7820u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PowerupItem_LoadLua
    e.sw32(esp + 0x8u, 0xce44fcu);
    ecx = esp + 0xcu;
    e.sw8(esp + 0x70u, 0x2u);
    { e.retslot(esp - 4, 0x8ea058u); CallRet r = e.call(0x441210u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObjectVector_Tidy
    ecx = e.r32(0xe188a8u);
    { u32 A = e.r32(ecx + 0x1fe4u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x70u, (u8)ebx);
    if (!zf) goto L_8ea0a3;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x28u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x8ea07eu); CallRet r = e.call(0x8e6e00u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_SessionMessage67_ConstructFromClass
    ecx = e.r32(0xe188a8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1ef0u);
    e.sw8(esp + 0x78u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ea096u); CallRet r = e.call(0x76a9f0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = esp + 0x38u;
    e.sw8(esp + 0x70u, (u8)ebx);
    { e.retslot(esp - 4, 0x8ea0a3u); CallRet r = e.call(0x7657d0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SessionMessage67_Destroy
L_8ea0a3:;
    ecx = esp + 0x2cu;
    { e.retslot(esp - 4, 0x8ea0acu); CallRet r = e.call(0x8e58e0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_List_Clear_008E58E0
    ecx = e.sr32(esp + 0x68u);
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x70u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x8ecec0 BSP_PowerupConfig_LoadLua: 415 lenh exe, ret 0x0
template <int PC, class E> CallRet l_8ecec0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca4480u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = 0x1510u;
    esp = (u32)(esp - eax);   // __chkstk 0xbf9410 (ll_guest32.cpp probes the whole frame)
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x44u, ecx);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa8u;
    { e.retslot(esp - 4, 0x8ecefau); CallRet r = e.call(0xb66bd0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Construct
    ebp = 0u;
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xacu;
    e.sw32(esp + 0x1530u, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8ecf11u); CallRet r = e.call(0xb6a020u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_Open
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x25u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebp);
    e.sw32(esp + 0x1cu, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ecf26u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8ecf44;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd16248u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8ecf41u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_8ecf44:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb0u;
    e.sw8(esp + 0x1534u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ecf5eu); CallRet r = e.call(0xb69d40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaStateOwner_RunScriptWithOverrides
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x152cu, 0x0u);
    if (zf) goto L_8ecf85;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8ecf7eu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8ecf85u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8ecf85:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    e.sw32(esp + 0x54u, ebp);
    e.sw32(esp + 0x58u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ecf9au); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x50u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8ecfb8;
    ecx = e.sr32(esp + 0x4cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd16244u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8ecfb5u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_8ecfb8:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    e.sw8(esp + 0x1534u, 0x2u);
    e.sw32(esp + 0x5cu, ebp);
    e.sw32(esp + 0x60u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ecfd5u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x58u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8ecff3;
    edx = e.sr32(esp + 0x54u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd16240u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8ecff0u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_8ecff3:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    e.sw8(esp + 0x1534u, 0x3u);
    e.sw32(esp + 0x64u, ebp);
    e.sw32(esp + 0x68u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ed010u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x60u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8ed02e;
    ecx = e.sr32(esp + 0x5cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd1623cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8ed02bu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_8ed02e:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x6cu;
    e.sw8(esp + 0x1534u, 0x4u);
    e.sw32(esp + 0x6cu, ebp);
    e.sw32(esp + 0x70u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ed04bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x68u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8ed069;
    edx = e.sr32(esp + 0x64u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd16238u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8ed066u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_8ed069:;
    eax = esp + 0x94u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xacu;
    e.sw8(esp + 0x1530u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8ed085u); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xcebae0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x84u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1534u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ed0a1u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x94u;
    e.sw8(esp + 0x152cu, 0x8u);
    { e.retslot(esp - 4, 0x8ed0b5u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    esp = (u32)(esp - 0x14u);
    edx = esp + 0x94u;
    ecx = esp;
    e.sw32(esp + 0x2cu, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8ed0cbu); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    ecx = esp + 0x80u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x8ed0d7u); CallRet r = e.call(0x4425c0u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_LuaReader_Construct
    eax = (u32)(eax + 0x4u);
    esi = 0xce44fcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw8(esp + 0x1530u, 0xau);
    e.sw32(esp + 0x20u, esi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8ed0f5u); CallRet r = e.call(0x44da70u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_inst_0044da70
    e.sw32(esp + 0x6cu, esi);
    ecx = esp + 0x70u;
    e.sw8(esp + 0x152cu, 0xdu);
    { e.retslot(esp - 4, 0x8ed10au); CallRet r = e.call(0x441210u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObjectVector_Tidy
    esi = 0x1u;
    eax = esp + 0x4cu;
    e.sw8(esp + 0x152cu, 0xcu);
    e.sw32(esp + 0x6cu, 0xce374cu);
    e.sw32(esp + 0x40u, esi);
    e.sw32(esp + 0x38u, eax);
    goto L_8ed130;
L_8ed130:;
    esp = (u32)(esp - 0x8u);
    eax = esp;
    ecx = esp + 0x24u;
    e.sw32(esp + 0x20u, esp);
    e.w32(eax, 0x1u);
    e.w32(eax + 0x4u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ed14bu); CallRet r = e.call(0xbd8e20u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaReader_EnterKey
    eax = esp + 0xd48u;
    ecx = 0xf9u;
    goto L_8ed160;
L_8ed160:;
    e.w32(eax, 0xffffffffu);
    eax = (u32)(eax + 0x8u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; ecx = R; (void)R; }
    if (!sf) { e.tick(); goto L_8ed160; }
    ecx = esp + 0xd48u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x151cu, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8ed186u); CallRet r = e.call(0xbd5f50u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaReader_EnumerateKeys
    { u32 A = e.sr32(esp + 0x1518u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x18u, ebp);
    if ((zf||sf!=of)) goto L_8ed3e6;
    edx = esp + 0xd4cu;
    e.sw32(esp + 0x3cu, edx);
L_8ed1a2:;
    eax = e.sr32(esp + 0x3cu);
    esi = e.r32(eax);
    eax = esi;
    e.sw32(esp + 0x30u, ebp);
    e.sw32(esp + 0x34u, ebp);
    edx = eax + 0x1u;
L_8ed1b5:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_8ed1b5; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ed1ccu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x34u);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8ed1e6;
    ecx = e.sr32(esp + 0x30u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8ed1e3u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_8ed1e6:;
    esp = (u32)(esp - 0x8u);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = esp;
    e.sw8(esp + 0x1534u, 0xeu);
    e.sw32(esp + 0x4cu, esp);
    e.w32(eax, ebp);
    ecx = edi;
    if (!zf) goto L_8ed204;
    ecx = 0xf88c34u;
L_8ed204:;
    e.w32(eax + 0x4u, ecx);
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ed210u); CallRet r = e.call(0xbd8e20u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaReader_EnterKey
    eax = esp + 0x570u;
    ecx = 0xf9u;
L_8ed220:;
    e.w32(eax, 0xffffffffu);
    eax = (u32)(eax + 0x8u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; ecx = R; (void)R; }
    if (!sf) { e.tick(); goto L_8ed220; }
    edx = esp + 0x570u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0xd44u, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8ed246u); CallRet r = e.call(0xbd5f50u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaReader_EnumerateKeys
    { u32 A = e.sr32(esp + 0xd40u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x44u, ebp);
    if ((zf||sf!=of)) goto L_8ed399;
    ebx = esp + 0x570u;
    edi = edi;
L_8ed260:;
    esi = e.r32(ebx + 0x4u);
    eax = esi;
    e.sw32(esp + 0x10u, ebp);
    e.sw32(esp + 0x14u, ebp);
    edx = eax + 0x1u;
L_8ed270:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_8ed270; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ed287u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x14u);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x10u);
    if (zf) goto L_8ed2a1;
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8ed29eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_8ed2a1:;
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x4cu);
    ecx = (u32)(ecx + 0x14u);
    e.sw8(esp + 0x1530u, 0xfu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8ed2bau); CallRet r = e.call(0x8eb4a0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PowerupClassMap_LookupOrInsert
    esi = eax;
    edx = esp + 0x10u;
    { u32 A = esi, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8ed2e2;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ed2ceu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8ed2e2;
    eax = e.r32(esi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(esi + 0x4u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8ed2dfu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_8ed2e2:;
    ecx = e.sr32(esp + 0x40u);
    e.w32(esi + 0x8u, ecx);
    edx = e.r32(ebx + 0x4u);
    eax = e.r32(ebx);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(esp + 0x20u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x4u);
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ed2fdu); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8ed309u); CallRet r = e.call(0x8e7350u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PowerupClass_LoadLua
    edx = e.sr32(esp + 0x1cu);
    eax = e.r32(edx + 0x8u);
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0x8ed316u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    { u8 A = e.r8(esi + 0xccu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8ed359;
    esi = e.sr32(esp + 0x48u);
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x34u;
    esi = (u32)(esi + 0x1b8u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8ed33au); CallRet r = e.call(0x8ec460u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PowerupRandomNameMap_LookupOrInsert
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8ed341u); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    ecx = e.sr32(esp + 0x38u);
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8ed352u); CallRet r = e.call(0x8ec460u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PowerupRandomNameMap_LookupOrInsert
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8ed359u); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
L_8ed359:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x152cu, 0xeu);
    if (zf) goto L_8ed378;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8ed371u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8ed378u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8ed378:;
    eax = e.sr32(esp + 0x44u);
    eax = (u32)(eax + 0x1u);
    ebx = (u32)(ebx + 0x8u);
    ebp = 0u;
    { u32 A = eax, B = (u32)(e.sr32(esp + 0xd40u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x44u, eax);
    if ((sf!=of)) { e.tick(); goto L_8ed260; }
    edi = e.sr32(esp + 0x34u);
L_8ed399:;
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0x8ed3a2u); CallRet r = e.call(0xbd7a20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaReader_LeaveKeyThunk
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x152cu, 0xcu);
    if (zf) goto L_8ed3c5;
    eax = e.sr32(esp + 0x30u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8ed3beu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8ed3c5u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8ed3c5:;
    eax = e.sr32(esp + 0x18u);
    e.sw32(esp + 0x3cu, (u32)(e.sr32(esp + 0x3cu) + 0x8u));
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(e.sr32(esp + 0x1518u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x18u, eax);
    if ((sf!=of)) { e.tick(); goto L_8ed1a2; }
    esi = e.sr32(esp + 0x40u);
L_8ed3e6:;
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0x8ed3efu); CallRet r = e.call(0xbd7a20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaReader_LeaveKeyThunk
    e.sw32(esp + 0x38u, (u32)(e.sr32(esp + 0x38u) + 0x8u));
    esi = (u32)(esi + 0x1u);
    { u32 A = esi, B = (u32)(0x3u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x40u, esi);
    if ((zf||sf!=of)) { e.tick(); goto L_8ed130; }
    e.sw32(esp + 0x1cu, 0xce44fcu);
    esi = e.sr32(esp + 0x24u);
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x152cu, 0x10u);
    if (zf) goto L_8ed43f;
    edi = e.sr32(esp + 0x28u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8ed436;
L_8ed424:;
    ecx = esi;
    { e.retslot(esp - 4, 0x8ed42bu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    esi = (u32)(esi + 0x14u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_8ed424; }
    esi = e.sr32(esp + 0x24u);
L_8ed436:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8ed43cu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_8ed43f:;
    ecx = esp + 0x80u;
    e.sw32(esp + 0x24u, ebp);
    e.sw32(esp + 0x28u, ebp);
    e.sw32(esp + 0x2cu, ebp);
    e.sw32(esp + 0x1cu, 0xce374cu);
    e.sw8(esp + 0x152cu, 0x5u);
    { e.retslot(esp - 4, 0x8ed467u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0x41dd20u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x58u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x153cu, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x8ed482u); CallRet r = e.call(0xbf7c6eu, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    ecx = esp + 0xa8u;
    e.sw32(esp + 0x152cu, 0xffffffffu);
    { e.retslot(esp - 4, 0x8ed499u); CallRet r = e.call(0xb669a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Close_00b669a0
    ecx = e.sr32(esp + 0x1524u);
    edi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x8f2f70 BSP_SceneEnum_DeclareSymbolsFromLua: 152 lenh exe, ret 0x8
template <int PC, class E> CallRet l_8f2f70(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca48c8u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x6cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    ecx = e.sr32(esp + 0x88u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x7cu, 0x0u);
    if (!zf) goto L_8f2fa4;
    ecx = 0xf89450u;
L_8f2fa4:;
    edx = edi + 0x11cu;
    ebx = ebx;
L_8f2fb0:;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(ecx));
    e.w8(edx, (u8)eax);
    ecx = (u32)(ecx + 0x1u);
    edx = (u32)(edx + 0x1u);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_8f2fb0; }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    esi = edi + 0x114u;
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8f2fcfu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8f2fe7;
    esi = e.r32(esi);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd162d8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8f2fe4u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_8f2fe7:;
    ecx = e.r32(0xe188a8u);
    eax = esp + 0x4cu;
    ecx = (u32)(ecx + 0x1a0cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8f2ffdu); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    ecx = esp + 0x84u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x28u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x84u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8f3019u); CallRet r = e.call(0xb68100u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByNativeString_00b68100
    ecx = esp + 0x4cu;
    e.sw8(esp + 0x7cu, 0x3u);
    { e.retslot(esp - 4, 0x8f3027u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x24u;
    { e.retslot(esp - 4, 0x8f3030u); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8f314e;
    ecx = esp + 0x10u;
    { e.retslot(esp - 4, 0x8f3041u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x38u;
    e.sw8(esp + 0x7cu, 0x4u);
    { e.retslot(esp - 4, 0x8f304fu); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    eax = esp + 0x38u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x84u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8f306au); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8f3078u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_8f3132;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x6u);
L_8f3083:;
    { u32 V = 0xce8ed0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x68u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x44u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8f3096u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0xcu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x84u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8f30a9u); CallRet r = e.call(0xb68630u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_ToDisplayString
    eax = e.r32(eax + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x80u, 0x7u);
    esi = eax;
    if (!zf) goto L_8f30bf;
    esi = 0xf89450u;
L_8f30bf:;
    ecx = esp + 0x14u;
    { e.retslot(esp - 4, 0x8f30c8u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8f30d1u); CallRet r = e.call(0x8f2e40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SceneEnum_InsertID
    eax = e.sr32(esp + 0x10u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x80u, (u8)ebx);
    if (zf) goto L_8f30f7;
    ecx = e.sr32(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8f30f0u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8f30f7u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8f30f7:;
    ecx = esp + 0x64u;
    e.sw8(esp + 0x80u, 0x5u);
    { e.retslot(esp - 4, 0x8f3108u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    edx = esp + 0x3cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8f311bu); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8f3129u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_8f3083; }
    ebx = e.sr32(esp); esp += 4;
L_8f3132:;
    ecx = esp + 0x38u;
    e.sw8(esp + 0x7cu, 0x4u);
    { e.retslot(esp - 4, 0x8f3140u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x10u;
    e.sw8(esp + 0x7cu, 0x3u);
    { e.retslot(esp - 4, 0x8f314eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_8f314e:;
    ecx = esp + 0x24u;
    e.sw8(esp + 0x7cu, 0x0u);
    { e.retslot(esp - 4, 0x8f315cu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x88u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(esp); esp += 4;
    e.sw32(esp + 0x78u, 0xffffffffu);
    esi = e.sr32(esp); esp += 4;
    if (zf) goto L_8f3188;
    eax = e.sr32(esp + 0x7cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8f3181u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8f3188u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8f3188:;
    ecx = e.sr32(esp + 0x6cu);
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x78u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x907ca0 STL_MissionScoreTree672_AllocateBlankNode: 17 lenh exe, ret 0x0
template <int PC, class E> CallRet l_907ca0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0x2a0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x907caau); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_907cb7;
    e.w32(eax, 0x0u);
L_907cb7:;
    ecx = eax + 0x4u;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_907cc4;
    e.w32(ecx, 0x0u);
L_907cc4:;
    ecx = eax + 0x8u;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_907cd1;
    e.w32(ecx, 0x0u);
L_907cd1:;
    e.w8(eax + 0x29cu, 0x1u);
    e.w8(eax + 0x29du, 0x0u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x90abb0 BSP_MissionScoreRecord_SendSync: 1231 lenh exe, ret 0x0
template <int PC, class E> CallRet l_90abb0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca550bu; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x1b4u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebp = ecx;
    eax = e.r32(0xe188a8u);
    edi = 0x1u;
    { u32 A = e.r32(eax + 0x1fe4u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1cu, ebp);
    if (!zf) goto L_90bd7d;
    esi = 0u;
    { u8 A = e.r8(eax + 0x218cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90bd7d;
    { u32 V = 0x15u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x90ac0bu); CallRet r = e.call(0x75b430u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SessionMessage_ConstructBase
    e.sw32(esp + 0x34u, edi);
    e.sw32(esp + 0x30u, 0xd035b8u);
    ecx = e.sr32(ebp);
    eax = e.sr32(ebp + 0x250u);
    edx = e.sr32(ebp + 0x4u);
    x0 = X{{e.sr32(ebp + 0x14u), 0u, 0u, 0u}};
    e.sw32(esp + 0x5cu, ecx);
    ecx = e.sr32(ebp + 0x8u);
    e.sw32(esp + 0x64u, ecx);
    ecx = e.sr32(ebp + 0x17cu);
    e.sw32(esp + 0x4cu, eax);
    e.sw32(esp + 0xa8u, eax);
    eax = e.sr32(ebp + 0x1e8u);
    e.sw32(esp + 0x60u, edx);
    edx = e.sr32(ebp + 0x1e4u);
    e.sw32(esp + 0xa4u, ecx);
    ecx = e.sr32(ebp + 0x1ccu);
    e.sw32(esp + 0x9cu, eax);
    eax = e.sr32(ebp + 0x1c8u);
    e.sw32(esp + 0x98u, edx);
    edx = e.sr32(ebp + 0x178u);
    e.sw32(esp + 0x6cu, ecx);
    ecx = e.sr32(ebp + 0x1d8u);
    e.sw32(esp + 0x68u, eax);
    eax = e.sr32(ebp + 0x1d4u);
    e.sw32(esp + 0xa0u, edx);
    edx = e.sr32(ebp + 0x1d0u);
    e.sw32(esp + 0x78u, ecx);
    ecx = e.sr32(ebp + 0x184u);
    e.sw32(esp + 0x74u, eax);
    eax = e.sr32(ebp + 0x1e0u);
    e.sw32(esp + 0x70u, edx);
    edx = e.sr32(ebp + 0x1dcu);
    e.sw32(esp + 0x88u, ecx);
    ecx = e.sr32(ebp + 0x18cu);
    e.sw32(esp + 0x80u, eax);
    eax = e.sr32(ebp + 0x188u);
    e.sw32(esp + 0x7cu, edx);
    edx = e.sr32(ebp + 0x180u);
    e.sw32(esp + 0x58u, x0.u[0]);
    x0 = X{{e.sr32(ebp + 0xcu), 0u, 0u, 0u}};
    e.sw32(esp + 0x90u, ecx);
    ecx = e.r32(0xe188a8u);
    e.sw32(esp + 0x8cu, eax);
    e.sw32(esp + 0x84u, edx);
    edx = e.sr32(ebp + 0x194u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x34u;
    e.sw32(esp + 0x54u, x0.u[0]);
    x0 = X{{e.sr32(ebp + 0x10u), 0u, 0u, 0u}};
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1ef0u);
    e.sw32(esp + 0x1d4u, esi);
    e.sw32(esp + 0x50u, esi);
    e.sw32(esp + 0x5cu, x0.u[0]);
    e.sw32(esp + 0x9cu, edx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x90ad3eu); CallRet r = e.call(0x76a9f0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = e.sr32(ebp + 0x1cu);
    eax = e.r32(ecx);
    ebp = (u32)(ebp + 0x18u);
    esi = ebp;
    edi = eax;
    e.sw32(esp + 0x14u, esi);
    e.sw32(esp + 0x18u, edi);
L_90ad52:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = e.sr32(ebp + 0x4u);
    if (zf) goto L_90ad5d;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90ad62;
L_90ad5d:;
    { e.retslot(esp - 4, 0x90ad62u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90ad62:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90ade8;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x48u, 0x2u);
    if (!zf) goto L_90ad7b;
    { e.retslot(esp - 4, 0x90ad7bu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90ad7b:;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90ad85;
    { e.retslot(esp - 4, 0x90ad85u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90ad85:;
    ecx = e.r32(edi + 0x10u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_90ad91;
    ecx = 0xf899a0u;
L_90ad91:;
    edx = esp + 0xacu;
L_90ad98:;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(ecx));
    e.w8(edx, (u8)eax);
    ecx = (u32)(ecx + 0x1u);
    edx = (u32)(edx + 0x1u);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_90ad98; }
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90adb0;
    { e.retslot(esp - 4, 0x90adb0u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90adb0:;
    ecx = e.r32(0xe188a8u);
    edx = e.r32(edi + 0x14u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x34u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1ef0u);
    e.sw32(esp + 0x1c0u, edx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x90add2u); CallRet r = e.call(0x76a9f0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = esp + 0x14u;
    { e.retslot(esp - 4, 0x90addbu); CallRet r = e.call(0x4fbd20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_NativeStringIntTree_IncrementIterator
    edi = e.sr32(esp + 0x18u);
    esi = e.sr32(esp + 0x14u);
    e.tick(); goto L_90ad52;
L_90ade8:;
    ebp = e.sr32(esp + 0x1cu);
    ecx = e.sr32(ebp + 0x28u);
    eax = e.r32(ecx);
    ebp = (u32)(ebp + 0x24u);
    esi = ebp;
    ebx = eax;
    e.sw32(esp + 0x14u, esi);
    e.sw32(esp + 0x18u, ebx);
L_90ae00:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(ebp + 0x4u);
    if (zf) goto L_90ae0b;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90ae10;
L_90ae0b:;
    { e.retslot(esp - 4, 0x90ae10u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90ae10:;
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90ae96;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x48u, 0x3u);
    if (!zf) goto L_90ae29;
    { e.retslot(esp - 4, 0x90ae29u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90ae29:;
    { u32 A = ebx, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90ae33;
    { e.retslot(esp - 4, 0x90ae33u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90ae33:;
    ecx = e.r32(ebx + 0x10u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_90ae3f;
    ecx = 0xf899a0u;
L_90ae3f:;
    edx = esp + 0xacu;
L_90ae46:;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(ecx));
    e.w8(edx, (u8)eax);
    ecx = (u32)(ecx + 0x1u);
    edx = (u32)(edx + 0x1u);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_90ae46; }
    { u32 A = ebx, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90ae5e;
    { e.retslot(esp - 4, 0x90ae5eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90ae5e:;
    ecx = e.r32(0xe188a8u);
    edx = e.r32(ebx + 0x14u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x34u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1ef0u);
    e.sw32(esp + 0x1c0u, edx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x90ae80u); CallRet r = e.call(0x76a9f0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = esp + 0x14u;
    { e.retslot(esp - 4, 0x90ae89u); CallRet r = e.call(0x4fbd20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_NativeStringIntTree_IncrementIterator
    ebx = e.sr32(esp + 0x18u);
    esi = e.sr32(esp + 0x14u);
    e.tick(); goto L_90ae00;
L_90ae96:;
    ebp = e.sr32(esp + 0x1cu);
    ecx = e.sr32(ebp + 0x34u);
    eax = e.r32(ecx);
    ebp = (u32)(ebp + 0x30u);
    esi = ebp;
    ebx = eax;
    e.sw32(esp + 0x14u, esi);
    e.sw32(esp + 0x18u, ebx);
    edi = edi;
L_90aeb0:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(ebp + 0x4u);
    if (zf) goto L_90aebb;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90aec0;
L_90aebb:;
    { e.retslot(esp - 4, 0x90aec0u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90aec0:;
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90af46;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x48u, 0x4u);
    if (!zf) goto L_90aed9;
    { e.retslot(esp - 4, 0x90aed9u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90aed9:;
    { u32 A = ebx, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90aee3;
    { e.retslot(esp - 4, 0x90aee3u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90aee3:;
    ecx = e.r32(ebx + 0x10u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_90aeef;
    ecx = 0xf899a0u;
L_90aeef:;
    edx = esp + 0xacu;
L_90aef6:;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(ecx));
    e.w8(edx, (u8)eax);
    ecx = (u32)(ecx + 0x1u);
    edx = (u32)(edx + 0x1u);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_90aef6; }
    { u32 A = ebx, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90af0e;
    { e.retslot(esp - 4, 0x90af0eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90af0e:;
    ecx = e.r32(0xe188a8u);
    edx = e.r32(ebx + 0x14u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x34u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1ef0u);
    e.sw32(esp + 0x1c0u, edx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x90af30u); CallRet r = e.call(0x76a9f0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = esp + 0x14u;
    { e.retslot(esp - 4, 0x90af39u); CallRet r = e.call(0x4fbd20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_NativeStringIntTree_IncrementIterator
    ebx = e.sr32(esp + 0x18u);
    esi = e.sr32(esp + 0x14u);
    e.tick(); goto L_90aeb0;
L_90af46:;
    ebp = e.sr32(esp + 0x1cu);
    ecx = e.sr32(ebp + 0x40u);
    eax = e.r32(ecx);
    ebp = (u32)(ebp + 0x3cu);
    esi = ebp;
    ebx = eax;
    e.sw32(esp + 0x14u, esi);
    e.sw32(esp + 0x18u, ebx);
    edi = edi;
L_90af60:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(ebp + 0x4u);
    if (zf) goto L_90af6b;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90af70;
L_90af6b:;
    { e.retslot(esp - 4, 0x90af70u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90af70:;
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90aff6;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x48u, 0x5u);
    if (!zf) goto L_90af89;
    { e.retslot(esp - 4, 0x90af89u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90af89:;
    { u32 A = ebx, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90af93;
    { e.retslot(esp - 4, 0x90af93u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90af93:;
    ecx = e.r32(ebx + 0x10u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_90af9f;
    ecx = 0xf899a0u;
L_90af9f:;
    edx = esp + 0xacu;
L_90afa6:;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(ecx));
    e.w8(edx, (u8)eax);
    ecx = (u32)(ecx + 0x1u);
    edx = (u32)(edx + 0x1u);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_90afa6; }
    { u32 A = ebx, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90afbe;
    { e.retslot(esp - 4, 0x90afbeu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90afbe:;
    ecx = e.r32(0xe188a8u);
    edx = e.r32(ebx + 0x14u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x34u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1ef0u);
    e.sw32(esp + 0x1c0u, edx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x90afe0u); CallRet r = e.call(0x76a9f0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = esp + 0x14u;
    { e.retslot(esp - 4, 0x90afe9u); CallRet r = e.call(0x4fbd20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_NativeStringIntTree_IncrementIterator
    ebx = e.sr32(esp + 0x18u);
    esi = e.sr32(esp + 0x14u);
    e.tick(); goto L_90af60;
L_90aff6:;
    ebp = e.sr32(esp + 0x1cu);
    ecx = e.sr32(ebp + 0x4cu);
    eax = e.r32(ecx);
    ebp = (u32)(ebp + 0x48u);
    esi = ebp;
    ebx = eax;
    e.sw32(esp + 0x14u, esi);
    e.sw32(esp + 0x18u, ebx);
    edi = edi;
L_90b010:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(ebp + 0x4u);
    if (zf) goto L_90b01b;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90b020;
L_90b01b:;
    { e.retslot(esp - 4, 0x90b020u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b020:;
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90b0a6;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x48u, 0x6u);
    if (!zf) goto L_90b039;
    { e.retslot(esp - 4, 0x90b039u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b039:;
    { u32 A = ebx, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b043;
    { e.retslot(esp - 4, 0x90b043u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b043:;
    ecx = e.r32(ebx + 0x10u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b04f;
    ecx = 0xf899a0u;
L_90b04f:;
    edx = esp + 0xacu;
L_90b056:;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(ecx));
    e.w8(edx, (u8)eax);
    ecx = (u32)(ecx + 0x1u);
    edx = (u32)(edx + 0x1u);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_90b056; }
    { u32 A = ebx, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b06e;
    { e.retslot(esp - 4, 0x90b06eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b06e:;
    ecx = e.r32(0xe188a8u);
    edx = e.r32(ebx + 0x14u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x34u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1ef0u);
    e.sw32(esp + 0x1c0u, edx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x90b090u); CallRet r = e.call(0x76a9f0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = esp + 0x14u;
    { e.retslot(esp - 4, 0x90b099u); CallRet r = e.call(0x4fbd20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_NativeStringIntTree_IncrementIterator
    ebx = e.sr32(esp + 0x18u);
    esi = e.sr32(esp + 0x14u);
    e.tick(); goto L_90b010;
L_90b0a6:;
    ebp = e.sr32(esp + 0x1cu);
    ecx = e.sr32(ebp + 0x58u);
    eax = e.r32(ecx);
    ebp = (u32)(ebp + 0x54u);
    esi = ebp;
    ebx = eax;
    e.sw32(esp + 0x14u, esi);
    e.sw32(esp + 0x18u, ebx);
    edi = edi;
L_90b0c0:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(ebp + 0x4u);
    if (zf) goto L_90b0cb;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90b0d0;
L_90b0cb:;
    { e.retslot(esp - 4, 0x90b0d0u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b0d0:;
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90b156;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x48u, 0x7u);
    if (!zf) goto L_90b0e9;
    { e.retslot(esp - 4, 0x90b0e9u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b0e9:;
    { u32 A = ebx, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b0f3;
    { e.retslot(esp - 4, 0x90b0f3u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b0f3:;
    ecx = e.r32(ebx + 0x10u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b0ff;
    ecx = 0xf899a0u;
L_90b0ff:;
    edx = esp + 0xacu;
L_90b106:;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(ecx));
    e.w8(edx, (u8)eax);
    ecx = (u32)(ecx + 0x1u);
    edx = (u32)(edx + 0x1u);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_90b106; }
    { u32 A = ebx, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b11e;
    { e.retslot(esp - 4, 0x90b11eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b11e:;
    ecx = e.r32(0xe188a8u);
    edx = e.r32(ebx + 0x14u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x34u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1ef0u);
    e.sw32(esp + 0x1c0u, edx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x90b140u); CallRet r = e.call(0x76a9f0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = esp + 0x14u;
    { e.retslot(esp - 4, 0x90b149u); CallRet r = e.call(0x4fbd20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_NativeStringIntTree_IncrementIterator
    ebx = e.sr32(esp + 0x18u);
    esi = e.sr32(esp + 0x14u);
    e.tick(); goto L_90b0c0;
L_90b156:;
    ebp = e.sr32(esp + 0x1cu);
    ecx = e.sr32(ebp + 0x64u);
    eax = e.r32(ecx);
    ebp = (u32)(ebp + 0x60u);
    esi = ebp;
    ebx = eax;
    e.sw32(esp + 0x14u, esi);
    e.sw32(esp + 0x18u, ebx);
    edi = edi;
L_90b170:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(ebp + 0x4u);
    if (zf) goto L_90b17b;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90b180;
L_90b17b:;
    { e.retslot(esp - 4, 0x90b180u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b180:;
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90b206;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x48u, 0x8u);
    if (!zf) goto L_90b199;
    { e.retslot(esp - 4, 0x90b199u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b199:;
    { u32 A = ebx, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b1a3;
    { e.retslot(esp - 4, 0x90b1a3u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b1a3:;
    ecx = e.r32(ebx + 0x10u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b1af;
    ecx = 0xf899a0u;
L_90b1af:;
    edx = esp + 0xacu;
L_90b1b6:;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(ecx));
    e.w8(edx, (u8)eax);
    ecx = (u32)(ecx + 0x1u);
    edx = (u32)(edx + 0x1u);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_90b1b6; }
    { u32 A = ebx, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b1ce;
    { e.retslot(esp - 4, 0x90b1ceu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b1ce:;
    ecx = e.r32(0xe188a8u);
    edx = e.r32(ebx + 0x14u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x34u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1ef0u);
    e.sw32(esp + 0x1c0u, edx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x90b1f0u); CallRet r = e.call(0x76a9f0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = esp + 0x14u;
    { e.retslot(esp - 4, 0x90b1f9u); CallRet r = e.call(0x4fbd20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_NativeStringIntTree_IncrementIterator
    ebx = e.sr32(esp + 0x18u);
    esi = e.sr32(esp + 0x14u);
    e.tick(); goto L_90b170;
L_90b206:;
    ebp = e.sr32(esp + 0x1cu);
    ecx = e.sr32(ebp + 0x70u);
    eax = e.r32(ecx);
    ebp = (u32)(ebp + 0x6cu);
    esi = ebp;
    ebx = eax;
    e.sw32(esp + 0x14u, esi);
    e.sw32(esp + 0x18u, ebx);
    edi = edi;
L_90b220:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(ebp + 0x4u);
    if (zf) goto L_90b22b;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90b230;
L_90b22b:;
    { e.retslot(esp - 4, 0x90b230u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b230:;
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90b2b6;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x48u, 0x13u);
    if (!zf) goto L_90b249;
    { e.retslot(esp - 4, 0x90b249u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b249:;
    { u32 A = ebx, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b253;
    { e.retslot(esp - 4, 0x90b253u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b253:;
    ecx = e.r32(ebx + 0x10u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b25f;
    ecx = 0xf899a0u;
L_90b25f:;
    edx = esp + 0xacu;
L_90b266:;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(ecx));
    e.w8(edx, (u8)eax);
    ecx = (u32)(ecx + 0x1u);
    edx = (u32)(edx + 0x1u);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_90b266; }
    { u32 A = ebx, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b27e;
    { e.retslot(esp - 4, 0x90b27eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b27e:;
    ecx = e.r32(0xe188a8u);
    edx = e.r32(ebx + 0x14u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x34u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1ef0u);
    e.sw32(esp + 0x1c0u, edx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x90b2a0u); CallRet r = e.call(0x76a9f0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = esp + 0x14u;
    { e.retslot(esp - 4, 0x90b2a9u); CallRet r = e.call(0x4fbd20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_NativeStringIntTree_IncrementIterator
    ebx = e.sr32(esp + 0x18u);
    esi = e.sr32(esp + 0x14u);
    e.tick(); goto L_90b220;
L_90b2b6:;
    ebp = e.sr32(esp + 0x1cu);
    ecx = e.sr32(ebp + 0x1f0u);
    eax = e.r32(ecx);
    ebp = (u32)(ebp + 0x1ecu);
    esi = ebp;
    ebx = eax;
    e.sw32(esp + 0x14u, esi);
    e.sw32(esp + 0x18u, ebx);
L_90b2d4:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(ebp + 0x4u);
    if (zf) goto L_90b2df;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90b2e4;
L_90b2df:;
    { e.retslot(esp - 4, 0x90b2e4u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b2e4:;
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90b370;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x48u, 0x9u);
    if (!zf) goto L_90b2fd;
    { e.retslot(esp - 4, 0x90b2fdu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b2fd:;
    { u32 A = ebx, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b307;
    { e.retslot(esp - 4, 0x90b307u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b307:;
    ecx = e.r32(ebx + 0x10u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b313;
    ecx = 0xf899a0u;
L_90b313:;
    edx = esp + 0xacu;
    ebx = ebx;
L_90b320:;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(ecx));
    e.w8(edx, (u8)eax);
    ecx = (u32)(ecx + 0x1u);
    edx = (u32)(edx + 0x1u);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_90b320; }
    { u32 A = ebx, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b338;
    { e.retslot(esp - 4, 0x90b338u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b338:;
    ecx = e.r32(0xe188a8u);
    edx = e.r32(ebx + 0x14u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x34u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1ef0u);
    e.sw32(esp + 0x1c0u, edx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x90b35au); CallRet r = e.call(0x76a9f0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = esp + 0x14u;
    { e.retslot(esp - 4, 0x90b363u); CallRet r = e.call(0x4fbd20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_NativeStringIntTree_IncrementIterator
    ebx = e.sr32(esp + 0x18u);
    esi = e.sr32(esp + 0x14u);
    e.tick(); goto L_90b2d4;
L_90b370:;
    ebp = e.sr32(esp + 0x1cu);
    ecx = e.sr32(ebp + 0x1fcu);
    eax = e.r32(ecx);
    ebp = (u32)(ebp + 0x1f8u);
    esi = ebp;
    ebx = eax;
    e.sw32(esp + 0x14u, esi);
    e.sw32(esp + 0x18u, ebx);
    edi = edi;
L_90b390:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(ebp + 0x4u);
    if (zf) goto L_90b39b;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90b3a0;
L_90b39b:;
    { e.retslot(esp - 4, 0x90b3a0u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b3a0:;
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90b426;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x48u, 0xau);
    if (!zf) goto L_90b3b9;
    { e.retslot(esp - 4, 0x90b3b9u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b3b9:;
    { u32 A = ebx, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b3c3;
    { e.retslot(esp - 4, 0x90b3c3u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b3c3:;
    ecx = e.r32(ebx + 0x10u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b3cf;
    ecx = 0xf899a0u;
L_90b3cf:;
    edx = esp + 0xacu;
L_90b3d6:;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(ecx));
    e.w8(edx, (u8)eax);
    ecx = (u32)(ecx + 0x1u);
    edx = (u32)(edx + 0x1u);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_90b3d6; }
    { u32 A = ebx, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b3ee;
    { e.retslot(esp - 4, 0x90b3eeu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b3ee:;
    ecx = e.r32(0xe188a8u);
    edx = e.r32(ebx + 0x14u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x34u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1ef0u);
    e.sw32(esp + 0x1c0u, edx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x90b410u); CallRet r = e.call(0x76a9f0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = esp + 0x14u;
    { e.retslot(esp - 4, 0x90b419u); CallRet r = e.call(0x4fbd20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_NativeStringIntTree_IncrementIterator
    ebx = e.sr32(esp + 0x18u);
    esi = e.sr32(esp + 0x14u);
    e.tick(); goto L_90b390;
L_90b426:;
    ebp = e.sr32(esp + 0x1cu);
    ecx = e.sr32(ebp + 0x118u);
    edi = e.r32(ecx);
    ebp = (u32)(ebp + 0x114u);
    esi = ebp;
    e.sw32(esp + 0x14u, esi);
    e.sw32(esp + 0x18u, edi);
L_90b442:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = e.sr32(ebp + 0x4u);
    if (zf) goto L_90b44d;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90b452;
L_90b44d:;
    { e.retslot(esp - 4, 0x90b452u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b452:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90b4c2;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x48u, 0xfu);
    if (!zf) goto L_90b46b;
    { e.retslot(esp - 4, 0x90b46bu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b46b:;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b475;
    { e.retslot(esp - 4, 0x90b475u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b475:;
    edx = e.r32(edi + 0xcu);
    e.sw32(esp + 0x1b0u, edx);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b489;
    { e.retslot(esp - 4, 0x90b489u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b489:;
    ecx = e.r32(0xe188a8u);
    x0 = X{{e.r32(edi + 0x10u), 0u, 0u, 0u}};
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x34u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1ef0u);
    e.sw32(esp + 0x1c4u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x90b4afu); CallRet r = e.call(0x76a9f0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = esp + 0x14u;
    { e.retslot(esp - 4, 0x90b4b8u); CallRet r = e.call(0x57f510u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    edi = e.sr32(esp + 0x18u);
    esi = e.sr32(esp + 0x14u);
    e.tick(); goto L_90b442;
L_90b4c2:;
    ebp = e.sr32(esp + 0x1cu);
    ecx = e.sr32(ebp + 0xb8u);
    esi = e.r32(ecx);
    ebp = (u32)(ebp + 0xb4u);
    e.sw32(esp + 0x14u, ebp);
    e.sw32(esp + 0x18u, esi);
L_90b4e0:;
    eax = e.sr32(esp + 0x1cu);
    edi = e.r32(eax + 0xb8u);
    eax = (u32)(eax + 0xb4u);
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_90b4f7;
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90b4fc;
L_90b4f7:;
    { e.retslot(esp - 4, 0x90b4fcu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b4fc:;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90b67a;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b50d;
    { e.retslot(esp - 4, 0x90b50du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b50d:;
    { u32 A = esi, B = (u32)(e.sr32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b517;
    { e.retslot(esp - 4, 0x90b517u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b517:;
    edx = e.r32(esi + 0x14u);
    ebx = e.r32(edx);
    edi = esi + 0x10u;
    e.sw32(esp + 0x24u, ebx);
    e.sw32(esp + 0x20u, edi);
L_90b527:;
    { u32 A = esi, B = (u32)(e.sr32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b531;
    { e.retslot(esp - 4, 0x90b531u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b531:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = esi + 0x10u;
    esi = e.r32(eax + 0x4u);
    if (zf) goto L_90b53f;
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90b544;
L_90b53f:;
    { e.retslot(esp - 4, 0x90b544u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b544:;
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90b664;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b555;
    { e.retslot(esp - 4, 0x90b555u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b555:;
    { u32 A = ebx, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b55f;
    { e.retslot(esp - 4, 0x90b55fu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b55f:;
    ebx = e.sr32(esp + 0x24u);
    eax = e.r32(ebx + 0x14u);
    edi = e.r32(eax);
    ebx = (u32)(ebx + 0x10u);
    esi = ebx;
    e.sw32(esp + 0x2cu, edi);
    e.sw32(esp + 0x28u, esi);
L_90b575:;
    ecx = e.sr32(esp + 0x20u);
    edx = e.sr32(esp + 0x24u);
    { u32 A = edx, B = (u32)(e.r32(ecx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b587;
    { e.retslot(esp - 4, 0x90b587u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b587:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebp = e.r32(ebx + 0x4u);
    if (zf) goto L_90b592;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90b597;
L_90b592:;
    { e.retslot(esp - 4, 0x90b597u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b597:;
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90b646;
    eax = e.sr32(esp + 0x14u);
    ecx = e.sr32(esp + 0x18u);
    e.sw32(esp + 0x48u, 0xbu);
    { u32 A = ecx, B = (u32)(e.r32(eax + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b5b9;
    { e.retslot(esp - 4, 0x90b5b9u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b5b9:;
    edx = e.sr32(esp + 0x18u);
    eax = e.r32(edx + 0xcu);
    ecx = e.sr32(esp + 0x20u);
    edx = e.sr32(esp + 0x24u);
    e.sw32(esp + 0x1acu, eax);
    { u32 A = edx, B = (u32)(e.r32(ecx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b5d9;
    { e.retslot(esp - 4, 0x90b5d9u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b5d9:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = e.sr32(esp + 0x24u);
    ecx = e.r32(eax + 0xcu);
    e.sw32(esp + 0x1b0u, ecx);
    if (!zf) goto L_90b5f0;
    { e.retslot(esp - 4, 0x90b5f0u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b5f0:;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b5fa;
    { e.retslot(esp - 4, 0x90b5fau); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b5fa:;
    edx = e.r32(edi + 0xcu);
    e.sw32(esp + 0x1b4u, edx);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b60e;
    { e.retslot(esp - 4, 0x90b60eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b60e:;
    eax = e.r32(edi + 0x10u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(0xe188a8u);
    ecx = (u32)(ecx + 0x1ef0u);
    e.sw32(esp + 0x1c0u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x90b630u); CallRet r = e.call(0x76a9f0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = esp + 0x28u;
    { e.retslot(esp - 4, 0x90b639u); CallRet r = e.call(0x57f4a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    edi = e.sr32(esp + 0x2cu);
    esi = e.sr32(esp + 0x28u);
    e.tick(); goto L_90b575;
L_90b646:;
    ecx = esp + 0x20u;
    { e.retslot(esp - 4, 0x90b64fu); CallRet r = e.call(0x57f920u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ebx = e.sr32(esp + 0x24u);
    edi = e.sr32(esp + 0x20u);
    esi = e.sr32(esp + 0x18u);
    ebp = e.sr32(esp + 0x14u);
    e.tick(); goto L_90b527;
L_90b664:;
    ecx = esp + 0x14u;
    { e.retslot(esp - 4, 0x90b66du); CallRet r = e.call(0x57f3c0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    esi = e.sr32(esp + 0x18u);
    ebp = e.sr32(esp + 0x14u);
    e.tick(); goto L_90b4e0;
L_90b67a:;
    ebp = e.sr32(esp + 0x1cu);
    edx = e.sr32(ebp + 0xc4u);
    esi = e.r32(edx);
    ebp = (u32)(ebp + 0xc0u);
    e.sw32(esp + 0x14u, ebp);
    e.sw32(esp + 0x18u, esi);
    goto L_90b6a0;
L_90b6a0:;
    eax = e.sr32(esp + 0x1cu);
    edi = e.r32(eax + 0xc4u);
    eax = (u32)(eax + 0xc0u);
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_90b6b7;
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90b6bc;
L_90b6b7:;
    { e.retslot(esp - 4, 0x90b6bcu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b6bc:;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90b83a;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b6cd;
    { e.retslot(esp - 4, 0x90b6cdu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b6cd:;
    { u32 A = esi, B = (u32)(e.sr32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b6d7;
    { e.retslot(esp - 4, 0x90b6d7u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b6d7:;
    eax = e.r32(esi + 0x14u);
    ebx = e.r32(eax);
    edi = esi + 0x10u;
    e.sw32(esp + 0x24u, ebx);
    e.sw32(esp + 0x20u, edi);
L_90b6e7:;
    { u32 A = esi, B = (u32)(e.sr32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b6f1;
    { e.retslot(esp - 4, 0x90b6f1u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b6f1:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = esi + 0x10u;
    esi = e.r32(eax + 0x4u);
    if (zf) goto L_90b6ff;
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90b704;
L_90b6ff:;
    { e.retslot(esp - 4, 0x90b704u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b704:;
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90b824;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b715;
    { e.retslot(esp - 4, 0x90b715u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b715:;
    { u32 A = ebx, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b71f;
    { e.retslot(esp - 4, 0x90b71fu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b71f:;
    ebx = e.sr32(esp + 0x24u);
    ecx = e.r32(ebx + 0x14u);
    edi = e.r32(ecx);
    ebx = (u32)(ebx + 0x10u);
    esi = ebx;
    e.sw32(esp + 0x2cu, edi);
    e.sw32(esp + 0x28u, esi);
L_90b735:;
    edx = e.sr32(esp + 0x20u);
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax, B = (u32)(e.r32(edx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b747;
    { e.retslot(esp - 4, 0x90b747u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b747:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebp = e.r32(ebx + 0x4u);
    if (zf) goto L_90b752;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90b757;
L_90b752:;
    { e.retslot(esp - 4, 0x90b757u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b757:;
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90b806;
    ecx = e.sr32(esp + 0x14u);
    edx = e.sr32(esp + 0x18u);
    e.sw32(esp + 0x48u, 0xdu);
    { u32 A = edx, B = (u32)(e.r32(ecx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b779;
    { e.retslot(esp - 4, 0x90b779u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b779:;
    eax = e.sr32(esp + 0x18u);
    ecx = e.r32(eax + 0xcu);
    edx = e.sr32(esp + 0x20u);
    eax = e.sr32(esp + 0x24u);
    e.sw32(esp + 0x1acu, ecx);
    { u32 A = eax, B = (u32)(e.r32(edx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b799;
    { e.retslot(esp - 4, 0x90b799u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b799:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ecx = e.sr32(esp + 0x24u);
    edx = e.r32(ecx + 0xcu);
    e.sw32(esp + 0x1b0u, edx);
    if (!zf) goto L_90b7b0;
    { e.retslot(esp - 4, 0x90b7b0u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b7b0:;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b7ba;
    { e.retslot(esp - 4, 0x90b7bau); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b7ba:;
    eax = e.r32(edi + 0xcu);
    e.sw32(esp + 0x1b4u, eax);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b7ce;
    { e.retslot(esp - 4, 0x90b7ceu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b7ce:;
    ecx = e.r32(edi + 0x10u);
    e.sw32(esp + 0x1b8u, ecx);
    ecx = e.r32(0xe188a8u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x34u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1ef0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x90b7f0u); CallRet r = e.call(0x76a9f0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = esp + 0x28u;
    { e.retslot(esp - 4, 0x90b7f9u); CallRet r = e.call(0x57f4a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    edi = e.sr32(esp + 0x2cu);
    esi = e.sr32(esp + 0x28u);
    e.tick(); goto L_90b735;
L_90b806:;
    ecx = esp + 0x20u;
    { e.retslot(esp - 4, 0x90b80fu); CallRet r = e.call(0x57f920u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ebx = e.sr32(esp + 0x24u);
    edi = e.sr32(esp + 0x20u);
    esi = e.sr32(esp + 0x18u);
    ebp = e.sr32(esp + 0x14u);
    e.tick(); goto L_90b6e7;
L_90b824:;
    ecx = esp + 0x14u;
    { e.retslot(esp - 4, 0x90b82du); CallRet r = e.call(0x57f3c0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    esi = e.sr32(esp + 0x18u);
    ebp = e.sr32(esp + 0x14u);
    e.tick(); goto L_90b6a0;
L_90b83a:;
    ebp = e.sr32(esp + 0x1cu);
    eax = e.sr32(ebp + 0xacu);
    esi = e.r32(eax);
    ebp = (u32)(ebp + 0xa8u);
    e.sw32(esp + 0x14u, ebp);
    e.sw32(esp + 0x18u, esi);
    goto L_90b860;
L_90b860:;
    eax = e.sr32(esp + 0x1cu);
    edi = e.r32(eax + 0xacu);
    eax = (u32)(eax + 0xa8u);
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_90b877;
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90b87c;
L_90b877:;
    { e.retslot(esp - 4, 0x90b87cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b87c:;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90b9fa;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b88d;
    { e.retslot(esp - 4, 0x90b88du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b88d:;
    { u32 A = esi, B = (u32)(e.sr32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b897;
    { e.retslot(esp - 4, 0x90b897u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b897:;
    ecx = e.r32(esi + 0x14u);
    ebx = e.r32(ecx);
    edi = esi + 0x10u;
    e.sw32(esp + 0x24u, ebx);
    e.sw32(esp + 0x20u, edi);
L_90b8a7:;
    { u32 A = esi, B = (u32)(e.sr32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b8b1;
    { e.retslot(esp - 4, 0x90b8b1u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b8b1:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = esi + 0x10u;
    esi = e.r32(eax + 0x4u);
    if (zf) goto L_90b8bf;
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90b8c4;
L_90b8bf:;
    { e.retslot(esp - 4, 0x90b8c4u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b8c4:;
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90b9e4;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b8d5;
    { e.retslot(esp - 4, 0x90b8d5u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b8d5:;
    { u32 A = ebx, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b8df;
    { e.retslot(esp - 4, 0x90b8dfu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b8df:;
    ebx = e.sr32(esp + 0x24u);
    edx = e.r32(ebx + 0x14u);
    edi = e.r32(edx);
    ebx = (u32)(ebx + 0x10u);
    esi = ebx;
    e.sw32(esp + 0x2cu, edi);
    e.sw32(esp + 0x28u, esi);
L_90b8f5:;
    eax = e.sr32(esp + 0x20u);
    ecx = e.sr32(esp + 0x24u);
    { u32 A = ecx, B = (u32)(e.r32(eax + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b907;
    { e.retslot(esp - 4, 0x90b907u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b907:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebp = e.r32(ebx + 0x4u);
    if (zf) goto L_90b912;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90b917;
L_90b912:;
    { e.retslot(esp - 4, 0x90b917u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b917:;
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90b9c6;
    edx = e.sr32(esp + 0x14u);
    eax = e.sr32(esp + 0x18u);
    e.sw32(esp + 0x48u, 0xeu);
    { u32 A = eax, B = (u32)(e.r32(edx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b939;
    { e.retslot(esp - 4, 0x90b939u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b939:;
    ecx = e.sr32(esp + 0x18u);
    edx = e.r32(ecx + 0xcu);
    eax = e.sr32(esp + 0x20u);
    ecx = e.sr32(esp + 0x24u);
    e.sw32(esp + 0x1b0u, edx);
    { u32 A = ecx, B = (u32)(e.r32(eax + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b959;
    { e.retslot(esp - 4, 0x90b959u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b959:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edx = e.sr32(esp + 0x24u);
    eax = e.r32(edx + 0xcu);
    e.sw32(esp + 0x1acu, eax);
    if (!zf) goto L_90b970;
    { e.retslot(esp - 4, 0x90b970u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b970:;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b97a;
    { e.retslot(esp - 4, 0x90b97au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b97a:;
    ecx = e.r32(edi + 0xcu);
    e.sw32(esp + 0x1b4u, ecx);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90b98e;
    { e.retslot(esp - 4, 0x90b98eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90b98e:;
    ecx = e.r32(0xe188a8u);
    edx = e.r32(edi + 0x10u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x34u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1ef0u);
    e.sw32(esp + 0x1c0u, edx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x90b9b0u); CallRet r = e.call(0x76a9f0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = esp + 0x28u;
    { e.retslot(esp - 4, 0x90b9b9u); CallRet r = e.call(0x57f4a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    edi = e.sr32(esp + 0x2cu);
    esi = e.sr32(esp + 0x28u);
    e.tick(); goto L_90b8f5;
L_90b9c6:;
    ecx = esp + 0x20u;
    { e.retslot(esp - 4, 0x90b9cfu); CallRet r = e.call(0x57f430u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ebx = e.sr32(esp + 0x24u);
    edi = e.sr32(esp + 0x20u);
    esi = e.sr32(esp + 0x18u);
    ebp = e.sr32(esp + 0x14u);
    e.tick(); goto L_90b8a7;
L_90b9e4:;
    ecx = esp + 0x14u;
    { e.retslot(esp - 4, 0x90b9edu); CallRet r = e.call(0x57f350u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    esi = e.sr32(esp + 0x18u);
    ebp = e.sr32(esp + 0x14u);
    e.tick(); goto L_90b860;
L_90b9fa:;
    ebp = e.sr32(esp + 0x1cu);
    ecx = e.sr32(ebp + 0xa0u);
    esi = e.r32(ecx);
    ebp = (u32)(ebp + 0x9cu);
    e.sw32(esp + 0x14u, ebp);
    e.sw32(esp + 0x18u, esi);
    goto L_90ba20;
L_90ba20:;
    eax = e.sr32(esp + 0x1cu);
    edi = e.r32(eax + 0xa0u);
    eax = (u32)(eax + 0x9cu);
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_90ba37;
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90ba3c;
L_90ba37:;
    { e.retslot(esp - 4, 0x90ba3cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90ba3c:;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90bbba;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_90ba4d;
    { e.retslot(esp - 4, 0x90ba4du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90ba4d:;
    { u32 A = esi, B = (u32)(e.sr32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90ba57;
    { e.retslot(esp - 4, 0x90ba57u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90ba57:;
    edx = e.r32(esi + 0x14u);
    ebx = e.r32(edx);
    edi = esi + 0x10u;
    e.sw32(esp + 0x24u, ebx);
    e.sw32(esp + 0x20u, edi);
L_90ba67:;
    { u32 A = esi, B = (u32)(e.sr32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90ba71;
    { e.retslot(esp - 4, 0x90ba71u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90ba71:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = esi + 0x10u;
    esi = e.r32(eax + 0x4u);
    if (zf) goto L_90ba7f;
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90ba84;
L_90ba7f:;
    { e.retslot(esp - 4, 0x90ba84u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90ba84:;
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90bba4;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_90ba95;
    { e.retslot(esp - 4, 0x90ba95u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90ba95:;
    { u32 A = ebx, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90ba9f;
    { e.retslot(esp - 4, 0x90ba9fu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90ba9f:;
    ebx = e.sr32(esp + 0x24u);
    eax = e.r32(ebx + 0x14u);
    edi = e.r32(eax);
    ebx = (u32)(ebx + 0x10u);
    esi = ebx;
    e.sw32(esp + 0x2cu, edi);
    e.sw32(esp + 0x28u, esi);
L_90bab5:;
    ecx = e.sr32(esp + 0x20u);
    edx = e.sr32(esp + 0x24u);
    { u32 A = edx, B = (u32)(e.r32(ecx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90bac7;
    { e.retslot(esp - 4, 0x90bac7u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90bac7:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebp = e.r32(ebx + 0x4u);
    if (zf) goto L_90bad2;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90bad7;
L_90bad2:;
    { e.retslot(esp - 4, 0x90bad7u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90bad7:;
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90bb86;
    eax = e.sr32(esp + 0x14u);
    ecx = e.sr32(esp + 0x18u);
    e.sw32(esp + 0x48u, 0xcu);
    { u32 A = ecx, B = (u32)(e.r32(eax + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90baf9;
    { e.retslot(esp - 4, 0x90baf9u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90baf9:;
    edx = e.sr32(esp + 0x18u);
    eax = e.r32(edx + 0xcu);
    ecx = e.sr32(esp + 0x20u);
    edx = e.sr32(esp + 0x24u);
    e.sw32(esp + 0x1b0u, eax);
    { u32 A = edx, B = (u32)(e.r32(ecx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90bb19;
    { e.retslot(esp - 4, 0x90bb19u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90bb19:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = e.sr32(esp + 0x24u);
    ecx = e.r32(eax + 0xcu);
    e.sw32(esp + 0x1acu, ecx);
    if (!zf) goto L_90bb30;
    { e.retslot(esp - 4, 0x90bb30u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90bb30:;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90bb3a;
    { e.retslot(esp - 4, 0x90bb3au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90bb3a:;
    edx = e.r32(edi + 0xcu);
    e.sw32(esp + 0x1b4u, edx);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90bb4e;
    { e.retslot(esp - 4, 0x90bb4eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90bb4e:;
    eax = e.r32(edi + 0x10u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(0xe188a8u);
    ecx = (u32)(ecx + 0x1ef0u);
    e.sw32(esp + 0x1c0u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x90bb70u); CallRet r = e.call(0x76a9f0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = esp + 0x28u;
    { e.retslot(esp - 4, 0x90bb79u); CallRet r = e.call(0x57f4a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    edi = e.sr32(esp + 0x2cu);
    esi = e.sr32(esp + 0x28u);
    e.tick(); goto L_90bab5;
L_90bb86:;
    ecx = esp + 0x20u;
    { e.retslot(esp - 4, 0x90bb8fu); CallRet r = e.call(0x57f430u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ebx = e.sr32(esp + 0x24u);
    edi = e.sr32(esp + 0x20u);
    esi = e.sr32(esp + 0x18u);
    ebp = e.sr32(esp + 0x14u);
    e.tick(); goto L_90ba67;
L_90bba4:;
    ecx = esp + 0x14u;
    { e.retslot(esp - 4, 0x90bbadu); CallRet r = e.call(0x57f350u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    esi = e.sr32(esp + 0x18u);
    ebp = e.sr32(esp + 0x14u);
    e.tick(); goto L_90ba20;
L_90bbba:;
    ebp = e.sr32(esp + 0x1cu);
    edx = e.sr32(ebp + 0xd0u);
    ebx = e.r32(edx);
    ebp = (u32)(ebp + 0xccu);
    e.sw32(esp + 0x14u, ebp);
    e.sw32(esp + 0x18u, ebx);
    goto L_90bbe0;
L_90bbe0:;
    eax = e.sr32(esp + 0x1cu);
    esi = e.r32(eax + 0xd0u);
    eax = (u32)(eax + 0xccu);
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_90bbf7;
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90bbfc;
L_90bbf7:;
    { e.retslot(esp - 4, 0x90bbfcu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90bbfc:;
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90bce5;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_90bc0d;
    { e.retslot(esp - 4, 0x90bc0du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90bc0d:;
    { u32 A = ebx, B = (u32)(e.sr32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90bc17;
    { e.retslot(esp - 4, 0x90bc17u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90bc17:;
    eax = e.r32(ebx + 0x14u);
    edi = e.r32(eax);
    esi = ebx + 0x10u;
    e.sw32(esp + 0x2cu, edi);
    e.sw32(esp + 0x28u, esi);
L_90bc27:;
    { u32 A = ebx, B = (u32)(e.sr32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90bc31;
    { e.retslot(esp - 4, 0x90bc31u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90bc31:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebp = e.r32(ebx + 0x14u);
    eax = ebx + 0x10u;
    if (zf) goto L_90bc3f;
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90bc44;
L_90bc3f:;
    { e.retslot(esp - 4, 0x90bc44u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90bc44:;
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90bccf;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x48u, 0x10u);
    if (!zf) goto L_90bc5d;
    { e.retslot(esp - 4, 0x90bc5du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90bc5d:;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90bc67;
    { e.retslot(esp - 4, 0x90bc67u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90bc67:;
    ecx = e.r32(edi + 0xcu);
    edx = e.sr32(esp + 0x14u);
    e.sw32(esp + 0x1b0u, ecx);
    { u32 A = ebx, B = (u32)(e.r32(edx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90bc7f;
    { e.retslot(esp - 4, 0x90bc7fu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90bc7f:;
    eax = e.r32(ebx + 0xcu);
    e.sw32(esp + 0x1acu, eax);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90bc93;
    { e.retslot(esp - 4, 0x90bc93u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90bc93:;
    ecx = e.r32(edi + 0x10u);
    e.sw32(esp + 0x1b8u, ecx);
    ecx = e.r32(0xe188a8u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x34u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1ef0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x90bcb5u); CallRet r = e.call(0x76a9f0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = esp + 0x28u;
    { e.retslot(esp - 4, 0x90bcbeu); CallRet r = e.call(0x57f4a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    edi = e.sr32(esp + 0x2cu);
    esi = e.sr32(esp + 0x28u);
    ebp = e.sr32(esp + 0x14u);
    e.tick(); goto L_90bc27;
L_90bccf:;
    ecx = esp + 0x14u;
    { e.retslot(esp - 4, 0x90bcd8u); CallRet r = e.call(0x57f430u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ebx = e.sr32(esp + 0x18u);
    ebp = e.sr32(esp + 0x14u);
    e.tick(); goto L_90bbe0;
L_90bce5:;
    ebp = e.sr32(esp + 0x1cu);
    eax = e.sr32(ebp + 0xdcu);
    edi = e.r32(eax);
    ebp = (u32)(ebp + 0xd8u);
    esi = ebp;
    e.sw32(esp + 0x28u, esi);
    e.sw32(esp + 0x2cu, edi);
L_90bd01:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = e.sr32(ebp + 0x4u);
    if (zf) goto L_90bd0c;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90bd11;
L_90bd0c:;
    { e.retslot(esp - 4, 0x90bd11u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90bd11:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90bd7d;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x48u, 0x11u);
    if (!zf) goto L_90bd2a;
    { e.retslot(esp - 4, 0x90bd2au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90bd2a:;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90bd34;
    { e.retslot(esp - 4, 0x90bd34u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90bd34:;
    ecx = e.r32(edi + 0xcu);
    e.sw32(esp + 0x1b0u, ecx);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90bd48;
    { e.retslot(esp - 4, 0x90bd48u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90bd48:;
    ecx = e.r32(0xe188a8u);
    edx = e.r32(edi + 0x10u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x34u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1ef0u);
    e.sw32(esp + 0x1c0u, edx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x90bd6au); CallRet r = e.call(0x76a9f0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = esp + 0x28u;
    { e.retslot(esp - 4, 0x90bd73u); CallRet r = e.call(0x57f4a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    edi = e.sr32(esp + 0x2cu);
    esi = e.sr32(esp + 0x28u);
    e.tick(); goto L_90bd01;
L_90bd7d:;
    ecx = e.sr32(esp + 0x1c4u);
    edi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x90cdd0 BSP_StringIntMap_SumNationMissions: 311 lenh exe, ret 0x4
template <int PC, class E> CallRet l_90cdd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca5613u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x58u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    e.sw32(esp + 0x14u, ebx);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    e.sw32(esp + 0x24u, ebx);
    e.sw32(esp + 0x28u, ebx);
    e.sw32(esp + 0x2cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x90ce11u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90ce2f;
    ecx = e.sr32(esp + 0x20u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x90ce2cu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_90ce2f:;
    eax = e.sr32(ebp + 0x8u);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x6cu, ebx);
    if (!zf) goto L_90ce64;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x90ce47u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90ce76;
    edx = e.sr32(esp + 0x20u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf1468u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x90ce5fu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
    goto L_90ce76;
L_90ce64:;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90ce76;
    { u32 V = 0xd18780u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x90ce76u); CallRet r = e.call(0x41e350u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_AssignCString
L_90ce76:;
    e.sw32(esp + 0x28u, ebx);
    e.sw32(esp + 0x2cu, ebx);
    esi = 0x1u;
    edi = (u32)(edi + 0xcu);
    e.sw8(esp + 0x6cu, 0x1u);
    e.sw32(esp + 0x18u, esi);
    e.sw32(esp + 0x14u, edi);
    goto L_90ce9d;
L_90ce95:;
    ebx = e.sr32(esp + 0x10u);
    esi = e.sr32(esp + 0x18u);
L_90ce9d:;
    { u32 A = esi, B = (u32)(0xau); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_90ceff;
    eax = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    e.sw32(esp + 0x38u, eax);
    e.sw32(esp + 0x3cu, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x90ceb9u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x34u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_90ced7;
    eax = e.sr32(esp + 0x30u);
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce43bcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x90ced4u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_90ced7:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ebx = (u32)(ebx | 0x1u);
    ecx = esp + 0x38u;
    e.sw8(esp + 0x74u, 0x2u);
    e.sw32(esp + 0x18u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x90cef2u); CallRet r = e.call(0x4263b0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ConcatInt
    e.sw32(esp + 0x6cu, 0x3u);
    ebx = (u32)(ebx | 0x2u);
    goto L_90cf18;
L_90ceff:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x44u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x90cf09u); CallRet r = e.call(0x4260b0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_FromInt
    edi = e.sr32(esp + 0x34u);
    e.sw32(esp + 0x6cu, 0x4u);
    ebx = (u32)(ebx | 0x4u);
L_90cf18:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x3cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    e.sw32(esp + 0x18u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x90cf2bu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    esi = eax;
    eax = esp + 0x28u;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x6cu, 0x5u);
    if (zf) goto L_90cf66;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x90cf4bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90cf66;
    ecx = e.sr32(esp + 0x28u);
    edx = e.r32(esi + 0x4u);
    eax = e.sr32(esp + 0x2cu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x90cf63u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_90cf66:;
    ecx = e.sr32(esp + 0x3cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x6cu, 0x4u);
    if (zf) goto L_90cf8a;
    eax = e.sr32(esp + 0x38u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x90cf83u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x90cf8au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_90cf8a:;
    { u8 A = (u8)ebx, B = (u8)(0x4u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x6cu, 0x3u);
    if (zf) goto L_90cfbd;
    ecx = e.sr32(esp + 0x44u);
    ebx = (u32)(ebx & 0xfffffffbu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, ebx);
    if (zf) goto L_90cfbd;
    eax = e.sr32(esp + 0x40u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x90cfb6u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x90cfbdu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_90cfbd:;
    { u8 A = (u8)ebx, B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x6cu, 0x2u);
    if (zf) goto L_90cff0;
    ecx = e.sr32(esp + 0x4cu);
    ebx = (u32)(ebx & 0xfffffffdu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, ebx);
    if (zf) goto L_90cff0;
    eax = e.sr32(esp + 0x48u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x90cfe9u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x90cff0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_90cff0:;
    { u8 A = (u8)ebx, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x6cu, 0x1u);
    if (zf) goto L_90d01f;
    ebx = (u32)(ebx & 0xfffffffeu);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, ebx);
    if (zf) goto L_90d01f;
    eax = e.sr32(esp + 0x30u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x90d018u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x90d01fu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_90d01f:;
    edi = e.sr32(esp + 0x14u);
    ecx = esp + 0x28u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x90d02fu); CallRet r = e.call(0x4bf370u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CaseInsensitiveStringIntMap_LowerBound
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    esi = eax;
    e.sw32(esp + 0x54u, esi);
    if (!zf) goto L_90d03e;
    { e.retslot(esp - 4, 0x90d03eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90d03e:;
    { u32 A = esi, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x50u, edi);
    if (zf) goto L_90d078;
    { u32 A = e.sr32(esp + 0x28u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90d057;
    eax = e.r32(esi + 0xcu);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    goto L_90d06e;
L_90d057:;
    { u32 A = e.r32(esi + 0xcu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90d072;
    edx = e.r32(esi + 0x10u);
    eax = e.sr32(esp + 0x2cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x90d06bu); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
L_90d06e:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf!=of)) goto L_90d078;
L_90d072:;
    eax = esp + 0x50u;
    goto L_90d087;
L_90d078:;
    ecx = e.r32(edi + 0x4u);
    e.sw32(esp + 0x5cu, ecx);
    e.sw32(esp + 0x58u, edi);
    eax = esp + 0x58u;
L_90d087:;
    esi = e.r32(eax);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edx = e.sr32(esp + 0x14u);
    edi = e.r32(eax + 0x4u);
    ebx = e.r32(edx + 0x4u);
    if (zf) goto L_90d09b;
    { u32 A = esi, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90d0a0;
L_90d09b:;
    { e.retslot(esp - 4, 0x90d0a0u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90d0a0:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_90d139;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_90d0b1;
    { e.retslot(esp - 4, 0x90d0b1u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90d0b1:;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90d0bb;
    { e.retslot(esp - 4, 0x90d0bbu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_90d0bb:;
    eax = e.r32(edi + 0x14u);
    e.sw32(esp + 0x1cu, (u32)(e.sr32(esp + 0x1cu) + eax));
    eax = e.sr32(esp + 0x18u);
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(0xfu); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x18u, eax);
    if ((sf!=of)) { e.tick(); goto L_90ce95; }
    ecx = e.sr32(esp + 0x2cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x6cu, 0x0u);
    if (zf) goto L_90d0fa;
    eax = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x90d0f3u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x90d0fau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_90d0fa:;
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x6cu, 0xffffffffu);
    if (zf) goto L_90d121;
    edx = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x90d11au); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x90d121u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_90d121:;
    eax = e.sr32(esp + 0x1cu);
    ecx = e.sr32(esp + 0x64u);
    e.fs_w32(0u, ecx);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_90d139:;
    ecx = e.sr32(esp + 0x2cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x6cu, 0x0u);
    if (zf) goto L_90d15d;
    eax = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x90d156u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x90d15du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_90d15d:;
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x6cu, 0xffffffffu);
    if (zf) goto L_90d184;
    ecx = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x90d17du); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x90d184u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_90d184:;
    ecx = e.sr32(esp + 0x64u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    eax = 0u;
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x90d2f0 BSP_LuaObjectHolder_Destruct: 19 lenh exe, ret 0x0
template <int PC, class E> CallRet l_90d2f0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca5628u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.sw32(esp + 0x4u, esi);
    e.w32(esi, 0xd18784u);
    ecx = esi + 0x4u;
    e.sw32(esp + 0x10u, 0x0u);
    { e.retslot(esp - 4, 0x90d323u); CallRet r = e.call(0x441210u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObjectVector_Tidy
    ecx = e.sr32(esp + 0x8u);
    e.w32(esi, 0xce3784u);
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x90f290 BSP_MissionScoring_SetSlotActionMedal: 9 lenh exe, ret 0xc
template <int PC, class E> CallRet l_90f290(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    edx = e.sr32(esp + 0x4u);
    eax = e.sr32(esp + 0x8u);
    edx = edx * 0x284u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edx + ecx + 0x64u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x90f2a8u); CallRet r = e.call(0x5070c0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CaseInsensitiveStringIntMap_Index
    ecx = (u32)e.sr8(esp + 0xcu);
    e.w32(eax, ecx);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0x90fa40 BSP_MissionScoring_SyncProfileCounters: 290 lenh exe, ret 0x0
template <int PC, class E> CallRet l_90fa40(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    eax = e.fs_r32(0u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca586eu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    eax = e.r32(0xe188a8u);
    ecx = e.r32(eax + 0x1fe4u);
    esp = (u32)(esp - 0x1acu);
    { u32 A = ecx, B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    if (!zf) goto L_90fcd6;
    { u32 V = 0x15u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x90fa82u); CallRet r = e.call(0x75b430u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SessionMessage_ConstructBase
    e.sw32(esp + 0x24u, 0x1u);
    e.sw32(esp + 0x20u, 0xd035b8u);
    e.sw32(esp + 0x3cu, 0xffffffffu);
    eax = e.r32(0xe188a8u);
    ecx = e.r32(eax + 0x18ecu);
    edx = e.r32(0xd187e4u);
    eax = e.r32(0xd187e8u);
    e.sw32(esp + 0x3cu, ecx);
    ecx = e.r32(0xd187ecu);
    e.sw32(esp + 0x9cu, edx);
    edx = (edx & 0xFFFF0000u) | (u16)(e.r16(0xd187f0u));
    e.sw32(esp + 0xa0u, eax);
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(0xd187f2u));
    e.sw32(esp + 0xa4u, ecx);
    { u32 V = 0xd187e4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xcu;
    e.sw32(esp + 0x1c0u, 0x0u);
    e.sw32(esp + 0x3cu, 0x13u);
    e.sw16(esp + 0xacu, (u16)edx);
    e.sw8(esp + 0xaeu, (u8)eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x90fb0bu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(0xe188a8u);
    edx = esp + 0x8u;
    ecx = (u32)(ecx + 0x650u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x1c0u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x90fb29u); CallRet r = e.call(0x5097d0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Profile_GetNamedCounter
    e.sw32(esp + 0x1a8u, eax);
    eax = e.sr32(esp + 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1bcu, 0x0u);
    if (zf) goto L_90fb57;
    ecx = e.sr32(esp + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x90fb50u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x90fb57u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_90fb57:;
    ecx = e.r32(0xe188a8u);
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1ef0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x90fb6du); CallRet r = e.call(0x770af0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Session_SendMessageToSecondaryFirstPeer
    ecx = e.r32(0xd187d4u);
    edx = e.r32(0xd187d8u);
    eax = e.r32(0xd187dcu);
    e.sw32(esp + 0x9cu, ecx);
    ecx = (ecx & 0xFFFF0000u) | (u16)(e.r16(0xd187e0u));
    e.sw32(esp + 0xa0u, edx);
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(0xd187e2u));
    e.sw16(esp + 0xa8u, (u16)ecx);
    { u32 V = 0xd187d4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xcu;
    e.sw32(esp + 0xa8u, eax);
    e.sw8(esp + 0xaeu, (u8)edx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x90fbbdu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(0xe188a8u);
    eax = esp + 0x8u;
    ecx = (u32)(ecx + 0x650u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x1c0u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x90fbdbu); CallRet r = e.call(0x5097d0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Profile_GetNamedCounter
    e.sw32(esp + 0x1a8u, eax);
    eax = e.sr32(esp + 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1bcu, 0x0u);
    if (zf) goto L_90fc09;
    ecx = e.sr32(esp + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x90fc02u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x90fc09u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_90fc09:;
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(0xe188a8u);
    ecx = (u32)(ecx + 0x1ef0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x90fc1fu); CallRet r = e.call(0x770af0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Session_SendMessageToSecondaryFirstPeer
    edx = e.r32(0xd187c4u);
    ecx = e.r32(0xd187ccu);
    eax = e.r32(0xd187c8u);
    e.sw32(esp + 0x9cu, edx);
    edx = e.r32(0xd187d0u);
    e.sw32(esp + 0xa4u, ecx);
    { u32 V = 0xd187c4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xcu;
    e.sw32(esp + 0xa4u, eax);
    e.sw32(esp + 0xacu, edx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x90fc60u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(0xe188a8u);
    eax = esp + 0x8u;
    ecx = (u32)(ecx + 0x650u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x1c0u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x90fc7eu); CallRet r = e.call(0x5097d0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Profile_GetNamedCounter
    e.sw32(esp + 0x1a8u, eax);
    eax = e.sr32(esp + 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1bcu, 0x0u);
    if (zf) goto L_90fcac;
    ecx = e.sr32(esp + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x90fca5u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x90fcacu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_90fcac:;
    ecx = e.r32(0xe188a8u);
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1ef0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x90fcc2u); CallRet r = e.call(0x770af0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Session_SendMessageToSecondaryFirstPeer
    ecx = e.sr32(esp + 0x1b4u);
    e.fs_w32(0u, ecx);
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_90fcd6:;
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_90fef5;
    esi = e.r32(eax + 0x18ecu);
    { u32 V = 0xd187e4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x90fcf3u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ebx = 0x4u;
    { u32 V = 0xd187e4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xcu;
    e.sw32(esp + 0x1c0u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x90fd0du); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(0xe188a8u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    ecx = (u32)(ecx + 0x650u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x1c4u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x90fd2du); CallRet r = e.call(0x5097d0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Profile_GetNamedCounter
    edx = e.r32(0xe188a8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(edx + 0x21a0u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x90fd45u); CallRet r = e.call(0x90ede0u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_MissionScoring_GrantAward
    eax = e.sr32(esp + 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1bcu, (u8)ebx);
    if (zf) goto L_90fd6b;
    ecx = e.sr32(esp + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x90fd64u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x90fd6bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_90fd6b:;
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1bcu, 0xffffffffu);
    if (zf) goto L_90fd95;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x90fd8eu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x90fd95u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_90fd95:;
    { u32 V = 0xd187d4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xcu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x90fda3u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ebx = 0x6u;
    { u32 V = 0xd187d4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    e.sw32(esp + 0x1c0u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x90fdbdu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(0xe188a8u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xcu;
    ecx = (u32)(ecx + 0x650u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x1c4u, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x90fdddu); CallRet r = e.call(0x5097d0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Profile_GetNamedCounter
    edx = e.r32(0xe188a8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(edx + 0x21a0u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x90fdf5u); CallRet r = e.call(0x90ede0u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_MissionScoring_GrantAward
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1bcu, (u8)ebx);
    if (zf) goto L_90fe1b;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x90fe14u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x90fe1bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_90fe1b:;
    ecx = e.sr32(esp + 0xcu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1bcu, 0xffffffffu);
    if (zf) goto L_90fe45;
    eax = e.sr32(esp + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x90fe3eu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x90fe45u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_90fe45:;
    { u32 V = 0xd187c4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x90fe53u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ebx = 0x8u;
    { u32 V = 0xd187c4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x1c0u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x90fe6du); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(0xe188a8u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    ecx = (u32)(ecx + 0x650u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x1c4u, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x90fe8du); CallRet r = e.call(0x5097d0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Profile_GetNamedCounter
    edx = e.r32(0xe188a8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(edx + 0x21a0u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x90fea5u); CallRet r = e.call(0x90ede0u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_MissionScoring_GrantAward
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1bcu, (u8)ebx);
    if (zf) goto L_90fecb;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x90fec4u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x90fecbu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_90fecb:;
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1bcu, 0xffffffffu);
    if (zf) goto L_90fef5;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x90feeeu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x90fef5u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_90fef5:;
    ecx = e.sr32(esp + 0x1b4u);
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x9105f0 BSP_ObjectiveListsMessage_Apply: 198 lenh exe, ret 0x0
template <int PC, class E> CallRet l_9105f0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false, sf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca58c8u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0xcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.sw32(esp + 0xcu, 0x0u);
    e.sw32(esp + 0x10u, 0x0u);
    eax = e.r32(esi + 0x18u);
    ebx = (u32)(ebx | 0xffffffffu);
    { u32 A = eax, B = (u32)(0x7u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x1cu, 0x0u);
    if (!(cf||zf)) goto L_910892;
    switch (e.r32(eax * 4 + 0x9108c8u)) { case 0x91063au: goto L_91063a; case 0x9106b5u: goto L_9106b5; case 0x9106d6u: goto L_9106d6; case 0x9106f7u: goto L_9106f7; case 0x910718u: goto L_910718; case 0x910739u: goto L_910739; case 0x91075au: goto L_91075a; case 0x91077bu: goto L_91077b; default: return e.trap(0x910633u); }
L_91063a:;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(esi + 0x134u));
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9106a3;
    ecx = 0xe196ccu;
    { e.retslot(esp - 4, 0x91064eu); CallRet r = e.call(0x498ff0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_CheckedNativeStringVector_Clear_00498ff0
    ecx = 0xe196dcu;
    { e.retslot(esp - 4, 0x910658u); CallRet r = e.call(0x498ff0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_CheckedNativeStringVector_Clear_00498ff0
    ecx = 0xe196ecu;
    { e.retslot(esp - 4, 0x910662u); CallRet r = e.call(0x498ff0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_CheckedNativeStringVector_Clear_00498ff0
    ecx = 0xe196fcu;
    { e.retslot(esp - 4, 0x91066cu); CallRet r = e.call(0x5f6190u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_BitVector_Clear_005F6190
    ecx = 0xe19710u;
    { e.retslot(esp - 4, 0x910676u); CallRet r = e.call(0x5f6190u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_BitVector_Clear_005F6190
    ecx = 0xe19724u;
    { e.retslot(esp - 4, 0x910680u); CallRet r = e.call(0x5f6190u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_BitVector_Clear_005F6190
    ecx = 0xe19738u;
    { e.retslot(esp - 4, 0x91068au); CallRet r = e.call(0x622f50u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ecx = 0xe19748u;
    { e.retslot(esp - 4, 0x910694u); CallRet r = e.call(0x622f50u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ecx = 0xe19758u;
    { e.retslot(esp - 4, 0x91069eu); CallRet r = e.call(0x622f50u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    goto L_910892;
L_9106a3:;
    { u8 A = (u8)eax, B = (u8)(0x1u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_910892;
    { e.retslot(esp - 4, 0x9106b0u); CallRet r = e.call(0x626c50u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaOptionTables_ApplyDefaultStrings
    goto L_910892;
L_9106b5:;
    esi = (u32)(esi + 0x1cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9106c2u); CallRet r = e.call(0x41e350u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_AssignCString
    eax = esp + 0xcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe196ccu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9106d1u); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    goto L_910892;
L_9106d6:;
    esi = (u32)(esi + 0x1cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9106e3u); CallRet r = e.call(0x41e350u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_AssignCString
    ecx = esp + 0xcu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe196dcu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9106f2u); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    goto L_910892;
L_9106f7:;
    esi = (u32)(esi + 0x1cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x910704u); CallRet r = e.call(0x41e350u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_AssignCString
    edx = esp + 0xcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe196ecu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x910713u); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    goto L_910892;
L_910718:;
    esi = (u32)(esi + 0x1cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x910725u); CallRet r = e.call(0x41e350u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_AssignCString
    eax = esp + 0xcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe19768u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x910734u); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    goto L_910892;
L_910739:;
    esi = (u32)(esi + 0x1cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x910746u); CallRet r = e.call(0x41e350u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_AssignCString
    ecx = esp + 0xcu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe19778u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x910755u); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    goto L_910892;
L_91075a:;
    esi = (u32)(esi + 0x1cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x910767u); CallRet r = e.call(0x41e350u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_AssignCString
    edx = esp + 0xcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe19788u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x910776u); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    goto L_910892;
L_91077b:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    { u32 A = e.r32(esi + 0x11cu), B = (u32)(ebx); u32 R = (u32)(A + B); sf = ((R >> 31) & 1) != 0; e.w32(esi + 0x11cu, R); (void)R; }
    if (sf) goto L_9107aa;
L_910786:;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(esi + edi + 0x1cu));
    edi = (u32)(edi + 0x1u);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_910795;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    goto L_910797;
L_910795:;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
L_910797:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe196fcu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9107a2u); CallRet r = e.call(0x49f2d0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = e.r32(esi + 0x11cu), B = (u32)(ebx); u32 R = (u32)(A + B); sf = ((R >> 31) & 1) != 0; e.w32(esi + 0x11cu, R); (void)R; }
    if (!sf) { e.tick(); goto L_910786; }
L_9107aa:;
    { u32 A = e.r32(esi + 0x120u), B = (u32)(ebx); u32 R = (u32)(A + B); sf = ((R >> 31) & 1) != 0; e.w32(esi + 0x120u, R); (void)R; }
    if (sf) goto L_9107d6;
L_9107b2:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(esi + edi + 0x1cu));
    edi = (u32)(edi + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9107c1;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    goto L_9107c3;
L_9107c1:;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
L_9107c3:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe19710u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9107ceu); CallRet r = e.call(0x49f2d0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = e.r32(esi + 0x120u), B = (u32)(ebx); u32 R = (u32)(A + B); sf = ((R >> 31) & 1) != 0; e.w32(esi + 0x120u, R); (void)R; }
    if (!sf) { e.tick(); goto L_9107b2; }
L_9107d6:;
    { u32 A = e.r32(esi + 0x124u), B = (u32)(ebx); u32 R = (u32)(A + B); sf = ((R >> 31) & 1) != 0; e.w32(esi + 0x124u, R); (void)R; }
    if (sf) goto L_910804;
    edi = edi;
L_9107e0:;
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(esi + edi + 0x1cu));
    edi = (u32)(edi + 0x1u);
    { u8 A = (u8)edx, B = (u8)((u8)edx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9107ef;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    goto L_9107f1;
L_9107ef:;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
L_9107f1:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe19724u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9107fcu); CallRet r = e.call(0x49f2d0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = e.r32(esi + 0x124u), B = (u32)(ebx); u32 R = (u32)(A + B); sf = ((R >> 31) & 1) != 0; e.w32(esi + 0x124u, R); (void)R; }
    if (!sf) { e.tick(); goto L_9107e0; }
L_910804:;
    { u32 A = e.r32(esi + 0x128u), B = (u32)(ebx); u32 R = (u32)(A + B); sf = ((R >> 31) & 1) != 0; e.w32(esi + 0x128u, R); (void)R; }
    if (sf) goto L_910833;
L_910810:;
    eax = (u32)(i32)(int8_t)e.r8(esi + edi + 0x1cu);
    ecx = esp + 0xcu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe19738u;
    e.sw32(esp + 0x10u, eax);
    edi = (u32)(edi + 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x91082bu); CallRet r = e.call(0x6257d0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = e.r32(esi + 0x128u), B = (u32)(ebx); u32 R = (u32)(A + B); sf = ((R >> 31) & 1) != 0; e.w32(esi + 0x128u, R); (void)R; }
    if (!sf) { e.tick(); goto L_910810; }
L_910833:;
    { u32 A = e.r32(esi + 0x12cu), B = (u32)(ebx); u32 R = (u32)(A + B); sf = ((R >> 31) & 1) != 0; e.w32(esi + 0x12cu, R); (void)R; }
    if (sf) goto L_910863;
    goto L_910840;
L_910840:;
    edx = (u32)(i32)(int8_t)e.r8(esi + edi + 0x1cu);
    eax = esp + 0xcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe19748u;
    e.sw32(esp + 0x10u, edx);
    edi = (u32)(edi + 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x91085bu); CallRet r = e.call(0x6257d0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = e.r32(esi + 0x12cu), B = (u32)(ebx); u32 R = (u32)(A + B); sf = ((R >> 31) & 1) != 0; e.w32(esi + 0x12cu, R); (void)R; }
    if (!sf) { e.tick(); goto L_910840; }
L_910863:;
    { u32 A = e.r32(esi + 0x130u), B = (u32)(ebx); u32 R = (u32)(A + B); sf = ((R >> 31) & 1) != 0; e.w32(esi + 0x130u, R); (void)R; }
    if (sf) goto L_910891;
    edi = edi + esi + 0x1cu;
L_910870:;
    ecx = (u32)(i32)(int8_t)e.r8(edi);
    edx = esp + 0xcu;
    e.sw32(esp + 0xcu, ecx);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe19758u;
    edi = (u32)(edi + 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x910889u); CallRet r = e.call(0x6257d0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = e.r32(esi + 0x130u), B = (u32)(ebx); u32 R = (u32)(A + B); sf = ((R >> 31) & 1) != 0; e.w32(esi + 0x130u, R); (void)R; }
    if (!sf) { e.tick(); goto L_910870; }
L_910891:;
    edi = e.sr32(esp); esp += 4;
L_910892:;
    eax = e.sr32(esp + 0x10u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    esi = e.sr32(esp); esp += 4;
    e.sw32(esp + 0x18u, ebx);
    ebx = e.sr32(esp); esp += 4;
    if (zf) goto L_9108b7;
    ecx = e.sr32(esp + 0x4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x9108b0u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9108b7u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_9108b7:;
    ecx = e.sr32(esp + 0xcu);
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x913d80 BSP_MissionScoring_RecordComponentFailure: 233 lenh exe, ret 0xc
template <int PC, class E> CallRet l_913d80(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xffffffc0u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca5b30u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x68u);
    eax = e.r32(0xe188a8u);
    { u32 A = e.r32(eax + 0x1fe4u), B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x18u, ecx);
    if (zf) goto L_9140e0;
    ecx = e.sr32(ebp + 0xcu);
    ecx = e.r32(ecx + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1cu, ecx);
    if (zf) goto L_9140e0;
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x108u);
    { e.retslot(esp - 4, 0x913dd3u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    edi = e.sr32(ebp + 0x8u);
    esi = eax;
    { u8 A = e.r8(esi + 0x21u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_913fb8;
    ebx = e.r32(esi + 0x1cu);
    { u32 A = ebx, B = (u32)(0x7u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) goto L_913fb8;
    eax = e.r32(esi + 0xacu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_913e3f;
    ecx = e.r32(esi + 0x4u);
    { e.retslot(esp - 4, 0x913e00u); CallRet r = e.call(0x779a00u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_OrdnanceKind_ToCategory
    ecx = e.r32(esi + 0xacu);
    eax = e.r32(ecx + eax * 4 + 0x1acu);
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_913e3f;
    edx = e.r32(0xe188a8u);
    ecx = e.r32(edi + 0x54u);
    eax = e.r32(edx + eax * 4 + 0x18ccu);
    { u32 A = ecx, B = (u32)(e.r32(eax + 0x28u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_913e3f;
    eax = e.sr32(esp + 0x18u);
    ebx = ebx * 0x284u;
    e.w32(ebx + eax + 0x194u, (u32)(e.r32(ebx + eax + 0x194u) + 0x1u));
    ebx = ebx + eax + 0x194u;
L_913e3f:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_913fb4;
    eax = e.r32(edi + 0x54u);
    ecx = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(e.r32(ecx + 0x54u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_913fb4;
    edx = e.r32(edi);
    eax = e.r32(edx + 0x5cu);
    ebx = e.r32(esi + 0xacu);
    { u32 V = 0x6u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x913e68u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_913fb4;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_913fb4;
    edx = e.r32(ebx);
    eax = e.r32(edx + 0x5cu);
    { u32 V = 0x12u; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x913e83u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_913fb4;
    { u32 A = e.sr32(ebp + 0x10u), B = (u32)(0x8u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_913fb4;
    { u32 V = 0xd187c4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x913ea3u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    edx = e.r32(esi + 0x1cu);
    eax = e.sr32(esp + 0x18u);
    edx = edx * 0x284u;
    ecx = esp + 0x38u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edx + eax + 0x70u;
    e.sw32(esp + 0x80u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x913ec9u); CallRet r = e.call(0x5070c0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CaseInsensitiveStringIntMap_Index
    e.w32(eax, (u32)(e.r32(eax) + 0x1u));
    ecx = esp + 0x38u;
    e.sw32(esp + 0x7cu, 0xffffffffu);
    { e.retslot(esp - 4, 0x913eddu); CallRet r = e.call(0x41dd20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_NativeString_DestroyStorage
    { u32 V = 0xd188e0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x913eebu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esp + 0x38u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(0xe19900u);
    ecx = (u32)(ecx + 0x10u);
    e.sw32(esp + 0x80u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x913f09u); CallRet r = e.call(0x50fc30u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AwardTable_FindRecord
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = eax + 0x44u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x913f13u); CallRet r = e.call(0x481750u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ebx = e.r32(eax);
    ecx = esp + 0x38u;
    e.sw32(esp + 0x7cu, 0xffffffffu);
    { e.retslot(esp - 4, 0x913f26u); CallRet r = e.call(0x41dd20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_NativeString_DestroyStorage
    { u32 V = 0xd187c4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x913f34u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = e.r32(esi + 0x1cu);
    ecx = e.sr32(esp + 0x18u);
    eax = eax * 0x284u;
    edx = esp + 0x38u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax + ecx + 0x70u;
    e.sw32(esp + 0x80u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x913f5au); CallRet r = e.call(0x5070c0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CaseInsensitiveStringIntMap_Index
    { u32 A = e.r32(eax), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ecx = esp + 0x38u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    e.sw32(esp + 0x7cu, 0xffffffffu);
    { e.retslot(esp - 4, 0x913f70u); CallRet r = e.call(0x41dd20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_NativeString_DestroyStorage
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_913fb4;
    { u32 V = 0xd188e0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x913f82u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = e.r32(esi + 0x1cu);
    ecx = e.sr32(esp + 0x18u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x40u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x8cu, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x913fa3u); CallRet r = e.call(0x90ede0u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_MissionScoring_GrantAward
    ecx = esp + 0x38u;
    e.sw32(esp + 0x7cu, 0xffffffffu);
    { e.retslot(esp - 4, 0x913fb4u); CallRet r = e.call(0x41dd20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_NativeString_DestroyStorage
L_913fb4:;
    e.w8(esi + 0x21u, 0x1u);
L_913fb8:;
    edx = e.r32(edi);
    eax = e.r32(edx + 0x5cu);
    { u32 V = 0x6u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x913fc3u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9140e0;
    esi = edi + 0xa20u;
    ecx = esi;
    { e.retslot(esp - 4, 0x913fd8u); CallRet r = e.call(0x939f70u, ecx, nullptr, 0, RET_ST0, edx); edx = r.edx; s0 = r.st0; }   // 
    e.swf(esp + 0x30u, st32(s0));
    ecx = esi;
    { e.retslot(esp - 4, 0x913fe3u); CallRet r = e.call(0x939f80u, ecx, nullptr, 0, RET_ST0, edx); edx = r.edx; s0 = r.st0; }   // 
    e.swf(esp + 0x20u, st32(s0));
    ecx = esi;
    { e.retslot(esp - 4, 0x913feeu); CallRet r = e.call(0x939fc0u, ecx, nullptr, 0, RET_ST0, edx); edx = r.edx; s0 = r.st0; }   // 
    e.swf(esp + 0x2cu, st32(s0));
    ecx = esi;
    { e.retslot(esp - 4, 0x913ff9u); CallRet r = e.call(0x939fb0u, ecx, nullptr, 0, RET_ST0, edx); edx = r.edx; s0 = r.st0; }   // 
    e.swf(esp + 0x1cu, st32(s0));
    eax = e.r32(edi + 0x158u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    x0 = X{{e.r32(edi + 0x370u), 0u, 0u, 0u}};
    ecx = (u32)e.r16(edi + 0x174u);
    e.sw32(esp + 0x38u, x0.u[0]);
    if (!zf) goto L_914021;
    eax = 0xf899a0u;
L_914021:;
    s0 = ld(e.srf(esp + 0x1cu));
    esp = (u32)(esp - 0x18u);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x38u)));
    ecx = (u32)(u16)ecx;
    e.sw64f(esp + 0x38u, s0);
    s1 = ld(e.srf(esp + 0x44u));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x48u)));
    e.sw64f(esp + 0x48u, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.sw64f(esp + 0x10u, s1);
    e.sw64f(esp + 0x8u, s0);
    s0 = ld(e.srf(esp + 0x50u));
    e.sw64f(esp, s0);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd188c4u; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x91405cu); CallRet r = e.call(0x4254b0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; }   // 
    s0 = ld(e.rf(edi + 0x370u));
    s1 = e.sr64f(esp + 0x54u);
    esp = (u32)(esp + 0x24u);
    s1 = xadd<PC>(s1, e.sr64f(esp + 0x20u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9140e0;
    ebx = (u32)e.r16(edi + 0x174u);
    esi = e.r32(edi + 0x180u);
    { u32 A = esi, B = (u32)(0x7u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x38u, ebx);
    if (!(cf||zf)) goto L_9140e0;
    edx = e.sr32(esp + 0x18u);
    edi = 0u;
    esi = esi * 0x284u;
    esi = esi + edx + 0x140u;
L_9140a0:;
    ecx = e.r32(esi + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9140d4;
    eax = e.r32(esi + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 1); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_9140d4;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9140c1;
    eax = e.r32(esi + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 1); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_9140c6;
L_9140c1:;
    { e.retslot(esp - 4, 0x9140c6u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_9140c6:;
    eax = e.r32(esi + 0x4u);
    { u16 A = (u16)ebx, B = (u16)(e.r16(eax + edi * 2)); u16 R = (u16)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9140e0;
    edi = (u32)(edi + 0x1u);
    e.tick(); goto L_9140a0;
L_9140d4:;
    ecx = esp + 0x38u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9140e0u); CallRet r = e.call(0x7265e0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_9140e0:;
    ecx = e.sr32(esp + 0x74u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0x9150a0 BSP_MissionScoring_ForceRefresh: 64 lenh exe, ret 0x4
template <int PC, class E> CallRet l_9150a0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.fs_r32(0u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca5bc8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x30u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x44u);
    eax = esi;
    eax = eax * 0x284u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = eax + ecx + 0x4u;
    ecx = edi;
    { e.retslot(esp - 4, 0x9150d1u); CallRet r = e.call(0x914390u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_MissionScoreRecord_RecomputeCategoryTotals
    ecx = edi;
    { e.retslot(esp - 4, 0x9150d8u); CallRet r = e.call(0x90ea00u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_MissionScoreRecord_PublishToLua
    ecx = e.r32(0xe188a8u);
    { u32 A = e.r32(ecx + 0x1fe4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_915182;
    { u32 V = 0xcf9d28u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xcu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9150f9u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(0xe188a8u);
    edx = esp + 0x24u;
    ecx = (u32)(ecx + 0x1a0cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x44u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x915117u); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xcf8268u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x48u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x91512du); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x48u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x91513fu); CallRet r = e.call(0xb67460u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetNativeStringInteger
    ecx = esp + 0x10u;
    e.sw8(esp + 0x40u, 0x1u);
    { e.retslot(esp - 4, 0x91514du); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x24u;
    e.sw8(esp + 0x40u, 0x0u);
    { e.retslot(esp - 4, 0x91515bu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = e.sr32(esp + 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x40u, 0xffffffffu);
    if (zf) goto L_915182;
    ecx = e.sr32(esp + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x91517bu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x915182u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_915182:;
    ecx = e.sr32(esp + 0x38u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x3cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x91ce90 BSP_MissionScoreRecord_ConstructNativeContainers_Provisional: 538 lenh exe, ret 0x0
template <int PC, class E> CallRet l_91ce90(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca62b9u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = esi + 0x18u;
    ecx = edi;
    e.sw32(esp + 0xcu, esi);
    { e.retslot(esp - 4, 0x91ceb9u); CallRet r = e.call(0x5826b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_WarningTree28_AllocateBlankNode_005826b0
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x19u, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    ebx = 0u;
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0x24u;
    ecx = edi;
    e.sw32(esp + 0x18u, ebx);
    { e.retslot(esp - 4, 0x91cee4u); CallRet r = e.call(0x5826b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_WarningTree28_AllocateBlankNode_005826b0
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x19u, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0x30u;
    ecx = edi;
    e.sw8(esp + 0x18u, 0x1u);
    { e.retslot(esp - 4, 0x91cf0eu); CallRet r = e.call(0x5826b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_WarningTree28_AllocateBlankNode_005826b0
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x19u, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0x3cu;
    ecx = edi;
    e.sw8(esp + 0x18u, 0x2u);
    { e.retslot(esp - 4, 0x91cf38u); CallRet r = e.call(0x5826b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_WarningTree28_AllocateBlankNode_005826b0
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x19u, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0x48u;
    ecx = edi;
    e.sw8(esp + 0x18u, 0x3u);
    { e.retslot(esp - 4, 0x91cf62u); CallRet r = e.call(0x5826b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_WarningTree28_AllocateBlankNode_005826b0
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x19u, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0x54u;
    ecx = edi;
    e.sw8(esp + 0x18u, 0x4u);
    { e.retslot(esp - 4, 0x91cf8cu); CallRet r = e.call(0x5826b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_WarningTree28_AllocateBlankNode_005826b0
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x19u, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0x60u;
    ecx = edi;
    e.sw8(esp + 0x18u, 0x5u);
    { e.retslot(esp - 4, 0x91cfb6u); CallRet r = e.call(0x5826b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_WarningTree28_AllocateBlankNode_005826b0
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x19u, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0x6cu;
    ecx = edi;
    e.sw8(esp + 0x18u, 0x6u);
    { e.retslot(esp - 4, 0x91cfe0u); CallRet r = e.call(0x5826b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_WarningTree28_AllocateBlankNode_005826b0
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x19u, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0x78u;
    ecx = edi;
    e.sw8(esp + 0x18u, 0x7u);
    { e.retslot(esp - 4, 0x91d00au); CallRet r = e.call(0x5826b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_WarningTree28_AllocateBlankNode_005826b0
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x19u, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0x84u;
    ecx = edi;
    e.sw8(esp + 0x18u, 0x8u);
    { e.retslot(esp - 4, 0x91d037u); CallRet r = e.call(0x5826b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_WarningTree28_AllocateBlankNode_005826b0
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x19u, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0x90u;
    ecx = edi;
    e.sw8(esp + 0x18u, 0x9u);
    { e.retslot(esp - 4, 0x91d064u); CallRet r = e.call(0x5826b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_WarningTree28_AllocateBlankNode_005826b0
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x19u, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0x9cu;
    e.sw8(esp + 0x18u, 0xau);
    ecx = edi;
    { e.retslot(esp - 4, 0x91d091u); CallRet r = e.call(0x582700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x1du, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0xa8u;
    ecx = edi;
    e.sw8(esp + 0x18u, 0xbu);
    { e.retslot(esp - 4, 0x91d0beu); CallRet r = e.call(0x582700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x1du, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0xb4u;
    ecx = edi;
    e.sw8(esp + 0x18u, 0xcu);
    { e.retslot(esp - 4, 0x91d0ebu); CallRet r = e.call(0x582750u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x1du, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0xc0u;
    ecx = edi;
    e.sw8(esp + 0x18u, 0xdu);
    { e.retslot(esp - 4, 0x91d118u); CallRet r = e.call(0x582750u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x1du, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0xccu;
    ecx = edi;
    e.sw8(esp + 0x18u, 0xeu);
    { e.retslot(esp - 4, 0x91d145u); CallRet r = e.call(0x5827a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x1du, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0xd8u;
    ecx = edi;
    e.sw8(esp + 0x18u, 0xfu);
    { e.retslot(esp - 4, 0x91d172u); CallRet r = e.call(0x5827f0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x15u, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0xe4u;
    ecx = edi;
    e.sw8(esp + 0x18u, 0x10u);
    { e.retslot(esp - 4, 0x91d19fu); CallRet r = e.call(0x5827f0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x15u, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0xf0u;
    ecx = edi;
    e.sw8(esp + 0x18u, 0x11u);
    { e.retslot(esp - 4, 0x91d1ccu); CallRet r = e.call(0x5827f0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x15u, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0xfcu;
    ecx = edi;
    e.sw8(esp + 0x18u, 0x12u);
    { e.retslot(esp - 4, 0x91d1f9u); CallRet r = e.call(0x5827f0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x15u, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0x108u;
    ecx = edi;
    e.sw8(esp + 0x18u, 0x13u);
    { e.retslot(esp - 4, 0x91d226u); CallRet r = e.call(0x5827f0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x15u, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0x114u;
    ecx = edi;
    e.sw8(esp + 0x18u, 0x14u);
    { e.retslot(esp - 4, 0x91d253u); CallRet r = e.call(0x582840u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x15u, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0x120u;
    ecx = edi;
    e.sw8(esp + 0x18u, 0x15u);
    { e.retslot(esp - 4, 0x91d280u); CallRet r = e.call(0x5826b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_WarningTree28_AllocateBlankNode_005826b0
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x19u, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    e.w32(esi + 0x130u, ebx);
    e.w32(esi + 0x134u, ebx);
    e.w32(esi + 0x138u, ebx);
    e.w32(esi + 0x140u, ebx);
    e.w32(esi + 0x144u, ebx);
    e.w32(esi + 0x148u, ebx);
    e.w32(esi + 0x150u, ebx);
    e.w32(esi + 0x154u, ebx);
    e.w32(esi + 0x158u, ebx);
    edi = esi + 0x15cu;
    ecx = edi;
    e.sw8(esp + 0x18u, 0x19u);
    { e.retslot(esp - 4, 0x91d2e3u); CallRet r = e.call(0x582890u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x15u, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0x198u;
    ecx = edi;
    e.sw8(esp + 0x18u, 0x1au);
    { e.retslot(esp - 4, 0x91d310u); CallRet r = e.call(0x5828e0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x15u, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0x1a4u;
    ecx = edi;
    e.sw8(esp + 0x18u, 0x1bu);
    { e.retslot(esp - 4, 0x91d33du); CallRet r = e.call(0x5828e0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x15u, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0x1b0u;
    ecx = edi;
    e.sw8(esp + 0x18u, 0x1cu);
    { e.retslot(esp - 4, 0x91d36au); CallRet r = e.call(0x5828e0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x15u, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0x1bcu;
    ecx = edi;
    e.sw8(esp + 0x18u, 0x1du);
    { e.retslot(esp - 4, 0x91d397u); CallRet r = e.call(0x582930u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x3du, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0x1ecu;
    ecx = edi;
    e.sw8(esp + 0x18u, 0x1eu);
    { e.retslot(esp - 4, 0x91d3c4u); CallRet r = e.call(0x5826b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_WarningTree28_AllocateBlankNode_005826b0
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x19u, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0x1f8u;
    ecx = edi;
    e.sw8(esp + 0x18u, 0x1fu);
    { e.retslot(esp - 4, 0x91d3f1u); CallRet r = e.call(0x5826b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // STL_WarningTree28_AllocateBlankNode_005826b0
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x19u, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0x204u;
    ecx = edi;
    e.sw8(esp + 0x18u, 0x20u);
    { e.retslot(esp - 4, 0x91d41eu); CallRet r = e.call(0x582630u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x21u, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0x210u;
    ecx = edi;
    e.sw8(esp + 0x18u, 0x21u);
    { e.retslot(esp - 4, 0x91d44bu); CallRet r = e.call(0x582630u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x21u, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0x21cu;
    ecx = edi;
    e.sw8(esp + 0x18u, 0x22u);
    { e.retslot(esp - 4, 0x91d478u); CallRet r = e.call(0x582630u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x21u, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0x228u;
    ecx = edi;
    e.sw8(esp + 0x18u, 0x23u);
    { e.retslot(esp - 4, 0x91d4a5u); CallRet r = e.call(0x582630u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x21u, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0x234u;
    ecx = edi;
    e.sw8(esp + 0x18u, 0x24u);
    { e.retslot(esp - 4, 0x91d4d2u); CallRet r = e.call(0x582630u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x21u, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    edi = esi + 0x240u;
    ecx = edi;
    e.sw8(esp + 0x18u, 0x25u);
    { e.retslot(esp - 4, 0x91d4ffu); CallRet r = e.call(0x582630u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.w32(edi + 0x4u, eax);
    e.w8(eax + 0x21u, 0x1u);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax, eax);
    eax = e.r32(edi + 0x4u);
    e.w32(eax + 0x8u, eax);
    e.w32(edi + 0x8u, ebx);
    e.w32(esi + 0x254u, ebx);
    e.w32(esi + 0x258u, ebx);
    e.w32(esi + 0x25cu, ebx);
    e.w32(esi + 0x260u, ebx);
    e.w32(esi + 0x264u, ebx);
    e.w32(esi + 0x268u, ebx);
    x0 = X{{0u, 0u, 0u, 0u}};
    ecx = e.sr32(esp + 0x10u);
    e.w32(esi + 0x8u, ebx);
    e.w32(esi + 0x4u, ebx);
    e.w32(esi, ebx);
    e.w32(esi + 0x1e0u, ebx);
    e.w32(esi + 0x1dcu, ebx);
    e.w32(esi + 0x1d8u, ebx);
    e.w32(esi + 0x1d4u, ebx);
    e.w32(esi + 0x1d0u, ebx);
    e.w32(esi + 0x1ccu, ebx);
    e.w32(esi + 0x1c8u, ebx);
    e.w32(esi + 0x17cu, ebx);
    e.w32(esi + 0x178u, ebx);
    e.w32(esi + 0x1e8u, ebx);
    e.w32(esi + 0x1e4u, ebx);
    e.w32(esi + 0x250u, ebx);
    e.w32(esi + 0x18cu, ebx);
    e.w32(esi + 0x188u, ebx);
    e.w32(esi + 0x184u, ebx);
    e.w32(esi + 0x180u, ebx);
    e.w32(esi + 0x16cu, ebx);
    e.w32(esi + 0x168u, ebx);
    e.w32(esi + 0x174u, ebx);
    e.w32(esi + 0x170u, ebx);
    e.w32(esi + 0x190u, ebx);
    e.w32(esi + 0x194u, ebx);
    e.w32(esi + 0x14u, x0.u[0]);
    e.w32(esi + 0x10u, x0.u[0]);
    e.w32(esi + 0xcu, x0.u[0]);
    e.w32(esi + 0x26cu, ebx);
    e.w32(esi + 0x278u, ebx);
    e.w32(esi + 0x270u, ebx);
    e.w32(esi + 0x27cu, ebx);
    e.w32(esi + 0x274u, ebx);
    e.w32(esi + 0x280u, ebx);
    edi = e.sr32(esp); esp += 4;
    e.w8(esi + 0x24cu, (u8)ebx);
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x920f00 BSP_LuaTable_FormatSummary: 363 lenh exe, ret 0x1c
template <int PC, class E> CallRet l_920f00(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca6781u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x5cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebp = 0u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x10u, ebp);
    esi = e.sr32(esp + 0x7cu);
    edi = 0x1u;
    { u32 V = 0xce4d38u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x78u, edi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x920f3bu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esp + 0x44u;
    e.sw32(esp + 0x10u, edi);
    { e.retslot(esp - 4, 0x920f48u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x58u;
    e.sw8(esp + 0x74u, 0x2u);
    { e.retslot(esp - 4, 0x920f56u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    eax = esp + 0x58u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x88u;
    e.sw8(esp + 0x7cu, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x920f71u); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    edx = esp + 0x44u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x84u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x920f82u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_921222;
    ebx = ebx;
L_920f90:;
    { u32 A = e.sr32(esp + 0x94u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_92122b;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x1cu, ebp);
    e.sw32(esp + 0x20u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x920fb2u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebx = e.sr32(esp + 0x18u);
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_920fd0;
    eax = e.sr32(esp + 0x14u);
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce55bcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x920fcdu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_920fd0:;
    edx = esp + 0x44u;
    ecx = esp + 0x34u;
    e.sw8(esp + 0x74u, 0x4u);
    { e.retslot(esp - 4, 0x920fe2u); CallRet r = e.call(0x43c1c0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaValue_FormatSourceText
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x30u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x7cu, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x920ff8u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ebp = eax;
    edi = e.r32(ebp);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x74u, 0x6u);
    if (zf) goto L_92102c;
    ebx = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + ebx;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x921015u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ecx = e.r32(ebp + 0x4u);
    edx = e.r32(esi + 0x4u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + ebx);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x921025u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    ebx = e.sr32(esp + 0x24u);
    esp = (u32)(esp + 0xcu);
L_92102c:;
    ecx = e.sr32(esp + 0x30u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x74u, 0x5u);
    if (zf) goto L_921050;
    eax = e.sr32(esp + 0x2cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x921049u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x921050u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_921050:;
    ecx = e.sr32(esp + 0x38u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x74u, 0x4u);
    if (zf) goto L_921074;
    eax = e.sr32(esp + 0x34u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x92106du); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x921074u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_921074:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x74u, 0x3u);
    if (zf) goto L_921094;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x92108du); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x921094u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_921094:;
    ecx = esp + 0x58u;
    { e.retslot(esp - 4, 0x92109du); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_921110;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw32(esp + 0x24u, ebx);
    e.sw32(esp + 0x28u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9210b8u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x20u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x1cu);
    if (zf) goto L_9210d6;
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd18be4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9210d3u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_9210d6:;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x74u, 0x7u);
    if (zf) goto L_9210fe;
    ebx = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = ebx + ebp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9210eeu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edx = e.r32(esi + 0x4u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + ebx);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9210fbu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_9210fe:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x74u, 0x3u);
    if (zf) goto L_921170;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebp = (u32)(ebp + 0x1u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    goto L_921164;
L_921110:;
    edx = esp + 0x58u;
    ecx = esp + 0x3cu;
    { e.retslot(esp - 4, 0x92111du); CallRet r = e.call(0x43c1c0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaValue_FormatSourceText
    ebx = eax;
    edi = e.r32(ebx);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x74u, 0x8u);
    if (zf) goto L_92114c;
    ebp = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + ebp;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x921139u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ecx = e.r32(ebx + 0x4u);
    edx = e.r32(esi + 0x4u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + ebp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x921149u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_92114c:;
    ecx = e.sr32(esp + 0x40u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x74u, 0x3u);
    if (zf) goto L_921170;
    eax = e.sr32(esp + 0x3cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
L_921164:;
    { e.retslot(esp - 4, 0x921169u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x921170u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_921170:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x2cu, ebx);
    e.sw32(esp + 0x30u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x921187u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x28u);
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x24u);
    if (zf) goto L_9211a5;
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce4bfcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9211a2u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_9211a5:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x74u, 0x9u);
    if (zf) goto L_9211cd;
    ebx = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = ebx + edi;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9211bdu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edx = e.r32(esi + 0x4u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + ebx);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9211cau); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_9211cd:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x74u, 0x3u);
    if (zf) goto L_9211e9;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = (u32)(edi + 0x1u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x9211e2u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9211e9u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_9211e9:;
    eax = esp + 0x58u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x88u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9211ffu); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    e.sw32(esp + 0x94u, (u32)(e.sr32(esp + 0x94u) - 0x1u));
    edx = esp + 0x44u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x84u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x921218u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    ebp = 0u;
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_920f90; }
L_921222:;
    { u32 A = e.sr32(esp + 0x94u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9212a4;
L_92122b:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x2cu, ebp);
    e.sw32(esp + 0x30u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x921240u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x28u);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x24u);
    if (zf) goto L_92125e;
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf3f98u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x92125bu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_92125e:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x74u, 0xau);
    if (zf) goto L_921286;
    ebx = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = ebx + ebp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x921276u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edx = e.r32(esi + 0x4u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + ebx);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x921283u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_921286:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x74u, 0x3u);
    if (zf) goto L_9212a2;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebp = (u32)(ebp + 0x1u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x92129bu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9212a2u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_9212a2:;
    ebp = 0u;
L_9212a4:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x2cu, ebp);
    e.sw32(esp + 0x30u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9212b9u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x28u);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x24u);
    if (zf) goto L_9212d7;
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce4cd4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9212d4u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_9212d7:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x74u, 0xbu);
    if (zf) goto L_9212ff;
    ebx = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = ebx + ebp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9212efu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edx = e.r32(esi + 0x4u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + ebx);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9212fcu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_9212ff:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x74u, 0x3u);
    if (zf) goto L_92131b;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebp = (u32)(ebp + 0x1u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x921314u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x92131bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_92131b:;
    ecx = esp + 0x58u;
    e.sw8(esp + 0x74u, 0x2u);
    { e.retslot(esp - 4, 0x921329u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x44u;
    e.sw8(esp + 0x74u, 0x1u);
    { e.retslot(esp - 4, 0x921337u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x80u;
    e.sw8(esp + 0x74u, 0x0u);
    { e.retslot(esp - 4, 0x921348u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x6cu);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x68u);
    e.ret_esp(esp + 32u); return CallRet{eax, 0.0, edx};
}

// 0x921360 BSP_LuaWatchList_FormatValues: 1009 lenh exe, ret 0x4
template <int PC, class E> CallRet l_921360(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca6938u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x17cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = 0u;
    edi = ecx;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x50u, edi);
    e.sw32(esp + 0x18u, esi);
    e.sw32(esp + 0x1cu, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9213a1u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebx = e.sr32(esp + 0x14u);
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9213bf;
    eax = e.sr32(esp + 0x10u);
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9213bcu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_9213bf:;
    eax = e.r32(edi + 0x8u);
    ebp = e.r32(eax);
    edi = (u32)(edi + 0x4u);
    e.sw32(esp + 0x194u, esi);
L_9213ce:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = e.r32(edi + 0x4u);
    e.sw32(esp + 0x158u, ebp);
    if (zf) goto L_9213e1;
    { e.retslot(esp - 4, 0x9213e1u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_9213e1:;
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_922193;
    ecx = e.r32(0xe188a8u);
    edx = esp + 0x174u;
    ecx = (u32)(ecx + 0x1a0cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x921402u); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    esi = eax;
    { u32 A = ebp, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x1u);
    if (!zf) goto L_921416;
    { e.retslot(esp - 4, 0x921416u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_921416:;
    eax = esp + 0x1bu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ebx = ebp + 0x8u;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x164u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x48u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x921432u); CallRet r = e.call(0xb68d70u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_LuaObject_ResolveDotPath
    ecx = esp + 0x174u;
    e.sw8(esp + 0x194u, 0x3u);
    { e.retslot(esp - 4, 0x921446u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = e.sr8(esp + 0x1bu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9215ff;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = 0u;
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    e.sw32(esp + 0x3cu, esi);
    e.sw32(esp + 0x40u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x921468u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebx = e.sr32(esp + 0x38u);
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_921486;
    edx = e.sr32(esp + 0x34u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd18c18u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x921483u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_921486:;
    { u32 A = ebp, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x4u);
    if (!zf) goto L_921498;
    { e.retslot(esp - 4, 0x921498u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_921498:;
    eax = e.sr32(esp + 0x3cu);
    eax = e.r32(eax + 0x4u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = eax;
    if (!zf) goto L_9214aa;
    esi = 0xf899a1u;
L_9214aa:;
    eax = 0u;
    e.sw32(esp + 0x40u, eax);
    e.sw32(esp + 0x44u, eax);
    eax = esi;
    edx = eax + 0x1u;
L_9214c0:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_9214c0; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9214d7u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x44u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x40u);
    if (zf) goto L_9214f1;
    ecx = ebp + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9214eeu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_9214f1:;
    edx = esp + 0x40u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xc8u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw8(esp + 0x19cu, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x92150fu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = esp + 0x34u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xb0u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x19cu, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x92152bu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    esi = eax;
    eax = esp + 0x10u;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x7u);
    if (zf) goto L_921566;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x92154bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_921566;
    ecx = e.sr32(esp + 0x10u);
    edx = e.r32(esi + 0x4u);
    eax = e.sr32(esp + 0x14u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x921563u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_921566:;
    ecx = e.sr32(esp + 0xb0u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x6u);
    if (zf) goto L_921593;
    eax = e.sr32(esp + 0xacu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x92158cu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x921593u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_921593:;
    ecx = e.sr32(esp + 0xc8u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x5u);
    if (zf) goto L_9215c0;
    eax = e.sr32(esp + 0xc4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x9215b9u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9215c0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_9215c0:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x4u);
    if (zf) goto L_9215df;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x9215d8u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9215dfu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_9215df:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x3u);
    if (zf) goto L_92215c;
    eax = e.sr32(esp + 0x34u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    goto L_922150;
L_9215ff:;
    ecx = esp + 0x15cu;
    { e.retslot(esp - 4, 0x92160bu); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_92198c;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x2cu, edi);
    e.sw32(esp + 0x30u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x92162au); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_921648;
    ecx = e.sr32(esp + 0x24u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd18c14u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x921645u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_921648:;
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x14u);
    edx = esp + 0x174u;
    ecx = esp;
    e.sw32(esp + 0x188u, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x1b0u, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x92166bu); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    ebx = e.sr32(esp + 0x60u);
    eax = esp + 0x15cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0x92167eu); CallRet r = e.call(0x920f00u, ecx, A, 7, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 28; }   // BSP_LuaTable_FormatSummary
    eax = e.r32(eax + 0x4u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x9u);
    esi = eax;
    if (!zf) goto L_921694;
    esi = 0xf899a1u;
L_921694:;
    eax = esi;
    e.sw32(esp + 0x1cu, edi);
    e.sw32(esp + 0x20u, edi);
    edx = eax + 0x1u;
L_9216a1:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_9216a1; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9216b8u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.sr32(esp + 0x20u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9216d4;
    ecx = e.sr32(esp + 0x1cu);
    edx = e.sr32(esp + 0x20u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9216d1u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_9216d4:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.sw8(esp + 0x19cu, 0xau);
    e.sw32(esp + 0x34u, edi);
    e.sw32(esp + 0x38u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9216f1u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x30u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_92170f;
    ecx = e.sr32(esp + 0x2cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd18c08u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x92170cu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_92170f:;
    { u32 A = ebp, B = (u32)(e.r32(ebx + 0x8u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = ebx + 0x4u;
    e.sw8(esp + 0x194u, 0xbu);
    if (!zf) goto L_921724;
    { e.retslot(esp - 4, 0x921724u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_921724:;
    edx = e.sr32(esp + 0x3cu);
    eax = e.r32(edx + 0x4u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = eax;
    if (!zf) goto L_921736;
    esi = 0xf899a1u;
L_921736:;
    eax = esi;
    e.sw32(esp + 0x4cu, edi);
    e.sw32(esp + 0x50u, edi);
    edx = eax + 0x1u;
L_921743:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_921743; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x92175au); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x50u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x4cu);
    if (zf) goto L_921774;
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x921771u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_921774:;
    ecx = esp + 0x4cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xe8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw8(esp + 0x19cu, 0xcu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x921792u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x128u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x19cu, 0xdu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9217aeu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xd8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x19cu, 0xeu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9217cau); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = esp + 0x24u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x120u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x19cu, 0xfu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9217e6u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    esi = eax;
    eax = esp + 0x10u;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x10u);
    if (zf) goto L_921821;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x921806u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_921821;
    ecx = e.sr32(esp + 0x10u);
    edx = e.r32(esi + 0x4u);
    eax = e.sr32(esp + 0x14u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x92181eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_921821:;
    ecx = e.sr32(esp + 0x120u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0xfu);
    if (zf) goto L_92184e;
    eax = e.sr32(esp + 0x11cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x921847u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x92184eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_92184e:;
    ecx = e.sr32(esp + 0xd8u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0xeu);
    if (zf) goto L_92187b;
    eax = e.sr32(esp + 0xd4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x921874u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x92187bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_92187b:;
    ecx = e.sr32(esp + 0x128u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0xdu);
    if (zf) goto L_9218a8;
    eax = e.sr32(esp + 0x124u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x9218a1u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9218a8u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_9218a8:;
    ecx = e.sr32(esp + 0xe8u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0xcu);
    if (zf) goto L_9218d5;
    eax = e.sr32(esp + 0xe4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x9218ceu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9218d5u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_9218d5:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0xbu);
    if (zf) goto L_9218f4;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x9218edu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9218f4u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_9218f4:;
    ecx = e.sr32(esp + 0x30u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0xau);
    if (zf) goto L_92191b;
    eax = e.sr32(esp + 0x2cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x921914u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x92191bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_92191b:;
    ecx = e.sr32(esp + 0x20u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x9u);
    if (zf) goto L_921942;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x92193bu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x921942u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_921942:;
    ecx = e.sr32(esp + 0x148u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x8u);
    if (zf) goto L_92196f;
    eax = e.sr32(esp + 0x144u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x921968u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x92196fu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_92196f:;
    ecx = e.sr32(esp + 0x28u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x3u);
    if (zf) goto L_92215c;
    eax = e.sr32(esp + 0x24u);
    goto L_922149;
L_92198c:;
    ecx = esp + 0x15cu;
    { e.retslot(esp - 4, 0x921998u); CallRet r = e.call(0xb66160u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsLightUserdata
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_921ed2;
    ecx = esp + 0x15cu;
    { e.retslot(esp - 4, 0x9219acu); CallRet r = e.call(0xb662d0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_ToUserdata
    esi = eax;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_921d03;
    { u32 V = 0xd18c14u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x80u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9219c7u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    edx = e.r32(esi);
    eax = e.r32(edx + 0x10u);
    ecx = esi;
    e.sw8(esp + 0x194u, 0x11u);
    { e.retslot(esp - 4, 0x9219d8u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x90u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9219e5u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0xd08b78u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x70u;
    e.sw8(esp + 0x198u, 0x12u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9219fbu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0xd18c00u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa0u;
    e.sw8(esp + 0x198u, 0x13u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x921a14u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 A = ebp, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x14u);
    if (!zf) goto L_921a26;
    { e.retslot(esp - 4, 0x921a26u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_921a26:;
    eax = e.r32(ebx + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_921a32;
    eax = 0xf899a1u;
L_921a32:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x921a3cu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esp + 0x54u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xc0u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw8(esp + 0x19cu, 0x15u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x921a5au); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = esp + 0x9cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xb8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x19cu, 0x16u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x921a79u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = (u32)e.r16(esi + 0x174u);
    ecx = (u32)(u16)ecx;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x118u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x19cu, 0x17u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x921a9bu); CallRet r = e.call(0x4263b0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ConcatInt
    ecx = esp + 0x6cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x108u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x19cu, 0x18u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x921ab7u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = esp + 0x8cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x138u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x19cu, 0x19u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x921ad6u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = esp + 0x7cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xf8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x19cu, 0x1au);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x921af2u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    esi = eax;
    eax = esp + 0x10u;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x1bu);
    if (zf) goto L_921b2d;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x921b12u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_921b2d;
    ecx = e.sr32(esp + 0x10u);
    edx = e.r32(esi + 0x4u);
    eax = e.sr32(esp + 0x14u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x921b2au); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_921b2d:;
    ecx = e.sr32(esp + 0xf8u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x1au);
    if (zf) goto L_921b5a;
    eax = e.sr32(esp + 0xf4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x921b53u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x921b5au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_921b5a:;
    ecx = e.sr32(esp + 0x138u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x19u);
    if (zf) goto L_921b87;
    eax = e.sr32(esp + 0x134u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x921b80u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x921b87u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_921b87:;
    ecx = e.sr32(esp + 0x108u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x18u);
    if (zf) goto L_921bb4;
    eax = e.sr32(esp + 0x104u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x921badu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x921bb4u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_921bb4:;
    ecx = e.sr32(esp + 0x118u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x17u);
    if (zf) goto L_921be1;
    eax = e.sr32(esp + 0x114u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x921bdau); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x921be1u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_921be1:;
    ecx = e.sr32(esp + 0xb8u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x16u);
    if (zf) goto L_921c0e;
    eax = e.sr32(esp + 0xb4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x921c07u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x921c0eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_921c0e:;
    ecx = e.sr32(esp + 0xc0u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x15u);
    if (zf) goto L_921c3b;
    eax = e.sr32(esp + 0xbcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x921c34u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x921c3bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_921c3b:;
    ecx = e.sr32(esp + 0x58u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x14u);
    if (zf) goto L_921c62;
    eax = e.sr32(esp + 0x54u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x921c5bu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x921c62u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_921c62:;
    ecx = e.sr32(esp + 0xa0u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x13u);
    if (zf) goto L_921c8f;
    eax = e.sr32(esp + 0x9cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x921c88u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x921c8fu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_921c8f:;
    ecx = e.sr32(esp + 0x70u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x12u);
    if (zf) goto L_921cb6;
    eax = e.sr32(esp + 0x6cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x921cafu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x921cb6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_921cb6:;
    ecx = e.sr32(esp + 0x90u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x11u);
    if (zf) goto L_921ce3;
    eax = e.sr32(esp + 0x8cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x921cdcu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x921ce3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_921ce3:;
    ecx = e.sr32(esp + 0x80u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x3u);
    if (zf) goto L_92215c;
    eax = e.sr32(esp + 0x7cu);
    goto L_922149;
L_921d03:;
    { u32 V = 0xce4390u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x78u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x921d11u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0xd18becu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x68u;
    e.sw8(esp + 0x198u, 0x1cu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x921d27u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 A = ebp, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x1du);
    if (!zf) goto L_921d39;
    { e.retslot(esp - 4, 0x921d39u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_921d39:;
    eax = e.r32(ebx + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_921d45;
    eax = 0xf899a1u;
L_921d45:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x921d4fu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esp + 0x5cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xf0u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw8(esp + 0x19cu, 0x1eu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x921d6du); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = esp + 0x64u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xe0u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x19cu, 0x1fu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x921d89u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = esp + 0x74u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xd0u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x19cu, 0x20u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x921da5u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    esi = eax;
    eax = esp + 0x10u;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x21u);
    if (zf) goto L_921de0;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x921dc5u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_921de0;
    ecx = e.sr32(esp + 0x10u);
    edx = e.r32(esi + 0x4u);
    eax = e.sr32(esp + 0x14u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x921dddu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_921de0:;
    ecx = e.sr32(esp + 0xd0u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x20u);
    if (zf) goto L_921e0d;
    eax = e.sr32(esp + 0xccu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x921e06u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x921e0du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_921e0d:;
    ecx = e.sr32(esp + 0xe0u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x1fu);
    if (zf) goto L_921e3a;
    eax = e.sr32(esp + 0xdcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x921e33u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x921e3au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_921e3a:;
    ecx = e.sr32(esp + 0xf0u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x1eu);
    if (zf) goto L_921e67;
    eax = e.sr32(esp + 0xecu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x921e60u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x921e67u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_921e67:;
    ecx = e.sr32(esp + 0x60u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x1du);
    if (zf) goto L_921e8e;
    eax = e.sr32(esp + 0x5cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x921e87u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x921e8eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_921e8e:;
    ecx = e.sr32(esp + 0x68u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x1cu);
    if (zf) goto L_921eb5;
    eax = e.sr32(esp + 0x64u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x921eaeu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x921eb5u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_921eb5:;
    ecx = e.sr32(esp + 0x78u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x3u);
    if (zf) goto L_92215c;
    eax = e.sr32(esp + 0x74u);
    goto L_922149;
L_921ed2:;
    { u32 V = 0xce4390u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa8u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x921ee3u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0xcf1a80u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    e.sw8(esp + 0x198u, 0x22u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x921efcu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 A = ebp, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x23u);
    if (!zf) goto L_921f0e;
    { e.retslot(esp - 4, 0x921f0eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_921f0e:;
    eax = e.r32(ebx + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_921f1a;
    eax = 0xf899a1u;
L_921f1a:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x88u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x921f27u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    edx = esp + 0x15cu;
    ecx = esp + 0x14cu;
    e.sw8(esp + 0x194u, 0x24u);
    { e.retslot(esp - 4, 0x921f42u); CallRet r = e.call(0x43c1c0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaValue_FormatSourceText
    esi = eax;
    ecx = esp + 0x84u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x140u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw8(esp + 0x19cu, 0x25u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x921f65u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = esp + 0x94u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x130u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x19cu, 0x26u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x921f84u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x110u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x19cu, 0x27u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x921f9cu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = esp + 0xa4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x100u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x19cu, 0x28u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x921fbbu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    esi = eax;
    edx = esp + 0x10u;
    { u32 A = edx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x29u);
    if (zf) goto L_921ff4;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x921fd9u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_921ff4;
    eax = e.sr32(esp + 0x10u);
    ecx = e.r32(esi + 0x4u);
    edx = e.sr32(esp + 0x14u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x921ff1u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_921ff4:;
    ecx = e.sr32(esp + 0x100u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x28u);
    if (zf) goto L_922021;
    eax = e.sr32(esp + 0xfcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x92201au); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x922021u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_922021:;
    ecx = e.sr32(esp + 0x110u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x27u);
    if (zf) goto L_92204e;
    eax = e.sr32(esp + 0x10cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x922047u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x92204eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_92204e:;
    ecx = e.sr32(esp + 0x130u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x26u);
    if (zf) goto L_92207b;
    eax = e.sr32(esp + 0x12cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x922074u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x92207bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_92207b:;
    ecx = e.sr32(esp + 0x140u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x25u);
    if (zf) goto L_9220a8;
    eax = e.sr32(esp + 0x13cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x9220a1u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9220a8u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_9220a8:;
    ecx = e.sr32(esp + 0x150u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x24u);
    if (zf) goto L_9220d5;
    eax = e.sr32(esp + 0x14cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x9220ceu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9220d5u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_9220d5:;
    ecx = e.sr32(esp + 0x88u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x23u);
    if (zf) goto L_922102;
    eax = e.sr32(esp + 0x84u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x9220fbu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x922102u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_922102:;
    ecx = e.sr32(esp + 0x98u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x22u);
    if (zf) goto L_92212f;
    eax = e.sr32(esp + 0x94u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x922128u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x92212fu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_92212f:;
    ecx = e.sr32(esp + 0xa8u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x194u, 0x3u);
    if (zf) goto L_92215c;
    eax = e.sr32(esp + 0xa4u);
L_922149:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
L_922150:;
    { e.retslot(esp - 4, 0x922155u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x92215cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_92215c:;
    ecx = esp + 0x15cu;
    e.sw8(esp + 0x194u, 0x0u);
    { e.retslot(esp - 4, 0x922170u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    edi = e.sr32(esp + 0x48u);
    esi = e.sr32(esp + 0x158u);
    edi = (u32)(edi + 0x4u);
    { u32 A = esi, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_922188;
    { e.retslot(esp - 4, 0x922188u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_922188:;
    ebp = e.r32(esi);
    ebx = e.sr32(esp + 0x14u);
    e.tick(); goto L_9213ce;
L_922193:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x194u, 0xffffffffu);
    if (zf) goto L_9221b9;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x9221b2u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9221b9u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_9221b9:;
    ecx = e.sr32(esp + 0x18cu);
    edi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x927050 BSP_MissionEntity_ApplySpawnDescriptor: 231 lenh exe, ret 0x0
template <int PC, class E> CallRet l_927050(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0;
    bool cf = false, zf = false, sf = false, pf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.fs_r32(0u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca6e46u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0xa4u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0xc0u);
    ebp = 0u;
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    if (zf) goto L_927386;
    ecx = e.r32(eax + 0x4u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_92721b;
    ecx = e.r32(eax + 0x8u);
    { u32 V = 0xce8ee0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x927099u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    eax = e.r32(eax + 0xcu);
    e.w32(esi + 0x58u, eax);
    eax = e.r32(esi + 0xc0u);
    ecx = e.r32(eax + 0x8u);
    { u32 V = 0xce5804u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9270b2u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    eax = e.r32(eax + 0xcu);
    ecx = e.r32(esi + 0xc0u);
    e.w32(esi + 0x54u, eax);
    ecx = e.r32(ecx + 0x8u);
    { u32 V = 0xd19258u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9270cbu); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_927133;
    edx = e.r32(esi + 0xc0u);
    ecx = e.r32(edx + 0x8u);
    { u32 V = 0xd19258u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9270e2u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    ecx = eax;
    { e.retslot(esp - 4, 0x9270e9u); CallRet r = e.call(0x8f0df0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SceneProperty_GetStringValue
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9270f3u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = e.r32(esi);
    edx = e.r32(eax + 0xcu);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0xc0u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x927109u); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xb8u, 0xffffffffu);
    if (zf) goto L_927133;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x92712cu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x927133u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_927133:;
    eax = e.r32(esi + 0xc0u);
    ecx = e.r32(eax + 0x8u);
    { u32 V = 0xcea028u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x927146u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_927386;
    ecx = e.r32(esi + 0xc0u);
    ecx = e.r32(ecx + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x4u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x927160u); CallRet r = e.call(0x4f01f0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_RemoveRecord
    edx = e.r32(esi + 0xc0u);
    ecx = e.r32(edx + 0x8u);
    { u32 V = 0xcea018u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x927173u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    edi = eax;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9271b7;
    { u32 A = e.r32(edi + 0x4u), B = (u32)(0x5u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9271b7;
    ecx = edi;
    { e.retslot(esp - 4, 0x927186u); CallRet r = e.call(0x8f0e20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SceneProperty_GetValueText
    edx = eax + 0x1u;
L_927190:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_927190; }
    { u32 A = eax, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; eax = R; (void)R; }
    if (zf) goto L_9271b7;
    ecx = edi;
    { e.retslot(esp - 4, 0x9271a4u); CallRet r = e.call(0x8f0e20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SceneProperty_GetValueText
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(0xe188a8u);
    ecx = e.r32(eax + 0x19ccu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9271b5u); CallRet r = e.call(0x925a90u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_EntityRegistry_FindEntityByName
    ebp = eax;
L_9271b7:;
    ecx = e.r32(esi + 0xc0u);
    ecx = e.r32(ecx + 0x8u);
    { u32 V = 0xcea008u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9271cau); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9271e4;
    edx = esp + 0x70u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9271dau); CallRet r = e.call(0x924280u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_SceneProperty_CopyFloat16
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9271e4u); CallRet r = e.call(0x4134f0u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Matrix_Copy4x4X87
L_9271e4:;
    edx = e.r32(0xe188a8u);
    eax = e.r32(esi);
    ecx = esp + 0x30u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(edx + 0x19ccu);
    edx = e.r32(eax + 0x98u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x927203u); CallRet r = e.call(edx, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // 
    ecx = e.sr32(esp + 0xb0u);
    e.fs_w32(0u, ecx);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xb0u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_92721b:;
    { u32 A = ecx, B = (u32)(0x3u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_927386;
    esp = (u32)(esp - 0x14u);
    eax = esp;
    e.sw32(esp + 0x2cu, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x927235u); CallRet r = e.call(0x9238a0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // SEntity_GetSavedEntityLuaData
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x92723eu); CallRet r = e.call(0x4425c0u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_LuaReader_Construct
    esp = (u32)(esp - 0x8u);
    eax = esp;
    ecx = esp + 0x24u;
    e.sw32(esp + 0xc0u, 0x1u);
    e.sw32(esp + 0x18u, esp);
    e.w32(eax, ebp);
    e.w32(eax + 0x4u, 0xd190e4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x927264u); CallRet r = e.call(0xbd8e20u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaReader_EnterKey
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.sw32(esp + 0x18u, esp);
    e.w32(eax, 0x3u);
    ecx = esp + 0x16u;
    e.w32(eax + 0x4u, ecx);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x20u, esp);
    e.w32(eax, ebp);
    e.w32(eax + 0x4u, 0xce4a08u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x927295u); CallRet r = e.call(0xbd6830u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_LuaReader_ReadField
    { u8 A = e.sr8(esp + 0xeu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9272a4;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9272a4u); CallRet r = e.call(0x922f80u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SceneNode_Disable
L_9272a4:;
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x3u);
    e.w8(eax + 0x4u, 0x0u);
    e.sw32(esp + 0x18u, esp);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.sw32(esp + 0x20u, esp);
    e.w32(eax, 0x3u);
    edx = esp + 0x1fu;
    e.w32(eax + 0x4u, edx);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    ecx = esp + 0x34u;
    e.sw32(esp + 0x28u, esp);
    e.w32(eax, ebp);
    e.w32(eax + 0x4u, 0xd190d8u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x9272e8u); CallRet r = e.call(0xbd68d0u, ecx, A, 6, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_LuaReader_ReadFieldOrDefault
    { u8 A = e.sr8(esp + 0xfu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9272fa;
    e.w8(esi + 0x5du, 0x1u);
    e.w32(esi + 0x70u, 0x1u);
L_9272fa:;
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
    ecx = esp + 0x28u;
    e.w32(eax + 0x4u, ecx);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    ecx = esp + 0x34u;
    e.sw32(esp + 0x28u, esp);
    e.w32(eax, ebp);
    e.w32(eax + 0x4u, 0xd190ccu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x927342u); CallRet r = e.call(0xbd68d0u, ecx, A, 6, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_LuaReader_ReadFieldOrDefault
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (!pf) goto L_927369;
    edx = e.r32(esi);
    s0 = ld(e.srf(esp + 0x18u));
    eax = e.r32(edx + 0xf4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x927369u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_927369:;
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0x927372u); CallRet r = e.call(0xbd7a20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaReader_LeaveKeyThunk
    ecx = esp + 0x1cu;
    e.sw32(esp + 0xb8u, 0xffffffffu);
    { e.retslot(esp - 4, 0x927386u); CallRet r = e.call(0x441a20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaReader_DestroyStackInstance
L_927386:;
    ecx = e.sr32(esp + 0xb0u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    ebp = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xb0u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x927b40 BSP_MissionEntity_LuaSelfObject: 40 lenh exe, ret 0x4
template <int PC, class E> CallRet l_927b40(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca6ef9u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x2cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.sw32(esp + 0x4u, 0x0u);
    ecx = e.r32(0xe188a8u);
    eax = esp + 0x1cu;
    ecx = (u32)(ecx + 0x1a0cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x927b79u); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xce7494u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xcu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw32(esp + 0x40u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x927b92u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    esi = (u32)(esi + 0x178u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x44u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x40u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x927baau); CallRet r = e.call(0xb68100u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByNativeString_00b68100
    ecx = esp + 0x8u;
    e.sw32(esp + 0x4u, 0x1u);
    e.sw8(esp + 0x38u, 0x1u);
    { e.retslot(esp - 4, 0x927bc0u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x38u, 0x0u);
    { e.retslot(esp - 4, 0x927bceu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x30u);
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x38u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

}  // namespace lua_lift
