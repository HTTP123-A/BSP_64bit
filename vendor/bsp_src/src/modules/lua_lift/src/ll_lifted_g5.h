#pragma once
// SINH TU DONG boi tools\fxlift.py - khong sua tay
#include "ll_lift.h"
namespace lua_lift {

// 0xac6be0 BSP_GuiPreloadLuaAssets_Unreferenced: 220 lenh exe, ret 0x8
template <int PC, class E> CallRet l_ac6be0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb8ae0u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x70u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0xcu, ecx);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    e.sw32(esp + 0x14u, edx);
    { e.retslot(esp - 4, 0xac6c12u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x50u;
    e.sw32(esp + 0x84u, 0x0u);
    { e.retslot(esp - 4, 0xac6c26u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    esi = e.sr32(ebp + 0xcu);
    eax = esp + 0x50u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x68u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ebx = 0x1u;
    ecx = esi;
    e.sw8(esp + 0x8cu, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xac6c46u); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    edx = esp + 0x64u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xac6c52u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ac6ec8;
    edi = e.sr32(ebp + 0x8u);
L_ac6c5d:;
    ecx = esp + 0x50u;
    { e.retslot(esp - 4, 0xac6c66u); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ac6c82;
    edx = e.sr32(esp + 0x14u);
    ecx = e.sr32(esp + 0x10u);
    eax = esp + 0x50u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xac6c7du); CallRet r = e.call(0xac6be0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiPreloadLuaAssets_Unreferenced
    goto L_ac6ea0;
L_ac6c82:;
    ecx = esp + 0x64u;
    { e.retslot(esp - 4, 0xac6c8bu); CallRet r = e.call(0xb660a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsString
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ac6ea0;
    ecx = esp + 0x50u;
    { e.retslot(esp - 4, 0xac6c9cu); CallRet r = e.call(0xb660a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsString
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ac6ea0;
    { u32 V = 0xce5fecu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x68u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xac6cb2u); CallRet r = e.call(0xb660f0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_EqualsCString
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ac6d79;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x40u, x0.u[0]);
    e.sw32(esp + 0x44u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    ecx = esp + 0x50u;
    e.sw32(esp + 0x48u, x0.u[0]);
    e.sw32(esp + 0x4cu, x0.u[0]);
    { e.retslot(esp - 4, 0xac6ce6u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xac6cf0u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw8(esp + 0x84u, 0x2u);
    { e.retslot(esp - 4, 0xac6cfdu); CallRet r = e.call(0x4c12b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_GuiManager_GetOrCreate
    s0 = 0.0;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    ecx = esp + 0x3cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x48u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xac6d19u); CallRet r = e.call(0xaa2660u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_GUI_ResolveTextureAndAtlasUV
    esi = eax;
    e.sw32(esp + 0x18u, esi);
    ecx = e.sr32(esp + 0x10u);
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x88u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xac6d35u); CallRet r = e.call(0xac6b50u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x84u, 0x2u);
    if (zf) goto L_ac6d57;
    eax = esi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xac6d4bu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ac6d57;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0xac6d57u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_ac6d57:;
    ecx = e.sr32(esp + 0x24u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x84u, (u8)ebx);
    if (zf) goto L_ac6ea0;
    eax = e.sr32(esp + 0x20u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    goto L_ac6e94;
L_ac6d79:;
    { u32 V = 0xd5cb6cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x68u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xac6d87u); CallRet r = e.call(0xb660f0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_EqualsCString
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ac6e18;
    ecx = esp + 0x50u;
    { e.retslot(esp - 4, 0xac6d98u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xac6da2u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw8(esp + 0x84u, 0x4u);
    { e.retslot(esp - 4, 0xac6dafu); CallRet r = e.call(0x4c1400u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ResourceManager_GetSingleton
    ecx = esp + 0x28u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xac6dbbu); CallRet r = e.call(0xb80d70u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeResourceManager_LoadDefaultFactory
    esi = eax;
    e.sw32(esp + 0x18u, esi);
    ecx = e.sr32(esp + 0x14u);
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x88u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xac6dd7u); CallRet r = e.call(0xac6ac0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x84u, 0x4u);
    if (zf) goto L_ac6df9;
    eax = esi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xac6dedu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ac6df9;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0xac6df9u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_ac6df9:;
    ecx = e.sr32(esp + 0x2cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x84u, (u8)ebx);
    if (zf) goto L_ac6ea0;
    eax = e.sr32(esp + 0x28u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    goto L_ac6e94;
L_ac6e18:;
    { u32 V = 0xd1ac14u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x68u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xac6e26u); CallRet r = e.call(0xb660f0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_EqualsCString
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ac6ea0;
    ecx = esp + 0x50u;
    { e.retslot(esp - 4, 0xac6e33u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xac6e3du); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esp + 0x30u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(0xf8bbe8u);
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x8cu, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xac6e5au); CallRet r = e.call(0xa83fd0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SoundSampleCache_AcquireByName
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x88u, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xac6e6au); CallRet r = e.call(0xac6a30u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x84u, 0x6u);
    { e.retslot(esp - 4, 0xac6e7bu); CallRet r = e.call(0x4c3810u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_RefCountedPointerSlot_Destroy_004c3810
    eax = e.sr32(esp + 0x34u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x84u, (u8)ebx);
    if (zf) goto L_ac6ea0;
    ecx = e.sr32(esp + 0x30u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
L_ac6e94:;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xac6e99u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xac6ea0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ac6ea0:;
    esi = e.sr32(ebp + 0xcu);
    eax = esp + 0x50u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x68u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xac6eb4u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    edx = esp + 0x64u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xac6ec0u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_ac6c5d; }
L_ac6ec8:;
    ecx = esp + 0x50u;
    e.sw8(esp + 0x84u, 0x0u);
    { e.retslot(esp - 4, 0xac6ed9u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x64u;
    e.sw32(esp + 0x84u, 0xffffffffu);
    { e.retslot(esp - 4, 0xac6eedu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x7cu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb02210 BSP_SmartAreaEmissionDefinition_Load: 734 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b02210(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbb588u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x70u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    ebp = 0u;
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0xcu, ebp);
    esi = e.sr32(esp + 0x8cu);
    e.sw32(esp + 0x84u, ebp);
L_b02245:;
    eax = esp + 0xcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb02251u); CallRet r = e.call(0xaf5740u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TextBuffer_ReadNormalizedLine
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b0226b;
    ecx = e.sr32(esp + 0xcu);
    { u32 V = 0xce4d38u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb02264u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b02245; }
L_b0226b:;
    edx = esp + 0xcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb02277u); CallRet r = e.call(0xaf5740u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TextBuffer_ReadNormalizedLine
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b02ad9;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
L_b02280:;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0xce4cd4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb0228fu); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b02ad8;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb022a9u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b02abf;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x24u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb022c3u); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    eax = e.r32(eax);
    { u32 V = 0xd5d78cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb022d0u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    edx = e.sr32(esp + 0x28u);
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b02303;
    eax = edx;
    esi = eax + 0x1u;
L_b022e5:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b022e5; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb022fcu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb02303u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b02303:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, ebp);
    if (zf) goto L_b026c1;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb0231fu); CallRet r = e.call(0xaf44c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativePooledText_GetSuffix
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x8cu, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb0232fu); CallRet r = e.call(0xafa650u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ParticleDefinition_LoadFlag
    edx = e.sr32(esp + 0x24u);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0x88u, 0x0u);
    if (zf) goto L_b02364;
    eax = edx;
    esi = eax + 0x1u;
L_b02346:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b02346; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb0235du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb02364u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b02364:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, ebp);
    if (!zf) goto L_b02abf;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb02380u); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x30u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw8(esp + 0x90u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb02398u); CallRet r = e.call(0xaf44c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativePooledText_GetSuffix
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x90u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb023adu); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    edx = e.r32(eax);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb023b5u); CallRet r = e.call(0xbfa66cu, ecx, A, 1, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    e.swf(esp + 0x1cu, st32(s0));
    edx = e.sr32(esp + 0x2cu);
    esp = (u32)(esp + 0x4u);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b023ee;
    eax = edx;
    esi = eax + 0x1u;
L_b023d0:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b023d0; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb023e7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb023eeu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b023ee:;
    edx = e.sr32(esp + 0x2cu);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x28u, ebp);
    e.sw8(esp + 0x88u, 0x2u);
    if (zf) goto L_b02425;
    eax = edx;
    esi = eax + 0x1u;
L_b02407:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b02407; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb0241eu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb02425u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b02425:;
    ecx = esp + 0x70u;
    e.sw32(esp + 0x2cu, ebp);
    { e.retslot(esp - 4, 0xb02432u); CallRet r = e.call(0xafbed0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ParticleParameterBuilder_Construct
    s0 = 0.0;
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = esp + 0x78u;
    e.swf(esp, st32(s0));
    e.sw8(esp + 0x90u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb0244fu); CallRet r = e.call(0xafc360u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ParticleParameterBuilder_InsertDefaultEndpoints
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x38u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb0245fu); CallRet r = e.call(0xaf44c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativePooledText_GetSuffix
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x90u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb02475u); CallRet r = e.call(0xaf44c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativePooledText_GetSuffix
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    e.sw8(esp + 0x8cu, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb02487u); CallRet r = e.call(0xafc470u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ParticleParameterBuilder_ParsePooledLine
    ecx = e.sr32(esp + 0x30u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x88u, 0x5u);
    if (zf) goto L_b024be;
    eax = ecx;
    esi = eax + 0x1u;
L_b024a0:;
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)edx, B = (u8)((u8)edx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b024a0; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb024b7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb024beu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b024be:;
    edx = e.sr32(esp + 0x34u);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x30u, ebp);
    e.sw8(esp + 0x88u, 0x4u);
    if (zf) goto L_b024f5;
    eax = edx;
    esi = eax + 0x1u;
L_b024d7:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b024d7; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb024eeu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb024f5u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b024f5:;
    s0 = ld(e.srf(esp + 0x18u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    edx = esp + 0x74u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x40u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb02512u); CallRet r = e.call(0xaf9d00u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ParticleDefinition_LoadBaseParameter
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b02553;
    ecx = e.sr32(esp + 0x70u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb02520u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    edx = e.sr32(esp + 0x18u);
    esp = (u32)(esp + 0x4u);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x70u, ebp);
    e.sw32(esp + 0x74u, ebp);
    e.sw32(esp + 0x78u, ebp);
    e.sw8(esp + 0x88u, 0x0u);
    if (zf) goto L_b025d0;
    eax = edx;
    esi = eax + 0x1u;
L_b02548:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b02548; }
    goto L_b025bb;
L_b02553:;
    edx = e.sr32(esp + 0x14u);
    { u32 V = 0xd5de78u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb02562u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b025d9;
    ecx = esp + 0x70u;
    { e.retslot(esp - 4, 0xb02572u); CallRet r = e.call(0xafbf60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ParticleParameterBuilder_CreateRuntimeParameter
    s0 = ld(e.srf(esp + 0x18u));
    s0 = xmul<PC>(s0, e.r64f(0xd7a358u));
    e.wf(eax, st32(s0));
    e.w32(edi + 0x80u, eax);
    eax = e.sr32(esp + 0x70u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb0258eu); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    edx = e.sr32(esp + 0x18u);
    esp = (u32)(esp + 0x4u);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x70u, ebp);
    e.sw32(esp + 0x74u, ebp);
    e.sw32(esp + 0x78u, ebp);
    e.sw8(esp + 0x88u, 0x0u);
    if (zf) goto L_b025d0;
    eax = edx;
    esi = eax + 0x1u;
L_b025b2:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b025b2; }
L_b025bb:;
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb025c9u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb025d0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b025d0:;
    e.sw32(esp + 0x14u, ebp);
    goto L_b02abf;
L_b025d9:;
    ecx = e.sr32(esp + 0x14u);
    { u32 V = 0xce5b54u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb025e8u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b02611;
    ecx = esp + 0x70u;
    { e.retslot(esp - 4, 0xb025f8u); CallRet r = e.call(0xafbf60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ParticleParameterBuilder_CreateRuntimeParameter
    s0 = ld(e.srf(esp + 0x18u));
    s0 = xmul<PC>(s0, e.r64f(0xd7a358u));
    e.wf(eax, st32(s0));
    edx = e.sr32(esp + 0x70u);
    e.w32(edi + 0x84u, eax);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    goto L_b02647;
L_b02611:;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0xd5de6cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb02620u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b02671;
    ecx = esp + 0x70u;
    { e.retslot(esp - 4, 0xb02630u); CallRet r = e.call(0xafbf60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ParticleParameterBuilder_CreateRuntimeParameter
    s0 = ld(e.srf(esp + 0x18u));
    s0 = xmul<PC>(s0, e.r64f(0xd7a358u));
    e.wf(eax, st32(s0));
    ecx = e.sr32(esp + 0x70u);
    e.w32(edi + 0x88u, eax);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
L_b02647:;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb0264cu); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    ecx = esp + 0x14u;
    e.sw32(esp + 0x70u, ebp);
    e.sw32(esp + 0x74u, ebp);
    e.sw32(esp + 0x78u, ebp);
    e.sw8(esp + 0x88u, 0x0u);
    { e.retslot(esp - 4, 0xb0266cu); CallRet r = e.call(0xaee2a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_NativePooledText_Clear
    goto L_b02abf;
L_b02671:;
    edx = e.sr32(esp + 0x14u);
    { u32 V = 0xd5de60u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb02680u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x70u;
    if (!zf) goto L_b026a6;
    { e.retslot(esp - 4, 0xb02690u); CallRet r = e.call(0xafbf60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ParticleParameterBuilder_CreateRuntimeParameter
    s0 = ld(e.srf(esp + 0x18u));
    s0 = xmul<PC>(s0, e.r64f(0xd7a358u));
    ecx = esp + 0x70u;
    e.wf(eax, st32(s0));
    e.w32(edi + 0x8cu, eax);
L_b026a6:;
    { e.retslot(esp - 4, 0xb026abu); CallRet r = e.call(0xaf4110u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ParticleParameterBuilder_ReleaseKeys
    ecx = esp + 0x14u;
    e.sw8(esp + 0x88u, 0x0u);
    { e.retslot(esp - 4, 0xb026bcu); CallRet r = e.call(0xaee2a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_NativePooledText_Clear
    goto L_b02abf;
L_b026c1:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x3cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb026d0u); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    ecx = e.r32(eax);
    { u32 V = 0xd5d97cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb026ddu); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    edx = e.sr32(esp + 0x40u);
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b02710;
    eax = edx;
    esi = eax + 0x1u;
L_b026f2:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b026f2; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb02709u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb02710u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b02710:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x38u, ebp);
    if (zf) goto L_b028c2;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x44u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb0272cu); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    esi = e.r32(eax);
    eax = esi;
    e.sw8(esp + 0x88u, 0x7u);
    e.sw32(esp + 0x58u, ebp);
    e.sw32(esp + 0x5cu, ebp);
    edx = eax + 0x1u;
L_b02743:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b02743; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb0275au); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x5cu);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b02774;
    ecx = e.sr32(esp + 0x58u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb02771u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b02774:;
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x40u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw8(esp + 0x90u, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb0278cu); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    esi = e.r32(eax);
    eax = esi;
    e.sw8(esp + 0x88u, 0x9u);
    e.sw32(esp + 0x50u, ebp);
    e.sw32(esp + 0x54u, ebp);
    edx = eax + 0x1u;
L_b027a3:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b027a3; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb027bau); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x54u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b027d4;
    ecx = e.sr32(esp + 0x50u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb027d1u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b027d4:;
    edx = e.sr32(esp + 0x90u);
    ebx = e.sr32(esp + 0x1cu);
    eax = e.r32(ebx + 0x10u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x64u;
    ecx = esp + 0x5cu;
    e.sw8(esp + 0x94u, 0xau);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb027fau); CallRet r = e.call(0xaf9fb0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ParticleDefinition_CreateNamedType
    edi = eax;
    eax = e.sr32(esp + 0x54u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x88u, 0x9u);
    if (zf) goto L_b02823;
    ecx = e.sr32(esp + 0x50u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb0281cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb02823u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b02823:;
    edx = e.sr32(esp + 0x3cu);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x88u, 0x8u);
    if (zf) goto L_b02856;
    eax = edx;
    esi = eax + 0x1u;
L_b02838:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b02838; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb0284fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb02856u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b02856:;
    ecx = e.sr32(esp + 0x5cu);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x3cu, ebp);
    e.sw8(esp + 0x88u, 0x7u);
    if (zf) goto L_b02881;
    eax = e.sr32(esp + 0x58u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb0287au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb02881u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b02881:;
    edx = e.sr32(esp + 0x40u);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x88u, 0x0u);
    if (zf) goto L_b028b4;
    eax = edx;
    esi = eax + 0x1u;
L_b02896:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b02896; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb028adu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb028b4u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b028b4:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw32(esp + 0x44u, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb028c0u); CallRet r = e.call(0xaf9f00u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ParticleDefinition_AppendEmitter
    edi = ebx;
L_b028c2:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x48u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb028d1u); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    ecx = e.r32(eax);
    { u32 V = 0xd0dad8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb028deu); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    edx = e.sr32(esp + 0x4cu);
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b02911;
    eax = edx;
    esi = eax + 0x1u;
L_b028f3:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b028f3; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb0290au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb02911u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b02911:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, ebp);
    if (zf) goto L_b02abf;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x50u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb0292du); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    esi = e.r32(eax);
    eax = esi;
    e.sw8(esp + 0x88u, 0xbu);
    e.sw32(esp + 0x68u, ebp);
    e.sw32(esp + 0x6cu, ebp);
    edx = eax + 0x1u;
L_b02944:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b02944; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x70u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb0295bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x6cu);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b02975;
    ecx = e.sr32(esp + 0x68u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb02972u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b02975:;
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x4cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw8(esp + 0x90u, 0xcu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb0298du); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    esi = e.r32(eax);
    eax = esi;
    e.sw8(esp + 0x88u, 0xdu);
    e.sw32(esp + 0x60u, ebp);
    e.sw32(esp + 0x64u, ebp);
    edx = eax + 0x1u;
L_b029a4:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b029a4; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x68u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb029bbu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x64u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b029d5;
    ecx = e.sr32(esp + 0x60u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb029d2u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b029d5:;
    edx = e.sr32(esp + 0x90u);
    ebx = e.sr32(esp + 0x1cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x70u;
    ecx = esp + 0x68u;
    e.sw8(esp + 0x90u, 0xeu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb029f7u); CallRet r = e.call(0xb00ce0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ParticleTypeDefinition_Create
    edi = eax;
    eax = e.sr32(esp + 0x64u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x88u, 0xdu);
    if (zf) goto L_b02a20;
    ecx = e.sr32(esp + 0x60u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb02a19u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb02a20u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b02a20:;
    edx = e.sr32(esp + 0x48u);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x88u, 0xcu);
    if (zf) goto L_b02a53;
    eax = edx;
    esi = eax + 0x1u;
L_b02a35:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b02a35; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb02a4cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb02a53u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b02a53:;
    ecx = e.sr32(esp + 0x6cu);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x48u, ebp);
    e.sw8(esp + 0x88u, 0xbu);
    if (zf) goto L_b02a7e;
    eax = e.sr32(esp + 0x68u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb02a77u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb02a7eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b02a7e:;
    edx = e.sr32(esp + 0x4cu);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x88u, 0x0u);
    if (zf) goto L_b02ab1;
    eax = edx;
    esi = eax + 0x1u;
L_b02a93:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b02a93; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb02aaau); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb02ab1u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b02ab1:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw32(esp + 0x50u, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb02abdu); CallRet r = e.call(0xaf9f20u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ParticleDefinition_AppendParticle
    edi = ebx;
L_b02abf:;
    ecx = e.sr32(esp + 0x90u);
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb02ad0u); CallRet r = e.call(0xaf5740u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TextBuffer_ReadNormalizedLine
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b02280; }
L_b02ad8:;
    ebx = e.sr32(esp); esp += 4;
L_b02ad9:;
    edx = e.sr32(esp + 0xcu);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x84u, 0xffffffffu);
    if (zf) goto L_b02b0f;
    eax = edx;
    esi = eax + 0x1u;
L_b02af1:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b02af1; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb02b08u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb02b0fu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b02b0f:;
    ecx = e.sr32(esp + 0x7cu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    ebp = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x7cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb02fd0 BSP_SphereEmissionDefinition_Load: 715 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b02fd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbb658u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x70u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    ebp = 0u;
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0xcu, ebp);
    esi = e.sr32(esp + 0x8cu);
    e.sw32(esp + 0x84u, ebp);
L_b03005:;
    eax = esp + 0xcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb03011u); CallRet r = e.call(0xaf5740u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TextBuffer_ReadNormalizedLine
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b0302b;
    ecx = e.sr32(esp + 0xcu);
    { u32 V = 0xce4d38u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb03024u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b03005; }
L_b0302b:;
    edx = esp + 0xcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb03037u); CallRet r = e.call(0xaf5740u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TextBuffer_ReadNormalizedLine
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b03849;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
L_b03040:;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0xce4cd4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb0304fu); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b03848;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb03069u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b0382f;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x24u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb03083u); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    eax = e.r32(eax);
    { u32 V = 0xd5d78cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb03090u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    edx = e.sr32(esp + 0x28u);
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b030c3;
    eax = edx;
    esi = eax + 0x1u;
L_b030a5:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b030a5; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb030bcu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb030c3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b030c3:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, ebp);
    if (zf) goto L_b03431;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb030dfu); CallRet r = e.call(0xaf44c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativePooledText_GetSuffix
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x8cu, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb030efu); CallRet r = e.call(0xafa650u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ParticleDefinition_LoadFlag
    edx = e.sr32(esp + 0x24u);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0x88u, 0x0u);
    if (zf) goto L_b03124;
    eax = edx;
    esi = eax + 0x1u;
L_b03106:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b03106; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb0311du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb03124u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b03124:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, ebp);
    if (!zf) goto L_b0382f;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb03140u); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x30u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw8(esp + 0x90u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb03158u); CallRet r = e.call(0xaf44c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativePooledText_GetSuffix
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x90u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb0316du); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    edx = e.r32(eax);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb03175u); CallRet r = e.call(0xbfa66cu, ecx, A, 1, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    e.swf(esp + 0x1cu, st32(s0));
    edx = e.sr32(esp + 0x2cu);
    esp = (u32)(esp + 0x4u);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b031ae;
    eax = edx;
    esi = eax + 0x1u;
L_b03190:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b03190; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb031a7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb031aeu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b031ae:;
    edx = e.sr32(esp + 0x2cu);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x28u, ebp);
    e.sw8(esp + 0x88u, 0x2u);
    if (zf) goto L_b031e5;
    eax = edx;
    esi = eax + 0x1u;
L_b031c7:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b031c7; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb031deu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb031e5u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b031e5:;
    ecx = esp + 0x70u;
    e.sw32(esp + 0x2cu, ebp);
    { e.retslot(esp - 4, 0xb031f2u); CallRet r = e.call(0xafbed0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ParticleParameterBuilder_Construct
    s0 = 0.0;
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = esp + 0x78u;
    e.swf(esp, st32(s0));
    e.sw8(esp + 0x90u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb0320fu); CallRet r = e.call(0xafc360u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ParticleParameterBuilder_InsertDefaultEndpoints
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x38u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb0321fu); CallRet r = e.call(0xaf44c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativePooledText_GetSuffix
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x90u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb03235u); CallRet r = e.call(0xaf44c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativePooledText_GetSuffix
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    e.sw8(esp + 0x8cu, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb03247u); CallRet r = e.call(0xafc470u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ParticleParameterBuilder_ParsePooledLine
    ecx = e.sr32(esp + 0x30u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x88u, 0x5u);
    if (zf) goto L_b0327e;
    eax = ecx;
    esi = eax + 0x1u;
L_b03260:;
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)edx, B = (u8)((u8)edx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b03260; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb03277u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb0327eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b0327e:;
    edx = e.sr32(esp + 0x34u);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x30u, ebp);
    e.sw8(esp + 0x88u, 0x4u);
    if (zf) goto L_b032b5;
    eax = edx;
    esi = eax + 0x1u;
L_b03297:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b03297; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb032aeu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb032b5u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b032b5:;
    s0 = ld(e.srf(esp + 0x18u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    edx = esp + 0x74u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x40u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb032d2u); CallRet r = e.call(0xaf9d00u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ParticleDefinition_LoadBaseParameter
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b03313;
    ecx = e.sr32(esp + 0x70u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb032e0u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    edx = e.sr32(esp + 0x18u);
    esp = (u32)(esp + 0x4u);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x70u, ebp);
    e.sw32(esp + 0x74u, ebp);
    e.sw32(esp + 0x78u, ebp);
    e.sw8(esp + 0x88u, 0x0u);
    if (zf) goto L_b03390;
    eax = edx;
    esi = eax + 0x1u;
L_b03308:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b03308; }
    goto L_b0337b;
L_b03313:;
    edx = e.sr32(esp + 0x14u);
    { u32 V = 0xd5de78u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb03322u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b03399;
    ecx = esp + 0x70u;
    { e.retslot(esp - 4, 0xb03332u); CallRet r = e.call(0xafbf60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ParticleParameterBuilder_CreateRuntimeParameter
    s0 = ld(e.srf(esp + 0x18u));
    s0 = xmul<PC>(s0, e.r64f(0xd7a358u));
    e.wf(eax, st32(s0));
    e.w32(edi + 0x80u, eax);
    eax = e.sr32(esp + 0x70u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb0334eu); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    edx = e.sr32(esp + 0x18u);
    esp = (u32)(esp + 0x4u);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x70u, ebp);
    e.sw32(esp + 0x74u, ebp);
    e.sw32(esp + 0x78u, ebp);
    e.sw8(esp + 0x88u, 0x0u);
    if (zf) goto L_b03390;
    eax = edx;
    esi = eax + 0x1u;
L_b03372:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b03372; }
L_b0337b:;
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb03389u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb03390u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b03390:;
    e.sw32(esp + 0x14u, ebp);
    goto L_b0382f;
L_b03399:;
    ecx = e.sr32(esp + 0x14u);
    { u32 V = 0xd5deacu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb033a8u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b033f9;
    ecx = esp + 0x70u;
    { e.retslot(esp - 4, 0xb033b8u); CallRet r = e.call(0xafbf60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ParticleParameterBuilder_CreateRuntimeParameter
    s0 = ld(e.srf(esp + 0x18u));
    s0 = xmul<PC>(s0, e.r64f(0xd7a358u));
    e.wf(eax, st32(s0));
    e.w32(edi + 0x84u, eax);
L_b033ca:;
    edx = e.sr32(esp + 0x70u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
L_b033cf:;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb033d4u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    ecx = esp + 0x14u;
    e.sw32(esp + 0x70u, ebp);
    e.sw32(esp + 0x74u, ebp);
    e.sw32(esp + 0x78u, ebp);
    e.sw8(esp + 0x88u, 0x0u);
    { e.retslot(esp - 4, 0xb033f4u); CallRet r = e.call(0xaee2a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_NativePooledText_Clear
    goto L_b0382f;
L_b033f9:;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0xd5dea0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb03408u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b033ca; }
    ecx = esp + 0x70u;
    { e.retslot(esp - 4, 0xb03418u); CallRet r = e.call(0xafbf60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ParticleParameterBuilder_CreateRuntimeParameter
    s0 = ld(e.srf(esp + 0x18u));
    s0 = xmul<PC>(s0, e.r64f(0xd7a358u));
    e.wf(eax, st32(s0));
    ecx = e.sr32(esp + 0x70u);
    e.w32(edi + 0x88u, eax);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.tick(); goto L_b033cf;
L_b03431:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x3cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb03440u); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    ecx = e.r32(eax);
    { u32 V = 0xd5d97cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb0344du); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    edx = e.sr32(esp + 0x40u);
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b03480;
    eax = edx;
    esi = eax + 0x1u;
L_b03462:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b03462; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb03479u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb03480u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b03480:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x38u, ebp);
    if (zf) goto L_b03632;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x44u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb0349cu); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    esi = e.r32(eax);
    eax = esi;
    e.sw8(esp + 0x88u, 0x7u);
    e.sw32(esp + 0x58u, ebp);
    e.sw32(esp + 0x5cu, ebp);
    edx = eax + 0x1u;
L_b034b3:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b034b3; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb034cau); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x5cu);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b034e4;
    ecx = e.sr32(esp + 0x58u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb034e1u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b034e4:;
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x40u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw8(esp + 0x90u, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb034fcu); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    esi = e.r32(eax);
    eax = esi;
    e.sw8(esp + 0x88u, 0x9u);
    e.sw32(esp + 0x50u, ebp);
    e.sw32(esp + 0x54u, ebp);
    edx = eax + 0x1u;
L_b03513:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b03513; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb0352au); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x54u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b03544;
    ecx = e.sr32(esp + 0x50u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb03541u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b03544:;
    edx = e.sr32(esp + 0x90u);
    ebx = e.sr32(esp + 0x1cu);
    eax = e.r32(ebx + 0x10u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x64u;
    ecx = esp + 0x5cu;
    e.sw8(esp + 0x94u, 0xau);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb0356au); CallRet r = e.call(0xaf9fb0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ParticleDefinition_CreateNamedType
    edi = eax;
    eax = e.sr32(esp + 0x54u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x88u, 0x9u);
    if (zf) goto L_b03593;
    ecx = e.sr32(esp + 0x50u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb0358cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb03593u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b03593:;
    edx = e.sr32(esp + 0x3cu);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x88u, 0x8u);
    if (zf) goto L_b035c6;
    eax = edx;
    esi = eax + 0x1u;
L_b035a8:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b035a8; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb035bfu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb035c6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b035c6:;
    ecx = e.sr32(esp + 0x5cu);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x3cu, ebp);
    e.sw8(esp + 0x88u, 0x7u);
    if (zf) goto L_b035f1;
    eax = e.sr32(esp + 0x58u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb035eau); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb035f1u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b035f1:;
    edx = e.sr32(esp + 0x40u);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x88u, 0x0u);
    if (zf) goto L_b03624;
    eax = edx;
    esi = eax + 0x1u;
L_b03606:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b03606; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb0361du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb03624u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b03624:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw32(esp + 0x44u, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb03630u); CallRet r = e.call(0xaf9f00u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ParticleDefinition_AppendEmitter
    edi = ebx;
L_b03632:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x48u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb03641u); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    ecx = e.r32(eax);
    { u32 V = 0xd0dad8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb0364eu); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    edx = e.sr32(esp + 0x4cu);
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b03681;
    eax = edx;
    esi = eax + 0x1u;
L_b03663:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b03663; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb0367au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb03681u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b03681:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, ebp);
    if (zf) goto L_b0382f;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x50u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb0369du); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    esi = e.r32(eax);
    eax = esi;
    e.sw8(esp + 0x88u, 0xbu);
    e.sw32(esp + 0x68u, ebp);
    e.sw32(esp + 0x6cu, ebp);
    edx = eax + 0x1u;
L_b036b4:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b036b4; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x70u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb036cbu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x6cu);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b036e5;
    ecx = e.sr32(esp + 0x68u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb036e2u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b036e5:;
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x4cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw8(esp + 0x90u, 0xcu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb036fdu); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    esi = e.r32(eax);
    eax = esi;
    e.sw8(esp + 0x88u, 0xdu);
    e.sw32(esp + 0x60u, ebp);
    e.sw32(esp + 0x64u, ebp);
    edx = eax + 0x1u;
L_b03714:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b03714; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x68u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb0372bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x64u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b03745;
    ecx = e.sr32(esp + 0x60u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb03742u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b03745:;
    edx = e.sr32(esp + 0x90u);
    ebx = e.sr32(esp + 0x1cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x70u;
    ecx = esp + 0x68u;
    e.sw8(esp + 0x90u, 0xeu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb03767u); CallRet r = e.call(0xb00ce0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ParticleTypeDefinition_Create
    edi = eax;
    eax = e.sr32(esp + 0x64u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x88u, 0xdu);
    if (zf) goto L_b03790;
    ecx = e.sr32(esp + 0x60u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb03789u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb03790u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b03790:;
    edx = e.sr32(esp + 0x48u);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x88u, 0xcu);
    if (zf) goto L_b037c3;
    eax = edx;
    esi = eax + 0x1u;
L_b037a5:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b037a5; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb037bcu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb037c3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b037c3:;
    ecx = e.sr32(esp + 0x6cu);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x48u, ebp);
    e.sw8(esp + 0x88u, 0xbu);
    if (zf) goto L_b037ee;
    eax = e.sr32(esp + 0x68u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb037e7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb037eeu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b037ee:;
    edx = e.sr32(esp + 0x4cu);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x88u, 0x0u);
    if (zf) goto L_b03821;
    eax = edx;
    esi = eax + 0x1u;
L_b03803:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b03803; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb0381au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb03821u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b03821:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw32(esp + 0x50u, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb0382du); CallRet r = e.call(0xaf9f20u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ParticleDefinition_AppendParticle
    edi = ebx;
L_b0382f:;
    ecx = e.sr32(esp + 0x90u);
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb03840u); CallRet r = e.call(0xaf5740u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TextBuffer_ReadNormalizedLine
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b03040; }
L_b03848:;
    ebx = e.sr32(esp); esp += 4;
L_b03849:;
    edx = e.sr32(esp + 0xcu);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x84u, 0xffffffffu);
    if (zf) goto L_b0387f;
    eax = edx;
    esi = eax + 0x1u;
L_b03861:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b03861; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb03878u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb0387fu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b0387f:;
    ecx = e.sr32(esp + 0x7cu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    ebp = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x7cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb039f0 BSP_ConeEmissionDefinition_Destroy: 56 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b039f0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbb698u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x8u, esi);
    e.w32(esi, 0xd5debcu);
    edi = e.r32(esi + 0x80u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14u, 0x0u);
    if (zf) goto L_b03a34;
    ecx = edi;
    { e.retslot(esp - 4, 0xb03a2du); CallRet r = e.call(0xaffdf0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ParticleParameter_DisposePayload
    ecx = edi;
    { e.retslot(esp - 4, 0xb03a34u); CallRet r = e.call(0xb00090u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ParticleParameter_ReturnPoolSlot
L_b03a34:;
    edi = e.r32(esi + 0x84u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b03a4c;
    ecx = edi;
    { e.retslot(esp - 4, 0xb03a45u); CallRet r = e.call(0xaffdf0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ParticleParameter_DisposePayload
    ecx = edi;
    { e.retslot(esp - 4, 0xb03a4cu); CallRet r = e.call(0xb00090u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ParticleParameter_ReturnPoolSlot
L_b03a4c:;
    edi = e.r32(esi + 0x88u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b03a64;
    ecx = edi;
    { e.retslot(esp - 4, 0xb03a5du); CallRet r = e.call(0xaffdf0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ParticleParameter_DisposePayload
    ecx = edi;
    { e.retslot(esp - 4, 0xb03a64u); CallRet r = e.call(0xb00090u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ParticleParameter_ReturnPoolSlot
L_b03a64:;
    edi = e.r32(esi + 0x8cu);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b03a7c;
    ecx = edi;
    { e.retslot(esp - 4, 0xb03a75u); CallRet r = e.call(0xaffdf0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ParticleParameter_DisposePayload
    ecx = edi;
    { e.retslot(esp - 4, 0xb03a7cu); CallRet r = e.call(0xb00090u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ParticleParameter_ReturnPoolSlot
L_b03a7c:;
    edi = e.r32(esi + 0x90u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b03a94;
    ecx = edi;
    { e.retslot(esp - 4, 0xb03a8du); CallRet r = e.call(0xaffdf0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ParticleParameter_DisposePayload
    ecx = edi;
    { e.retslot(esp - 4, 0xb03a94u); CallRet r = e.call(0xb00090u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ParticleParameter_ReturnPoolSlot
L_b03a94:;
    ecx = esi;
    e.sw32(esp + 0x14u, 0xffffffffu);
    { e.retslot(esp - 4, 0xb03aa3u); CallRet r = e.call(0xafa100u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ParticleDefinition_DestroyBase
    ecx = e.sr32(esp + 0xcu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb03ec0 BSP_ConeEmissionDefinition_Load: 754 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b03ec0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbb728u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x70u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    ebp = 0u;
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0xcu, ebp);
    esi = e.sr32(esp + 0x8cu);
    e.sw32(esp + 0x84u, ebp);
L_b03ef5:;
    eax = esp + 0xcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb03f01u); CallRet r = e.call(0xaf5740u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TextBuffer_ReadNormalizedLine
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b03f1b;
    ecx = e.sr32(esp + 0xcu);
    { u32 V = 0xce4d38u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb03f14u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b03ef5; }
L_b03f1b:;
    edx = esp + 0xcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb03f27u); CallRet r = e.call(0xaf5740u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TextBuffer_ReadNormalizedLine
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b047d7;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
L_b03f30:;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0xce4cd4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb03f3fu); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b047d6;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb03f59u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b047bd;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x24u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb03f73u); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    eax = e.r32(eax);
    { u32 V = 0xd5d78cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb03f80u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    edx = e.sr32(esp + 0x28u);
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b03fb3;
    eax = edx;
    esi = eax + 0x1u;
L_b03f95:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b03f95; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb03facu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb03fb3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b03fb3:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, ebp);
    if (zf) goto L_b043ba;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb03fcfu); CallRet r = e.call(0xaf44c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativePooledText_GetSuffix
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x8cu, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb03fdfu); CallRet r = e.call(0xafa650u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ParticleDefinition_LoadFlag
    edx = e.sr32(esp + 0x24u);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0x88u, 0x0u);
    if (zf) goto L_b04014;
    eax = edx;
    esi = eax + 0x1u;
L_b03ff6:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b03ff6; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb0400du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb04014u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b04014:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, ebp);
    if (!zf) goto L_b047bd;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb04030u); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x30u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw8(esp + 0x90u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb04048u); CallRet r = e.call(0xaf44c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativePooledText_GetSuffix
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x90u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb0405du); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    edx = e.r32(eax);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb04065u); CallRet r = e.call(0xbfa66cu, ecx, A, 1, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    e.swf(esp + 0x1cu, st32(s0));
    edx = e.sr32(esp + 0x2cu);
    esp = (u32)(esp + 0x4u);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b0409e;
    eax = edx;
    esi = eax + 0x1u;
L_b04080:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b04080; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb04097u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb0409eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b0409e:;
    edx = e.sr32(esp + 0x2cu);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x28u, ebp);
    e.sw8(esp + 0x88u, 0x2u);
    if (zf) goto L_b040d5;
    eax = edx;
    esi = eax + 0x1u;
L_b040b7:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b040b7; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb040ceu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb040d5u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b040d5:;
    ecx = esp + 0x70u;
    e.sw32(esp + 0x2cu, ebp);
    { e.retslot(esp - 4, 0xb040e2u); CallRet r = e.call(0xafbed0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ParticleParameterBuilder_Construct
    s0 = 0.0;
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = esp + 0x78u;
    e.swf(esp, st32(s0));
    e.sw8(esp + 0x90u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb040ffu); CallRet r = e.call(0xafc360u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ParticleParameterBuilder_InsertDefaultEndpoints
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x38u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb0410fu); CallRet r = e.call(0xaf44c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativePooledText_GetSuffix
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x90u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb04125u); CallRet r = e.call(0xaf44c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativePooledText_GetSuffix
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    e.sw8(esp + 0x8cu, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb04137u); CallRet r = e.call(0xafc470u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ParticleParameterBuilder_ParsePooledLine
    ecx = e.sr32(esp + 0x30u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x88u, 0x5u);
    if (zf) goto L_b0416e;
    eax = ecx;
    esi = eax + 0x1u;
L_b04150:;
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)edx, B = (u8)((u8)edx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b04150; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb04167u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb0416eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b0416e:;
    edx = e.sr32(esp + 0x34u);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x30u, ebp);
    e.sw8(esp + 0x88u, 0x4u);
    if (zf) goto L_b041a5;
    eax = edx;
    esi = eax + 0x1u;
L_b04187:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b04187; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb0419eu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb041a5u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b041a5:;
    s0 = ld(e.srf(esp + 0x18u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    edx = esp + 0x74u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x40u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb041c2u); CallRet r = e.call(0xaf9d00u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ParticleDefinition_LoadBaseParameter
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b04203;
    ecx = e.sr32(esp + 0x70u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb041d0u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    edx = e.sr32(esp + 0x18u);
    esp = (u32)(esp + 0x4u);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x70u, ebp);
    e.sw32(esp + 0x74u, ebp);
    e.sw32(esp + 0x78u, ebp);
    e.sw8(esp + 0x88u, 0x0u);
    if (zf) goto L_b04280;
    eax = edx;
    esi = eax + 0x1u;
L_b041f8:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b041f8; }
    goto L_b0426b;
L_b04203:;
    edx = e.sr32(esp + 0x14u);
    { u32 V = 0xd5df10u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb04212u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b04289;
    ecx = esp + 0x70u;
    { e.retslot(esp - 4, 0xb04222u); CallRet r = e.call(0xafbf60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ParticleParameterBuilder_CreateRuntimeParameter
    s0 = ld(e.srf(esp + 0x18u));
    s0 = xmul<PC>(s0, e.r64f(0xd7a358u));
    e.wf(eax, st32(s0));
    e.w32(edi + 0x80u, eax);
    eax = e.sr32(esp + 0x70u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb0423eu); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    edx = e.sr32(esp + 0x18u);
    esp = (u32)(esp + 0x4u);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x70u, ebp);
    e.sw32(esp + 0x74u, ebp);
    e.sw32(esp + 0x78u, ebp);
    e.sw8(esp + 0x88u, 0x0u);
    if (zf) goto L_b04280;
    eax = edx;
    esi = eax + 0x1u;
L_b04262:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b04262; }
L_b0426b:;
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb04279u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb04280u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b04280:;
    e.sw32(esp + 0x14u, ebp);
    goto L_b047bd;
L_b04289:;
    ecx = e.sr32(esp + 0x14u);
    { u32 V = 0xd5df00u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb04298u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b042c1;
    ecx = esp + 0x70u;
    { e.retslot(esp - 4, 0xb042a8u); CallRet r = e.call(0xafbf60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ParticleParameterBuilder_CreateRuntimeParameter
    s0 = ld(e.srf(esp + 0x18u));
    s0 = xmul<PC>(s0, e.r64f(0xd7a358u));
    e.wf(eax, st32(s0));
    edx = e.sr32(esp + 0x70u);
    e.w32(edi + 0x84u, eax);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    goto L_b042f7;
L_b042c1:;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0xd5def4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb042d0u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b04321;
    ecx = esp + 0x70u;
    { e.retslot(esp - 4, 0xb042e0u); CallRet r = e.call(0xafbf60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ParticleParameterBuilder_CreateRuntimeParameter
    s0 = ld(e.srf(esp + 0x18u));
    s0 = xmul<PC>(s0, e.r64f(0xd7a358u));
    e.wf(eax, st32(s0));
    ecx = e.sr32(esp + 0x70u);
    e.w32(edi + 0x88u, eax);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
L_b042f7:;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb042fcu); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    ecx = esp + 0x14u;
    e.sw32(esp + 0x70u, ebp);
    e.sw32(esp + 0x74u, ebp);
    e.sw32(esp + 0x78u, ebp);
    e.sw8(esp + 0x88u, 0x0u);
    { e.retslot(esp - 4, 0xb0431cu); CallRet r = e.call(0xaee2a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_NativePooledText_Clear
    goto L_b047bd;
L_b04321:;
    edx = e.sr32(esp + 0x14u);
    { u32 V = 0xd5dee4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb04330u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b04354;
    ecx = esp + 0x70u;
    { e.retslot(esp - 4, 0xb04340u); CallRet r = e.call(0xafbf60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ParticleParameterBuilder_CreateRuntimeParameter
    s0 = ld(e.srf(esp + 0x18u));
    s0 = xmul<PC>(s0, e.r64f(0xd7a358u));
    e.wf(eax, st32(s0));
    e.w32(edi + 0x8cu, eax);
    goto L_b04385;
L_b04354:;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0xd5ded4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb04363u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x70u;
    if (!zf) goto L_b043a4;
    { e.retslot(esp - 4, 0xb04373u); CallRet r = e.call(0xafbf60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ParticleParameterBuilder_CreateRuntimeParameter
    s0 = ld(e.srf(esp + 0x18u));
    s0 = xmul<PC>(s0, e.r64f(0xd7a358u));
    e.wf(eax, st32(s0));
    e.w32(edi + 0x90u, eax);
L_b04385:;
    ecx = esp + 0x70u;
    { e.retslot(esp - 4, 0xb0438eu); CallRet r = e.call(0xaf4110u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ParticleParameterBuilder_ReleaseKeys
    ecx = esp + 0x14u;
    e.sw8(esp + 0x88u, 0x0u);
    { e.retslot(esp - 4, 0xb0439fu); CallRet r = e.call(0xaee2a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_NativePooledText_Clear
    goto L_b047bd;
L_b043a4:;
    { e.retslot(esp - 4, 0xb043a9u); CallRet r = e.call(0xaf4110u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ParticleParameterBuilder_ReleaseKeys
    ecx = esp + 0x14u;
    e.sw8(esp + 0x88u, 0x0u);
    { e.retslot(esp - 4, 0xb043bau); CallRet r = e.call(0xaee2a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_NativePooledText_Clear
L_b043ba:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb043c9u); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    edx = e.r32(eax);
    { u32 V = 0xd5d97cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb043d6u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    edx = e.sr32(esp + 0x40u);
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b0440e;
    eax = edx;
    esi = eax + 0x1u;
    goto L_b043f0;
L_b043f0:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b043f0; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb04407u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb0440eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b0440e:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x38u, ebp);
    if (zf) goto L_b045c0;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x44u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb0442au); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    esi = e.r32(eax);
    eax = esi;
    e.sw8(esp + 0x88u, 0x7u);
    e.sw32(esp + 0x58u, ebp);
    e.sw32(esp + 0x5cu, ebp);
    edx = eax + 0x1u;
L_b04441:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b04441; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb04458u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x5cu);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b04472;
    ecx = e.sr32(esp + 0x58u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb0446fu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b04472:;
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x40u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw8(esp + 0x90u, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb0448au); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    esi = e.r32(eax);
    eax = esi;
    e.sw8(esp + 0x88u, 0x9u);
    e.sw32(esp + 0x50u, ebp);
    e.sw32(esp + 0x54u, ebp);
    edx = eax + 0x1u;
L_b044a1:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b044a1; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb044b8u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x54u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b044d2;
    ecx = e.sr32(esp + 0x50u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb044cfu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b044d2:;
    edx = e.sr32(esp + 0x90u);
    ebx = e.sr32(esp + 0x1cu);
    eax = e.r32(ebx + 0x10u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x64u;
    ecx = esp + 0x5cu;
    e.sw8(esp + 0x94u, 0xau);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb044f8u); CallRet r = e.call(0xaf9fb0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ParticleDefinition_CreateNamedType
    edi = eax;
    eax = e.sr32(esp + 0x54u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x88u, 0x9u);
    if (zf) goto L_b04521;
    ecx = e.sr32(esp + 0x50u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb0451au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb04521u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b04521:;
    edx = e.sr32(esp + 0x3cu);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x88u, 0x8u);
    if (zf) goto L_b04554;
    eax = edx;
    esi = eax + 0x1u;
L_b04536:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b04536; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb0454du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb04554u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b04554:;
    ecx = e.sr32(esp + 0x5cu);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x3cu, ebp);
    e.sw8(esp + 0x88u, 0x7u);
    if (zf) goto L_b0457f;
    eax = e.sr32(esp + 0x58u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb04578u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb0457fu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b0457f:;
    edx = e.sr32(esp + 0x40u);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x88u, 0x0u);
    if (zf) goto L_b045b2;
    eax = edx;
    esi = eax + 0x1u;
L_b04594:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b04594; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb045abu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb045b2u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b045b2:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw32(esp + 0x44u, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb045beu); CallRet r = e.call(0xaf9f00u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ParticleDefinition_AppendEmitter
    edi = ebx;
L_b045c0:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x48u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb045cfu); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    ecx = e.r32(eax);
    { u32 V = 0xd0dad8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb045dcu); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    edx = e.sr32(esp + 0x4cu);
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b0460f;
    eax = edx;
    esi = eax + 0x1u;
L_b045f1:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b045f1; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb04608u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb0460fu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b0460f:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, ebp);
    if (zf) goto L_b047bd;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x50u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb0462bu); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    esi = e.r32(eax);
    eax = esi;
    e.sw8(esp + 0x88u, 0xbu);
    e.sw32(esp + 0x68u, ebp);
    e.sw32(esp + 0x6cu, ebp);
    edx = eax + 0x1u;
L_b04642:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b04642; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x70u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb04659u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x6cu);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b04673;
    ecx = e.sr32(esp + 0x68u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb04670u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b04673:;
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x4cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw8(esp + 0x90u, 0xcu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb0468bu); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    esi = e.r32(eax);
    eax = esi;
    e.sw8(esp + 0x88u, 0xdu);
    e.sw32(esp + 0x60u, ebp);
    e.sw32(esp + 0x64u, ebp);
    edx = eax + 0x1u;
L_b046a2:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b046a2; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x68u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb046b9u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x64u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b046d3;
    ecx = e.sr32(esp + 0x60u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb046d0u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b046d3:;
    edx = e.sr32(esp + 0x90u);
    ebx = e.sr32(esp + 0x1cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x70u;
    ecx = esp + 0x68u;
    e.sw8(esp + 0x90u, 0xeu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb046f5u); CallRet r = e.call(0xb00ce0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ParticleTypeDefinition_Create
    edi = eax;
    eax = e.sr32(esp + 0x64u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x88u, 0xdu);
    if (zf) goto L_b0471e;
    ecx = e.sr32(esp + 0x60u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb04717u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb0471eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b0471e:;
    edx = e.sr32(esp + 0x48u);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x88u, 0xcu);
    if (zf) goto L_b04751;
    eax = edx;
    esi = eax + 0x1u;
L_b04733:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b04733; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb0474au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb04751u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b04751:;
    ecx = e.sr32(esp + 0x6cu);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x48u, ebp);
    e.sw8(esp + 0x88u, 0xbu);
    if (zf) goto L_b0477c;
    eax = e.sr32(esp + 0x68u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb04775u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb0477cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b0477c:;
    edx = e.sr32(esp + 0x4cu);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x88u, 0x0u);
    if (zf) goto L_b047af;
    eax = edx;
    esi = eax + 0x1u;
L_b04791:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b04791; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb047a8u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb047afu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b047af:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw32(esp + 0x50u, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb047bbu); CallRet r = e.call(0xaf9f20u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ParticleDefinition_AppendParticle
    edi = ebx;
L_b047bd:;
    ecx = e.sr32(esp + 0x90u);
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb047ceu); CallRet r = e.call(0xaf5740u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TextBuffer_ReadNormalizedLine
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b03f30; }
L_b047d6:;
    ebx = e.sr32(esp); esp += 4;
L_b047d7:;
    edx = e.sr32(esp + 0xcu);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x84u, 0xffffffffu);
    if (zf) goto L_b0480e;
    eax = edx;
    esi = eax + 0x1u;
L_b047f0:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b047f0; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb04807u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb0480eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b0480e:;
    ecx = e.sr32(esp + 0x7cu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    ebp = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x7cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb5a1f0 BSP_MshdLayer_ReadLua: 900 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b5a1f0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc0b20u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x60u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x78u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x18u, ecx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb5a217u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5a22d;
    ecx = eax;
    { e.retslot(esp - 4, 0xb5a225u); CallRet r = e.call(0xb56b90u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_MshdLayer_Construct
    edi = eax;
    e.sw32(esp + 0x10u, eax);
    goto L_b5a233;
L_b5a22d:;
    edi = 0u;
    e.sw32(esp + 0x10u, edi);
L_b5a233:;
    esi = e.sr32(esp + 0x80u);
    { u32 V = 0xce8ed0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x4cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a24bu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0x0u);
    { e.retslot(esp - 4, 0xb5a25au); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb5a264u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ebp = e.sr32(esp + 0x1cu);
    ebx = e.sr32(esp + 0x18u);
    edi = (u32)(edi + 0x4u);
    ecx = esp + 0x18u;
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x78u, 0x1u);
    if (zf) goto L_b5a29a;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a286u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5a29a;
    eax = e.r32(edi);
    edx = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5a297u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b5a29a:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x78u, 0x0u);
    if (zf) goto L_b5a2b6;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5a2afu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5a2b6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b5a2b6:;
    ebp = (u32)(ebp | 0xffffffffu);
    ecx = esp + 0x48u;
    e.sw32(esp + 0x78u, ebp);
    { e.retslot(esp - 4, 0xb5a2c6u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd626c8u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x4cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a2d7u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0x2u);
    { e.retslot(esp - 4, 0xb5a2e6u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    edi = e.sr32(esp + 0x10u);
    ecx = esp + 0x48u;
    e.w32(edi + 0x54u, eax);
    e.sw32(esp + 0x78u, ebp);
    { e.retslot(esp - 4, 0xb5a2fau); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd61bd0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a30bu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0x3u);
    { e.retslot(esp - 4, 0xb5a31au); CallRet r = e.call(0xb660a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsString
    ecx = esp + 0x48u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw32(esp + 0x78u, ebp);
    { e.retslot(esp - 4, 0xb5a329u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5a3c2;
    { u32 V = 0xd61bd0u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x4cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a342u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0x4u);
    { e.retslot(esp - 4, 0xb5a351u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb5a35bu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ebx = e.sr32(esp + 0x18u);
    edi = (u32)(edi + 0x70u);
    eax = esp + 0x18u;
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x78u, 0x5u);
    if (zf) goto L_b5a391;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a379u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5a391;
    eax = e.r32(edi);
    ecx = e.sr32(esp + 0x1cu);
    edx = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5a38eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b5a391:;
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x78u, 0x4u);
    if (zf) goto L_b5a3b1;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebx = (u32)(ebx + 0x1u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5a3aau); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5a3b1u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b5a3b1:;
    ecx = esp + 0x48u;
    e.sw32(esp + 0x78u, ebp);
    { e.retslot(esp - 4, 0xb5a3beu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    edi = e.sr32(esp + 0x10u);
L_b5a3c2:;
    { u32 V = 0xce94bcu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x4cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a3d3u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0x6u);
    { e.retslot(esp - 4, 0xb5a3e2u); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    ecx = esp + 0x48u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw32(esp + 0x78u, ebp);
    { e.retslot(esp - 4, 0xb5a3f1u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5a425;
    { u32 V = 0xce94bcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a406u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0x7u);
    { e.retslot(esp - 4, 0xb5a415u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x48u;
    e.w32(edi + 0x10u, eax);
    e.sw32(esp + 0x78u, ebp);
    { e.retslot(esp - 4, 0xb5a425u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_b5a425:;
    { u32 V = 0xd626c0u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x4cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a436u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0x8u);
    { e.retslot(esp - 4, 0xb5a445u); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    ecx = esp + 0x48u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw32(esp + 0x78u, ebp);
    { e.retslot(esp - 4, 0xb5a454u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5a488;
    { u32 V = 0xd626c0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x4cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a469u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0x9u);
    { e.retslot(esp - 4, 0xb5a478u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x48u;
    e.w32(edi + 0x14u, eax);
    e.sw32(esp + 0x78u, ebp);
    { e.retslot(esp - 4, 0xb5a488u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_b5a488:;
    { u32 V = 0xd61bc0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a499u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0xau);
    { e.retslot(esp - 4, 0xb5a4a8u); CallRet r = e.call(0xb66000u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsBoolean
    ecx = esp + 0x48u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw32(esp + 0x78u, ebp);
    { e.retslot(esp - 4, 0xb5a4b7u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5a4eb;
    { u32 V = 0xd61bc0u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x4cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a4ccu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0xbu);
    { e.retslot(esp - 4, 0xb5a4dbu); CallRet r = e.call(0xb66250u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetBoolean
    ecx = esp + 0x48u;
    e.w8(edi + 0x18u, (u8)eax);
    e.sw32(esp + 0x78u, ebp);
    { e.retslot(esp - 4, 0xb5a4ebu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_b5a4eb:;
    { u32 V = 0xd626a8u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x4cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a4fcu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0xcu);
    { e.retslot(esp - 4, 0xb5a50bu); CallRet r = e.call(0xb66000u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsBoolean
    ecx = esp + 0x48u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw32(esp + 0x78u, ebp);
    { e.retslot(esp - 4, 0xb5a51au); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5a54e;
    { u32 V = 0xd626a8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a52fu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0xdu);
    { e.retslot(esp - 4, 0xb5a53eu); CallRet r = e.call(0xb66250u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetBoolean
    ecx = esp + 0x48u;
    e.w8(edi + 0x19u, (u8)eax);
    e.sw32(esp + 0x78u, ebp);
    { e.retslot(esp - 4, 0xb5a54eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_b5a54e:;
    { u32 V = 0xd62698u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x4cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a55fu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0xeu);
    { e.retslot(esp - 4, 0xb5a56eu); CallRet r = e.call(0xb66000u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsBoolean
    ecx = esp + 0x48u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw32(esp + 0x78u, ebp);
    { e.retslot(esp - 4, 0xb5a57du); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5a5b1;
    { u32 V = 0xd62698u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x4cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a592u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0xfu);
    { e.retslot(esp - 4, 0xb5a5a1u); CallRet r = e.call(0xb66250u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetBoolean
    ecx = esp + 0x48u;
    e.w8(edi + 0x1au, (u8)eax);
    e.sw32(esp + 0x78u, ebp);
    { e.retslot(esp - 4, 0xb5a5b1u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_b5a5b1:;
    { u32 V = 0xd62688u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a5c2u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0x10u);
    { e.retslot(esp - 4, 0xb5a5d1u); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    ecx = esp + 0x48u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw32(esp + 0x78u, ebp);
    { e.retslot(esp - 4, 0xb5a5e0u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5a614;
    { u32 V = 0xd62688u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x4cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a5f5u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0x11u);
    { e.retslot(esp - 4, 0xb5a604u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x48u;
    e.w32(edi + 0x1cu, eax);
    e.sw32(esp + 0x78u, ebp);
    { e.retslot(esp - 4, 0xb5a614u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_b5a614:;
    { u32 V = 0xd62678u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x4cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a625u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0x12u);
    { e.retslot(esp - 4, 0xb5a634u); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    ecx = esp + 0x48u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw32(esp + 0x78u, ebp);
    { e.retslot(esp - 4, 0xb5a643u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5a677;
    { u32 V = 0xd62678u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a658u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0x13u);
    { e.retslot(esp - 4, 0xb5a667u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x48u;
    e.w32(edi + 0x20u, eax);
    e.sw32(esp + 0x78u, ebp);
    { e.retslot(esp - 4, 0xb5a677u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_b5a677:;
    { u32 V = 0xd62660u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x4cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a688u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0x14u);
    { e.retslot(esp - 4, 0xb5a697u); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    ecx = esp + 0x48u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw32(esp + 0x78u, ebp);
    { e.retslot(esp - 4, 0xb5a6a6u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5a6da;
    { u32 V = 0xd62660u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x4cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a6bbu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0x15u);
    { e.retslot(esp - 4, 0xb5a6cau); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x48u;
    e.w32(edi + 0x5cu, eax);
    e.sw32(esp + 0x78u, ebp);
    { e.retslot(esp - 4, 0xb5a6dau); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_b5a6da:;
    { u32 V = 0xd62644u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a6ebu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0x16u);
    { e.retslot(esp - 4, 0xb5a6fau); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    ecx = esp + 0x48u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw32(esp + 0x78u, ebp);
    { e.retslot(esp - 4, 0xb5a709u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5a73d;
    { u32 V = 0xd62644u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x4cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a71eu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0x17u);
    { e.retslot(esp - 4, 0xb5a72du); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x48u;
    e.w32(edi + 0x60u, eax);
    e.sw32(esp + 0x78u, ebp);
    { e.retslot(esp - 4, 0xb5a73du); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_b5a73d:;
    { u32 V = 0xd62630u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x4cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a74eu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0x18u);
    { e.retslot(esp - 4, 0xb5a75du); CallRet r = e.call(0xb66000u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsBoolean
    ecx = esp + 0x48u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw32(esp + 0x78u, ebp);
    { e.retslot(esp - 4, 0xb5a76cu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5a7a0;
    { u32 V = 0xd62630u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a781u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0x19u);
    { e.retslot(esp - 4, 0xb5a790u); CallRet r = e.call(0xb66250u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetBoolean
    ecx = esp + 0x48u;
    e.w8(edi + 0x58u, (u8)eax);
    e.sw32(esp + 0x78u, ebp);
    { e.retslot(esp - 4, 0xb5a7a0u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_b5a7a0:;
    { u32 V = 0xd61a78u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x4cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a7b1u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0x1au);
    { e.retslot(esp - 4, 0xb5a7c0u); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    ecx = esp + 0x48u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw32(esp + 0x78u, ebp);
    { e.retslot(esp - 4, 0xb5a7cfu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = 0xcu;
    { e.retslot(esp - 4, 0xb5a7d9u); CallRet r = e.call(0xb62760u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ShaderStateListPool_AllocateGlobalSlot
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5a82b;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5a7ef;
    ecx = 0u;
    e.w32(eax, ecx);
    e.w32(eax + 0x4u, ecx);
    e.w32(eax + 0x8u, ecx);
    edi = eax;
    goto L_b5a7f1;
L_b5a7ef:;
    edi = 0u;
L_b5a7f1:;
    { u32 V = 0xd61a78u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x4cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a802u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = e.sr32(esp + 0x14u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = ecx + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x84u, 0x1bu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5a81cu); CallRet r = e.call(0xb579b0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShaderDescriptor_ReadRenderStates
    ecx = esp + 0x48u;
    e.sw32(esp + 0x78u, ebp);
    { e.retslot(esp - 4, 0xb5a829u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    goto L_b5a83f;
L_b5a82b:;
    ecx = 0u;
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b5a83b;
    e.w32(eax, ecx);
    e.w32(eax + 0x4u, ecx);
    e.w32(eax + 0x8u, ecx);
    goto L_b5a83d;
L_b5a83b:;
    eax = 0u;
L_b5a83d:;
    edi = eax;
L_b5a83f:;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0xd61a20u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(eax + 0xcu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a857u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0x1cu);
    { e.retslot(esp - 4, 0xb5a866u); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    ecx = esp + 0x48u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw32(esp + 0x78u, ebp);
    { e.retslot(esp - 4, 0xb5a875u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5a981;
    { u32 V = 0xd61a20u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x38u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a88eu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x48u;
    e.sw32(esp + 0x78u, 0x1du);
    { e.retslot(esp - 4, 0xb5a89fu); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x20u;
    e.sw8(esp + 0x78u, 0x1eu);
    { e.retslot(esp - 4, 0xb5a8adu); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    e.sw8(esp + 0x80u, 0x1fu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a8c8u); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb5a8d6u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b5a958;
    ebx = ebx;
L_b5a8e0:;
    ecx = esp + 0x48u;
    { e.retslot(esp - 4, 0xb5a8e9u); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5a933;
    ecx = e.sr32(esp + 0x14u);
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb5a8fbu); CallRet r = e.call(0xb57b50u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ShaderStateDefinitions_ReadSampler
    edi = e.sr32(esp + 0x10u);
    edi = (u32)(edi + 0x24u);
    ebx = eax;
    eax = e.r32(edi + 0x8u);
    { u32 A = e.r32(edi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b5a921;
    eax = (u32)(eax + 0x4u);
    { u32 A = eax, B = (u32)(0x6u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_b5a919;
    eax = 0x6u;
L_b5a919:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb5a921u); CallRet r = e.call(0xb34620u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PointerArray_ReserveMinimumSix
L_b5a921:;
    ecx = e.r32(edi + 0x4u);
    edx = e.r32(edi);
    eax = edx + ecx * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5a92f;
    e.w32(eax, ebx);
L_b5a92f:;
    e.w32(edi + 0x4u, (u32)(e.r32(edi + 0x4u) + 0x1u));
L_b5a933:;
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a946u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb5a954u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_b5a8e0; }
L_b5a958:;
    ecx = esp + 0x20u;
    e.sw8(esp + 0x78u, 0x1eu);
    { e.retslot(esp - 4, 0xb5a966u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x48u;
    e.sw8(esp + 0x78u, 0x1du);
    { e.retslot(esp - 4, 0xb5a974u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x34u;
    e.sw32(esp + 0x78u, ebp);
    { e.retslot(esp - 4, 0xb5a981u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_b5a981:;
    { u32 V = 0xd62624u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x4cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a992u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0x20u);
    { e.retslot(esp - 4, 0xb5a9a1u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebx = eax;
    eax = 0u;
    e.sw32(esp + 0x18u, eax);
    e.sw32(esp + 0x1cu, eax);
    eax = ebx;
    edx = eax + 0x1u;
L_b5a9b2:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b5a9b2; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5a9c9u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5a9e3;
    ecx = e.sr32(esp + 0x18u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5a9e0u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b5a9e3:;
    ebx = e.sr32(esp + 0x10u);
    ebx = (u32)(ebx + 0x30u);
    edx = esp + 0x18u;
    { u32 A = ebx, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x78u, 0x21u);
    if (zf) goto L_b5aa1c;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5aa05u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.sr32(esp + 0x18u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b5aa1c;
    eax = e.r32(ebx);
    ecx = e.r32(ebx + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5aa19u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b5aa1c:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x78u, 0x20u);
    if (zf) goto L_b5aa3c;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5aa35u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5aa3cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b5aa3c:;
    ecx = esp + 0x48u;
    e.sw32(esp + 0x78u, ebp);
    { e.retslot(esp - 4, 0xb5aa49u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd62614u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x4cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5aa5au); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0x22u);
    { e.retslot(esp - 4, 0xb5aa69u); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    ecx = esp + 0x48u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw32(esp + 0x78u, ebp);
    { e.retslot(esp - 4, 0xb5aa78u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5aab7;
    { u32 V = 0xd62614u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x4cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5aa8du); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x48u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x18u);
    e.sw32(esp + 0x7cu, 0x23u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb5aaa3u); CallRet r = e.call(0xb59e70u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ShaderConstantList_ReadLua
    edx = e.sr32(esp + 0x10u);
    ecx = esp + 0x48u;
    e.w32(edx + 0x64u, eax);
    e.sw32(esp + 0x78u, ebp);
    { e.retslot(esp - 4, 0xb5aab7u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_b5aab7:;
    { u32 V = 0xd6260cu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x4cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5aac8u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0x24u);
    { e.retslot(esp - 4, 0xb5aad7u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebx = eax;
    eax = 0u;
    e.sw32(esp + 0x18u, eax);
    e.sw32(esp + 0x1cu, eax);
    eax = ebx;
    edx = eax + 0x1u;
L_b5aae8:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b5aae8; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5aaffu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5ab19;
    ecx = e.sr32(esp + 0x18u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5ab16u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b5ab19:;
    ebx = e.sr32(esp + 0x10u);
    ebx = (u32)(ebx + 0x38u);
    edx = esp + 0x18u;
    { u32 A = ebx, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x78u, 0x25u);
    if (zf) goto L_b5ab52;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5ab3bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.sr32(esp + 0x18u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b5ab52;
    eax = e.r32(ebx);
    ecx = e.r32(ebx + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5ab4fu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b5ab52:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x78u, 0x24u);
    if (zf) goto L_b5ab72;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5ab6bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5ab72u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b5ab72:;
    ecx = esp + 0x48u;
    e.sw32(esp + 0x78u, ebp);
    { e.retslot(esp - 4, 0xb5ab7fu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd62600u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x4cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5ab90u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0x26u);
    { e.retslot(esp - 4, 0xb5ab9fu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebx = eax;
    eax = 0u;
    e.sw32(esp + 0x18u, eax);
    e.sw32(esp + 0x1cu, eax);
    eax = ebx;
    edx = eax + 0x1u;
L_b5abb0:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b5abb0; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5abc7u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_b5abe1;
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5abdeu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b5abe1:;
    ebx = e.sr32(esp + 0x10u);
    ebx = (u32)(ebx + 0x40u);
    ecx = esp + 0x18u;
    { u32 A = ebx, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x78u, 0x27u);
    if (zf) goto L_b5ac13;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5abffu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5ac13;
    eax = e.r32(ebx);
    edx = e.r32(ebx + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5ac10u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b5ac13:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x78u, 0x26u);
    if (zf) goto L_b5ac2f;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5ac28u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5ac2fu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b5ac2f:;
    edi = (u32)(edi | 0xffffffffu);
    ecx = esp + 0x48u;
    e.sw32(esp + 0x78u, edi);
    { e.retslot(esp - 4, 0xb5ac3fu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd625f0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x4cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5ac50u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0x28u);
    { e.retslot(esp - 4, 0xb5ac5fu); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    ecx = esp + 0x48u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw32(esp + 0x78u, edi);
    { e.retslot(esp - 4, 0xb5ac6eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5acad;
    { u32 V = 0xd625f0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5ac83u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = e.sr32(esp + 0x14u);
    edx = esp + 0x48u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x7cu, 0x29u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb5ac99u); CallRet r = e.call(0xb59e70u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ShaderConstantList_ReadLua
    ecx = e.sr32(esp + 0x10u);
    e.w32(ecx + 0x68u, eax);
    ecx = esp + 0x48u;
    e.sw32(esp + 0x78u, edi);
    { e.retslot(esp - 4, 0xb5acadu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_b5acad:;
    { u32 V = 0xd625e8u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x4cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5acbeu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0x2au);
    { e.retslot(esp - 4, 0xb5accdu); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    ecx = esp + 0x48u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw32(esp + 0x78u, edi);
    { e.retslot(esp - 4, 0xb5acdcu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5ad14;
    { u32 V = 0xd625e8u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x4cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5acf1u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0x2bu);
    { e.retslot(esp - 4, 0xb5ad00u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = e.sr32(esp + 0x10u);
    e.w32(ecx + 0x6cu, eax);
    ecx = esp + 0x48u;
    e.sw32(esp + 0x78u, edi);
    { e.retslot(esp - 4, 0xb5ad14u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_b5ad14:;
    { u32 V = 0xd625e0u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x60u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5ad25u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x78u, 0x2cu);
    { e.retslot(esp - 4, 0xb5ad34u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebp = 0u;
    edi = eax;
    e.sw32(esp + 0x18u, ebp);
    e.sw32(esp + 0x1cu, ebp);
    edx = eax + 0x1u;
L_b5ad43:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b5ad43; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5ad5au); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x1cu);
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b5ad74;
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5ad71u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b5ad74:;
    edi = e.sr32(esp + 0x10u);
    edi = (u32)(edi + 0x48u);
    ecx = esp + 0x18u;
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x78u, 0x2du);
    if (zf) goto L_b5ada6;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5ad92u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b5ada6;
    eax = e.r32(edi);
    edx = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5ada3u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b5ada6:;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x78u, 0x2cu);
    if (zf) goto L_b5adc2;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebx = (u32)(ebx + 0x1u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5adbbu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5adc2u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b5adc2:;
    ecx = esp + 0x5cu;
    e.sw32(esp + 0x78u, 0xffffffffu);
    { e.retslot(esp - 4, 0xb5add3u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x70u);
    eax = e.sr32(esp + 0x10u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x6cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb5aff0 BSP_MshdVersion_ReadLua: 185 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b5aff0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc0ba0u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x5cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x78u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x14u, ecx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb5b017u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    ebx = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b5b04b;
    e.w32(eax, 0xd62264u);
    e.w32(eax + 0x4u, ebx);
    e.w32(eax + 0x8u, ebx);
    e.w32(eax + 0x50u, ebx);
    e.w32(eax + 0x54u, ebx);
    e.w32(eax + 0x58u, ebx);
    e.w32(eax + 0x5cu, ebx);
    e.w32(eax + 0x60u, ebx);
    e.w32(eax + 0x64u, ebx);
    e.w32(eax + 0x68u, ebx);
    e.w32(eax + 0x6cu, ebx);
    e.w32(eax + 0x70u, ebx);
    edi = eax;
    goto L_b5b04d;
L_b5b04b:;
    edi = 0u;
L_b5b04d:;
    ebp = e.sr32(esp + 0x7cu);
    { u32 V = 0xce8ed0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x48u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5b062u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x74u, ebx);
    { e.retslot(esp - 4, 0xb5b06du); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb5b077u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    esi = edi + 0x4u;
    ecx = esp + 0x14u;
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x74u, 0x1u);
    if (zf) goto L_b5b0af;
    edx = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5b095u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.sr32(esp + 0x14u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b5b0af;
    eax = e.r32(esi);
    ecx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.sr32(esp + 0x1cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5b0acu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b5b0af:;
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x74u, 0x0u);
    if (zf) goto L_b5b0d3;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5b0ccu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb5b0d3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b5b0d3:;
    esi = (u32)(esi | 0xffffffffu);
    ecx = esp + 0x44u;
    e.sw32(esp + 0x74u, esi);
    { e.retslot(esp - 4, 0xb5b0e3u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xd626e0u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x48u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5b0f4u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw32(esp + 0x74u, 0x2u);
    { e.retslot(esp - 4, 0xb5b103u); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    ecx = esp + 0x44u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw32(esp + 0x74u, esi);
    { e.retslot(esp - 4, 0xb5b112u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5b14a;
    { u32 V = 0xd626e0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x5cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5b127u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi + 0xcu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x18u);
    e.sw32(esp + 0x7cu, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5b13du); CallRet r = e.call(0xb55f00u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_MshdCaps_Read
    ecx = esp + 0x58u;
    e.sw32(esp + 0x74u, esi);
    { e.retslot(esp - 4, 0xb5b14au); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_b5b14a:;
    ecx = esp + 0x30u;
    { e.retslot(esp - 4, 0xb5b153u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ebx = 0x4u;
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x74u, ebx);
    { e.retslot(esp - 4, 0xb5b165u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x34u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.sw8(esp + 0x7cu, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5b17bu); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb5b187u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b5b209;
    goto L_b5b190;
L_b5b190:;
    ecx = esp + 0x30u;
    { e.retslot(esp - 4, 0xb5b199u); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5b1e8;
    ecx = e.sr32(esp + 0x10u);
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb5b1abu); CallRet r = e.call(0xb5adf0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_MshdRenderMode_ReadLua
    ebp = eax;
    esi = edi + 0x68u;
    e.w32(ebp + 0x1cu, edi);
    eax = e.r32(esi + 0x8u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b5b1cf;
    eax = (u32)(eax + eax);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_b5b1c7;
    eax = 0x1u;
L_b5b1c7:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb5b1cfu); CallRet r = e.call(0xb56260u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_MshdRenderModePointers_Reserve
L_b5b1cf:;
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(esi);
    eax = ecx + eax * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b5b1dd;
    e.w32(eax, ebp);
L_b5b1dd:;
    e.w32(esi + 0x4u, (u32)(e.r32(esi + 0x4u) + 0x1u));
    ebp = e.sr32(esp + 0x7cu);
    esi = (u32)(esi | 0xffffffffu);
L_b5b1e8:;
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x34u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb5b1f9u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb5b205u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_b5b190; }
L_b5b209:;
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x74u, (u8)ebx);
    { e.retslot(esp - 4, 0xb5b216u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x30u;
    e.sw32(esp + 0x74u, esi);
    { e.retslot(esp - 4, 0xb5b223u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x6cu);
    eax = edi;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x68u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb66000 BSP_LuaObject_IsBoolean: 27 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b66000(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = ecx;
    ecx = e.r32(eax + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b66017;
    eax = (u32)(eax | 0xffffffffu);
    edx = 0u;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edx = (edx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    eax = (eax & 0xFFFFFF00u) | (u8)((u8)edx);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_b66017:;
    { u32 A = ecx, B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b66034;
    ecx = e.r32(eax);
    ecx = e.r32(ecx + 0x4u);
    edx = e.r32(eax + 0x8u);
    { e.retslot(esp - 4, 0xb66029u); CallRet r = e.call(0xa675a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    edx = 0u;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edx = (edx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    eax = (eax & 0xFFFFFF00u) | (u8)((u8)edx);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_b66034:;
    eax = 0x5u;
    edx = 0u;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edx = (edx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    eax = (eax & 0xFFFFFF00u) | (u8)((u8)edx);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb66270 BSP_LuaObject_GetNumber: 10 lenh exe, ret 0x0 -> st0
template <int PC, class E> CallRet l_b66270(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = ecx;
    ecx = e.r32(eax);
    ecx = e.r32(ecx + 0x4u);
    edx = e.r32(eax + 0x8u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb66280u); CallRet r = e.call(0xa67770u, ecx, A, 1, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // lua_tonumber
    e.swf(esp, st32(s0));
    s0 = ld(e.srf(esp));
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, s0, edx};
}

// 0xb66710 BSP_LuaObject_PushCString: 12 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b66710(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi);
    ecx = e.r32(eax + 0x4u);
    edx = 0x1u;
    { e.retslot(esp - 4, 0xb66722u); CallRet r = e.call(0xa672f0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // lua_checkstack
    ecx = e.r32(esi);
    edx = e.sr32(esp + 0x8u);
    ecx = e.r32(ecx + 0x4u);
    { e.retslot(esp - 4, 0xb66730u); CallRet r = e.call(0xa67a50u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb66790 BSP_LuaObject_SetCString: 20 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b66790(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi);
    ecx = e.r32(eax + 0x4u);
    edx = 0x2u;
    { e.retslot(esp - 4, 0xb667a2u); CallRet r = e.call(0xa672f0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // lua_checkstack
    ecx = e.r32(esi);
    edx = e.sr32(esp + 0x8u);
    ecx = e.r32(ecx + 0x4u);
    { e.retslot(esp - 4, 0xb667b0u); CallRet r = e.call(0xa67a50u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    eax = e.r32(esi);
    edx = e.sr32(esp + 0xcu);
    ecx = e.r32(eax + 0x4u);
    { e.retslot(esp - 4, 0xb667beu); CallRet r = e.call(0xa67a50u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(esi);
    edx = e.r32(esi + 0x8u);
    ecx = e.r32(ecx + 0x4u);
    { e.retslot(esp - 4, 0xb667cbu); CallRet r = e.call(0xa67e10u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb66c00 BSP_LuaStateOwner_ConstructBorrowed: 27 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b66c00(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool sf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    edx = 0u;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.w8(esi, (u8)edx);
    e.w32(esi + 0x4u, edx);
    e.w32(esi + 0xcu, edx);
    e.w32(esi + 0x10u, edx);
    ecx = 0x31u;
    eax = esi + 0x28u;
L_b66c18:;
    e.w32(eax, edx);
    eax = (u32)(eax + 0x18u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; ecx = R; (void)R; }
    if (!sf) { e.tick(); goto L_b66c18; }
    ecx = e.sr32(esp + 0x8u);
    e.w32(esi + 0x4c4u, edx);
    e.w8(esi, (u8)edx);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = 0xb69e00u;
    e.w32(esi + 0x4u, ecx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb66c3cu); CallRet r = e.call(0xa67b20u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.r32(esi + 0x4u);
    { u32 V = 0xd62c04u; esp -= 4; e.sw32(esp, V); }
    edx = 0xffffd8eeu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb66c4eu); CallRet r = e.call(0xa67e40u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb66fa0 BSP_LuaObject_CopyConstruct: 29 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b66fa0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = ecx;
    ecx = e.sr32(esp + 0x4u);
    edx = e.r32(ecx);
    e.w32(eax, edx);
    edx = e.r32(ecx + 0x4u);
    e.w32(eax + 0x4u, edx);
    edx = e.r32(ecx + 0x8u);
    e.w32(eax + 0x8u, edx);
    edx = e.r32(ecx + 0xcu);
    e.w32(eax + 0xcu, edx);
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(ecx + 0x10u));
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    edx = e.r32(eax);
    e.w8(eax + 0x10u, (u8)ecx);
    if (zf) goto L_b66ff2;
    ecx = e.r32(edx + 0xcu);
    ecx = (u32)(ecx + e.r32(eax + 0x8u));
    { u32 A = ecx, B = (u32)(e.r32(edx + 0x4c4u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_b66fe1;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx + 0x1u;
    e.w32(edx + 0x4c4u, esi);
    esi = e.sr32(esp); esp += 4;
L_b66fe1:;
    ecx = ecx + ecx * 2;
    ecx = edx + ecx * 8 + 0x14u;
    edx = e.r32(ecx + 0x14u);
    e.w32(ecx + edx * 4, eax);
    e.w32(ecx + 0x14u, (u32)(e.r32(ecx + 0x14u) + 0x1u));
L_b66ff2:;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb67190 BSP_LuaObject_IterateNext: 94 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b67190(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x18u);
    { u32 A = e.r32(edi + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = ecx;
    if (zf) goto L_b671b5;
    eax = e.r32(edi + 0x8u);
    ecx = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb671aeu); CallRet r = e.call(0xb66de0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_LuaStateOwner_ReleaseTrackedObject
    e.w32(edi + 0x4u, 0x0u);
L_b671b5:;
    ecx = e.r32(ebp);
    esi = e.sr32(esp + 0x14u);
    ecx = e.r32(ecx + 0x4u);
    ebx = e.r32(esi + 0x8u);
    { e.retslot(esp - 4, 0xb671c7u); CallRet r = e.call(0xa673d0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // 
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b671d6;
    { u32 A = e.r32(esi + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b671fe;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    goto L_b671ef;
L_b671d6:;
    eax = e.r32(ebp);
    ecx = e.r32(eax + 0x4u);
    edx = ebx;
    { e.retslot(esp - 4, 0xb671e3u); CallRet r = e.call(0xa67570u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    { u32 A = e.r32(esi + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b671fe;
    ecx = e.r32(esi + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
L_b671ef:;
    ecx = e.r32(esi);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb671f7u); CallRet r = e.call(0xb66de0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_LuaStateOwner_ReleaseTrackedObject
    e.w32(esi + 0x4u, 0x0u);
L_b671fe:;
    edx = e.r32(ebp);
    ecx = e.r32(edx + 0x4u);
    edx = e.r32(ebp + 0x8u);
    { e.retslot(esp - 4, 0xb6720cu); CallRet r = e.call(0xa683a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // lua_next
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b672a5;
    eax = e.r32(ebp);
    ecx = e.r32(eax + 0x4u);
    { e.retslot(esp - 4, 0xb6721fu); CallRet r = e.call(0xa673d0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // 
    ecx = e.r32(ebp);
    eax = (u32)(eax - 0x1u);
    edx = ecx;
    e.w32(esi, ecx);
    ebx = 0x2u;
    e.w32(esi + 0x4u, ebx);
    e.w32(esi + 0x8u, eax);
    e.w8(esi + 0x10u, 0x1u);
    ecx = e.r32(edx + 0xcu);
    ecx = (u32)(ecx + eax);
    { u32 A = ecx, B = (u32)(e.r32(edx + 0x4c4u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_b6724e;
    eax = ecx + 0x1u;
    e.w32(edx + 0x4c4u, eax);
L_b6724e:;
    ecx = ecx + ecx * 2;
    eax = edx + ecx * 8 + 0x14u;
    edx = e.r32(eax + 0x14u);
    e.w32(eax + edx * 4, esi);
    esi = 0x1u;
    e.w32(eax + 0x14u, (u32)(e.r32(eax + 0x14u) + esi));
    eax = e.r32(ebp);
    ecx = e.r32(eax + 0x4u);
    { e.retslot(esp - 4, 0xb6726eu); CallRet r = e.call(0xa673d0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // 
    ecx = e.r32(ebp);
    edx = ecx;
    e.w32(edi, ecx);
    e.w32(edi + 0x4u, ebx);
    e.w32(edi + 0x8u, eax);
    e.w8(edi + 0x10u, 0x1u);
    ecx = e.r32(edx + 0xcu);
    ecx = (u32)(ecx + eax);
    { u32 A = ecx, B = (u32)(e.r32(edx + 0x4c4u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_b67295;
    eax = ecx + 0x1u;
    e.w32(edx + 0x4c4u, eax);
L_b67295:;
    ecx = ecx + ecx * 2;
    eax = edx + ecx * 8 + 0x14u;
    edx = e.r32(eax + 0x14u);
    e.w32(eax + edx * 4, edi);
    e.w32(eax + 0x14u, (u32)(e.r32(eax + 0x14u) + esi));
L_b672a5:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb67700 BSP_LuaObject_Destruct: 13 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b67700(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 A = e.r32(esi + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6771e;
    eax = e.r32(esi + 0x8u);
    ecx = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb67717u); CallRet r = e.call(0xb66de0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_LuaStateOwner_ReleaseTrackedObject
    e.w32(esi + 0x4u, 0x0u);
L_b6771e:;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb67720 BSP_LuaObject_GetByIndex: 63 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b67720(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ebx = 0u;
    { u32 A = e.r32(esi + 0x4u), B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x8u, ebx);
    if (!zf) goto L_b677b7;
    eax = e.r32(esi);
    ecx = e.r32(eax + 0x4u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = ebx + 0x1u;
    { e.retslot(esp - 4, 0xb67743u); CallRet r = e.call(0xa672f0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // lua_checkstack
    s0 = (double)(i32)e.sr32(esp + 0x18u);
    ecx = e.r32(esi);
    ecx = e.r32(ecx + 0x4u);
    esp = (u32)(esp - 0x8u);
    e.sw64f(esp, s0);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb67757u); CallRet r = e.call(0xa679d0u, ecx, A, 2, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 8; }   // 
    eax = e.r32(esi);
    edx = e.r32(esi + 0x8u);
    ecx = e.r32(eax + 0x4u);
    { e.retslot(esp - 4, 0xb67764u); CallRet r = e.call(0xa67c20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(esi);
    ecx = e.r32(ecx + 0x4u);
    { e.retslot(esp - 4, 0xb6776eu); CallRet r = e.call(0xa673d0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // 
    edx = e.r32(esi);
    edi = eax;
    eax = e.sr32(esp + 0x14u);
    e.w32(eax + 0x8u, edi);
    e.w32(eax, edx);
    e.w32(eax + 0x4u, 0x2u);
    e.w32(eax + 0xcu, ebx);
    e.w8(eax + 0x10u, 0x1u);
    ecx = e.r32(edx + 0xcu);
    ecx = (u32)(ecx + edi);
    { u32 A = ecx, B = (u32)(e.r32(edx + 0x4c4u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    edi = e.sr32(esp); esp += 4;
    if ((sf!=of)) goto L_b677a0;
    esi = ecx + 0x1u;
    e.w32(edx + 0x4c4u, esi);
L_b677a0:;
    ecx = ecx + ecx * 2;
    ecx = edx + ecx * 8 + 0x14u;
    edx = e.r32(ecx + 0x14u);
    esi = e.sr32(esp); esp += 4;
    e.w32(ecx + edx * 4, eax);
    e.w32(ecx + 0x14u, (u32)(e.r32(ecx + 0x14u) + 0x1u));
    ebx = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
L_b677b7:;
    ecx = e.r32(esi + 0x8u);
    edx = e.r32(esi);
    eax = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + e.sr32(esp + 0x14u));
    esi = e.sr32(esp); esp += 4;
    e.w32(eax + 0xcu, ebx);
    e.w8(eax + 0x10u, (u8)ebx);
    e.w32(eax, edx);
    e.w32(eax + 0x4u, 0x2u);
    e.w32(eax + 0x8u, ecx);
    ebx = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb67800 BSP_LuaObject_GetByName: 70 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b67800(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 A = e.r32(esi + 0x4u), B = (u32)(0x3u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = e.r32(esi);
    ecx = e.r32(eax + 0x4u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x8u, 0x0u);
    edx = 0x1u;
    if (zf) goto L_b6784b;
    { e.retslot(esp - 4, 0xb67822u); CallRet r = e.call(0xa672f0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // lua_checkstack
    edx = e.sr32(esp + 0x14u);
    eax = edx;
    edi = eax + 0x1u;
    goto L_b67830;
L_b67830:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b67830; }
    ecx = e.r32(esi);
    ecx = e.r32(ecx + 0x4u);
    eax = (u32)(eax - edi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb67846u); CallRet r = e.call(0xa67a10u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = e.r32(esi + 0x8u);
    goto L_b6787b;
L_b6784b:;
    { e.retslot(esp - 4, 0xb67850u); CallRet r = e.call(0xa672f0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // lua_checkstack
    edx = e.sr32(esp + 0x14u);
    eax = edx;
    edi = eax + 0x1u;
L_b67860:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b67860; }
    ecx = e.r32(esi);
    ecx = e.r32(ecx + 0x4u);
    eax = (u32)(eax - edi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb67876u); CallRet r = e.call(0xa67a10u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = 0xffffd8eeu;
L_b6787b:;
    eax = e.r32(esi);
    ecx = e.r32(eax + 0x4u);
    { e.retslot(esp - 4, 0xb67885u); CallRet r = e.call(0xa67c20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(esi);
    ecx = e.r32(ecx + 0x4u);
    { e.retslot(esp - 4, 0xb6788fu); CallRet r = e.call(0xa673d0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // 
    edx = e.r32(esi);
    edi = eax;
    eax = e.sr32(esp + 0x10u);
    e.w32(eax, edx);
    e.w32(eax + 0x4u, 0x2u);
    e.w32(eax + 0x8u, edi);
    e.w32(eax + 0xcu, 0x0u);
    e.w8(eax + 0x10u, 0x1u);
    ecx = e.r32(edx + 0xcu);
    ecx = (u32)(ecx + edi);
    { u32 A = ecx, B = (u32)(e.r32(edx + 0x4c4u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_b678c4;
    esi = ecx + 0x1u;
    e.w32(edx + 0x4c4u, esi);
L_b678c4:;
    ecx = ecx + ecx * 2;
    ecx = edx + ecx * 8 + 0x14u;
    edx = e.r32(ecx + 0x14u);
    edi = e.sr32(esp); esp += 4;
    e.w32(ecx + edx * 4, eax);
    e.w32(ecx + 0x14u, (u32)(e.r32(ecx + 0x14u) + 0x1u));
    esi = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb67930 BSP_LuaObject_NewTable: 23 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b67930(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi);
    ecx = e.r32(eax + 0x4u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    edx = 0u;
    e.sw32(esp + 0x8u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6794au); CallRet r = e.call(0xa67d10u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.r32(esi);
    ecx = e.r32(ecx + 0x4u);
    { e.retslot(esp - 4, 0xb67954u); CallRet r = e.call(0xa673d0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // 
    edx = e.r32(esi);
    ecx = eax;
    eax = e.sr32(esp + 0xcu);
    e.w32(eax, edx);
    e.w32(eax + 0x4u, 0x2u);
    e.w32(eax + 0x8u, ecx);
    e.w32(eax + 0xcu, 0x0u);
    e.w8(eax + 0x10u, 0x0u);
    esi = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb67f10 BSP_LuaObject_ReadPackedBgra: 117 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b67f10(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    u16 cw = PC == PC24 ? 0x007F : 0x027F;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x1cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb67f23u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ecx = e.r32(eax);
    ecx = e.r32(ecx + 0x4u);
    edx = e.r32(eax + 0x8u);
    { e.retslot(esp - 4, 0xb67f30u); CallRet r = e.call(0xa67770u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // lua_tonumber
    e.sw16(esp + 0xau, cw);
    eax = (u32)e.sr16(esp + 0xau);
    edi = e.sr32(esp + 0x28u);
    eax = (u32)(eax | 0xc00u);
    { u32 A = e.sr32(esp + 0x14u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xcu, eax);
    cw = e.sr16(esp + 0xcu);
    e.sw32(esp + 0xcu, (u32)fist32rc(s0, cw));
    edx = (edx & 0xFFFFFF00u) | (u8)(e.sr8(esp + 0xcu));
    e.w8(edi + 0x2u, (u8)edx);
    cw = e.sr16(esp + 0xau);
    if (zf) goto L_b67f75;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x1cu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb67f75u); CallRet r = e.call(0xb66de0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_LuaStateOwner_ReleaseTrackedObject
L_b67f75:;
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb67f83u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ecx = e.r32(eax);
    ecx = e.r32(ecx + 0x4u);
    edx = e.r32(eax + 0x8u);
    { e.retslot(esp - 4, 0xb67f90u); CallRet r = e.call(0xa67770u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // lua_tonumber
    e.sw16(esp + 0x28u, cw);
    eax = (u32)e.sr16(esp + 0x28u);
    eax = (u32)(eax | 0xc00u);
    { u32 A = e.sr32(esp + 0x14u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xcu, eax);
    cw = e.sr16(esp + 0xcu);
    e.sw32(esp + 0xcu, (u32)fist32rc(s0, cw));
    edx = (edx & 0xFFFFFF00u) | (u8)(e.sr8(esp + 0xcu));
    e.w8(edi + 0x1u, (u8)edx);
    cw = e.sr16(esp + 0x28u);
    if (zf) goto L_b67fd1;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x1cu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb67fd1u); CallRet r = e.call(0xb66de0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_LuaStateOwner_ReleaseTrackedObject
L_b67fd1:;
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb67fdfu); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ecx = e.r32(eax);
    ecx = e.r32(ecx + 0x4u);
    edx = e.r32(eax + 0x8u);
    { e.retslot(esp - 4, 0xb67fecu); CallRet r = e.call(0xa67770u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // lua_tonumber
    e.sw16(esp + 0x28u, cw);
    eax = (u32)e.sr16(esp + 0x28u);
    eax = (u32)(eax | 0xc00u);
    { u32 A = e.sr32(esp + 0x14u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xcu, eax);
    cw = e.sr16(esp + 0xcu);
    e.sw32(esp + 0xcu, (u32)fist32rc(s0, cw));
    edx = (edx & 0xFFFFFF00u) | (u8)(e.sr8(esp + 0xcu));
    e.w8(edi, (u8)edx);
    cw = e.sr16(esp + 0x28u);
    if (zf) goto L_b6802c;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x1cu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6802cu); CallRet r = e.call(0xb66de0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_LuaStateOwner_ReleaseTrackedObject
L_b6802c:;
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6803au); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ecx = e.r32(eax);
    ecx = e.r32(ecx + 0x4u);
    edx = e.r32(eax + 0x8u);
    { e.retslot(esp - 4, 0xb68047u); CallRet r = e.call(0xa67770u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // lua_tonumber
    e.sw16(esp + 0x28u, cw);
    eax = (u32)e.sr16(esp + 0x28u);
    eax = (u32)(eax | 0xc00u);
    { u32 A = e.sr32(esp + 0x14u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xcu, eax);
    cw = e.sr16(esp + 0xcu);
    e.sw32(esp + 0xcu, (u32)fist32rc(s0, cw));
    edx = (edx & 0xFFFFFF00u) | (u8)(e.sr8(esp + 0xcu));
    e.w8(edi + 0x3u, (u8)edx);
    cw = e.sr16(esp + 0x28u);
    if (zf) goto L_b68088;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x1cu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb68088u); CallRet r = e.call(0xb66de0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_LuaStateOwner_ReleaseTrackedObject
L_b68088:;
    eax = edi;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x1cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb68100 BSP_LuaObject_GetByNativeString_00b68100: 16 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b68100(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = e.sr32(esp + 0xcu);
    eax = e.r32(eax + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp, 0x0u);
    if (!zf) goto L_b68118;
    eax = 0x108ff2cu;
L_b68118:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0xcu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb68124u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb68550 BSP_LuaObject_GetTypeName: 41 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b68550(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = ecx;
    ecx = e.r32(eax + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp, 0x0u);
    if (!zf) goto L_b68579;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0xcu);
    eax = (u32)(eax | 0xffffffffu);
    edx = eax;
    ecx = esi;
    { e.retslot(esp - 4, 0xb68572u); CallRet r = e.call(0xb68460u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaType_ToName
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_b68579:;
    { u32 A = ecx, B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b685a0;
    ecx = e.r32(eax);
    ecx = e.r32(ecx + 0x4u);
    edx = e.r32(eax + 0x8u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6858bu); CallRet r = e.call(0xa675a0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0xcu);
    edx = eax;
    ecx = esi;
    { e.retslot(esp - 4, 0xb68599u); CallRet r = e.call(0xb68460u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaType_ToName
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_b685a0:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0xcu);
    eax = 0x5u;
    edx = eax;
    ecx = esi;
    { e.retslot(esp - 4, 0xb685b3u); CallRet r = e.call(0xb68460u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaType_ToName
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb68d70 BSP_LuaObject_ResolveDotPath: 306 lenh exe, ret 0xc
template <int PC, class E> CallRet l_b68d70(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc15e9u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x4cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebp = 0u;
    e.sw32(esp + 0x10u, ebp);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x70u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb68d9cu); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
    esi = e.sr32(esp + 0x70u);
    edi = 0u;
    ebx = 0u;
    eax = esp + 0x14u;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x64u, ebp);
    e.sw32(esp + 0x10u, 0x1u);
    e.sw32(esp + 0x14u, edi);
    e.sw32(esp + 0x18u, ebx);
    if (zf) goto L_b68dec;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb68dceu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b68de8;
    ecx = e.sr32(esp + 0x14u);
    edx = e.r32(esi + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb68de5u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b68de8:;
    edi = e.sr32(esp + 0x14u);
L_b68dec:;
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = e.sr32(esp + 0x74u);
    e.sw32(esp + 0x64u, 0x1u);
    e.w8(eax, 0x1u);
    if (zf) goto L_b690ec;
L_b68e03:;
    ebp = 0u;
    e.sw32(esp + 0x1cu, ebp);
    e.sw32(esp + 0x20u, ebp);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x64u, 0x2u);
    if (zf) goto L_b69034;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b69034;
    { u32 V = 0xce3a70u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb68e2du); CallRet r = e.call(0xbf9a50u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _strcspn
    edi = eax;
    esp = (u32)(esp + 0x8u);
    { u32 A = edi, B = (u32)(e.sr32(esp + 0x14u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b69030;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf!=of)) goto L_b69030;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb68e54u); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    esi = eax;
    edx = esp + 0x1cu;
    { u32 A = edx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x64u, 0x3u);
    if (zf) goto L_b68e8a;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb68e6fu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x20u);
    if (zf) goto L_b68e8a;
    eax = e.sr32(esp + 0x1cu);
    ecx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb68e87u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b68e8a:;
    ecx = e.sr32(esp + 0x28u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x64u, 0x2u);
    if (zf) goto L_b68eae;
    eax = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb68ea7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb68eaeu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b68eae:;
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    edi = (u32)(edi + 0x1u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x34u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb68ec5u); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    esi = eax;
    eax = esp + 0x14u;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x64u, 0x4u);
    if (zf) goto L_b68efd;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb68ee2u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_b68efd;
    ecx = e.sr32(esp + 0x14u);
    edx = e.r32(esi + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb68efau); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b68efd:;
    ecx = e.sr32(esp + 0x30u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x64u, 0x2u);
    if (zf) goto L_b68f21;
    eax = e.sr32(esp + 0x2cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb68f1au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb68f21u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b68f21:;
    edi = e.sr32(esp + 0x14u);
L_b68f25:;
    { u32 A = e.sr32(esp + 0x1cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b690cb;
    esi = e.sr32(esp + 0x6cu);
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b6909a;
    { u32 A = eax, B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b68f5a;
    ecx = e.r32(esi);
    ecx = e.r32(ecx + 0x4u);
    edx = e.r32(esi + 0x8u);
    { e.retslot(esp - 4, 0xb68f51u); CallRet r = e.call(0xa675a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(0x5u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b6909a;
L_b68f5a:;
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x38u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb68f6bu); CallRet r = e.call(0xb68100u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByNativeString_00b68100
    eax = e.sr32(esp + 0x38u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b69002;
    { u32 A = eax, B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b69002;
    ecx = e.sr32(esp + 0x34u);
    ecx = e.r32(ecx + 0x4u);
    edx = e.sr32(esp + 0x3cu);
    { e.retslot(esp - 4, 0xb68f90u); CallRet r = e.call(0xa675a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b69002;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = ebp;
    if (!zf) goto L_b68f9f;
    eax = 0x108ff2cu;
L_b68f9f:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb68fa5u); CallRet r = e.call(0xbf8417u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    esi = eax;
    esp = (u32)(esp + 0x4u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b68fc9;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b68ffe;
    { u32 V = 0xce43bcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb68fbdu); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b68ffe;
L_b68fc9:;
    ecx = e.sr32(esp + 0x6cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x4cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb68fd8u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb68fe2u); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    { u32 A = e.sr32(esp + 0x4cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b68ffe;
    eax = e.sr32(esp + 0x50u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x50u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x54u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb68ffeu); CallRet r = e.call(0xb66de0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_LuaStateOwner_ReleaseTrackedObject
L_b68ffe:;
    esi = e.sr32(esp + 0x6cu);
L_b69002:;
    edx = esp + 0x34u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6900eu); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    { u32 A = e.sr32(esp + 0x38u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b690a1;
    eax = e.sr32(esp + 0x3cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x40u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6902eu); CallRet r = e.call(0xb66de0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_LuaStateOwner_ReleaseTrackedObject
    goto L_b690a1;
L_b69030:;
    edi = e.sr32(esp + 0x14u);
L_b69034:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb69040u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b6907d;
    eax = e.sr32(esp + 0x1cu);
    ebp = e.sr32(esp + 0x20u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb69054u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b6906e;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb69067u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6906eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6906e:;
    ebx = 0u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x14u, ebx);
    e.tick(); goto L_b68f21;
L_b6907d:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b69091;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6908eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b69091:;
    ebp = e.sr32(esp + 0x20u);
    e.tick(); goto L_b68f25;
L_b6909a:;
    edx = e.sr32(esp + 0x74u);
    e.w8(edx, 0x0u);
L_b690a1:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x64u, 0x1u);
    if (zf) goto L_b690c1;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb690bau); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb690c1u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b690c1:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b68e03; }
    goto L_b690ec;
L_b690cb:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = e.sr32(esp + 0x74u);
    e.w8(eax, 0x0u);
    e.sw8(esp + 0x64u, 0x1u);
    if (zf) goto L_b690ec;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb690e5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb690ecu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b690ec:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x64u, 0x0u);
    if (zf) goto L_b69108;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb69101u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb69108u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b69108:;
    ecx = e.sr32(esp + 0x5cu);
    eax = e.sr32(esp + 0x6cu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x58u);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0xb692c0 BSP_LuaObject_GetPathAsString: 48 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b692c0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc1608u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x18u);
    edx = e.sr32(esp + 0x2cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x30u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x10u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb692f5u); CallRet r = e.call(0xb68d70u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_LuaObject_ResolveDotPath
    { u8 A = e.sr8(esp + 0x30u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    esi = e.sr32(esp + 0x2cu);
    e.sw32(esp + 0x24u, 0x0u);
    if (zf) goto L_b69327;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xcu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb69312u); CallRet r = e.call(0xb69130u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_ToDisplayString_00b69130
    { u32 A = e.sr32(esp + 0xcu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6934f;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    goto L_b69346;
L_b69327:;
    { u32 V = 0xcf8594u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb69333u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 A = e.sr32(esp + 0xcu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6934f;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
L_b69346:;
    ecx = e.sr32(esp + 0x14u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6934fu); CallRet r = e.call(0xb66de0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_LuaStateOwner_ReleaseTrackedObject
L_b6934f:;
    ecx = e.sr32(esp + 0x1cu);
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x24u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb69d40 BSP_LuaStateOwner_RunScriptWithOverrides: 55 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b69d40(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc1688u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0xcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0x28u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x28u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb69d6du); CallRet r = e.call(0xb66ca0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaStateOwner_LoadAndCallChunk
    eax = 0u;
    e.sw32(esp + 0x10u, eax);
    e.sw32(esp + 0x14u, eax);
    e.sw32(esp + 0x18u, eax);
    ecx = e.r32(0x109ceecu);
    e.sw32(esp + 0x24u, eax);
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb69d90u); CallRet r = e.call(0xbdef90u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_VfsManager_AppendLuaScriptOverrides
    esi = e.sr32(esp + 0x10u);
    ecx = e.sr32(esp + 0x14u);
    ebx = esi + ecx * 8;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b69db0;
L_b69da0:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb69da9u); CallRet r = e.call(0xb66ca0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaStateOwner_LoadAndCallChunk
    esi = (u32)(esi + 0x8u);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b69da0; }
L_b69db0:;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    e.sw32(esp + 0x28u, 0xffffffffu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb69dc3u); CallRet r = e.call(0x427110u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeStringVector_Resize
    edx = e.sr32(esp + 0x10u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb69dcdu); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    ecx = e.sr32(esp + 0x20u);
    esp = (u32)(esp + 0x4u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb69e00 BSP_LuaStateOwner_DoFileCallback: 76 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b69e00(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc16ccu; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x4f8u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb69e25u); CallRet r = e.call(0xb66c00u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_ConstructBorrowed
    eax = esp + 0x8u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.sw32(esp + 0x504u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb69e3eu); CallRet r = e.call(0xb679b0u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_OpenCallFrame
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb69e4eu); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    edx = e.r32(eax);
    ecx = e.r32(edx + 0x4u);
    edx = e.r32(eax + 0x8u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x504u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb69e65u); CallRet r = e.call(0xa67810u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb69e6fu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    e.sw8(esp + 0x508u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb69e87u); CallRet r = e.call(0xb69d40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaStateOwner_RunScriptWithOverrides
    eax = e.sr32(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x500u, 0x2u);
    if (zf) goto L_b69ead;
    ecx = e.sr32(esp);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb69ea6u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb69eadu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b69ead:;
    { u32 A = e.sr32(esp + 0x20u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b69ec9;
    ecx = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x24u);
    edx = esp + 0x24u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb69ec9u); CallRet r = e.call(0xb66de0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_LuaStateOwner_ReleaseTrackedObject
L_b69ec9:;
    { u32 A = e.sr32(esp + 0xcu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b69eed;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x14u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb69ee5u); CallRet r = e.call(0xb66de0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_LuaStateOwner_ReleaseTrackedObject
    e.sw32(esp + 0xcu, 0x0u);
L_b69eed:;
    ecx = e.sr32(esp + 0x34u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b69f01;
    { u8 A = e.sr8(esp + 0x30u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b69f01;
    { e.retslot(esp - 4, 0xb69f01u); CallRet r = e.call(0xa68a90u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // lua_close
L_b69f01:;
    ecx = e.sr32(esp + 0x4f8u);
    eax = 0u;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x504u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb69f20 BSP_LuaStateOwner_RegisterDoFile: 12 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b69f20(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ecx = e.r32(esi + 0x4u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    edx = 0xb69e00u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb69f32u); CallRet r = e.call(0xa67b20u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.r32(esi + 0x4u);
    { u32 V = 0xd62c04u; esp -= 4; e.sw32(esp, V); }
    edx = 0xffffd8eeu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb69f44u); CallRet r = e.call(0xa67e40u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb6a020 BSP_LuaStateOwner_Open: 269 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b6a020(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.w8(esi, 0x1u);
    { e.retslot(esp - 4, 0xb6a031u); CallRet r = e.call(0xa6a260u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    edx = 0xb669c0u;
    ecx = eax;
    e.w32(esi + 0x4u, eax);
    { e.retslot(esp - 4, 0xb6a040u); CallRet r = e.call(0xa67390u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // 
    ebx = 0u;
    { u32 A = e.r32(0xd62bbcu), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = 0x1u;
    if (zf) goto L_b6a093;
    ebx = e.sr32(esp + 0x1cu);
    edi = 0xd62bbcu;
L_b6a058:;
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b6a061;
    { u32 A = ebp, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b6a087;
L_b6a061:;
    edx = e.r32(edi);
    ecx = e.r32(esi + 0x4u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6a06du); CallRet r = e.call(0xa67b20u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = e.r32(edi - 0x4u);
    ecx = e.r32(esi + 0x4u);
    { e.retslot(esp - 4, 0xb6a078u); CallRet r = e.call(0xa67a50u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(esi + 0x4u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    edx = 0x1u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6a087u); CallRet r = e.call(0xa68090u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b6a087:;
    edi = (u32)(edi + 0x8u);
    ebp = (u32)(ebp + ebp);
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b6a058; }
    ebx = 0u;
L_b6a093:;
    ecx = e.r32(esi + 0x4u);
    { e.retslot(esp - 4, 0xb6a09bu); CallRet r = e.call(0xa673d0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // 
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x7u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.w32(esi + 0x8u, eax);
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6a0b3u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x14u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x10u);
    if (zf) goto L_b6a0d5;
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd0e714u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a0ceu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
    edx = edi;
    goto L_b6a0da;
L_b6a0d5:;
    edx = 0x108ff2cu;
L_b6a0da:;
    ecx = e.r32(esi + 0x4u);
    { e.retslot(esp - 4, 0xb6a0e2u); CallRet r = e.call(0xa6a190u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b6a0f3;
    ecx = e.r32(esi + 0x4u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    edx = 0u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6a0f3u); CallRet r = e.call(0xa680e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
L_b6a0f3:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6a10a;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebp = (u32)(ebp + 0x1u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a103u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a10au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6a10a:;
    { u8 A = e.r8(0x108ff20u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, ebx);
    e.sw32(esp + 0x14u, ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    if (zf) goto L_b6a14a;
    { u32 V = 0xdu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6a128u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x14u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x10u);
    if (zf) goto L_b6a173;
    ecx = ebp + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf7f38u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a143u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
    edx = edi;
    goto L_b6a178;
L_b6a14a:;
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6a151u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x14u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x10u);
    if (zf) goto L_b6a173;
    edx = ebp + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf7f28u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a16cu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
    edx = edi;
    goto L_b6a178;
L_b6a173:;
    edx = 0x108ff2cu;
L_b6a178:;
    ecx = e.r32(esi + 0x4u);
    { e.retslot(esp - 4, 0xb6a180u); CallRet r = e.call(0xa6a190u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b6a191;
    ecx = e.r32(esi + 0x4u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    edx = 0u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6a191u); CallRet r = e.call(0xa680e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
L_b6a191:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6a1a8;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebp = (u32)(ebp + 0x1u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a1a1u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a1a8u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6a1a8:;
    eax = e.r32(0x108ff28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6a303;
    { u32 V = 0xce4280u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6a1c0u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b6a234;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xbu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6a1e1u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x14u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x10u);
    if (zf) goto L_b6a203;
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62c58u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a1fcu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
    edx = edi;
    goto L_b6a208;
L_b6a203:;
    edx = 0x108ff2cu;
L_b6a208:;
    ecx = e.r32(esi + 0x4u);
    { e.retslot(esp - 4, 0xb6a210u); CallRet r = e.call(0xa6a190u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b6a221;
    ecx = e.r32(esi + 0x4u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    edx = 0u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6a221u); CallRet r = e.call(0xa680e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
L_b6a221:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6a303;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebp = (u32)(ebp + 0x1u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    goto L_b6a2f6;
L_b6a234:;
    eax = e.r32(0x108ff28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6a303;
    { u32 V = 0xce4284u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6a24cu); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b6a292;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6a26du); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x14u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x10u);
    if (zf) { e.tick(); goto L_b6a203; }
    ecx = ebp + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62c48u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a288u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
    edx = edi;
    e.tick(); goto L_b6a208;
L_b6a292:;
    eax = e.r32(0x108ff28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6a303;
    { u32 V = 0xce4288u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6a2a6u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b6a303;
    { u32 V = 0xd62c38u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6a2c0u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    edi = e.sr32(esp + 0x14u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edx = edi;
    if (!zf) goto L_b6a2cf;
    edx = 0x108ff2cu;
L_b6a2cf:;
    ecx = e.r32(esi + 0x4u);
    { e.retslot(esp - 4, 0xb6a2d7u); CallRet r = e.call(0xa6a190u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b6a2e8;
    ecx = e.r32(esi + 0x4u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    edx = 0u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6a2e8u); CallRet r = e.call(0xa680e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
L_b6a2e8:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6a303;
    edx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
L_b6a2f6:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a2fcu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a303u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6a303:;
    ecx = e.r32(esi + 0x4u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edx = 0xb69e00u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6a311u); CallRet r = e.call(0xa67b20u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.r32(esi + 0x4u);
    { u32 V = 0xd62c04u; esp -= 4; e.sw32(esp, V); }
    edx = 0xffffd8eeu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6a323u); CallRet r = e.call(0xa67e40u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { e.retslot(esp - 4, 0xb6a328u); CallRet r = e.call(0x884770u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaFundamentals_GetSingleton
    edi = e.r32(eax + 0x8u);
    { e.retslot(esp - 4, 0xb6a330u); CallRet r = e.call(0x884770u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaFundamentals_GetSingleton
    edx = e.r32(eax + 0x4u);
    ecx = e.r32(esi + 0x4u);
    { u32 V = 0xd0e6f8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6a341u); CallRet r = e.call(0xa6a160u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = e.r32(esi + 0x4u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    edx = 0u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6a34du); CallRet r = e.call(0xa68090u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb6a390 BSP_LuaObject_WriteLuaSourceText: 1832 lenh exe, ret 0x18
template <int PC, class E> CallRet l_b6a390(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc1951u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x1b8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(ebp + 0x14u);
    ebx = 0u;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(ebp + 0x8u);
    e.sw32(esp + 0x20u, ecx);
    if ((zf||sf!=of)) goto L_b6a43c;
L_b6a3c4:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6a3d9u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6a3f7;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd57d9cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a3f4u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b6a3f7:;
    edx = e.r32(edi);
    edx = e.r32(edx + 0x5cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x1d4u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6a40du); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1ccu, 0xffffffffu);
    if (zf) goto L_b6a437;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a430u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a437u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6a437:;
    { u32 A = esi, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; esi = R; (void)R; }
    if (!zf) { e.tick(); goto L_b6a3c4; }
L_b6a43c:;
    { u8 A = e.sr8(ebp + 0x1cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b6a4fe;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x2cu, ebx);
    e.sw32(esp + 0x30u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6a45du); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x28u);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x24u);
    if (zf) goto L_b6a47b;
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf8284u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a478u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b6a47b:;
    ecx = esp + 0x24u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(ebp + 0xcu);
    edx = esp + 0xa8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x1d4u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6a49bu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = e.r32(edi);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x5cu);
    ecx = edi;
    e.sw8(esp + 0x1d4u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6a4afu); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    eax = e.sr32(esp + 0xa8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x1u);
    if (zf) goto L_b6a4dc;
    ecx = e.sr32(esp + 0xa4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a4d5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a4dcu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6a4dc:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1ccu, 0xffffffffu);
    if (zf) goto L_b6a4fe;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a4f7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a4feu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6a4fe:;
    ecx = e.sr32(esp + 0x20u);
    eax = e.r32(ecx + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b6a50e;
    eax = (u32)(eax | 0xffffffffu);
    goto L_b6a529;
L_b6a50e:;
    { u32 A = eax, B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b6a524;
    eax = ecx;
    edx = e.r32(eax);
    ecx = e.r32(edx + 0x4u);
    edx = e.r32(eax + 0x8u);
    { e.retslot(esp - 4, 0xb6a522u); CallRet r = e.call(0xa675a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    goto L_b6a529;
L_b6a524:;
    eax = 0x5u;
L_b6a529:;
    eax = (u32)(eax - 0x1u);
    { u32 A = eax, B = (u32)(0x4u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) goto L_b6bc2e;
    switch (e.r32(eax * 4 + 0xb6bd24u)) { case 0xb6a53cu: goto L_b6a53c; case 0xb6a5acu: goto L_b6a5ac; case 0xb6a652u: goto L_b6a652; case 0xb6a7c2u: goto L_b6a7c2; case 0xb6bc2eu: goto L_b6bc2e; default: return e.trap(0xb6a535u); }
L_b6a53c:;
    eax = e.sr32(esp + 0x20u);
    ecx = e.r32(eax);
    ecx = e.r32(ecx + 0x4u);
    edx = e.r32(eax + 0x8u);
    { e.retslot(esp - 4, 0xb6a54du); CallRet r = e.call(0xa677e0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = 0xce4378u;
    if (!zf) goto L_b6a55b;
    eax = 0xce4370u;
L_b6a55b:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xc4u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6a568u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    edx = e.r32(edi);
    edx = e.r32(edx + 0x5cu);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xc4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x1d4u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6a586u); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    eax = e.sr32(esp + 0xc4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1ccu, 0xffffffffu);
    if (zf) goto L_b6bc86;
    ecx = e.sr32(esp + 0xc0u);
    goto L_b6bc73;
L_b6a5ac:;
    eax = e.sr32(esp + 0x20u);
    ecx = e.r32(eax);
    ecx = e.r32(ecx + 0x4u);
    edx = e.r32(eax + 0x8u);
    { e.retslot(esp - 4, 0xb6a5bdu); CallRet r = e.call(0xa67770u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // lua_tonumber
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6a5d2u); CallRet r = e.call(0x43bdf0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_ConstructFromFloat
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1ccu, 0x4u);
    if (zf) goto L_b6a61b;
    { u32 V = 0xce3a70u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6a5f0u); CallRet r = e.call(0xbf9440u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _strstr
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b6a61b;
    eax = (u32)(eax - e.sr32(esp + 0x14u));
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf!=of)) goto L_b6a61b;
    { u32 V = 0xce43bcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6a60du); CallRet r = e.call(0x584110u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_TrimRightSet
    { u32 V = 0xce3a70u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6a61bu); CallRet r = e.call(0x584110u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_TrimRightSet
L_b6a61b:;
    edx = e.r32(edi);
    edx = e.r32(edx + 0x5cu);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6a62bu); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1ccu, 0xffffffffu);
    if (zf) goto L_b6bc86;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    goto L_b6bc7a;
L_b6a652:;
    { u32 V = 0xce436cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6a660u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = e.sr32(esp + 0x20u);
    ecx = e.r32(eax);
    ecx = e.r32(ecx + 0x4u);
    edx = e.r32(eax + 0x8u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x1d0u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6a67eu); CallRet r = e.call(0xa67810u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6a688u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0xce436cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x13cu;
    e.sw8(esp + 0x1d0u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6a6a1u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    edx = esp + 0x24u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x12cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x7u);
    ecx = eax;
    e.sw8(esp + 0x1d4u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6a6beu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = esp + 0x34u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xe4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1d4u, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6a6dau); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = e.r32(edi);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x5cu);
    ecx = edi;
    e.sw8(esp + 0x1d4u, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6a6eeu); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    eax = e.sr32(esp + 0xe4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x8u);
    if (zf) goto L_b6a71b;
    ecx = e.sr32(esp + 0xe0u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a714u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a71bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6a71b:;
    ecx = e.sr32(esp + 0x12cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, (u8)ebx);
    if (zf) goto L_b6a747;
    eax = e.sr32(esp + 0x128u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a740u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a747u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6a747:;
    ecx = e.sr32(esp + 0x13cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x6u);
    if (zf) goto L_b6a774;
    eax = e.sr32(esp + 0x138u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a76du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a774u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6a774:;
    ecx = e.sr32(esp + 0x28u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x5u);
    if (zf) goto L_b6a79b;
    eax = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a794u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a79bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6a79b:;
    ecx = e.sr32(esp + 0x38u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1ccu, 0xffffffffu);
    if (zf) goto L_b6bc86;
    eax = e.sr32(esp + 0x34u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    goto L_b6bc7a;
L_b6a7c2:;
    { u8 A = e.sr8(ebp + 0x1cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b6a967;
    { u32 V = 0xd19b70u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa8u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6a7ddu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    edx = e.r32(edi);
    edx = e.r32(edx + 0x5cu);
    ebx = 0u;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xa8u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x1d4u, 0xau);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6a7fcu); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    eax = e.sr32(esp + 0xa8u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1ccu, 0xffffffffu);
    if (zf) goto L_b6a82c;
    ecx = e.sr32(esp + 0xa4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a825u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a82cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6a82c:;
    eax = e.sr32(ebp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b6a8d6;
    e.sw32(esp + 0xcu, eax);
    esi = 0xbu;
L_b6a840:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa4u;
    e.sw32(esp + 0xa4u, ebx);
    e.sw32(esp + 0xa8u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6a85eu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0xa0u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6a882;
    ecx = e.sr32(esp + 0x9cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd57d9cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a87fu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b6a882:;
    edx = e.r32(edi);
    edx = e.r32(edx + 0x5cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xa0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x1d4u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6a89bu); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    eax = e.sr32(esp + 0xa0u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1ccu, 0xffffffffu);
    if (zf) goto L_b6a8cb;
    ecx = e.sr32(esp + 0x9cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a8c4u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a8cbu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6a8cb:;
    { u32 A = e.sr32(esp + 0xcu), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; e.sw32(esp + 0xcu, R); (void)R; }
    if (!zf) { e.tick(); goto L_b6a840; }
L_b6a8d6:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x8cu;
    e.sw32(esp + 0x8cu, ebx);
    e.sw32(esp + 0x90u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6a8f4u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x88u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6a918;
    ecx = e.sr32(esp + 0x84u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62c68u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a915u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b6a918:;
    edx = e.r32(edi);
    edx = e.r32(edx + 0x5cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x88u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x1d4u, 0xcu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6a935u); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = e.sr32(esp + 0x88u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1ccu, 0xffffffffu);
    if (zf) goto L_b6a969;
    eax = e.sr32(esp + 0x84u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a95eu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6a965u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    goto L_b6a969;
L_b6a967:;
    ebx = 0u;
L_b6a969:;
    { u8 A = e.sr8(ebp + 0x10u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6b5c5;
    e.sw32(esp + 0x5cu, ebx);
    e.sw32(esp + 0x60u, ebx);
    e.sw32(esp + 0x64u, ebx);
    e.sw32(esp + 0x1ccu, 0xdu);
    e.sw32(esp + 0x38u, ebx);
    e.sw32(esp + 0x3cu, ebx);
    e.sw32(esp + 0x40u, ebx);
    eax = (u32)(eax | 0xffffffffu);
    e.sw32(esp + 0x44u, ebx);
    e.sw32(esp + 0x48u, ebx);
    e.sw32(esp + 0x4cu, eax);
    e.sw8(esp + 0x54u, 0x0u);
    e.sw32(esp + 0xacu, ebx);
    e.sw32(esp + 0xb0u, ebx);
    e.sw32(esp + 0xb4u, eax);
    e.sw8(esp + 0xbcu, 0x0u);
    eax = esp + 0xacu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x28u);
    e.sw8(esp + 0x1d4u, 0x10u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6a9e5u); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    goto L_b6a9f0;
L_b6a9f0:;
    eax = e.sr32(esp + 0x48u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6ab04;
    { u32 A = eax, B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b6aa13;
    edx = e.sr32(esp + 0x44u);
    ecx = e.r32(edx + 0x4u);
    edx = e.sr32(esp + 0x4cu);
    { e.retslot(esp - 4, 0xb6aa11u); CallRet r = e.call(0xa675a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    goto L_b6aa18;
L_b6aa13:;
    eax = 0x5u;
L_b6aa18:;
    { u32 A = eax, B = (u32)(0x3u); u32 R = (u32)(A - B); zf = R == 0; eax = R; (void)R; }
    if (zf) goto L_b6aab8;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; eax = R; (void)R; }
    if (!zf) goto L_b6aae7;
    eax = e.sr32(esp + 0x44u);
    ecx = e.r32(eax + 0x4u);
    edx = e.sr32(esp + 0x4cu);
    esi = 0u;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6aa3du); CallRet r = e.call(0xa67810u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edi = eax;
    e.sw32(esp + 0x24u, esi);
    e.sw32(esp + 0x28u, esi);
    edx = eax + 0x1u;
    ebx = ebx;
L_b6aa50:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b6aa50; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6aa67u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x28u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x24u);
    if (zf) goto L_b6aa81;
    ecx = ebx + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6aa7eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b6aa81:;
    edx = esp + 0x24u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    e.sw8(esp + 0x1d0u, 0x11u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6aa97u); CallRet r = e.call(0x450540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_CheckedNativeStringVector_Append_00450540
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x10u);
    if (zf) goto L_b6aae7;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebx = (u32)(ebx + 0x1u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6aaafu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6aab6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    goto L_b6aae7;
L_b6aab8:;
    eax = e.sr32(esp + 0x44u);
    ecx = e.r32(eax + 0x4u);
    edx = e.sr32(esp + 0x4cu);
    { e.retslot(esp - 4, 0xb6aac8u); CallRet r = e.call(0xa67770u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // lua_tonumber
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    eax = (u32)ftol_sse(s0);
    ecx = esp + 0xcu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    e.sw32(esp + 0x10u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6aae7u); CallRet r = e.call(0x442190u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b6aae7:;
    ecx = e.sr32(esp + 0x20u);
    edx = esp + 0xacu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x48u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6aafdu); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    ebx = 0u;
    e.tick(); goto L_b6a9f0;
L_b6ab04:;
    eax = e.sr32(esp + 0x60u);
    esi = e.sr32(esp + 0x5cu);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    edi = eax;
    if ((cf||zf)) goto L_b6ab28;
    { e.retslot(esp - 4, 0xb6ab17u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x60u);
    esi = e.sr32(esp + 0x5cu);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_b6ab28;
    { e.retslot(esp - 4, 0xb6ab28u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b6ab28:;
    ecx = edi;
    ecx = (u32)(ecx - esi);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); ecx = R; }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = edi;
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6ab39u); CallRet r = e.call(0x623170u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_IntroSortLoop_00623170
    eax = e.sr32(esp + 0x3cu);
    esi = e.sr32(esp + 0x38u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    edi = eax;
    if ((cf||zf)) goto L_b6ab5d;
    { e.retslot(esp - 4, 0xb6ab4cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x3cu);
    esi = e.sr32(esp + 0x38u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_b6ab5d;
    { e.retslot(esp - 4, 0xb6ab5du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b6ab5d:;
    edx = edi;
    edx = (u32)(edx - esi);
    { u32 A = edx; u32 R = (u32)((i32)A >> 3); edx = R; }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = edi;
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6ab6eu); CallRet r = e.call(0xb69f50u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ebx = 0u;
    e.sw32(esp + 0xcu, ebx);
L_b6ab74:;
    ecx = e.sr32(esp + 0x5cu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6b085;
    eax = e.sr32(esp + 0x60u);
    esi = e.sr32(esp + 0xcu);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_b6b085;
    { u8 A = e.sr8(ebp + 0x1cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    if (zf) goto L_b6ae1e;
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6abb4u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6abd2;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd16288u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6abcfu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b6abd2:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0x1d4u, 0x12u);
    e.sw32(esp + 0x20u, ebx);
    e.sw32(esp + 0x24u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6abefu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6ac0d;
    edx = e.sr32(esp + 0x18u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf5980u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6ac0au); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b6ac0d:;
    eax = e.sr32(esp + 0x5cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x13u);
    if (zf) goto L_b6ac2a;
    ecx = e.sr32(esp + 0x60u);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); ecx = R; }
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b6ac33;
L_b6ac2a:;
    { e.retslot(esp - 4, 0xb6ac2fu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x5cu);
L_b6ac33:;
    ecx = e.sr32(esp + 0xcu);
    edx = e.r32(eax + ecx * 4);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x164u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6ac47u); CallRet r = e.call(0x4260b0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_FromInt
    esi = eax;
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xccu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(ebp + 0xcu);
    e.sw8(esp + 0x1d4u, 0x14u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6ac66u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x134u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1d4u, 0x15u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6ac7eu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1d4u, 0x16u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6ac9au); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    esi = eax;
    eax = e.sr32(esp + 0x5cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6acb3;
    ecx = e.sr32(esp + 0x60u);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); ecx = R; }
    { u32 A = e.sr32(esp + 0xcu), B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b6acbc;
L_b6acb3:;
    { e.retslot(esp - 4, 0xb6acb8u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x5cu);
L_b6acbc:;
    ecx = e.sr32(esp + 0xcu);
    edx = e.r32(eax + ecx * 4);
    ecx = e.sr32(esp + 0x20u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x174u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6acd5u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = e.sr32(ebp + 0x14u);
    edx = e.sr32(ebp + 0x10u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(ebp + 0x8u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1e4u, 0x18u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xb6acf3u); CallRet r = e.call(0xb6a390u, ecx, A, 6, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_LuaObject_WriteLuaSourceText
    { u32 A = e.sr32(esp + 0x174u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6ad21;
    edx = e.sr32(esp + 0x178u);
    ecx = e.sr32(esp + 0x170u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x178u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6ad1au); CallRet r = e.call(0xb66de0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_LuaStateOwner_ReleaseTrackedObject
    e.sw32(esp + 0x174u, ebx);
L_b6ad21:;
    ecx = e.sr32(esp + 0x14cu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x16u);
    if (zf) goto L_b6ad4e;
    eax = e.sr32(esp + 0x148u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6ad47u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6ad4eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6ad4e:;
    ecx = e.sr32(esp + 0x134u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x15u);
    if (zf) goto L_b6ad7b;
    eax = e.sr32(esp + 0x130u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6ad74u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6ad7bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6ad7b:;
    ecx = e.sr32(esp + 0xccu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x14u);
    if (zf) goto L_b6ada8;
    eax = e.sr32(esp + 0xc8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6ada1u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6ada8u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6ada8:;
    ecx = e.sr32(esp + 0x164u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x13u);
    if (zf) goto L_b6add5;
    eax = e.sr32(esp + 0x160u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6adceu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6add5u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6add5:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x12u);
    if (zf) goto L_b6adf8;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6adf1u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6adf8u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6adf8:;
    { u32 A = e.sr32(esp + 0x14u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x10u);
    if (zf) goto L_b6b07b;
    ecx = e.sr32(esp + 0x10u);
    edx = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    goto L_b6b06f;
L_b6ae1e:;
    ecx = esp + 0x34u;
    e.sw32(esp + 0x34u, ebx);
    e.sw32(esp + 0x38u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6ae2fu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x30u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6ae4d;
    eax = e.sr32(esp + 0x2cu);
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd16288u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6ae4au); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b6ae4d:;
    eax = e.sr32(esp + 0x5cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x19u);
    if (zf) goto L_b6ae6a;
    ecx = e.sr32(esp + 0x60u);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); ecx = R; }
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b6ae73;
L_b6ae6a:;
    { e.retslot(esp - 4, 0xb6ae6fu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x5cu);
L_b6ae73:;
    ecx = e.sr32(esp + 0xcu);
    edx = e.r32(eax + ecx * 4);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x104u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6ae87u); CallRet r = e.call(0x4260b0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_FromInt
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = 0xcf5980u;
    ecx = esp + 0x144u;
    e.sw8(esp + 0x1d0u, 0x1au);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6aea1u); CallRet r = e.call(0x43c130u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_ConstructPrefixedHeader
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xf4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1d4u, 0x1bu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6aebdu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    esi = eax;
    eax = e.sr32(esp + 0x5cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6aed6;
    ecx = e.sr32(esp + 0x60u);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); ecx = R; }
    { u32 A = e.sr32(esp + 0xcu), B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b6aedf;
L_b6aed6:;
    { e.retslot(esp - 4, 0xb6aedbu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x5cu);
L_b6aedf:;
    ecx = e.sr32(esp + 0xcu);
    edx = e.r32(eax + ecx * 4);
    ecx = e.sr32(esp + 0x20u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x19cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6aef8u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = e.sr32(ebp + 0x14u);
    edx = e.sr32(ebp + 0x10u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(ebp + 0x8u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1e4u, 0x1du);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xb6af19u); CallRet r = e.call(0xb6a390u, ecx, A, 6, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_LuaObject_WriteLuaSourceText
    { u32 A = e.sr32(esp + 0x19cu), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6af47;
    edx = e.sr32(esp + 0x1a0u);
    ecx = e.sr32(esp + 0x198u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1a0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6af40u); CallRet r = e.call(0xb66de0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_LuaStateOwner_ReleaseTrackedObject
    e.sw32(esp + 0x19cu, ebx);
L_b6af47:;
    ecx = e.sr32(esp + 0xf4u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x1bu);
    if (zf) goto L_b6af74;
    eax = e.sr32(esp + 0xf0u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6af6du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6af74u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6af74:;
    ecx = e.sr32(esp + 0x144u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x1au);
    if (zf) goto L_b6afa1;
    eax = e.sr32(esp + 0x140u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6af9au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6afa1u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6afa1:;
    ecx = e.sr32(esp + 0x104u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x19u);
    if (zf) goto L_b6afce;
    eax = e.sr32(esp + 0x100u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6afc7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6afceu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6afce:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x10u);
    if (zf) goto L_b6aff1;
    eax = e.sr32(esp + 0x2cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6afeau); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6aff1u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6aff1:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x94u;
    e.sw32(esp + 0x94u, ebx);
    e.sw32(esp + 0x98u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6b00fu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x90u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6b033;
    ecx = e.sr32(esp + 0x8cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62c64u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b030u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b6b033:;
    ecx = e.sr32(ebp + 0x8u);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x5cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x90u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x1d4u, 0x1eu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6b04eu); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    eax = e.sr32(esp + 0x90u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x10u);
    if (zf) goto L_b6b07b;
    ecx = e.sr32(esp + 0x8cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
L_b6b06f:;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b074u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b07bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6b07b:;
    e.sw32(esp + 0xcu, (u32)(e.sr32(esp + 0xcu) + 0x1u));
    e.tick(); goto L_b6ab74;
L_b6b085:;
    edi = 0u;
    goto L_b6b090;
L_b6b090:;
    esi = e.sr32(esp + 0x38u);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6b4fb;
    eax = e.sr32(esp + 0x3cu);
    eax = (u32)(eax - esi);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_b6b4fb;
    { u8 A = e.sr8(ebp + 0x1cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    if (zf) goto L_b6b2ea;
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6b0ccu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6b0ea;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd584bcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b0e7u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b6b0ea:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = 0u;
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.sw8(esp + 0x1d4u, 0x1fu);
    e.sw32(esp + 0x34u, esi);
    e.sw32(esp + 0x38u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6b109u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebx = e.sr32(esp + 0x30u);
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6b127;
    edx = e.sr32(esp + 0x2cu);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd04cf4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b124u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b6b127:;
    eax = esp + 0x2cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x154u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(ebp + 0xcu);
    e.sw8(esp + 0x1d4u, 0x20u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6b144u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    esi = eax;
    eax = e.sr32(esp + 0x38u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x21u);
    if (zf) goto L_b6b163;
    ecx = e.sr32(esp + 0x3cu);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 3); ecx = R; }
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b6b16c;
L_b6b163:;
    { e.retslot(esp - 4, 0xb6b168u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x38u);
L_b6b16c:;
    eax = eax + edi * 8;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x114u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6b17fu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x15cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1d4u, 0x22u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6b19bu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    esi = eax;
    eax = e.sr32(esp + 0x38u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b6b1b2;
    ecx = e.sr32(esp + 0x3cu);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 3); ecx = R; }
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b6b1bb;
L_b6b1b2:;
    { e.retslot(esp - 4, 0xb6b1b7u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x38u);
L_b6b1bb:;
    ecx = e.sr32(esp + 0x20u);
    eax = eax + edi * 8;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x188u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6b1d0u); CallRet r = e.call(0xb68100u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByNativeString_00b68100
    ecx = e.sr32(ebp + 0x14u);
    edx = e.sr32(ebp + 0x10u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(ebp + 0x8u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1e4u, 0x24u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xb6b1f0u); CallRet r = e.call(0xb6a390u, ecx, A, 6, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_LuaObject_WriteLuaSourceText
    { u32 A = e.sr32(esp + 0x188u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6b223;
    edx = e.sr32(esp + 0x18cu);
    ecx = e.sr32(esp + 0x184u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b218u); CallRet r = e.call(0xb66de0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_LuaStateOwner_ReleaseTrackedObject
    e.sw32(esp + 0x188u, 0x0u);
L_b6b223:;
    ecx = e.sr32(esp + 0x15cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x22u);
    if (zf) goto L_b6b250;
    eax = e.sr32(esp + 0x158u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b249u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b250u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6b250:;
    ecx = e.sr32(esp + 0x114u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x21u);
    if (zf) goto L_b6b27d;
    eax = e.sr32(esp + 0x110u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b276u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b27du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6b27d:;
    ecx = e.sr32(esp + 0x154u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x20u);
    if (zf) goto L_b6b2aa;
    eax = e.sr32(esp + 0x150u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b2a3u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b2aau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6b2aa:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x1fu);
    if (zf) goto L_b6b2cd;
    eax = e.sr32(esp + 0x2cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b2c6u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b2cdu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6b2cd:;
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x10u);
    if (zf) goto L_b6b4f1;
    ecx = e.sr32(esp + 0x10u);
    goto L_b6b4de;
L_b6b2ea:;
    esi = 0u;
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6b2fdu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebx = e.sr32(esp + 0x1cu);
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6b31b;
    edx = e.sr32(esp + 0x18u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd584bcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b318u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b6b31b:;
    eax = e.sr32(esp + 0x38u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x25u);
    if (zf) goto L_b6b338;
    ecx = e.sr32(esp + 0x3cu);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 3); ecx = R; }
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b6b341;
L_b6b338:;
    { e.retslot(esp - 4, 0xb6b33du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x38u);
L_b6b341:;
    eax = eax + edi * 8;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = 0xd04cf4u;
    ecx = esp + 0x16cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6b356u); CallRet r = e.call(0x43c130u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_ConstructPrefixedHeader
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x124u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1d4u, 0x26u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6b372u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    esi = eax;
    eax = e.sr32(esp + 0x38u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b6b389;
    ecx = e.sr32(esp + 0x3cu);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 3); ecx = R; }
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b6b392;
L_b6b389:;
    { e.retslot(esp - 4, 0xb6b38eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x38u);
L_b6b392:;
    ecx = e.sr32(esp + 0x20u);
    eax = eax + edi * 8;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1b0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6b3a7u); CallRet r = e.call(0xb68100u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByNativeString_00b68100
    ecx = e.sr32(ebp + 0x14u);
    edx = e.sr32(ebp + 0x10u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(ebp + 0x8u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1e4u, 0x28u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xb6b3cau); CallRet r = e.call(0xb6a390u, ecx, A, 6, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_LuaObject_WriteLuaSourceText
    { u32 A = e.sr32(esp + 0x1b0u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6b3fd;
    edx = e.sr32(esp + 0x1b4u);
    ecx = e.sr32(esp + 0x1acu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1b4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b3f2u); CallRet r = e.call(0xb66de0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_LuaStateOwner_ReleaseTrackedObject
    esi = 0u;
    e.sw32(esp + 0x1b0u, esi);
    goto L_b6b3ff;
L_b6b3fd:;
    esi = 0u;
L_b6b3ff:;
    ecx = e.sr32(esp + 0x124u);
    { u32 A = ecx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x26u);
    if (zf) goto L_b6b42c;
    eax = e.sr32(esp + 0x120u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b425u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b42cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6b42c:;
    ecx = e.sr32(esp + 0x16cu);
    { u32 A = ecx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x25u);
    if (zf) goto L_b6b459;
    eax = e.sr32(esp + 0x168u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b452u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b459u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6b459:;
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x10u);
    if (zf) goto L_b6b47c;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b475u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b47cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6b47c:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x7cu;
    e.sw32(esp + 0x7cu, esi);
    e.sw32(esp + 0x80u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6b494u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x78u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6b4b2;
    ecx = e.sr32(esp + 0x74u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62c64u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b4afu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b6b4b2:;
    ecx = e.sr32(ebp + 0x8u);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x5cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x78u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x1d4u, 0x29u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6b4cau); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    eax = e.sr32(esp + 0x78u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x10u);
    if (zf) goto L_b6b4f1;
    ecx = e.sr32(esp + 0x74u);
L_b6b4de:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b4eau); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b4f1u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6b4f1:;
    edi = (u32)(edi + 0x1u);
    ebx = 0u;
    e.tick(); goto L_b6b090;
L_b6b4fb:;
    { u32 A = e.sr32(esp + 0xb0u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6b52d;
    eax = e.sr32(esp + 0xb4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0xb8u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b522u); CallRet r = e.call(0xb66de0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_LuaStateOwner_ReleaseTrackedObject
    esi = e.sr32(esp + 0x38u);
    e.sw32(esp + 0xb0u, ebx);
L_b6b52d:;
    { u32 A = e.sr32(esp + 0x48u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6b550;
    edx = e.sr32(esp + 0x4cu);
    ecx = e.sr32(esp + 0x44u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x4cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b548u); CallRet r = e.call(0xb66de0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_LuaStateOwner_ReleaseTrackedObject
    esi = e.sr32(esp + 0x38u);
    e.sw32(esp + 0x48u, ebx);
L_b6b550:;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0xdu);
    if (zf) goto L_b6b594;
    edi = e.sr32(esp + 0x3cu);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6b58b;
L_b6b564:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6b580;
    ecx = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b579u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b580u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6b580:;
    esi = (u32)(esi + 0x8u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b6b564; }
    esi = e.sr32(esp + 0x38u);
L_b6b58b:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6b591u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_b6b594:;
    eax = e.sr32(esp + 0x5cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x38u, ebx);
    e.sw32(esp + 0x3cu, ebx);
    e.sw32(esp + 0x40u, ebx);
    e.sw32(esp + 0x1ccu, 0xffffffffu);
    if (zf) goto L_b6bb14;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6b5bdu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    goto L_b6bb14;
L_b6b5c5:;
    eax = (u32)(eax | 0xffffffffu);
    e.sw32(esp + 0x44u, ebx);
    e.sw32(esp + 0x48u, ebx);
    e.sw32(esp + 0x4cu, eax);
    e.sw8(esp + 0x54u, 0x0u);
    e.sw32(esp + 0x1ccu, 0x2au);
    e.sw32(esp + 0x58u, ebx);
    e.sw32(esp + 0x5cu, ebx);
    e.sw32(esp + 0x60u, eax);
    e.sw8(esp + 0x68u, 0x0u);
    ecx = esp + 0x58u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x24u);
    edx = esp + 0x48u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6b608u); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    goto L_b6b610;
L_b6b610:;
    eax = e.sr32(esp + 0x48u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6bacd;
    e.sw32(esp + 0x10u, ebx);
    e.sw32(esp + 0x14u, ebx);
    { u32 A = eax, B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x2cu);
    if (!zf) goto L_b6b643;
    eax = e.sr32(esp + 0x44u);
    ecx = e.r32(eax + 0x4u);
    edx = e.sr32(esp + 0x4cu);
    { e.retslot(esp - 4, 0xb6b641u); CallRet r = e.call(0xa675a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    goto L_b6b648;
L_b6b643:;
    eax = 0x5u;
L_b6b648:;
    { u32 A = eax, B = (u32)(0x3u); u32 R = (u32)(A - B); zf = R == 0; eax = R; (void)R; }
    if (zf) goto L_b6ba35;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; eax = R; (void)R; }
    if (!zf) goto L_b6b862;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, edi);
    e.sw32(esp + 0x24u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6b671u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6b68f;
    ecx = e.sr32(esp + 0x18u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce436cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b68cu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b6b68f:;
    edx = e.sr32(esp + 0x44u);
    ecx = e.r32(edx + 0x4u);
    edx = e.sr32(esp + 0x4cu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x1d0u, 0x2eu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6b6a8u); CallRet r = e.call(0xa67810u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    esi = eax;
    e.sw32(esp + 0x34u, edi);
    e.sw32(esp + 0x38u, edi);
    edx = eax + 0x1u;
L_b6b6b5:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b6b6b5; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6b6ccu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x38u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b6b6e6;
    eax = e.sr32(esp + 0x34u);
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b6e3u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b6b6e6:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.sw8(esp + 0x1d4u, 0x2fu);
    e.sw32(esp + 0x34u, esi);
    e.sw32(esp + 0x38u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6b705u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebx = e.sr32(esp + 0x30u);
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6b723;
    ecx = e.sr32(esp + 0x2cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce436cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b720u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b6b723:;
    edx = esp + 0x34u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xdcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.sw8(esp + 0x1d4u, 0x30u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6b741u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xd4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1d4u, 0x31u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6b75du); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    esi = eax;
    eax = esp + 0x10u;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x32u);
    if (zf) goto L_b6b798;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6b77du); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6b798;
    ecx = e.sr32(esp + 0x10u);
    edx = e.r32(esi + 0x4u);
    eax = e.sr32(esp + 0x14u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b795u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b6b798:;
    ecx = e.sr32(esp + 0xd4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x31u);
    if (zf) goto L_b6b7c5;
    eax = e.sr32(esp + 0xd0u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b7beu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b7c5u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6b7c5:;
    ecx = e.sr32(esp + 0xdcu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x30u);
    if (zf) goto L_b6b7f2;
    eax = e.sr32(esp + 0xd8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b7ebu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b7f2u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6b7f2:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x2fu);
    if (zf) goto L_b6b815;
    eax = e.sr32(esp + 0x2cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b80eu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b815u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6b815:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x2eu);
    if (zf) goto L_b6b838;
    eax = e.sr32(esp + 0x34u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b831u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b838u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6b838:;
    ecx = e.sr32(esp + 0x1cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x2cu);
    if (zf) goto L_b6b85f;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b858u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b85fu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6b85f:;
    edi = e.sr32(ebp + 0x8u);
L_b6b862:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x2cu, ebx);
    e.sw32(esp + 0x30u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6b879u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x28u);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6b897;
    eax = e.sr32(esp + 0x24u);
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd16288u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b894u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b6b897:;
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = 0xcf5980u;
    ecx = esp + 0x10cu;
    e.sw8(esp + 0x1d0u, 0x33u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6b8b5u); CallRet r = e.call(0x43c130u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_ConstructPrefixedHeader
    edx = esp + 0x24u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xfcu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1d4u, 0x34u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6b8d1u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = e.sr32(ebp + 0x14u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x70u;
    e.sw8(esp + 0x1e4u, 0x35u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xb6b8eeu); CallRet r = e.call(0xb6a390u, ecx, A, 6, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_LuaObject_WriteLuaSourceText
    eax = e.sr32(esp + 0xfcu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x34u);
    if (zf) goto L_b6b91b;
    ecx = e.sr32(esp + 0xf8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b914u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b91bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6b91b:;
    ecx = e.sr32(esp + 0x10cu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x33u);
    if (zf) goto L_b6b948;
    eax = e.sr32(esp + 0x108u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b941u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b948u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6b948:;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x2cu);
    if (zf) goto L_b6b96b;
    eax = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b964u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b96bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6b96b:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x9cu;
    e.sw32(esp + 0x9cu, ebx);
    e.sw32(esp + 0xa0u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6b989u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x98u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6b9ad;
    ecx = e.sr32(esp + 0x94u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd62c64u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b9aau); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b6b9ad:;
    edx = e.r32(edi);
    edx = e.r32(edx + 0x5cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x98u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x1d4u, 0x36u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6b9c7u); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    eax = e.sr32(esp + 0x98u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x2cu);
    if (zf) goto L_b6b9f4;
    ecx = e.sr32(esp + 0x94u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b9edu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6b9f4u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6b9f4:;
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x2bu);
    if (zf) goto L_b6ba1b;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6ba14u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6ba1bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6ba1b:;
    ecx = e.sr32(esp + 0x20u);
    edx = esp + 0x58u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x48u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6ba2eu); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    ebx = 0u;
    e.tick(); goto L_b6b610;
L_b6ba35:;
    ecx = e.sr32(esp + 0x44u);
    ecx = e.r32(ecx + 0x4u);
    edx = e.sr32(esp + 0x4cu);
    { e.retslot(esp - 4, 0xb6ba45u); CallRet r = e.call(0xa67770u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // lua_tonumber
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    eax = (u32)ftol_sse(s0);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xecu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6ba5fu); CallRet r = e.call(0x4260b0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_FromInt
    esi = eax;
    edx = esp + 0x10u;
    { u32 A = edx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x2du);
    if (zf) goto L_b6ba97;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6ba7du); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6ba97;
    eax = e.sr32(esp + 0x10u);
    ecx = e.r32(esi + 0x4u);
    edx = e.sr32(esp + 0x14u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6ba94u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b6ba97:;
    ecx = e.sr32(esp + 0xecu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1ccu, 0x2cu);
    if (zf) { e.tick(); goto L_b6b862; }
    eax = e.sr32(esp + 0xe8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6bac1u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6bac8u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    e.tick(); goto L_b6b862;
L_b6bacd:;
    { u32 A = e.sr32(esp + 0x5cu), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6baf0;
    ecx = e.sr32(esp + 0x60u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x60u);
    edx = esp + 0x60u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6bae8u); CallRet r = e.call(0xb66de0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_LuaStateOwner_ReleaseTrackedObject
    eax = e.sr32(esp + 0x48u);
    e.sw32(esp + 0x5cu, ebx);
L_b6baf0:;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1ccu, 0xffffffffu);
    if (zf) goto L_b6bb14;
    eax = e.sr32(esp + 0x4cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x50u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6bb14u); CallRet r = e.call(0xb66de0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_LuaStateOwner_ReleaseTrackedObject
L_b6bb14:;
    { u8 A = e.sr8(ebp + 0x1cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b6bc86;
    eax = e.sr32(ebp + 0x14u);
    edi = e.sr32(ebp + 0x8u);
    ebx = 0u;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b6bbaf;
    e.sw32(esp + 0xcu, eax);
    esi = ebx + 0x37u;
L_b6bb35:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    e.sw32(esp + 0x74u, ebx);
    e.sw32(esp + 0x78u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6bb4au); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x70u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6bb68;
    edx = e.sr32(esp + 0x6cu);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd57d9cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6bb65u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b6bb68:;
    eax = e.r32(edi);
    edx = e.r32(eax + 0x5cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x70u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x1d4u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6bb7eu); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    eax = e.sr32(esp + 0x70u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1ccu, 0xffffffffu);
    if (zf) goto L_b6bba8;
    ecx = e.sr32(esp + 0x6cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6bba1u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6bba8u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6bba8:;
    { u32 A = e.sr32(esp + 0xcu), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; e.sw32(esp + 0xcu, R); (void)R; }
    if (!zf) { e.tick(); goto L_b6bb35; }
L_b6bbaf:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x84u;
    e.sw32(esp + 0x84u, ebx);
    e.sw32(esp + 0x88u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6bbcdu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x80u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6bbee;
    ecx = e.sr32(esp + 0x7cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce4cd4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6bbebu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b6bbee:;
    edx = e.r32(edi);
    edx = e.r32(edx + 0x5cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x80u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x1d4u, 0x38u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6bc0bu); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = e.sr32(esp + 0x80u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1ccu, 0xffffffffu);
    if (zf) goto L_b6bc86;
    eax = e.sr32(esp + 0x7cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    goto L_b6bc7a;
L_b6bc2e:;
    ecx = e.sr32(esp + 0x20u);
    eax = esp + 0x118u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb6bc3fu); CallRet r = e.call(0xb68550u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_GetTypeName
    edx = e.r32(edi);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x5cu);
    ecx = edi;
    e.sw32(esp + 0x1d4u, 0x39u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6bc56u); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    eax = e.sr32(esp + 0x11cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1ccu, 0xffffffffu);
    if (zf) goto L_b6bc86;
    ecx = e.sr32(esp + 0x118u);
L_b6bc73:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
L_b6bc7a:;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6bc7fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6bc86u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6bc86:;
    { u8 A = e.sr8(ebp + 0x18u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6bd0a;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = 0u;
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6bca7u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b6bcc5;
    ecx = e.sr32(esp + 0x18u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd19b70u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6bcc2u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b6bcc5:;
    ecx = e.sr32(ebp + 0x8u);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x5cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x1d4u, 0x3au);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb6bce0u); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = e.sr32(esp + 0x1cu);
    { u32 A = ecx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1ccu, 0xffffffffu);
    if (zf) goto L_b6bd0a;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6bd03u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6bd0au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b6bd0a:;
    ecx = e.sr32(esp + 0x1c4u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 28u); return CallRet{eax, 0.0, edx};
}

// 0xbd51e0 BSP_LuaObject_ReadVector2XY: 48 lenh exe, ret 0x14
template <int PC, class E> CallRet l_bd51e0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc5918u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x30u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = 0xd045f8u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x28u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x50u;
    e.sw32(esp + 0x48u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbd5217u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    edi = eax;
    { u32 V = 0xceb488u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x50u;
    e.sw8(esp + 0x48u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbd5231u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x40u, 0x2u);
    { e.retslot(esp - 4, 0xbd523du); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x8u, st32(s0));
    ecx = edi;
    { e.retslot(esp - 4, 0xbd5248u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    ecx = esp + 0x10u;
    e.wf(esi, st32(s0));
    e.sw8(esp + 0x40u, 0x1u);
    s0 = ld(e.srf(esp + 0xcu));
    e.wf(esi + 0x4u, st32(s0));
    { e.retslot(esp - 4, 0xbd5267u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x24u;
    e.sw8(esp + 0x40u, 0x0u);
    { e.retslot(esp - 4, 0xbd5275u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x48u;
    e.sw32(esp + 0x40u, 0xffffffffu);
    { e.retslot(esp - 4, 0xbd5286u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x38u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x3cu);
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
}

// 0xbd5790 BSP_LuaReader_LookupChild: 62 lenh exe, ret 0x8
template <int PC, class E> CallRet l_bd5790(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc59a1u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x1cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ebx = 0u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = edx;
    e.sw32(esp + 0x10u, esi);
    e.sw32(esp + 0x30u, ebx);
    e.sw32(esp + 0xcu, ebx);
    { e.retslot(esp - 4, 0xbd57c2u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    eax = e.sr32(esp + 0x38u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x30u, ebx);
    e.sw32(esp + 0xcu, 0x1u);
    if (!zf) goto L_bd57f1;
    eax = e.sr32(esp + 0x3cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbd57e7u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    e.sw32(esp + 0x30u, 0x1u);
    goto L_bd5831;
L_bd57f1:;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_bd5811;
    edx = e.sr32(esp + 0x3cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbd5807u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    e.sw32(esp + 0x30u, 0x2u);
    goto L_bd5831;
L_bd5811:;
    { u32 A = eax, B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_bd5846;
    ecx = (u32)ftol_sse(ld(fbits(e.sr32(esp + 0x3cu))));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbd5829u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    e.sw32(esp + 0x30u, 0x3u);
L_bd5831:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbd5839u); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0x14u;
    e.sw8(esp + 0x30u, (u8)ebx);
    { e.retslot(esp - 4, 0xbd5846u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_bd5846:;
    ecx = e.sr32(esp + 0x28u);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x28u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xbd5f50 BSP_LuaReader_EnumerateKeys: 120 lenh exe, ret 0x4
template <int PC, class E> CallRet l_bd5f50(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc5a68u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x44u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x60u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    ebx = 0u;
    ecx = esp + 0x2cu;
    e.w32(esi + 0x7d0u, ebx);
    { e.retslot(esp - 4, 0xbd5f83u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x18u;
    e.sw32(esp + 0x5cu, ebx);
    { e.retslot(esp - 4, 0xbd5f90u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ebx = 0x1u;
    ecx = esp + 0x40u;
    e.sw8(esp + 0x5cu, (u8)ebx);
    { e.retslot(esp - 4, 0xbd5fa2u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ebp = e.r32(edi + 0xcu);
    edi = (u32)(edi + 0x4u);
    { u32 A = e.r32(edi + 0x4u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw8(esp + 0x5cu, 0x2u);
    if ((cf||zf)) goto L_bd5fb7;
    { e.retslot(esp - 4, 0xbd5fb7u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_bd5fb7:;
    eax = ebp - 0x14u;
    { u32 A = eax, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x14u, ebp);
    if (!(cf||zf)) goto L_bd5fc8;
    { u32 A = eax, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_bd5fcd;
L_bd5fc8:;
    { e.retslot(esp - 4, 0xbd5fcdu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_bd5fcd:;
    ebp = (u32)(ebp + 0xffffffecu);
    { u32 A = ebp, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_bd5fda;
    { e.retslot(esp - 4, 0xbd5fdau); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_bd5fda:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbd5fe4u); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    eax = esp + 0x40u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbd5ff7u); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbd6005u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_bd60bd;
    ecx = ecx;
L_bd6010:;
    ecx = esp + 0x18u;
    { e.retslot(esp - 4, 0xbd6019u); CallRet r = e.call(0xb660a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsString
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x18u;
    if (zf) goto L_bd6037;
    { e.retslot(esp - 4, 0xbd6026u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ecx = e.r32(esi + 0x7d0u);
    edx = 0u;
    e.w32(esi + ecx * 8, edx);
    e.w32(esi + ecx * 8 + 0x4u, eax);
    goto L_bd608e;
L_bd6037:;
    { e.retslot(esp - 4, 0xbd603cu); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x18u;
    if (zf) goto L_bd605a;
    { e.retslot(esp - 4, 0xbd6049u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = e.r32(esi + 0x7d0u);
    edx = ebx;
    e.w32(esi + ecx * 8, edx);
    e.w32(esi + ecx * 8 + 0x4u, eax);
    goto L_bd608e;
L_bd605a:;
    { e.retslot(esp - 4, 0xbd605fu); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bd6094;
    ecx = esp + 0x18u;
    { e.retslot(esp - 4, 0xbd606cu); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x64u, st32(s0));
    eax = e.r32(esi + 0x7d0u);
    s0 = ld(e.srf(esp + 0x64u));
    ecx = 0x2u;
    e.swf(esp + 0x14u, st32(s0));
    e.w32(esi + eax * 8, ecx);
    ecx = e.sr32(esp + 0x14u);
    e.w32(esi + eax * 8 + 0x4u, ecx);
L_bd608e:;
    e.w32(esi + 0x7d0u, (u32)(e.r32(esi + 0x7d0u) + ebx));
L_bd6094:;
    edx = esp + 0x40u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbd60a7u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbd60b5u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_bd6010; }
L_bd60bd:;
    ecx = esp + 0x40u;
    e.sw8(esp + 0x5cu, (u8)ebx);
    { e.retslot(esp - 4, 0xbd60cau); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x18u;
    e.sw8(esp + 0x5cu, 0x0u);
    { e.retslot(esp - 4, 0xbd60d8u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x5cu, 0xffffffffu);
    { e.retslot(esp - 4, 0xbd60e9u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x54u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x50u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xbd63b0 BSP_LuaReader_StoreValue: 319 lenh exe, ret 0x0
template <int PC, class E> CallRet l_bd63b0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0;
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.fs_r32(0u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc5af8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x74u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = edx;
    eax = e.r32(edi);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    esi = ecx;
    if (!zf) goto L_bd642a;
    edi = e.r32(edi + 0x4u);
    { e.retslot(esp - 4, 0xbd63dcu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    esi = eax;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bd63f2;
    edx = eax + 0x1u;
L_bd63e5:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_bd63e5; }
    eax = (u32)(eax - edx);
    goto L_bd63f4;
L_bd63f2:;
    eax = 0u;
L_bd63f4:;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbd63feu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.r32(edi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bd6813;
    ecx = e.r32(edi);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbd6413u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp + 0x74u);
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x80u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_bd642a:;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_bd644d;
    edi = e.r32(edi + 0x4u);
    { e.retslot(esp - 4, 0xbd6437u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    e.w32(edi, eax);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp + 0x74u);
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x80u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_bd644d:;
    { u32 A = eax, B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_bd6470;
    edi = e.r32(edi + 0x4u);
    { e.retslot(esp - 4, 0xbd645au); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.wf(edi, st32(s0));
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp + 0x74u);
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x80u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_bd6470:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = 0x3u;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_bd6499;
    edi = e.r32(edi + 0x4u);
    { e.retslot(esp - 4, 0xbd6482u); CallRet r = e.call(0xb66250u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetBoolean
    ebx = e.sr32(esp); esp += 4;
    e.w8(edi, (u8)eax);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp + 0x74u);
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x80u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_bd6499:;
    { u32 A = eax, B = (u32)(0x4u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_bd64ff;
    { e.retslot(esp - 4, 0xbd64a3u); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esi;
    if (zf) goto L_bd64d0;
    { e.retslot(esp - 4, 0xbd64aeu); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    edi = e.r32(edi + 0x4u);
    ecx = eax;
    { e.retslot(esp - 4, 0xbd64b9u); CallRet r = e.call(e.r32(0x109ced4u), ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ebx = e.sr32(esp); esp += 4;
    e.w32(edi, eax);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp + 0x74u);
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x80u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_bd64d0:;
    { e.retslot(esp - 4, 0xbd64d5u); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bd6812;
    edi = e.r32(edi + 0x4u);
    ecx = esi;
    { e.retslot(esp - 4, 0xbd64e8u); CallRet r = e.call(e.r32(0x109ced8u), ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ebx = e.sr32(esp); esp += 4;
    e.w32(edi, eax);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp + 0x74u);
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x80u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_bd64ff:;
    { u32 A = eax, B = (u32)(0x5u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    if (!zf) goto L_bd65c2;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x4cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbd6514u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ebx = eax;
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x38u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x94u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbd652fu); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ebp = eax;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0x94u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbd6547u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ecx = eax;
    e.sw8(esp + 0x8cu, 0x2u);
    { e.retslot(esp - 4, 0xbd6556u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x10u, st32(s0));
    ecx = ebp;
    { e.retslot(esp - 4, 0xbd6561u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x14u, st32(s0));
    ecx = ebx;
    { e.retslot(esp - 4, 0xbd656cu); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x18u, st32(s0));
    edi = e.r32(edi + 0x4u);
    s0 = ld(e.srf(esp + 0x10u));
    e.wf(edi, st32(s0));
    ecx = esp + 0x20u;
    s0 = ld(e.srf(esp + 0x14u));
    e.sw8(esp + 0x8cu, 0x1u);
    e.wf(edi + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.wf(edi + 0x8u, st32(s0));
    { e.retslot(esp - 4, 0xbd6598u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x34u;
    e.sw8(esp + 0x8cu, 0x0u);
    { e.retslot(esp - 4, 0xbd65a9u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x48u;
    e.sw32(esp + 0x8cu, 0xffffffffu);
    { e.retslot(esp - 4, 0xbd65bdu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    goto L_bd6811;
L_bd65c2:;
    { u32 A = eax, B = (u32)(0x6u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_bd6641;
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x38u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbd65d3u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ebp = eax;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x4cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x94u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbd65eau); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ecx = eax;
    e.sw8(esp + 0x8cu, 0x4u);
    { e.retslot(esp - 4, 0xbd65f9u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x18u, st32(s0));
    ecx = ebp;
    { e.retslot(esp - 4, 0xbd6604u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x14u, st32(s0));
    edi = e.r32(edi + 0x4u);
    s0 = ld(e.srf(esp + 0x18u));
    e.wf(edi, st32(s0));
    ecx = esp + 0x48u;
    s0 = ld(e.srf(esp + 0x14u));
    e.sw8(esp + 0x8cu, (u8)ebx);
    e.wf(edi + 0x4u, st32(s0));
    { e.retslot(esp - 4, 0xbd6628u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x34u;
    e.sw32(esp + 0x8cu, 0xffffffffu);
    { e.retslot(esp - 4, 0xbd663cu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    goto L_bd6811;
L_bd6641:;
    { u32 A = eax, B = (u32)(0x7u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_bd66cf;
    edi = e.r32(edi + 0x4u);
    eax = 0u;
    ebp = edi;
L_bd6651:;
    ebx = eax + 0x1u;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbd6661u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    e.sw32(esp + 0x8cu, 0x5u);
    eax = 0u;
    edi = edi;
L_bd6670:;
    edi = eax + 0x1u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x4cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbd6682u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ecx = eax;
    e.sw8(esp + 0x8cu, 0x6u);
    { e.retslot(esp - 4, 0xbd6691u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.wf(ebp, st32(s0));
    ecx = esp + 0x48u;
    e.sw8(esp + 0x8cu, 0x5u);
    { e.retslot(esp - 4, 0xbd66a5u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = edi;
    ebp = (u32)(ebp + 0x4u);
    { u32 A = eax, B = (u32)(0x4u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_bd6670; }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x8cu, 0xffffffffu);
    { e.retslot(esp - 4, 0xbd66c3u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = ebx;
    { u32 A = eax, B = (u32)(0x4u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_bd6651; }
    goto L_bd6811;
L_bd66cf:;
    { u32 A = eax, B = (u32)(0x8u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_bd67ed;
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x74u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbd66e4u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ebp = eax;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x94u, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbd66feu); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ebx = eax;
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x38u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0x94u, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbd6716u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    e.sw32(esp + 0x18u, eax);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x4cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0x94u, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbd6730u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ecx = eax;
    e.sw8(esp + 0x8cu, 0xau);
    { e.retslot(esp - 4, 0xbd673fu); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x14u, st32(s0));
    ecx = e.sr32(esp + 0x18u);
    { e.retslot(esp - 4, 0xbd674cu); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x18u, st32(s0));
    ecx = ebx;
    { e.retslot(esp - 4, 0xbd6757u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x10u, st32(s0));
    ecx = ebp;
    { e.retslot(esp - 4, 0xbd6762u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    eax = e.r32(edi + 0x4u);
    e.swf(esp + 0x20u, st32(s0));
    ecx = e.sr32(esp + 0x20u);
    s0 = ld(e.srf(esp + 0x18u));
    e.w32(eax, ecx);
    e.swf(esp + 0x24u, st32(s0));
    edx = e.sr32(esp + 0x24u);
    s0 = ld(e.srf(esp + 0x10u));
    e.w32(eax + 0x4u, edx);
    e.swf(esp + 0x28u, st32(s0));
    ecx = e.sr32(esp + 0x28u);
    s0 = ld(e.srf(esp + 0x1cu));
    e.w32(eax + 0x8u, ecx);
    e.swf(esp + 0x2cu, st32(s0));
    edx = e.sr32(esp + 0x2cu);
    ecx = esp + 0x48u;
    e.w32(eax + 0xcu, edx);
    e.sw8(esp + 0x8cu, 0x9u);
    { e.retslot(esp - 4, 0xbd67b5u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x34u;
    e.sw8(esp + 0x8cu, 0x8u);
    { e.retslot(esp - 4, 0xbd67c6u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x5cu;
    e.sw8(esp + 0x8cu, 0x7u);
    { e.retslot(esp - 4, 0xbd67d7u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x70u;
    e.sw32(esp + 0x8cu, 0xffffffffu);
    { e.retslot(esp - 4, 0xbd67ebu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    goto L_bd6811;
L_bd67ed:;
    { u32 A = eax, B = (u32)(0xau); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_bd6811;
    { e.retslot(esp - 4, 0xbd67f7u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbd67fdu); CallRet r = e.call(0xbf8417u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.sw32(esp + 0x20u, eax);
    eax = e.r32(edi + 0x4u);
    x0 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
    esp = (u32)(esp + 0x4u);
    e.w32(eax, x0.u[0]);
L_bd6811:;
    ebp = e.sr32(esp); esp += 4;
L_bd6812:;
    ebx = e.sr32(esp); esp += 4;
L_bd6813:;
    ecx = e.sr32(esp + 0x7cu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x80u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xbd68d0 BSP_LuaReader_ReadFieldOrDefault: 56 lenh exe, ret 0x18
template <int PC, class E> CallRet l_bd68d0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.fs_r32(0u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc5b38u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x1cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx + 0x4u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(esi + 0x8u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_bd68fa;
    { e.retslot(esp - 4, 0xbd68fau); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_bd68fa:;
    eax = edi - 0x14u;
    { u32 A = eax, B = (u32)(e.r32(esi + 0x8u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = esi;
    e.sw32(esp + 0x10u, edi);
    if (!(cf||zf)) goto L_bd690e;
    { u32 A = eax, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_bd6913;
L_bd690e:;
    { e.retslot(esp - 4, 0xbd6913u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_bd6913:;
    esi = edi - 0x14u;
    { u32 A = esi, B = (u32)(e.r32(ebx + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    ebx = e.sr32(esp); esp += 4;
    if (cf) goto L_bd6921;
    { e.retslot(esp - 4, 0xbd6921u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_bd6921:;
    eax = e.sr32(esp + 0x38u);
    ecx = e.sr32(esp + 0x34u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esi;
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbd6936u); CallRet r = e.call(0xbd5790u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaReader_LookupChild
    ecx = esp + 0x10u;
    e.sw32(esp + 0x2cu, 0x0u);
    { e.retslot(esp - 4, 0xbd6947u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    if (zf) goto L_bd695d;
    edx = esp + 0x3cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbd695bu); CallRet r = e.call(0xbd61c0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaReader_StoreDefault
    goto L_bd696a;
L_bd695d:;
    edx = esp + 0x34u;
    ecx = esp + 0x8u;
    { e.retslot(esp - 4, 0xbd696au); CallRet r = e.call(0xbd63b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaReader_StoreValue
L_bd696a:;
    ecx = esp + 0x8u;
    e.sw32(esp + 0x24u, 0xffffffffu);
    { e.retslot(esp - 4, 0xbd697bu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x1cu);
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x28u);
    e.ret_esp(esp + 28u); return CallRet{eax, 0.0, edx};
}

// 0xbd7000 BSP_LuaObject_WriteVector2XY: 92 lenh exe, ret 0x14
template <int PC, class E> CallRet l_bd7000(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc5bf8u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ebx = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    e.sw32(esp + 0x20u, ebx);
    e.sw32(esp + 0x10u, ebx);
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbd7037u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0xcu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bd7055;
    ecx = e.sr32(esp + 0x8u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xceb488u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbd7052u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_bd7055:;
    s0 = ld(e.rf(esi));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xcu;
    e.swf(esp, st32(s0));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    e.sw8(esp + 0x20u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbd706eu); CallRet r = e.call(0xb67400u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetNumberField
    ecx = e.sr32(esp + 0xcu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x18u, (u8)ebx);
    if (zf) goto L_bd7091;
    eax = e.sr32(esp + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbd708au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbd7091u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bd7091:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    e.sw32(esp + 0x10u, ebx);
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbd70a6u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0xcu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bd70c4;
    ecx = e.sr32(esp + 0x8u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd045f8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbd70c1u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_bd70c4:;
    s0 = ld(e.rf(esi + 0x4u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xcu;
    e.swf(esp, st32(s0));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    e.sw8(esp + 0x20u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbd70deu); CallRet r = e.call(0xb67400u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetNumberField
    ecx = e.sr32(esp + 0xcu);
    esi = e.sr32(esp); esp += 4;
    e.sw8(esp + 0x14u, (u8)ebx);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp); esp += 4;
    if (zf) goto L_bd7102;
    eax = e.sr32(esp);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbd70fbu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbd7102u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bd7102:;
    ecx = esp + 0x18u;
    e.sw32(esp + 0x10u, 0xffffffffu);
    { e.retslot(esp - 4, 0xbd7113u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x8u);
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
}

// 0xbdef90 BSP_VfsManager_AppendLuaScriptOverrides: 300 lenh exe, ret 0x8
template <int PC, class E> CallRet l_bdef90(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc6588u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x40u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(ebp + 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x14u, ecx);
    { u32 V = 0xce7898u; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x17u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbdefceu); CallRet r = e.call(0x4bcb80u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ReverseFindAnyByte
    esi = eax;
    esi = (u32)(esi - 0xffffffffu);
    { u32 A = esi; u32 R = (u32)(0u - A); cf = A != 0; esi = R; }
    esi = (u32)(cf ? 0xFFFFFFFFu : 0u);
    esi = (u32)(esi & eax);
    eax = e.r32(ebx + 0x4u);
    edx = 0u;
    { u32 A = eax, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bdf017;
    ecx = e.r32(ebx);
    { u32 A = ecx, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bdf017;
    { u32 A = esi, B = (u32)(edx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_bdeff0;
    esi = 0u;
    goto L_bdeff4;
L_bdeff0:;
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) goto L_bdf017;
L_bdeff4:;
    eax = (u32)(eax + esi);
    { u32 V = 0xce3a70u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbdf001u); CallRet r = e.call(0xbf9a50u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _strcspn
    eax = (u32)(eax + esi);
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(e.r32(ebx)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_bdf011;
    edi = (u32)(edi | 0xffffffffu);
    edx = 0u;
    goto L_bdf01a;
L_bdf011:;
    edi = eax;
    edx = 0u;
    goto L_bdf01a;
L_bdf017:;
    edi = (u32)(edi | 0xffffffffu);
L_bdf01a:;
    e.sw32(esp + 0x18u, edx);
    e.sw32(esp + 0x1cu, edx);
    e.sw32(esp + 0x54u, edx);
    e.sw32(esp + 0x20u, edx);
    e.sw32(esp + 0x24u, edx);
    { u32 A = edi, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x54u, 0x1u);
    if (zf) goto L_bdf0eb;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x38u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbdf04au); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    esi = eax;
    ecx = esp + 0x18u;
    { u32 A = ecx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x54u, 0x2u);
    if (zf) goto L_bdf07e;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbdf063u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bdf07e;
    edx = e.sr32(esp + 0x18u);
    eax = e.r32(esi + 0x4u);
    ecx = e.sr32(esp + 0x1cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbdf07bu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_bdf07e:;
    ecx = e.sr32(esp + 0x34u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x54u, 0x1u);
    if (zf) goto L_bdf0a2;
    eax = e.sr32(esp + 0x30u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbdf09bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbdf0a2u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bdf0a2:;
    eax = e.r32(ebx + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_bdf0ae;
    eax = 0x109cef0u;
L_bdf0ae:;
    esi = eax + edi;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bdf0cd;
    eax = esi;
    edx = eax + 0x1u;
    ebx = ebx;
L_bdf0c0:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_bdf0c0; }
    eax = (u32)(eax - edx);
    goto L_bdf0cf;
L_bdf0cd:;
    eax = 0u;
L_bdf0cf:;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbdf0dbu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bdf11c;
    edx = e.sr32(esp + 0x20u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    goto L_bdf113;
L_bdf0eb:;
    eax = esp + 0x18u;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bdf11c;
    eax = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbdf101u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bdf11c;
    ecx = e.sr32(esp + 0x18u);
    edx = e.r32(ebx + 0x4u);
    eax = e.sr32(esp + 0x1cu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
L_bdf113:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbdf119u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_bdf11c:;
    ecx = e.sr32(esp + 0x10u);
    ebx = e.r32(ecx + 0x48u);
    eax = ecx;
    edx = e.r32(eax + 0x4cu);
    eax = e.r32(eax + 0x48u);
    eax = eax + edx * 8;
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14u, eax);
    if (zf) goto L_bdf2a8;
    ebx = ebx;
L_bdf140:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    e.sw32(esp + 0x30u, edi);
    e.sw32(esp + 0x34u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbdf157u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x2cu);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x28u);
    if (zf) goto L_bdf175;
    ecx = edi + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce7890u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbdf172u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_bdf175:;
    edx = esp + 0x28u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x44u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0x5cu, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbdf18du); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x5cu, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbdf19fu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x5cu, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbdf1b5u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    eax = e.sr32(esp + 0x3cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x54u, 0x7u);
    if (zf) goto L_bdf1d9;
    ecx = e.sr32(esp + 0x38u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbdf1d2u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbdf1d9u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bdf1d9:;
    ecx = e.sr32(esp + 0x44u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x54u, 0x8u);
    if (zf) goto L_bdf1fd;
    eax = e.sr32(esp + 0x40u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbdf1f6u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbdf1fdu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bdf1fd:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x54u, 0x9u);
    if (zf) goto L_bdf219;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbdf212u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbdf219u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bdf219:;
    ecx = e.sr32(esp + 0x10u);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x8u);
    eax = esp + 0x30u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbdf229u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bdf277;
    ecx = e.sr32(ebp + 0xcu);
    eax = esp + 0x30u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbdf23au); CallRet r = e.call(0x4cdc20u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeStringVector_Append
    { u8 A = e.sr8(esp + 0xfu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bdf25c;
    ecx = e.sr32(ebp + 0x8u);
    { e.retslot(esp - 4, 0xbdf249u); CallRet r = e.call(0x419ca0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_NativeString_DataOrEmpty
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd684e8u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbdf254u); CallRet r = e.call(0x4254b0u, ecx, A, 2, RET_EAX, edx); edx = r.edx; }   // 
    esp = (u32)(esp + 0x8u);
    e.sw8(esp + 0xfu, 0x0u);
L_bdf25c:;
    eax = e.sr32(esp + 0x34u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_bdf269;
    eax = 0x109cef0u;
L_bdf269:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd684d4u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbdf274u); CallRet r = e.call(0x4254b0u, ecx, A, 2, RET_EAX, edx); edx = r.edx; }   // 
    esp = (u32)(esp + 0x8u);
L_bdf277:;
    ecx = e.sr32(esp + 0x34u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x54u, 0x1u);
    if (zf) goto L_bdf29b;
    eax = e.sr32(esp + 0x30u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbdf294u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbdf29bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bdf29b:;
    ebx = (u32)(ebx + 0x8u);
    { u32 A = ebx, B = (u32)(e.sr32(esp + 0x14u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_bdf140; }
L_bdf2a8:;
    ecx = e.sr32(esp + 0x24u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x54u, 0x0u);
    if (zf) goto L_bdf2cc;
    eax = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbdf2c5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbdf2ccu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bdf2cc:;
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x54u, 0xffffffffu);
    if (zf) goto L_bdf2f3;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbdf2ecu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbdf2f3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bdf2f3:;
    ecx = e.sr32(esp + 0x4cu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xc43ca0 Dyn_Body_InitFromDescriptor: 154 lenh exe, ret 0x0
template <int PC, class E> CallRet l_c43ca0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    x0 = X{{0u, 0u, 0u, 0u}};
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = 0u;
    e.w32(eax + 0x74u, ebp);
    e.w32(eax + 0x78u, ebp);
    e.w32(eax + 0x7cu, ebp);
    ecx = e.r32(edx + 0x5cu);
    { u8 A = (u8)ecx, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.w32(eax + 0x50u, ecx);
    if (!zf) goto L_c43e4a;
    ecx = e.r32(eax + 0x4u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = (ebx & 0xFFFFFF00u) | (u8)(e.r8(edx));
    e.w8(ecx + 0xb4u, (u8)ebx);
    edi = e.r32(eax + 0x4u);
    edi = (u32)(edi + 0x84u);
    esi = edx + 0x14u;
    ecx = 0xcu;
    for (; ecx; --ecx, esi += 4, edi += 4) e.w32(edi, e.r32(esi));
    ecx = e.r32(eax + 0x4u);
    esi = e.r32(edx + 0x44u);
    e.w32(ecx, esi);
    esi = e.r32(edx + 0x48u);
    e.w32(ecx + 0x4u, esi);
    esi = e.r32(edx + 0x4cu);
    e.w32(ecx + 0x8u, esi);
    ecx = e.r32(eax + 0x4u);
    esi = e.r32(edx + 0x50u);
    e.w32(ecx + 0xcu, esi);
    esi = e.r32(edx + 0x54u);
    e.w32(ecx + 0x10u, esi);
    esi = e.r32(edx + 0x58u);
    e.w32(ecx + 0x14u, esi);
    ecx = (u32)(ecx + 0xcu);
    ecx = e.r32(eax + 0x4u);
    s0 = ld(e.rf(edx + 0x6cu));
    ebx = e.sr32(esp); esp += 4;
    e.wf(ecx + 0x1cu, st32(s0));
    ecx = e.r32(eax + 0x4u);
    s0 = ld(e.rf(edx + 0x68u));
    e.wf(ecx + 0x18u, st32(s0));
    ecx = e.r32(eax + 0x4u);
    e.w32(ecx + 0x40u, x0.u[0]);
    e.w32(ecx + 0x3cu, x0.u[0]);
    e.w32(ecx + 0x38u, x0.u[0]);
    ecx = (u32)(ecx + 0x38u);
    ecx = e.r32(eax + 0x4u);
    e.w32(ecx + 0x4cu, x0.u[0]);
    e.w32(ecx + 0x48u, x0.u[0]);
    e.w32(ecx + 0x44u, x0.u[0]);
    ecx = (u32)(ecx + 0x44u);
    ecx = e.r32(eax + 0x4u);
    e.w32(ecx + 0x28u, x0.u[0]);
    e.w32(ecx + 0x24u, x0.u[0]);
    e.w32(ecx + 0x20u, x0.u[0]);
    ecx = (u32)(ecx + 0x20u);
    ecx = e.r32(eax + 0x4u);
    e.w32(ecx + 0x34u, x0.u[0]);
    e.w32(ecx + 0x30u, x0.u[0]);
    e.w32(ecx + 0x2cu, x0.u[0]);
    s0 = ld(e.rf(edx + 0x60u));
    ecx = (u32)(ecx + 0x2cu);
    ecx = e.r32(eax + 0x4u);
    e.wf(ecx + 0xb8u, st32(s0));
    ecx = e.r32(eax + 0x4u);
    s0 = ld(e.rf(edx + 0x64u));
    e.wf(ecx + 0xbcu, st32(s0));
    ecx = e.r32(eax + 0x4u);
    s0 = ld(e.rf(edx + 0x4u));
    s1 = 1.0;
    s2 = s1;
    s0 = xdiv<PC>(s2, s0);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0xcu, st32(s1));
    s1 = ld(e.srf(esp + 0xcu));
    e.wf(ecx + 0x50u, st32(s1));
    s1 = 0.0;
    x1 = X{{e.r32(edx + 0x10u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0xcu, x1.u[0]);
    if ((cf||zf)) goto L_c43dbe;
    s2 = ld(e.srf(esp + 0xcu));
    s2 = xdiv<PC>(s0, s2);
    goto L_c43dc0;
L_c43dbe:;
    s2 = s1;
L_c43dc0:;
    x1 = X{{e.r32(edx + 0xcu), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0xcu, x1.u[0]);
    if ((cf||zf)) goto L_c43dd8;
    s3 = ld(e.srf(esp + 0xcu));
    s3 = xdiv<PC>(s0, s3);
    goto L_c43dda;
L_c43dd8:;
    s3 = s1;
L_c43dda:;
    x1 = X{{e.r32(edx + 0x8u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0xcu, x1.u[0]);
    if ((cf||zf)) goto L_c43df4;
    s1 = s3;
    s3 = ld(e.srf(esp + 0xcu));
    s0 = xdiv<PC>(s0, s3);
    goto L_c43dfc;
L_c43df4:;
    s0 = s3;
    { double T = s2; s2 = s1; s1 = T; }
    { double T = s2; s2 = s0; s0 = T; }
    { double T = s2; s2 = s1; s1 = T; }
L_c43dfc:;
    ecx = e.r32(eax + 0x4u);
    { double T = s2; s2 = s0; s0 = T; }
    e.wf(ecx + 0x54u, st32(s2));
    ecx = (u32)(ecx + 0x54u);
    e.wf(ecx + 0x4u, st32(s1));
    e.wf(ecx + 0x8u, st32(s0));
    ecx = e.r32(eax + 0x4u);
    e.w32(ecx + 0x68u, x0.u[0]);
    e.w32(ecx + 0x64u, x0.u[0]);
    e.w32(ecx + 0x60u, x0.u[0]);
    ecx = (u32)(ecx + 0x60u);
    ecx = e.r32(eax + 0x4u);
    ecx = (u32)(ecx + 0x6cu);
    e.w32(ecx + 0x8u, x0.u[0]);
    e.w32(ecx + 0x4u, x0.u[0]);
    e.w32(ecx, x0.u[0]);
    ecx = e.r32(eax + 0x4u);
    ecx = (u32)(ecx + 0x78u);
    e.w32(ecx + 0x8u, x0.u[0]);
    e.w32(ecx + 0x4u, x0.u[0]);
    e.w32(ecx, x0.u[0]);
L_c43e4a:;
    esi = edx + 0x14u;
    edi = eax + 0x8u;
    ecx = 0xcu;
    for (; ecx; --ecx, esi += 4, edi += 4) e.w32(edi, e.r32(esi));
    e.w32(eax + 0x54u, 0x14u);
    e.w32(eax + 0x40u, x0.u[0]);
    e.w32(eax + 0x3cu, x0.u[0]);
    e.w32(eax + 0x38u, x0.u[0]);
    e.w32(eax + 0x4cu, x0.u[0]);
    e.w32(eax + 0x48u, x0.u[0]);
    e.w32(eax + 0x44u, x0.u[0]);
    e.w32(eax + 0x58u, ebp);
    e.w32(eax + 0x5cu, ebp);
    e.w16(eax + 0x64u, (u16)ebp);
    e.w32(eax + 0x60u, ebp);
    ecx = e.r32(edx + 0x70u);
    edi = e.sr32(esp); esp += 4;
    e.w32(eax + 0x68u, ecx);
    edx = e.r32(edx + 0x74u);
    esi = e.sr32(esp); esp += 4;
    e.w32(eax + 0x70u, ebp);
    e.w32(eax + 0x6cu, edx);
    ebp = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xc64f93 EH_MissionEntityLock_Get: 2 lenh exe, ret 0x0
template <int PC, class E> CallRet l_c64f93(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0xd8d5ecu;
    { const u32 A[] = {e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.ret_esp(esp + 4u); return e.callx(0xbf6b43u, ecx, A, 4, RET_EAX, edx, eax, ebx, esi, edi); }   // jmp 
}

// 0xca6ef9 EH_MissionEntity_LuaSelfObject: 2 lenh exe, ret 0x0
template <int PC, class E> CallRet l_ca6ef9(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0xdda2c4u;
    { const u32 A[] = {e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.ret_esp(esp + 4u); return e.callx(0xbf6b43u, ecx, A, 4, RET_EAX, edx, eax, ebx, esi, edi); }   // jmp 
}

// 0xca70d0 EH_MissionEntity_OnKilledReleaseLuaSelf: 2 lenh exe, ret 0x0
template <int PC, class E> CallRet l_ca70d0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0xdda4e4u;
    { const u32 A[] = {e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.ret_esp(esp + 4u); return e.callx(0xbf6b43u, ecx, A, 4, RET_EAX, edx, eax, ebx, esi, edi); }   // jmp 
}

// 0xcc59a1 EHHandler_LuaReaderLookupChild_00cc59a1: 2 lenh exe, ret 0x0
template <int PC, class E> CallRet l_cc59a1(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0xdffbdcu;
    { const u32 A[] = {e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.ret_esp(esp + 4u); return e.callx(0xbf6b43u, ecx, A, 4, RET_EAX, edx, eax, ebx, esi, edi); }   // jmp 
}

// 0xcc5af8 EHHandler_LuaReader_StoreValue_00cc5af8: 2 lenh exe, ret 0x0
template <int PC, class E> CallRet l_cc5af8(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0xdffd2cu;
    { const u32 A[] = {e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.ret_esp(esp + 4u); return e.callx(0xbf6b43u, ecx, A, 4, RET_EAX, edx, eax, ebx, esi, edi); }   // jmp 
}

// 0xcc5b38 EHHandler_LuaReader_ReadFieldOrDefault_00cc5b38: 2 lenh exe, ret 0x0
template <int PC, class E> CallRet l_cc5b38(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0xdffddcu;
    { const u32 A[] = {e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.ret_esp(esp + 4u); return e.callx(0xbf6b43u, ecx, A, 4, RET_EAX, edx, eax, ebx, esi, edi); }   // jmp 
}

}  // namespace lua_lift
