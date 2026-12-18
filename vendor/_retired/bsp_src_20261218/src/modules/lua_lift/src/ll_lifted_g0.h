#pragma once
// SINH TU DONG boi tools\fxlift.py - khong sua tay
#include "ll_lift.h"
namespace lua_lift {

// 0x435f40 BSP_LuaGlobalTable_WriteArchiveText_00435F40: 100 lenh exe, ret 0x0
template <int PC, class E> CallRet l_435f40(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.fs_r32(0u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc5ee88u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x48u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    ecx = e.r32(0xf8abe8u);
    { e.retslot(esp - 4, 0x435f66u); CallRet r = e.call(0xa3e540u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_4360c3;
    eax = e.r32(0x109ceccu);
    { u32 A = e.r32(eax + 0x8u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4360c3;
    ecx = e.r32(0xe188a8u);
    edx = esp + 0x38u;
    ecx = (u32)(ecx + 0x1a0cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x435f93u); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xce4124u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw32(esp + 0x5cu, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x435facu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x38u;
    e.sw8(esp + 0x54u, 0x2u);
    { e.retslot(esp - 4, 0x435fbau); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    e.sw32(esp + 0x8u, 0xce4104u);
    e.sw32(esp + 0xcu, 0x0u);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    ecx = esp + 0x10u;
    e.sw8(esp + 0x5cu, 0x3u);
    e.sw32(esp + 0xcu, esp);
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xce4124u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x435feeu); CallRet r = e.call(0xbd8c80u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ArchiveTextWriter_BeginSection
    ecx = esp + 0x24u;
    { e.retslot(esp - 4, 0x435ff7u); CallRet r = e.call(0xb65f70u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_IsBound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_436097;
    ecx = esp + 0x10u;
    { e.retslot(esp - 4, 0x436008u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x38u;
    e.sw8(esp + 0x54u, 0x4u);
    { e.retslot(esp - 4, 0x436016u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    edx = esp + 0x38u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x5cu, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x43602eu); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x43603cu); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_43607b;
L_436040:;
    edx = esp + 0x38u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x436056u); CallRet r = e.call(0x435d30u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_LuaSlot_WriteArchive
    edx = esp + 0x38u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x436069u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x436077u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_436040; }
L_43607b:;
    ecx = esp + 0x38u;
    e.sw8(esp + 0x54u, 0x4u);
    { e.retslot(esp - 4, 0x436089u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x10u;
    e.sw8(esp + 0x54u, 0x3u);
    { e.retslot(esp - 4, 0x436097u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_436097:;
    ecx = esp + 0x8u;
    { e.retslot(esp - 4, 0x4360a0u); CallRet r = e.call(0xbd6cc0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ArchiveTextWriter_EndSection
    ecx = 0xbd53c0u;
    { e.retslot(esp - 4, 0x4360aau); CallRet r = e.call(0x6adb50u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_StorageOperation_RunContinuation
    ecx = esp + 0x24u;
    e.sw32(esp + 0x8u, 0xce3784u);
    e.sw32(esp + 0x54u, 0xffffffffu);
    { e.retslot(esp - 4, 0x4360c3u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_4360c3:;
    ecx = e.sr32(esp + 0x4cu);
    e.fs_w32(0u, ecx);
    edi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x54u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x436c50 BSP_ProfileManager_CopyLuaValueAcrossStates: 397 lenh exe, ret 0xc
template <int PC, class E> CallRet l_436c50(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false, sf = false, pf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xffffffc0u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc5f013u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x128u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(ebp + 0xcu);
    e.sw32(esp + 0x48u, ecx);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { e.retslot(esp - 4, 0x436c82u); CallRet r = e.call(0xb65f80u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetType
    { u32 A = eax, B = (u32)(0x4u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_436cb0;
    ecx = esi;
    { e.retslot(esp - 4, 0x436c93u); CallRet r = e.call(0xb65f80u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetType
    edi = e.sr32(ebp + 0x10u);
    ecx = edi;
    { e.retslot(esp - 4, 0x436c9du); CallRet r = e.call(0xb65f80u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetType
    eax = (u32)(eax + 0xffffffffu);
    { u32 A = eax, B = (u32)(0x4u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) goto L_437206;
    switch (e.r32(eax * 4 + 0x437220u)) { case 0x436ccdu: goto L_436ccd; case 0x436e34u: goto L_436e34; case 0x436e94u: goto L_436e94; case 0x436f94u: goto L_436f94; case 0x437013u: goto L_437013; case 0x437125u: goto L_437125; case 0x437154u: goto L_437154; case 0x4371eeu: goto L_4371ee; case 0x437206u: goto L_437206; default: return e.trap(0x436ca9u); }
L_436cb0:;
    edi = e.sr32(ebp + 0x10u);
    ecx = edi;
    { e.retslot(esp - 4, 0x436cbau); CallRet r = e.call(0xb65f80u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetType
    eax = (u32)(eax + 0xffffffffu);
    { u32 A = eax, B = (u32)(0x4u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) goto L_437206;
    switch (e.r32(eax * 4 + 0x437234u)) { case 0x436ccdu: goto L_436ccd; case 0x436e34u: goto L_436e34; case 0x436e94u: goto L_436e94; case 0x436f94u: goto L_436f94; case 0x437206u: goto L_437206; default: return e.trap(0x436cc6u); }
L_436ccd:;
    ecx = esi;
    { e.retslot(esp - 4, 0x436cd4u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xccu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x436ce1u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ebx = e.sr32(ebp + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw32(esp + 0x140u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x436cf7u); CallRet r = e.call(0xb67580u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_SetNewTable
    ecx = esp + 0xc8u;
    e.sw32(esp + 0x13cu, 0xffffffffu);
    { e.retslot(esp - 4, 0x436d0eu); CallRet r = e.call(0x41dd20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_NativeString_DestroyStorage
    ecx = esi;
    { e.retslot(esp - 4, 0x436d15u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb0u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x436d22u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xdcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw32(esp + 0x144u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x436d3du); CallRet r = e.call(0xb68100u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByNativeString_00b68100
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x3u);
    ecx = esp + 0xacu;
    e.sw8(esp + 0x13cu, (u8)ebx);
    { e.retslot(esp - 4, 0x436d52u); CallRet r = e.call(0x41dd20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_NativeString_DestroyStorage
    ecx = esp + 0x74u;
    { e.retslot(esp - 4, 0x436d5bu); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x98u;
    e.sw8(esp + 0x13cu, 0x4u);
    { e.retslot(esp - 4, 0x436d6fu); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x98u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x78u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x144u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x436d8bu); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    eax = esp + 0x74u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x436d97u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_436de2;
    goto L_436da0;
L_436da0:;
    ecx = esp + 0x98u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x50u);
    edx = esp + 0x78u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xe0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x436dbeu); CallRet r = e.call(0x436c50u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ProfileManager_CopyLuaValueAcrossStates
    ecx = esp + 0x98u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x78u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x436dd2u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    eax = esp + 0x74u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x436ddeu); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_436da0; }
L_436de2:;
    ecx = esp + 0x98u;
    e.sw8(esp + 0x13cu, 0x4u);
    { e.retslot(esp - 4, 0x436df6u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x74u;
    e.sw8(esp + 0x13cu, (u8)ebx);
    { e.retslot(esp - 4, 0x436e06u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xd8u;
    e.sw32(esp + 0x13cu, 0xffffffffu);
    { e.retslot(esp - 4, 0x436e1du); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x134u);
    e.fs_w32(0u, ecx);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
L_436e34:;
    ecx = esi;
    { e.retslot(esp - 4, 0x436e3bu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xd4u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x436e48u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    esi = eax;
    ecx = edi;
    e.sw32(esp + 0x13cu, 0x6u);
    { e.retslot(esp - 4, 0x436e5cu); CallRet r = e.call(0xb66250u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetBoolean
    ecx = e.sr32(ebp + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x436e66u); CallRet r = e.call(0xb673a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetBoolean
    ecx = esp + 0xd0u;
    e.sw32(esp + 0x13cu, 0xffffffffu);
    { e.retslot(esp - 4, 0x436e7du); CallRet r = e.call(0x41dd20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_NativeString_DestroyStorage
    ecx = e.sr32(esp + 0x134u);
    e.fs_w32(0u, ecx);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
L_436e94:;
    ecx = edi;
    { e.retslot(esp - 4, 0x436e9bu); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    esp = (u32)(esp - 0x8u);
    e.sw64f(esp, s0);
    s0 = std::floor(e.sr64f(esp));
    e.swf(esp + 0x50u, st32(s0));
    esp = (u32)(esp + 0x8u);
    s0 = ld(e.srf(esp + 0x48u));
    ecx = esi;
    e.swf(esp + 0x48u, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x48u)));
    s1 = 0.0;
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (!pf) goto L_436f36;
    { e.retslot(esp - 4, 0x436edau); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x94u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x436ee7u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    esi = eax;
    ecx = edi;
    e.sw32(esp + 0x13cu, 0x7u);
    { e.retslot(esp - 4, 0x436efbu); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(ebp + 0x8u);
    e.swf(esp, st32(s0));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x436f08u); CallRet r = e.call(0xb67400u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetNumberField
    ecx = esp + 0x90u;
    e.sw32(esp + 0x13cu, 0xffffffffu);
    { e.retslot(esp - 4, 0x436f1fu); CallRet r = e.call(0x41dd20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_NativeString_DestroyStorage
    ecx = e.sr32(esp + 0x134u);
    e.fs_w32(0u, ecx);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
L_436f36:;
    { e.retslot(esp - 4, 0x436f3bu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x8cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x436f48u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    esi = eax;
    ecx = edi;
    e.sw32(esp + 0x13cu, 0x8u);
    { e.retslot(esp - 4, 0x436f5cu); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = e.sr32(ebp + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x436f66u); CallRet r = e.call(0xb67460u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetNativeStringInteger
    ecx = esp + 0x88u;
    e.sw32(esp + 0x13cu, 0xffffffffu);
    { e.retslot(esp - 4, 0x436f7du); CallRet r = e.call(0x41dd20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_NativeString_DestroyStorage
    ecx = e.sr32(esp + 0x134u);
    e.fs_w32(0u, ecx);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
L_436f94:;
    ecx = edi;
    { e.retslot(esp - 4, 0x436f9bu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x436fa5u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ebx = 0x9u;
    ecx = esi;
    e.sw32(esp + 0x13cu, ebx);
    { e.retslot(esp - 4, 0x436fb8u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x436fc2u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esp + 0x58u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(ebp + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x144u, 0xau);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x436fd8u); CallRet r = e.call(0xb674c0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetStringField
    ecx = esp + 0x50u;
    e.sw8(esp + 0x13cu, (u8)ebx);
    { e.retslot(esp - 4, 0x436fe8u); CallRet r = e.call(0x41dd20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_NativeString_DestroyStorage
    ecx = esp + 0x58u;
    e.sw32(esp + 0x13cu, 0xffffffffu);
    { e.retslot(esp - 4, 0x436ffcu); CallRet r = e.call(0x41dd20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_NativeString_DestroyStorage
    ecx = e.sr32(esp + 0x134u);
    e.fs_w32(0u, ecx);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
L_437013:;
    ecx = esi;
    { e.retslot(esp - 4, 0x43701au); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ebx = e.sr32(ebp + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x437025u); CallRet r = e.call(0xb66670u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_SetNewTableAtIndex
    ecx = esi;
    { e.retslot(esp - 4, 0x43702cu); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xf0u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x43703cu); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ecx = esp + 0x60u;
    e.sw32(esp + 0x13cu, 0xbu);
    { e.retslot(esp - 4, 0x437050u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0xcu);
    ecx = esp + 0xb4u;
    e.sw8(esp + 0x13cu, (u8)ebx);
    { e.retslot(esp - 4, 0x437065u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    eax = esp + 0xb4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x144u, 0xdu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x437081u); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    edx = esp + 0x60u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x43708du); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_4370d3;
L_437091:;
    eax = esp + 0xb4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x54u);
    edx = esp + 0xf4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4370afu); CallRet r = e.call(0x436c50u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ProfileManager_CopyLuaValueAcrossStates
    eax = esp + 0xb4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4370c3u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    edx = esp + 0x60u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4370cfu); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_437091; }
L_4370d3:;
    ecx = esp + 0xb4u;
    e.sw8(esp + 0x13cu, (u8)ebx);
    { e.retslot(esp - 4, 0x4370e6u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x60u;
    e.sw8(esp + 0x13cu, 0xbu);
    { e.retslot(esp - 4, 0x4370f7u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xecu;
    e.sw32(esp + 0x13cu, 0xffffffffu);
    { e.retslot(esp - 4, 0x43710eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x134u);
    e.fs_w32(0u, ecx);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
L_437125:;
    ecx = edi;
    { e.retslot(esp - 4, 0x43712cu); CallRet r = e.call(0xb66250u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetBoolean
    ecx = esi;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x437134u); CallRet r = e.call(0xb66290u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = e.sr32(ebp + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x43713du); CallRet r = e.call(0xb66530u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetBooleanAtIndex
    ecx = e.sr32(esp + 0x134u);
    e.fs_w32(0u, ecx);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
L_437154:;
    ecx = edi;
    { e.retslot(esp - 4, 0x43715bu); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x48u, st32(s0));
    s0 = ld(e.srf(esp + 0x48u));
    esp = (u32)(esp - 0x8u);
    e.sw64f(esp + 0x58u, s0);
    e.sw64f(esp, s0);
    s0 = std::floor(e.sr64f(esp));
    e.swf(esp + 0x50u, st32(s0));
    esp = (u32)(esp + 0x8u);
    s0 = ld(e.srf(esp + 0x48u));
    ecx = edi;
    s0 = xsub<PC>(e.sr64f(esp + 0x50u), s0);
    s1 = 0.0;
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (!pf) goto L_4371c1;
    { e.retslot(esp - 4, 0x437196u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4371a1u); CallRet r = e.call(0xb66290u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = e.sr32(ebp + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4371aau); CallRet r = e.call(0xb66580u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetNumericElement
    ecx = e.sr32(esp + 0x134u);
    e.fs_w32(0u, ecx);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
L_4371c1:;
    { e.retslot(esp - 4, 0x4371c6u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4371ceu); CallRet r = e.call(0xb66290u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = e.sr32(ebp + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4371d7u); CallRet r = e.call(0xb665d0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetIntegerAtIndex
    ecx = e.sr32(esp + 0x134u);
    e.fs_w32(0u, ecx);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
L_4371ee:;
    ecx = edi;
    { e.retslot(esp - 4, 0x4371f5u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4371fdu); CallRet r = e.call(0xb66290u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = e.sr32(ebp + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x437206u); CallRet r = e.call(0xb66740u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_SetStringAtIndex
L_437206:;
    ecx = e.sr32(esp + 0x134u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0x43c530 BSP_LuaTable_DumpSourceText: 507 lenh exe, ret 0x8
template <int PC, class E> CallRet l_43c530(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc5f4dbu; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x98u);
    eax = e.r32(0x109ceccu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    e.sw32(esp + 0x38u, edx);
    e.sw32(esp + 0x3cu, ecx);
    e.sw32(esp + 0x24u, eax);
    e.sw32(esp + 0x1cu, edi);
    e.sw32(esp + 0x20u, edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw32(esp + 0xb4u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x43c582u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebx = e.sr32(esp + 0x1cu);
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    esi = e.sr32(esp + 0x20u);
    if ((cf||zf)) goto L_43c59a;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43c597u); CallRet r = e.call(0xbf79f0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memset
    esp = (u32)(esp + 0xcu);
L_43c59a:;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_43c5aa;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43c5a7u); CallRet r = e.call(0xbf79f0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memset
    esp = (u32)(esp + 0xcu);
L_43c5aa:;
    { u32 A = e.sr32(ebp + 0x8u), B = (u32)(edi); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    ecx = esp + 0xcu;
    if ((sf==of)) goto L_43c65b;
    { u32 V = 0xce43a0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x43c5c1u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esp + 0xcu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw8(esp + 0xb4u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x43c5dcu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = e.sr32(esp + 0x24u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0xb0u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x43c5eeu); CallRet r = e.call(0xbd49b0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SaveStorage_AppendArchiveBytes
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0x1u);
    if (zf) goto L_43c615;
    ecx = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43c60eu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43c615u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_43c615:;
    ecx = e.sr32(esp + 0x10u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0x0u);
    if (zf) goto L_43c63c;
    eax = e.sr32(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43c635u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43c63cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_43c63c:;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xacu, 0xffffffffu);
    if (zf) goto L_43cc03;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebx = (u32)(ebx + 0x1u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    goto L_43cbf7;
L_43c65b:;
    { u32 V = 0xce439cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x43c665u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = esp + 0xcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw8(esp + 0xb4u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x43c680u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = e.sr32(esp + 0x24u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0xb0u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x43c692u); CallRet r = e.call(0xbd49b0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SaveStorage_AppendArchiveBytes
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0x3u);
    if (zf) goto L_43c6b9;
    ecx = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43c6b2u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43c6b9u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_43c6b9:;
    ecx = e.sr32(esp + 0x10u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0x0u);
    if (zf) goto L_43c6e0;
    eax = e.sr32(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43c6d9u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43c6e0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_43c6e0:;
    ecx = esp + 0x8cu;
    { e.retslot(esp - 4, 0x43c6ecu); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x78u;
    e.sw8(esp + 0xacu, 0x5u);
    { e.retslot(esp - 4, 0x43c6fdu); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    esi = e.sr32(esp + 0x3cu);
    edx = esp + 0x78u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x90u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0xb4u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x43c71du); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    ecx = esp + 0x8cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x43c72cu); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_43caec;
L_43c734:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    e.sw32(esp + 0x30u, edi);
    e.sw32(esp + 0x34u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x43c749u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x2cu);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_43c767;
    edx = e.sr32(esp + 0x28u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce4398u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43c764u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_43c767:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw8(esp + 0xb4u, 0x7u);
    e.sw32(esp + 0x1cu, edi);
    e.sw32(esp + 0x20u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x43c784u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebx = e.sr32(esp + 0x18u);
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_43c7a2;
    eax = e.sr32(esp + 0x14u);
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce4394u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43c79fu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_43c7a2:;
    edx = esp + 0x8cu;
    ecx = esp + 0x70u;
    e.sw8(esp + 0xacu, 0x8u);
    { e.retslot(esp - 4, 0x43c7bau); CallRet r = e.call(0x43c1c0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaValue_FormatSourceText
    esi = eax;
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x5cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw8(esp + 0xb4u, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x43c7d7u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0xb4u, 0xau);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x43c7ecu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = esp + 0x28u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0xb4u, 0xbu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x43c805u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    esi = e.sr32(esp + 0x24u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0xb0u, 0xcu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x43c819u); CallRet r = e.call(0xbd49b0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SaveStorage_AppendArchiveBytes
    eax = e.sr32(esp + 0x4cu);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0xbu);
    if (zf) goto L_43c840;
    ecx = e.sr32(esp + 0x48u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43c839u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43c840u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_43c840:;
    ecx = e.sr32(esp + 0x64u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0xau);
    if (zf) goto L_43c867;
    eax = e.sr32(esp + 0x60u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43c860u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43c867u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_43c867:;
    ecx = e.sr32(esp + 0x5cu);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0x9u);
    if (zf) goto L_43c88e;
    eax = e.sr32(esp + 0x58u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43c887u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43c88eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_43c88e:;
    ecx = e.sr32(esp + 0x74u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0x8u);
    if (zf) goto L_43c8b5;
    eax = e.sr32(esp + 0x70u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43c8aeu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43c8b5u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_43c8b5:;
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0x7u);
    if (zf) goto L_43c8d8;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43c8d1u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43c8d8u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_43c8d8:;
    ecx = e.sr32(esp + 0x2cu);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0x6u);
    if (zf) goto L_43c8ff;
    eax = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43c8f8u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43c8ffu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_43c8ff:;
    ecx = esp + 0x78u;
    { e.retslot(esp - 4, 0x43c908u); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    if (zf) goto L_43c9a1;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    e.sw32(esp + 0x38u, edi);
    e.sw32(esp + 0x3cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x43c925u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x34u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_43c943;
    edx = e.sr32(esp + 0x30u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce4390u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43c940u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_43c943:;
    eax = esp + 0x30u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0xb0u, 0xdu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x43c957u); CallRet r = e.call(0xbd49b0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SaveStorage_AppendArchiveBytes
    eax = e.sr32(esp + 0x34u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0x6u);
    if (zf) goto L_43c97e;
    ecx = e.sr32(esp + 0x30u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43c977u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43c97eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_43c97e:;
    ecx = e.sr32(ebp + 0xcu);
    edx = e.sr32(ebp + 0x8u);
    edx = (u32)(edx + 0xffffffffu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(esp + 0x40u);
    edx = (u32)(edx + 0x1u);
    ecx = esp + 0x80u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x43c99cu); CallRet r = e.call(0x43c530u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaTable_DumpSourceText
    goto L_43cabd;
L_43c9a1:;
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    e.sw32(esp + 0x14u, edi);
    e.sw32(esp + 0x18u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x43c9b4u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x10u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0xcu);
    if (zf) goto L_43c9d2;
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce438cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43c9cfu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_43c9d2:;
    edx = esp + 0x78u;
    ecx = esp + 0x40u;
    e.sw8(esp + 0xacu, 0xeu);
    { e.retslot(esp - 4, 0x43c9e7u); CallRet r = e.call(0x43c1c0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaValue_FormatSourceText
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = 0xce3a90u;
    ecx = esp + 0x54u;
    e.sw8(esp + 0xb0u, 0xfu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x43c9feu); CallRet r = e.call(0x43c130u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_ConstructPrefixedHeader
    ecx = esp + 0xcu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x6cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0xb4u, 0x10u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x43ca17u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = e.sr32(esp + 0x24u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0xb0u, 0x11u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x43ca29u); CallRet r = e.call(0xbd49b0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SaveStorage_AppendArchiveBytes
    eax = e.sr32(esp + 0x6cu);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0x10u);
    if (zf) goto L_43ca50;
    ecx = e.sr32(esp + 0x68u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43ca49u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43ca50u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_43ca50:;
    ecx = e.sr32(esp + 0x54u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0xfu);
    if (zf) goto L_43ca77;
    eax = e.sr32(esp + 0x50u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43ca70u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43ca77u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_43ca77:;
    ecx = e.sr32(esp + 0x44u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0xeu);
    if (zf) goto L_43ca9e;
    eax = e.sr32(esp + 0x40u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43ca97u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43ca9eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_43ca9e:;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0x6u);
    if (zf) goto L_43cabd;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43cab6u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43cabdu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_43cabd:;
    esi = e.sr32(esp + 0x3cu);
    eax = esp + 0x78u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x90u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x43cad5u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    edx = esp + 0x8cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x43cae4u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_43c734; }
L_43caec:;
    { u32 A = e.sr32(esp + 0x38u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = 0xce4388u;
    if (!zf) goto L_43cafc;
    ebx = 0xce4384u;
L_43cafc:;
    eax = ebx;
    e.sw32(esp + 0xcu, edi);
    e.sw32(esp + 0x10u, edi);
    edx = eax + 0x1u;
L_43cb10:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_43cb10; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x43cb27u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x10u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0xcu);
    if (zf) goto L_43cb41;
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43cb3eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_43cb41:;
    ecx = esp + 0xcu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x44u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x12u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw8(esp + 0xb4u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x43cb5du); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = e.sr32(esp + 0x24u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0xb0u, 0x13u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x43cb6fu); CallRet r = e.call(0xbd49b0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SaveStorage_AppendArchiveBytes
    eax = e.sr32(esp + 0x44u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, (u8)ebx);
    if (zf) goto L_43cb95;
    ecx = e.sr32(esp + 0x40u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43cb8eu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43cb95u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_43cb95:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0x6u);
    if (zf) goto L_43cbb4;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43cbadu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43cbb4u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_43cbb4:;
    ecx = esp + 0x78u;
    e.sw8(esp + 0xacu, 0x5u);
    { e.retslot(esp - 4, 0x43cbc5u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x8cu;
    e.sw8(esp + 0xacu, 0x0u);
    { e.retslot(esp - 4, 0x43cbd9u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xacu, 0xffffffffu);
    if (zf) goto L_43cc03;
    ecx = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
L_43cbf7:;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43cbfcu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43cc03u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_43cc03:;
    ecx = e.sr32(esp + 0xa4u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x43d8f0 BSP_LuaTable_CopyIntoPropertyBag: 129 lenh exe, ret 0x0
template <int PC, class E> CallRet l_43d8f0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc5f63bu; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x2cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    ebp = edx;
    { e.retslot(esp - 4, 0x43d917u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0xcu;
    e.sw32(esp + 0x3cu, 0x0u);
    { e.retslot(esp - 4, 0x43d928u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    eax = esp + 0xcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x44u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x43d93eu); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x43d94au); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_43da58;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
L_43d954:;
    ecx = esp + 0x28u;
    { e.retslot(esp - 4, 0x43d95du); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    edi = eax;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x43d967u); CallRet r = e.call(0x43d870u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PropertyMap_EraseByName
    ecx = esp + 0x14u;
    { e.retslot(esp - 4, 0x43d970u); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_43d9b8;
    { u32 V = 0x114u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x43d97eu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x44u, 0x2u);
    if (zf) goto L_43d99b;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x43d997u); CallRet r = e.call(0x8f41a0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Construct
    esi = eax;
    goto L_43d99d;
L_43d99b:;
    esi = 0u;
L_43d99d:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.sw8(esp + 0x4cu, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x43d9abu); CallRet r = e.call(0x8f3b60u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ScenePropertyBag_AddSubBagProperty
    edx = esi;
    ecx = esp + 0x14u;
    { e.retslot(esp - 4, 0x43d9b6u); CallRet r = e.call(0x43d8f0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaTable_CopyIntoPropertyBag
    goto L_43da31;
L_43d9b8:;
    ecx = esp + 0x14u;
    { e.retslot(esp - 4, 0x43d9c1u); CallRet r = e.call(0xb66a60u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsInteger
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x14u;
    if (zf) goto L_43d9d9;
    { e.retslot(esp - 4, 0x43d9ceu); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x43d9d7u); CallRet r = e.call(0x8f3710u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ScenePropertyBag_AddIntProperty
    goto L_43da31;
L_43d9d9:;
    { e.retslot(esp - 4, 0x43d9deu); CallRet r = e.call(0xb66000u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsBoolean
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x14u;
    if (zf) goto L_43d9f6;
    { e.retslot(esp - 4, 0x43d9ebu); CallRet r = e.call(0xb66250u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetBoolean
    ecx = ebp;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x43d9f4u); CallRet r = e.call(0x8f3940u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ScenePropertyBag_AddBoolProperty
    goto L_43da31;
L_43d9f6:;
    { e.retslot(esp - 4, 0x43d9fbu); CallRet r = e.call(0xb66050u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNumber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x14u;
    if (zf) goto L_43da16;
    { e.retslot(esp - 4, 0x43da08u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x43da14u); CallRet r = e.call(0x8f3770u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ScenePropertyBag_AddFloatProperty
    goto L_43da31;
L_43da16:;
    { e.retslot(esp - 4, 0x43da1bu); CallRet r = e.call(0xb660a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsString
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_43da31;
    ecx = esp + 0x14u;
    { e.retslot(esp - 4, 0x43da28u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x43da31u); CallRet r = e.call(0x8f38a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ScenePropertyBag_AddStringProperty
L_43da31:;
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x43da42u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    edx = esp + 0x28u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x43da4eu); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_43d954; }
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
L_43da58:;
    ecx = esp + 0xcu;
    e.sw8(esp + 0x3cu, 0x0u);
    { e.retslot(esp - 4, 0x43da66u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x20u;
    e.sw32(esp + 0x3cu, 0xffffffffu);
    { e.retslot(esp - 4, 0x43da77u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x34u);
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x38u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x43eef0 STL_LuaObject_ConstructAt_0043EEF0: 17 lenh exe, ret 0x0
template <int PC, class E> CallRet l_43eef0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc5f721u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x8u);
    e.sw32(esp, ecx);
    e.sw32(esp + 0x4u, ecx);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, 0x0u);
    if (zf) goto L_43ef21;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x43ef21u); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
L_43ef21:;
    ecx = e.sr32(esp + 0x8u);
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x43faf0 STL_LuaObjectRange_CopyBackward_0043FAF0: 35 lenh exe, ret 0x0
template <int PC, class E> CallRet l_43faf0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0x14u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x14u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x14u);
    ecx = esi;
    ecx = (u32)(ecx - edi);
    eax = 0x66666667u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 3); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    eax = eax + eax * 4;
    eax = (u32)(eax + eax);
    eax = (u32)(eax + eax);
    ebx = ebp;
    ebx = (u32)(ebx - eax);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_43fb36;
    ebp = (u32)(ebp - esi);
L_43fb26:;
    esi = (u32)(esi - 0x14u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esi + ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x43fb32u); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_43fb26; }
L_43fb36:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    eax = ebx;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x440600 std_Uninit_fill_n_LuaObject_00440600: 42 lenh exe, ret 0x10
template <int PC, class E> CallRet l_440600(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc5f781u; esp -= 4; e.sw32(esp, V); }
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
L_440630:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_44067c;
    e.sw32(ebp - 0x1cu, esi);
    e.sw32(ebp - 0x20u, esi);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(ebp - 0x4u, 0x1u);
    if (zf) goto L_44064d;
    eax = e.sr32(ebp + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x44064du); CallRet r = e.call(0xb66fa0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_CopyConstruct
L_44064d:;
    edi = (u32)(edi - 0x1u);
    esi = (u32)(esi + 0x14u);
    e.sw8(ebp - 0x4u, (u8)ebx);
    e.sw32(ebp - 0x14u, esi);
    e.tick(); goto L_440630;
L_44067c:;
    ecx = e.sr32(ebp - 0xcu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0x440f50 BSP_DeviceEntity_OnKilledLua: 169 lenh exe, ret 0x0
template <int PC, class E> CallRet l_440f50(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = 0xc5f840u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x20u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0x70u);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    if (!zf) goto L_441157;
    { u32 V = 0xce44d0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x440f88u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = e.r32(esi);
    edx = e.r32(eax + 0x194u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x40u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x440fa3u); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = e.sr32(esp + 0x1cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x38u, 0xffffffffu);
    if (zf) goto L_440fca;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x440fc3u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x440fcau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_440fca:;
    edi = e.r32(esi + 0x3cu);
    eax = e.r32(edi);
    edx = e.r32(eax + 0x5cu);
    { u32 V = 0x1bu; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x440fd8u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_440ff7;
    eax = e.r32(edi + 0x538u);
    { u8 A = e.r8(eax + 0x175u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_440ff7;
    eax = e.r32(edi);
    edx = e.r32(eax + 0x1a8u);
    ecx = edi;
    { e.retslot(esp - 4, 0x440ff7u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_440ff7:;
    eax = e.r32(esi + 0x3cu);
    { u8 A = e.r8(eax + 0x5cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_441157;
    { u8 A = e.r8(eax + 0x5du), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_441157;
    { u8 A = e.r8(eax + 0x60u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_441157;
    { u8 A = e.r8(eax + 0x5eu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_441157;
    eax = e.r32(esi + 0x354u);
    eax = e.r32(eax + 0x70u);
    ebx = e.r32(0xce221cu);
    edi = 0u;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, edi);
    if (zf) goto L_441047;
    edi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x14u, edi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x441047u); CallRet r = e.call(ebx, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_441047:;
    eax = edi;
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = eax, B = (u32)(0xe17bf8u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x38u, 0x1u);
    if (zf) goto L_441135;
    eax = e.r32(esi + 0x348u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ecx = esi + 0x344u;
    if (zf) goto L_441088;
    edx = e.r32(ecx + 0x8u);
    edx = (u32)(edx - eax);
    { u32 A = edx; u32 R = (u32)((i32)A >> 2); zf = R == 0; edx = R; }
    if (zf) goto L_441088;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x441081u); CallRet r = e.call(0x43f8e0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ebp = e.r32(eax);
    ebp = (u32)(ebp + 0xcu);
    goto L_44108d;
L_441088:;
    ebp = 0xf87574u;
L_44108d:;
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_44109d;
    ecx = esi;
    { e.retslot(esp - 4, 0x44109du); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_44109d:;
    eax = esi + 0xccu;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = ebp;
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4410b1u); CallRet r = e.call(0x439820u, ecx, A, 2, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector3f_TransformProjectPoint
    eax = e.r32(esi + 0x360u);
    eax = e.r32(eax + 0x160u);
    ecx = e.r32(eax + 0xcu);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4410cbu); CallRet r = e.call(0xb6e0d0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_Node_GetInverseWorldMatrix
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4410dau); CallRet r = e.call(0x4142e0u, ecx, A, 2, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector3f_TransformAffinePoint
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edx = e.r32(esi + 0x360u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x160u);
    ebp = e.r32(eax + 0xcu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = esp;
    e.sw32(esp + 0x2cu, esp);
    e.w32(eax, 0x0u);
    if (zf) goto L_441103;
    e.w32(eax, edi);
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x441103u); CallRet r = e.call(ebx, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_441103:;
    edx = ebp;
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x44110eu); CallRet r = e.call(0x8689c0u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_PointEffect_Create
    ebx = e.r32(eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_441131;
    ebp = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x441124u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_441131;
    edx = e.r32(ebp);
    eax = e.r32(edx);
    ecx = ebp;
    { e.retslot(esp - 4, 0x441131u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_441131:;
    e.w8(ebx + 0x9u, 0x1u);
L_441135:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x38u, 0xffffffffu);
    if (zf) goto L_441157;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x44114bu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_441157;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x441157u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_441157:;
    ecx = esi;
    { e.retslot(esp - 4, 0x44115eu); CallRet r = e.call(0x878990u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_UnitTickableEntity_OnKilled
    ecx = e.sr32(esp + 0x30u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x2cu);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x441a70 BSP_LuaReader_Destruct: 25 lenh exe, ret 0x4
template <int PC, class E> CallRet l_441a70(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc5f918u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.sw32(esp + 0x4u, esi);
    e.w32(esi, 0xce44fcu);
    ecx = esi + 0x4u;
    e.sw32(esp + 0x10u, 0x0u);
    { e.retslot(esp - 4, 0x441aa3u); CallRet r = e.call(0x441210u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObjectVector_Tidy
    { u8 A = e.sr8(esp + 0x18u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi, 0xce374cu);
    if (zf) goto L_441ab9;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x441ab6u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_441ab9:;
    ecx = e.sr32(esp + 0x8u);
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x454ef0 BSP_ShakeChannel_Evaluate: 207 lenh exe, ret 0x8
template <int PC, class E> CallRet l_454ef0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x2cu);
    s0 = ld(e.srf(esp + 0x34u));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u8 A = e.r8(esi + 0xcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    s0 = xsub<PC>(s0, ld(e.rf(esi)));
    e.swf(esp + 0x4u, st32(s0));
    if (!zf) goto L_4551a4;
    x1 = X{{0u, 0u, 0u, 0u}};
    x0 = X{{e.sr32(esp + 0x4u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_4551a4;
    s0 = ld(e.rf(esi + 0x28u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(esi + 0x8u));
    s0 = xmul<PC>(s0, e.r64f(0xd7a328u));
    s1 = ld(e.srf(esp + 0x4u));
    s2 = ld(e.srf(esp + 0x8u));
    s3 = s2;
    s3 = xsub<PC>(s3, s0);
    { double A = s3, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_4550b5;
    s3 = ld(e.rf(esi + 0x68u));
    e.swf(esp + 0x8u, st32(s3));
    s3 = ld(e.srf(esp + 0x8u));
    s4 = s3;
    s0 = xadd<PC>(s0, s4);
    { double T = s3; s3 = s1; s1 = T; }
    { double A = s3, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s3;
    if (!(cf||zf)) goto L_4550bb;
    { double A = s2, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_454f95;
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    s0 = s1;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x454f6eu); CallRet r = e.call(0x454a50u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShakeChannel_ShiftAndRedrawKeys
    s0 = ld(e.srf(esp + 0x38u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x28u;
    e.swf(esp, st32(s0));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
L_454f7b:;
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x454f82u); CallRet r = e.call(0x454ef0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ShakeChannel_Evaluate
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    x1 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    x2 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    goto L_45518b;
L_454f95:;
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_454fb9;
    { u32 V = 0xfffffffdu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x454faau); CallRet r = e.call(0x454a50u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShakeChannel_ShiftAndRedrawKeys
    s0 = ld(e.srf(esp + 0x38u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    e.swf(esp, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.tick(); goto L_454f7b;
L_454fb9:;
    ecx = 0x1u;
    edx = esi + 0x38u;
L_454fc1:;
    s1 = ld(e.rf(edx));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_454fd2;
    ecx = (u32)(ecx + 0x1u);
    edx = (u32)(edx + 0x10u);
    { u32 A = ecx, B = (u32)(0x5u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_454fc1; }
L_454fd2:;
    { u32 A = ecx; u32 R = A << 4; ecx = R; }
    s1 = ld(e.rf(esi + ecx + 0x18u));
    esi = (u32)(esi + ecx);
    e.swf(esp + 0x38u, st32(s1));
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    s1 = ld(e.srf(esp + 0x38u));
    edx = esp + 0x8u;
    s2 = s1;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    s0 = xsub<PC>(s0, s2);
    edx = esp + 0x8u;
    ecx = esp + 0x3cu;
    e.sw32(esp + 0xcu, x0.u[0]);
    s1 = xsub<PC>(ld(e.rf(esi + 0x28u)), s1);
    e.sw32(esp + 0x8u, x1.u[0]);
    s0 = xdiv<PC>(s0, s1);
    e.swf(esp + 0x3cu, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x455016u); CallRet r = e.call(0x415690u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Math_ClampInPlace
    s0 = ld(e.rf(esi + 0x1cu));
    s1 = ld(e.srf(esp + 0x38u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x18u, st32(s1));
    s1 = ld(e.rf(esi + 0x20u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x1cu, st32(s1));
    s1 = ld(e.rf(esi + 0x24u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x20u, st32(s1));
    s1 = 1.0;
    s0 = xsub<PC>(s1, s0);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.rf(esi + 0xcu));
    s1 = ld(e.srf(esp + 0x38u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0xcu, st32(s1));
    s1 = ld(e.rf(esi + 0x10u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x10u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x14u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    x1 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    e.swf(esp + 0x20u, st32(s0));
    x2 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
    goto L_45518b;
L_4550b5:;
    s1 = s2;
    s0 = s1;
    goto L_4550bf;
L_4550bb:;
    s0 = s2;
L_4550bf:;
    x1 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    e.w32(esi + 0x48u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x10u), 0u, 0u, 0u}};
    e.sw32(esp + 0x38u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x38u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(x0.u[0]));
    ecx = 0x1u;
    e.sw32(esp, x1.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4550f7u); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.wf(esi + 0x3cu, st32(s0));
    x0 = X{{e.r32(esi + 0x14u), 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    e.sw32(esp + 0x38u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x38u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(x0.u[0]));
    ecx = 0x1u;
    e.sw32(esp, x1.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x45512bu); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.wf(esi + 0x40u, st32(s0));
    x1 = X{{e.r32(esi + 0x18u), 0u, 0u, 0u}};
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    e.sw32(esp + 0x38u, x1.u[0]);
    s0 = ld(e.srf(esp + 0x38u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(x1.u[0]));
    ecx = 0x1u;
    e.sw32(esp, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x45515fu); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.wf(esi + 0x44u, st32(s0));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x45516fu); CallRet r = e.call(0x454a50u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShakeChannel_ShiftAndRedrawKeys
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x45517cu); CallRet r = e.call(0x454a50u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_ShakeChannel_ShiftAndRedrawKeys
    x0 = X{{e.r32(esi + 0x3cu), 0u, 0u, 0u}};
    x1 = X{{e.r32(esi + 0x40u), 0u, 0u, 0u}};
    x2 = X{{e.r32(esi + 0x44u), 0u, 0u, 0u}};
L_45518b:;
    eax = e.sr32(esp + 0x34u);
    e.w32(eax, x0.u[0]);
    e.w32(eax + 0x4u, x1.u[0]);
    e.w32(eax + 0x8u, x2.u[0]);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x2cu);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
L_4551a4:;
    eax = e.sr32(esp + 0x34u);
    x0 = X{{e.r32(0xf87574u), 0u, 0u, 0u}};
    e.w32(eax, x0.u[0]);
    x0 = X{{e.r32(0xf87578u), 0u, 0u, 0u}};
    e.w32(eax + 0x4u, x0.u[0]);
    x0 = X{{e.r32(0xf8757cu), 0u, 0u, 0u}};
    e.w32(eax + 0x8u, x0.u[0]);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x2cu);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x4b21e0 BSP_WreckClass_ReadLuaFields: 266 lenh exe, ret 0x4
template <int PC, class E> CallRet l_4b21e0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc64b58u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x50u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0x68u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4b2208u); CallRet r = e.call(0x48f670u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // NamedClassBase_ReadLua_0048F670
    { u32 V = 0xce7310u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x28u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4b2219u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x24u;
    e.sw32(esp + 0x68u, 0x0u);
    { e.retslot(esp - 4, 0x4b222au); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_4b2364;
    { u32 V = 0xce7308u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x50u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4b2245u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x68u, 0x1u);
    { e.retslot(esp - 4, 0x4b2251u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.wf(esi + 0x2cu, st32(s0));
    ecx = esp + 0x4cu;
    e.sw8(esp + 0x68u, 0x0u);
    { e.retslot(esp - 4, 0x4b2262u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xce72fcu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x50u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4b2275u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x2u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x6cu, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4b2284u); CallRet r = e.call(0xb66290u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    edx = eax;
    ecx = esp + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4b228fu); CallRet r = e.call(0x870cd0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_EffectHandle_Acquire
    eax = e.r32(eax);
    edi = e.r32(esi + 0x34u);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x68u, 0x3u);
    if (zf) goto L_4b22c8;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x34u, eax);
    if (zf) goto L_4b22ae;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4b22aeu); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_4b22ae:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_4b22c8;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4b22bcu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_4b22c8;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x4b22c8u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_4b22c8:;
    eax = e.sr32(esp + 0x70u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x68u, (u8)ebx);
    if (zf) goto L_4b22f4;
    edi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4b22e0u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_4b22ec;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x4b22ecu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_4b22ec:;
    e.sw32(esp + 0x70u, 0x0u);
L_4b22f4:;
    ecx = esp + 0x4cu;
    e.sw8(esp + 0x68u, 0x0u);
    { e.retslot(esp - 4, 0x4b2302u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xce72f4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x50u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4b2315u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x68u, 0x4u);
    { e.retslot(esp - 4, 0x4b2321u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.wf(esi + 0x3cu, st32(s0));
    ecx = esp + 0x4cu;
    e.sw8(esp + 0x68u, 0x0u);
    { e.retslot(esp - 4, 0x4b2332u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xce72ecu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x50u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4b2345u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x68u, 0x5u);
    { e.retslot(esp - 4, 0x4b2351u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.wf(esi + 0x40u, st32(s0));
    ecx = esp + 0x4cu;
    e.sw8(esp + 0x68u, 0x0u);
    { e.retslot(esp - 4, 0x4b2362u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    goto L_4b236c;
L_4b2364:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(esi + 0x2cu, x0.u[0]);
L_4b236c:;
    { u32 V = 0xce72e4u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4b237du); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x10u;
    e.sw8(esp + 0x68u, 0x6u);
    { e.retslot(esp - 4, 0x4b238bu); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_4b24c5;
    { u32 V = 0xce7308u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x50u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4b23a6u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x68u, 0x7u);
    { e.retslot(esp - 4, 0x4b23b2u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.wf(esi + 0x30u, st32(s0));
    ecx = esp + 0x4cu;
    e.sw8(esp + 0x68u, 0x6u);
    { e.retslot(esp - 4, 0x4b23c3u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xce72fcu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x50u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4b23d6u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x6cu, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4b23e5u); CallRet r = e.call(0xb66290u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    edx = eax;
    ecx = esp + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4b23f0u); CallRet r = e.call(0x870cd0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_EffectHandle_Acquire
    eax = e.r32(eax);
    edi = e.r32(esi + 0x38u);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x68u, 0x9u);
    if (zf) goto L_4b2429;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x38u, eax);
    if (zf) goto L_4b240f;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4b240fu); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_4b240f:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_4b2429;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4b241du); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_4b2429;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x4b2429u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_4b2429:;
    eax = e.sr32(esp + 0x70u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x68u, (u8)ebx);
    if (zf) goto L_4b2455;
    edi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4b2441u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_4b244d;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x4b244du); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_4b244d:;
    e.sw32(esp + 0x70u, 0x0u);
L_4b2455:;
    ecx = esp + 0x4cu;
    e.sw8(esp + 0x68u, 0x6u);
    { e.retslot(esp - 4, 0x4b2463u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xce72f4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x50u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4b2476u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x68u, 0xau);
    { e.retslot(esp - 4, 0x4b2482u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.wf(esi + 0x44u, st32(s0));
    ecx = esp + 0x4cu;
    e.sw8(esp + 0x68u, 0x6u);
    { e.retslot(esp - 4, 0x4b2493u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xce72ecu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x50u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4b24a6u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x68u, 0xbu);
    { e.retslot(esp - 4, 0x4b24b2u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.wf(esi + 0x48u, st32(s0));
    ecx = esp + 0x4cu;
    e.sw8(esp + 0x68u, 0x6u);
    { e.retslot(esp - 4, 0x4b24c3u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    goto L_4b24cd;
L_4b24c5:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(esi + 0x30u, x0.u[0]);
L_4b24cd:;
    { u32 V = 0xce72dcu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x3cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4b24deu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0xce72f4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x50u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0xcu);
    ecx = esp + 0x40u;
    e.sw8(esp + 0x70u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4b24f7u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x68u, 0xdu);
    { e.retslot(esp - 4, 0x4b2503u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.wf(esi + 0x4cu, st32(s0));
    ecx = esp + 0x4cu;
    e.sw8(esp + 0x68u, (u8)ebx);
    { e.retslot(esp - 4, 0x4b2513u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xce72ecu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x50u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4b2526u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x68u, 0xeu);
    { e.retslot(esp - 4, 0x4b2532u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.wf(esi + 0x50u, st32(s0));
    ecx = esp + 0x4cu;
    e.sw8(esp + 0x68u, (u8)ebx);
    { e.retslot(esp - 4, 0x4b2542u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x38u;
    e.sw8(esp + 0x68u, 0x6u);
    { e.retslot(esp - 4, 0x4b2550u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x10u;
    e.sw8(esp + 0x68u, 0x0u);
    { e.retslot(esp - 4, 0x4b255eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x24u;
    e.sw32(esp + 0x68u, 0xffffffffu);
    { e.retslot(esp - 4, 0x4b256fu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x60u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x5cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x4c40a0 BSP_Game_UpdateInMissionSubsystems: 22 lenh exe, ret 0x0
template <int PC, class E> CallRet l_4c40a0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    s0 = ld(e.rf(esi + 0x21f0u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4c40b2u); CallRet r = e.call(0x875bb0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Game_RunFixedSimulationSteps
    ecx = esi;
    { e.retslot(esp - 4, 0x4c40b9u); CallRet r = e.call(0x4c3cb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_Game_BuildLocalPlayerUnitLists
    s0 = ld(e.rf(esi + 0x21f0u));
    ecx = e.r32(esi + 0x19ccu);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0xcu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4c40d0u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    s0 = ld(e.rf(esi + 0x21f0u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x30u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4c40e2u); CallRet r = e.call(0x447b80u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GameDynamicsList_UpdateFrame
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x4cc510 BSP_Game_ReleaseMissionResultStorage: 24 lenh exe, ret 0x0
template <int PC, class E> CallRet l_4cc510(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    esi = e.r32(edi);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_4cc546;
    ecx = e.r32(esi + 0x18u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_4cc537;
    eax = e.r32(esi + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4cc530u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4cc537u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4cc537:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4cc53du); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    e.w32(edi, 0x0u);
L_4cc546:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x4d30f0 BSP_Game_RefillScriptedNameList: 129 lenh exe, ret 0x0
template <int PC, class E> CallRet l_4d30f0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc65f50u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x5cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    eax = e.r32(edi + 0x1934u);
    ecx = e.r32(eax + 0x4u);
    esi = edi + 0x1930u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4d312bu); CallRet r = e.call(0x4cec60u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeStringSet_EraseSubtree
    eax = e.r32(esi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(esi + 0x4u);
    ebx = 0u;
    e.w32(esi + 0x8u, ebx);
    e.w32(eax, eax);
    eax = e.r32(esi + 0x4u);
    ecx = esp + 0x2cu;
    e.w32(eax + 0x8u, eax);
    { e.retslot(esp - 4, 0x4d314au); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x54u;
    e.sw32(esp + 0x74u, ebx);
    { e.retslot(esp - 4, 0x4d3157u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    edx = esp + 0x40u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi + 0x1a0cu;
    e.sw8(esp + 0x78u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4d316cu); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    eax = esp + 0x54u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    e.sw8(esp + 0x7cu, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4d3184u); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    edx = esp + 0x2cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x44u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4d3192u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_4d3255;
    ebx = ebx;
L_4d31a0:;
    ecx = esp + 0x54u;
    { e.retslot(esp - 4, 0x4d31a9u); CallRet r = e.call(0xb66200u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsFunction
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_4d322c;
    ecx = esp + 0x2cu;
    { e.retslot(esp - 4, 0x4d31b6u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    e.sw32(esp + 0x14u, eax);
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    edx = eax + 0x1u;
L_4d31c5:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_4d31c5; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4d31dcu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_4d31fa;
    ecx = e.sr32(esp + 0x14u);
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4d31f7u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_4d31fa:;
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0x7cu, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4d3210u); CallRet r = e.call(0x4d0640u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // STL_NativeStringSetCI_Insert_004D0640
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x74u, 0x2u);
    if (zf) goto L_4d322c;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4d3225u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4d322cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4d322c:;
    ecx = esp + 0x54u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x30u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4d323fu); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    eax = esp + 0x2cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x44u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4d324du); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_4d31a0; }
L_4d3255:;
    ecx = esp + 0x40u;
    e.sw8(esp + 0x74u, 0x1u);
    { e.retslot(esp - 4, 0x4d3263u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x54u;
    e.sw8(esp + 0x74u, (u8)ebx);
    { e.retslot(esp - 4, 0x4d3270u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x74u, 0xffffffffu);
    { e.retslot(esp - 4, 0x4d3281u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x6cu);
    edi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x4d32a0 BSP_Game_NilScriptAddedGlobals: 235 lenh exe, ret 0x0
template <int PC, class E> CallRet l_4d32a0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc65f98u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x64u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebp = ecx;
    eax = e.sr32(ebp + 0x1938u);
    ebx = 0u;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, ebp);
    if (zf) goto L_4d35a4;
    e.sw32(esp + 0x28u, ebx);
    e.sw32(esp + 0x2cu, ebx);
    e.sw32(esp + 0x30u, ebx);
    ecx = esp + 0x34u;
    e.sw32(esp + 0x7cu, ebx);
    { e.retslot(esp - 4, 0x4d32f1u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x5cu;
    e.sw8(esp + 0x7cu, 0x1u);
    { e.retslot(esp - 4, 0x4d32ffu); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    eax = esp + 0x48u;
    ecx = ebp + 0x1a0cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x80u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4d3317u); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    ecx = esp + 0x5cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x38u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x50u;
    e.sw8(esp + 0x84u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4d3332u); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    eax = esp + 0x34u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4d3340u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_4d343d;
    goto L_4d3350;
L_4d3350:;
    ecx = esp + 0x34u;
    { e.retslot(esp - 4, 0x4d3359u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    esi = eax;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    edx = eax + 0x1u;
L_4d3366:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_4d3366; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4d337du); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4d3397;
    ecx = e.sr32(esp + 0x18u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4d3394u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_4d3397:;
    ecx = esp + 0x5cu;
    e.sw8(esp + 0x7cu, 0x4u);
    { e.retslot(esp - 4, 0x4d33a5u); CallRet r = e.call(0xb66200u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsFunction
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_4d33f0;
    esi = e.sr32(esp + 0x10u);
    ebx = e.r32(esi + 0x1934u);
    edx = esp + 0x18u;
    esi = (u32)(esi + 0x1930u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4d33cau); CallRet r = e.call(0x4c7f10u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeStringSet_Find
    edi = eax;
    eax = e.r32(edi);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_4d33d6;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4d33db;
L_4d33d6:;
    { e.retslot(esp - 4, 0x4d33dbu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_4d33db:;
    { u32 A = e.r32(edi + 0x4u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4d33ee;
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4d33eeu); CallRet r = e.call(0x4cdc20u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeStringVector_Append
L_4d33ee:;
    ebx = 0u;
L_4d33f0:;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x7cu, 0x3u);
    if (zf) goto L_4d3410;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4d3409u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4d3410u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4d3410:;
    edx = esp + 0x5cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x38u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x50u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4d3423u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    ecx = esp + 0x34u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4d3431u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_4d3350; }
    ebp = e.sr32(esp + 0x10u);
L_4d343d:;
    { u32 A = e.sr32(esp + 0x2cu), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4d352d;
L_4d3447:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x6u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, ebx);
    e.sw32(esp + 0x24u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4d345cu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x1cu);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x18u);
    if (zf) goto L_4d347a;
    edx = edi + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce78f4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4d3477u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_4d347a:;
    eax = e.sr32(esp + 0x28u);
    ecx = e.sr32(esp + 0x2cu);
    edx = esp + 0x18u;
    ecx = eax + ecx * 8 - 0x8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x84u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4d349du); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp + 0x1a0cu;
    e.sw8(esp + 0x80u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4d34b1u); CallRet r = e.call(0xb66c60u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_ExecuteString
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x7cu, 0x5u);
    if (zf) goto L_4d34d5;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4d34ceu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4d34d5u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4d34d5:;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x7cu, 0x3u);
    if (zf) goto L_4d34f1;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4d34eau); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4d34f1u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4d34f1:;
    eax = e.sr32(esp + 0x2cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4d352d;
    edx = e.sr32(esp + 0x28u);
    ecx = e.r32(edx + eax * 8 - 0x4u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4d3520;
    eax = e.r32(edx + eax * 8 - 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4d3515u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4d351cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    eax = e.sr32(esp + 0x2cu);
L_4d3520:;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; eax = R; (void)R; }
    e.sw32(esp + 0x2cu, eax);
    if (!zf) { e.tick(); goto L_4d3447; }
L_4d352d:;
    ecx = e.sr32(ebp + 0x1934u);
    edx = e.r32(ecx + 0x4u);
    esi = ebp + 0x1930u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4d3544u); CallRet r = e.call(0x4cec60u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeStringSet_EraseSubtree
    eax = e.r32(esi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(esi + 0x4u);
    e.w32(esi + 0x8u, ebx);
    e.w32(eax, eax);
    esi = e.r32(esi + 0x4u);
    ecx = esp + 0x48u;
    e.w32(esi + 0x8u, esi);
    e.sw8(esp + 0x7cu, 0x2u);
    { e.retslot(esp - 4, 0x4d3566u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x5cu;
    e.sw8(esp + 0x7cu, 0x1u);
    { e.retslot(esp - 4, 0x4d3574u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x34u;
    e.sw8(esp + 0x7cu, 0x0u);
    { e.retslot(esp - 4, 0x4d3582u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x80u, 0xffffffffu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4d3597u); CallRet r = e.call(0x427110u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeStringVector_Resize
    eax = e.sr32(esp + 0x28u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4d35a1u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_4d35a4:;
    ecx = e.sr32(esp + 0x74u);
    edi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x4d7ea0 BSP_Game_CheckMissionCompletion: 70 lenh exe, ret 0x0
template <int PC, class E> CallRet l_4d7ea0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 A = e.r32(esi + 0x5e8u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4d7f84;
    { u32 A = e.r32(esi + 0x7188u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = esi + 0x7188u;
    if (zf) goto L_4d7f83;
    ecx = e.r32(esi + 0x19ccu);
    s0 = 0.0;
    eax = e.r32(ecx);
    edx = e.r32(eax + 0xcu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4d7ed8u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.r32(esi + 0x19ccu);
    { e.retslot(esp - 4, 0x4d7ee3u); CallRet r = e.call(0x903670u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_EntityWorld_FlushActivations
    s0 = 0.0;
    ecx = e.r32(esi + 0x19ccu);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0xcu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4d7ef6u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.r32(esi + 0x19ccu);
    { e.retslot(esp - 4, 0x4d7f01u); CallRet r = e.call(0x903670u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_EntityWorld_FlushActivations
    s0 = 0.0;
    ecx = e.r32(esi + 0x19ccu);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0xcu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4d7f14u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = esi;
    { e.retslot(esp - 4, 0x4d7f1bu); CallRet r = e.call(0x4c3cb0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_Game_BuildLocalPlayerUnitLists
    eax = e.r32(edi);
    s0 = ld(e.rf(eax + 0x8u));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(0xe18d48u);
    e.swf(esp, st32(s0));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x14u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x4d7f37u); CallRet r = e.call(0x4f8a20u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_MoviePlayer_Play
    ecx = e.r32(0xe18d48u);
    { u32 V = 0x4f89d0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4d7f47u); CallRet r = e.call(0x4f8970u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_MoviePlayer_SetCompletion
    eax = e.r32(edi);
    { u8 A = e.r8(eax + 0x21u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4d7f6e;
    ecx = esp + 0x8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x5d8u;
    e.sw32(esp + 0xcu, 0xfu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4d7f67u); CallRet r = e.call(0x4d3ed0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Game_EnqueueStateRequest
    e.w8(esi + 0x5ecu, 0x1u);
L_4d7f6e:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4d7f77u); CallRet r = e.call(0x4cd610u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Game_PrepareSoundTransition
    ecx = edi;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x4u);
    { e.ret_esp(esp + 4u); return e.call(0x4cc510u, ecx, nullptr, 0, RET_EAX, edx); }   // jmp BSP_Game_ReleaseMissionResultStorage
L_4d7f83:;
    edi = e.sr32(esp); esp += 4;
L_4d7f84:;
    esi = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x4fda50 BSP_VehicleClassLua_GetNameOrNoUnlock: 98 lenh exe, ret 0x8
template <int PC, class E> CallRet l_4fda50(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.fs_r32(0u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc687f0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x50u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x64u);
    { u32 A = esi, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4fdaaf;
    esi = e.sr32(esp + 0x68u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x13u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4fda81u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_4fdb88;
    ecx = e.r32(esi);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xceb184u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4fda9au); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
    esi = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp + 0x50u);
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x5cu);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
L_4fdaaf:;
    ecx = e.r32(0xe188a8u);
    edx = esp + 0x2cu;
    ecx = (u32)(ecx + 0x1a0cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4fdac5u); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xce5880u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw32(esp + 0x64u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4fdadeu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x5cu, 0x2u);
    { e.retslot(esp - 4, 0x4fdaecu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4fdafbu); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    { u32 V = 0xce8ed0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x44u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xcu;
    e.sw8(esp + 0x64u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4fdb13u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x5cu, 0x4u);
    { e.retslot(esp - 4, 0x4fdb1fu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    esi = eax;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_4fdb35;
    edx = eax + 0x1u;
L_4fdb28:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_4fdb28; }
    eax = (u32)(eax - edx);
    goto L_4fdb37;
L_4fdb35:;
    eax = 0u;
L_4fdb37:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x6cu);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4fdb46u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.r32(edi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_4fdb5a;
    edi = e.r32(edi);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4fdb57u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_4fdb5a:;
    ecx = esp + 0x44u;
    e.sw8(esp + 0x60u, 0x3u);
    { e.retslot(esp - 4, 0x4fdb68u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x8u;
    e.sw8(esp + 0x60u, 0x2u);
    { e.retslot(esp - 4, 0x4fdb76u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x60u, 0xffffffffu);
    { e.retslot(esp - 4, 0x4fdb87u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    edi = e.sr32(esp); esp += 4;
L_4fdb88:;
    ecx = e.sr32(esp + 0x54u);
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x5cu);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x4fdfd0 BSP_LuaObject_ReadStringField_004fdfd0: 54 lenh exe, ret 0x14
template <int PC, class E> CallRet l_4fdfd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc68870u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x14u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = edx;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.sw32(esp + 0x2cu, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4fe003u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x24u, 0x1u);
    { e.retslot(esp - 4, 0x4fe00fu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    edi = eax;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_4fe025;
    edx = eax + 0x1u;
L_4fe018:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_4fe018; }
    eax = (u32)(eax - edx);
    goto L_4fe027;
L_4fe025:;
    eax = 0u;
L_4fe027:;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4fe031u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_4fe045;
    esi = e.r32(esi);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4fe042u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_4fe045:;
    ecx = esp + 0x8u;
    e.sw8(esp + 0x24u, 0x0u);
    { e.retslot(esp - 4, 0x4fe053u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x24u, 0xffffffffu);
    { e.retslot(esp - 4, 0x4fe064u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.sr32(esp + 0x1cu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x20u);
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
}

// 0x5806a0 BSP_MainMenu_GetSelectedMission: 46 lenh exe, ret 0x0
template <int PC, class E> CallRet l_5806a0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(0xe198acu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(eax + 0x5cu);
    eax = e.r32(esi + 0x18u);
    esi = (u32)(esi + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(0xe194d8u);
    if (zf) goto L_5806d5;
    ecx = e.r32(esi + 0x8u);
    ecx = (u32)(ecx - eax);
    eax = 0x4ec4ec4fu;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 4); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_5806da;
L_5806d5:;
    { e.retslot(esp - 4, 0x5806dau); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_5806da:;
    ecx = e.r32(esi + 0x4u);
    edi = edi * 0x34u;
    eax = e.r32(edi + ecx + 0x28u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = e.r32(0xe194dcu);
    esi = edi + ecx + 0x24u;
    if (zf) goto L_58070c;
    ecx = e.r32(esi + 0x8u);
    ecx = (u32)(ecx - eax);
    eax = 0x79d06a97u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 9); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_580711;
L_58070c:;
    { e.retslot(esp - 4, 0x580711u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_580711:;
    eax = ebx;
    eax = eax * 0x434u;
    eax = (u32)(eax + e.r32(esi + 0x4u));
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x583e50 BSP_MainMenu_ClearObjectiveRows: 198 lenh exe, ret 0x0
template <int PC, class E> CallRet l_583e50(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x10u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = ecx;
    ecx = e.r32(ebp + 0x2c8u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x4u, ebp);
    if (zf) goto L_583e95;
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x34u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x583e6du); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.r32(ebp + 0x244u);
    e.w32(ebp + 0x2c8u, 0x0u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x34u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x583e86u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.r32(ebp + 0x248u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x34u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x583e95u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_583e95:;
    { u8 A = e.r8(ebp + 0x2c4u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_584059;
    ecx = e.r32(ebp + 0x2b8u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_583eb5;
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x583eb5u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_583eb5:;
    ecx = e.r32(ebp + 0x2bcu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_583ec8;
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x583ec8u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_583ec8:;
    ecx = e.r32(ebp + 0x2c0u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_583edb;
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x583edbu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_583edb:;
    eax = e.r32(ebp + 0x284u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = ebp + 0x280u;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(eax);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
L_583ef0:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.r32(ebx + 0x4u);
    if (zf) goto L_583efc;
    { e.retslot(esp - 4, 0x583efcu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_583efc:;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_583f28;
    { u32 A = esi, B = (u32)(e.r32(ebx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_583f0a;
    { e.retslot(esp - 4, 0x583f0au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_583f0a:;
    ecx = e.r32(esi + 0x8u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_583f1a;
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x583f1au); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_583f1a:;
    { u32 A = esi, B = (u32)(e.r32(ebx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_583f24;
    { e.retslot(esp - 4, 0x583f24u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_583f24:;
    esi = e.r32(esi);
    e.tick(); goto L_583ef0;
L_583f28:;
    ecx = e.r32(ebp + 0x29cu);
    esi = e.r32(ecx);
    edi = ebp + 0x298u;
L_583f36:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edx = e.r32(edi + 0x4u);
    e.sw32(esp + 0x18u, edx);
    if (zf) goto L_583f46;
    { e.retslot(esp - 4, 0x583f46u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_583f46:;
    { u32 A = esi, B = (u32)(e.sr32(esp + 0x18u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_583f74;
    { u32 A = esi, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_583f56;
    { e.retslot(esp - 4, 0x583f56u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_583f56:;
    ecx = e.r32(esi + 0x8u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_583f66;
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x583f66u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_583f66:;
    { u32 A = esi, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_583f70;
    { e.retslot(esp - 4, 0x583f70u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_583f70:;
    esi = e.r32(esi);
    e.tick(); goto L_583f36;
L_583f74:;
    eax = e.r32(ebp + 0x2a8u);
    esi = ebp + 0x2a4u;
    ebp = e.r32(eax);
L_583f82:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ecx = e.r32(esi + 0x4u);
    e.sw32(esp + 0x18u, ecx);
    if (zf) goto L_583f92;
    { e.retslot(esp - 4, 0x583f92u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_583f92:;
    { u32 A = ebp, B = (u32)(e.sr32(esp + 0x18u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_583fc1;
    { u32 A = ebp, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_583fa2;
    { e.retslot(esp - 4, 0x583fa2u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_583fa2:;
    ecx = e.r32(ebp + 0x8u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_583fb2;
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x583fb2u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_583fb2:;
    { u32 A = ebp, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_583fbc;
    { e.retslot(esp - 4, 0x583fbcu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_583fbc:;
    ebp = e.r32(ebp);
    e.tick(); goto L_583f82;
L_583fc1:;
    ecx = e.r32(ebx + 0x4u);
    eax = e.r32(ecx);
    e.w32(ecx, ecx);
    ecx = e.r32(ebx + 0x4u);
    e.w32(ecx + 0x4u, ecx);
    { u32 A = eax, B = (u32)(e.r32(ebx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(ebx + 0x8u, 0x0u);
    if (zf) goto L_583ff2;
    ebx = ebx;
L_583fe0:;
    ebp = e.r32(eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x583fe8u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    { u32 A = ebp, B = (u32)(e.r32(ebx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = ebp;
    if (!zf) { e.tick(); goto L_583fe0; }
L_583ff2:;
    ecx = e.r32(edi + 0x4u);
    eax = e.r32(ecx);
    e.w32(ecx, ecx);
    ecx = e.r32(edi + 0x4u);
    e.w32(ecx + 0x4u, ecx);
    { u32 A = eax, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(edi + 0x8u, 0x0u);
    if (zf) goto L_584022;
    goto L_584010;
L_584010:;
    ebp = e.r32(eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x584018u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    { u32 A = ebp, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = ebp;
    if (!zf) { e.tick(); goto L_584010; }
L_584022:;
    ecx = e.r32(esi + 0x4u);
    eax = e.r32(ecx);
    e.w32(ecx, ecx);
    ecx = e.r32(esi + 0x4u);
    e.w32(ecx + 0x4u, ecx);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(esi + 0x8u, 0x0u);
    if (zf) goto L_584052;
    goto L_584040;
L_584040:;
    edi = e.r32(eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x584048u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = edi;
    if (!zf) { e.tick(); goto L_584040; }
L_584052:;
    ebp = e.sr32(esp + 0x10u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
L_584059:;
    e.w8(ebp + 0x2c4u, 0x0u);
    s0 = ld(e.rf(ebp + 0x558u));
    s1 = 0.0;
    ecx = esp + 0x8u;
    s0 = xadd<PC>(s0, s1);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(ebp + 0x1b8u);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0xcu, st32(s1));
    s1 = ld(e.rf(ebp + 0x55cu));
    s1 = xadd<PC>(s1, s0);
    e.swf(esp + 0x10u, st32(s1));
    s0 = xadd<PC>(s0, ld(e.rf(ebp + 0x560u)));
    e.swf(esp + 0x14u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x584096u); CallRet r = e.call(0xaa8240u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_SetResolvedPosition
    ecx = e.r32(ebp + 0x1b8u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    edx = ebp + 0x40u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5840a7u); CallRet r = e.call(0xaa6bc0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_SetListenerFields
    ebp = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x585ff0 STL_MissionObjectivePair_DestroyStrings: 38 lenh exe, ret 0x0
template <int PC, class E> CallRet l_585ff0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc6fb98u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.sw32(esp + 0x4u, esi);
    eax = e.r32(esi + 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, 0x0u);
    if (zf) goto L_586032;
    ecx = e.r32(esi + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58602bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x586032u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_586032:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, 0xffffffffu);
    if (zf) goto L_586056;
    esi = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58604fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x586056u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_586056:;
    ecx = e.sr32(esp + 0x8u);
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x58b000 STL_MissionScalarTree_EraseRange_0058b000: 76 lenh exe, ret 0x14
template <int PC, class E> CallRet l_58b000(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x20u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    esi = ecx;
    eax = e.r32(esi + 0x4u);
    ebp = e.r32(eax);
    if (zf) goto L_58b01a;
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_58b01f;
L_58b01a:;
    { e.retslot(esp - 4, 0x58b01fu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58b01f:;
    ebx = e.sr32(esp + 0x24u);
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_58b080;
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebp = e.r32(esi + 0x4u);
    if (zf) goto L_58b036;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_58b03b;
L_58b036:;
    { e.retslot(esp - 4, 0x58b03bu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58b03b:;
    { u32 A = e.sr32(esp + 0x2cu), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_58b080;
    ecx = e.r32(esi + 0x4u);
    edx = e.r32(ecx + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58b04fu); CallRet r = e.call(0x582c80u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_MissionScalarTree_EraseSubtree_00582c80
    eax = e.r32(esi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(esi + 0x4u);
    e.w32(esi + 0x8u, 0x0u);
    e.w32(eax, eax);
    eax = e.r32(esi + 0x4u);
    e.w32(eax + 0x8u, eax);
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(eax);
    eax = e.sr32(esp + 0x1cu);
    edi = e.sr32(esp); esp += 4;
    e.w32(eax, esi);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.w32(eax + 0x4u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
L_58b080:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_58b08a;
    { u32 A = edi, B = (u32)(e.sr32(esp + 0x28u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_58b08f;
L_58b08a:;
    { e.retslot(esp - 4, 0x58b08fu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58b08f:;
    { u32 A = ebx, B = (u32)(e.sr32(esp + 0x2cu)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_58b0b6;
    ecx = esp + 0x20u;
    { e.retslot(esp - 4, 0x58b09eu); CallRet r = e.call(0x57f5f0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58b0acu); CallRet r = e.call(0x58a3a0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // 
    ebx = e.sr32(esp + 0x24u);
    edi = e.sr32(esp + 0x20u);
    e.tick(); goto L_58b080;
L_58b0b6:;
    eax = e.sr32(esp + 0x1cu);
    e.w32(eax, edi);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.w32(eax + 0x4u, ebx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
}

// 0x58bdf0 BSP_MainMenu_StartSelectedMission: 162 lenh exe, ret 0x0
template <int PC, class E> CallRet l_58bdf0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.fs_r32(0u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc700c8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x1cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x58be11u); CallRet r = e.call(0x5806a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_MainMenu_GetSelectedMission
    esi = eax;
    ecx = esi;
    { e.retslot(esp - 4, 0x58be1au); CallRet r = e.call(0x5c27e0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_MissionRecord_SideIndex
    eax = eax * 0x154u;
    edi = e.r32(0xe188a8u);
    edi = (u32)(edi + 0x2198u);
    ebx = 0u;
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = eax + esi + 0xb8u;
    if (zf) goto L_58be5c;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58be45u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_58be5c;
    eax = e.r32(edi);
    ecx = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58be59u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_58be5c:;
    eax = e.r32(esi + 0x24u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_58be68;
    eax = 0xe19504u;
L_58be68:;
    ecx = e.r32(0xe188a8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58be75u); CallRet r = e.call(0x4e2770u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Game_SetPendingScene
    e.sw32(esp + 0x14u, ebx);
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    e.sw32(esp + 0x20u, ebx);
    e.sw32(esp + 0x24u, ebx);
    e.sw8(esp + 0x28u, 0x1u);
    ebp = (u32)(ebp + 0x64u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    e.sw32(esp + 0x38u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58be9fu); CallRet r = e.call(0x506c80u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_StringVector_Assign
    edi = esi + 0x8u;
    edx = esp + 0x20u;
    { u32 A = edx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_58bed0;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58beb6u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_58bed0;
    eax = e.sr32(esp + 0x20u);
    ecx = e.r32(edi + 0x4u);
    edx = e.sr32(esp + 0x24u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58becdu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_58bed0:;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(esi + 0x20cu));
    ecx = esp + 0x10u;
    e.sw8(esp + 0x28u, (u8)eax);
    { e.retslot(esp - 4, 0x58bee3u); CallRet r = e.call(0x57d060u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_LoadingScreen_SetMissionText
    edi = e.r32(0xe188a8u);
    edi = (u32)(edi + 0x6b8u);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_58bf16;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58beffu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_58bf16;
    eax = e.r32(edi);
    ecx = e.r32(esi + 0x4u);
    edx = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58bf13u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_58bf16:;
    ecx = esi;
    { e.retslot(esp - 4, 0x58bf1du); CallRet r = e.call(0x5c27e0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // BSP_MissionRecord_SideIndex
    edx = eax;
    ecx = esi;
    { e.retslot(esp - 4, 0x58bf26u); CallRet r = e.call(0x626930u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_MissionStats_ResetForMission
    eax = e.r32(esi + 0xb4u);
    { u32 A = eax, B = (u32)(0x3u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_58bf3f;
    ecx = e.r32(0xe188a8u);
    e.w32(ecx + 0x6acu, eax);
    goto L_58bf5e;
L_58bf3f:;
    edx = e.r32(0xe198acu);
    eax = e.r32(edx + 0x58u);
    { u8 A = e.r8(eax + 0x5cu), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_58bf5e;
    eax = e.r32(0xe188a8u);
    ecx = e.r32(eax + 0x6b0u);
    e.w32(eax + 0x6acu, ecx);
L_58bf5e:;
    ecx = e.r32(0xe198acu);
    edx = e.r32(ecx + 0x58u);
    { u8 A = e.r8(edx + 0x5cu), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_58bf8e;
    ecx = e.r32(0xe188a8u);
    ecx = (u32)(ecx + 0x650u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58bf7eu); CallRet r = e.call(0x7f8d60u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_58bf8e;
    { e.retslot(esp - 4, 0x58bf87u); CallRet r = e.call(0x425c20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ProfileManager_GetSingleton
    ecx = eax;
    { e.retslot(esp - 4, 0x58bf8eu); CallRet r = e.call(0x437c70u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_ProfileManager_ClearCheckpointAndRewrite
L_58bf8e:;
    { e.retslot(esp - 4, 0x58bf93u); CallRet r = e.call(0x439020u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_Game_RequestMissionStart
    s0 = 0.0;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58bf9eu); CallRet r = e.call(0x4bec00u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_InputManager_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58bfa5u); CallRet r = e.call(0xa92c40u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_InputManager_Update
    ecx = e.r32(0xe1aed4u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_58bfe3;
    eax = e.r32(0xe188a8u);
    { u32 A = e.r32(eax + 0x1fe4u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_58bfe3;
    edx = e.r32(0xe198acu);
    eax = e.r32(edx + 0x58u);
    edx = (u32)e.r8(eax + 0x5cu);
    eax = 0u;
    { u32 A = e.r32(0xe08874u), B = (u32)(0x8u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = (eax & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    eax = eax * 4 + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58bfe3u); CallRet r = e.call(0x753810u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_MetricsSystem_ReportMissionStart
L_58bfe3:;
    ecx = esp + 0x10u;
    e.sw32(esp + 0x34u, 0xffffffffu);
    { e.retslot(esp - 4, 0x58bff4u); CallRet r = e.call(0x4d2a80u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_Game_ClearPendingMissionName
    ecx = e.sr32(esp + 0x2cu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x28u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x58d9e0 BSP_MainMenuScreen_BuildMissionMapIcons: 1561 lenh exe, ret 0x4
template <int PC, class E> CallRet l_58d9e0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc703b0u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x78u);
    { u8 A = e.sr8(ebp + 0x8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x14u, esi);
    if (zf) goto L_58da65;
    ecx = e.r32(esi + 0x314u);
    { e.retslot(esp - 4, 0x58da18u); CallRet r = e.call(0xaa83f0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(esi + 0x310u);
    { e.retslot(esp - 4, 0x58da23u); CallRet r = e.call(0xaa83f0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(esi + 0x320u);
    { e.retslot(esp - 4, 0x58da2eu); CallRet r = e.call(0xaa83f0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(esi + 0x31cu);
    { e.retslot(esp - 4, 0x58da39u); CallRet r = e.call(0xaa83f0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(esi + 0x318u);
    { e.retslot(esp - 4, 0x58da44u); CallRet r = e.call(0xaa83f0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    e.w32(esi + 0x330u, 0x0u);
L_58da4e:;
    ecx = e.sr32(esp + 0x84u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_58da65:;
    eax = e.r32(0xe198acu);
    esi = e.r32(eax + 0x5cu);
    eax = e.r32(esi + 0x18u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_58da8f;
    ecx = e.r32(esi + 0x1cu);
    ecx = (u32)(ecx - eax);
    eax = 0x4ec4ec4fu;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 4); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) goto L_58da94;
L_58da8f:;
    { e.retslot(esp - 4, 0x58da94u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58da94:;
    eax = e.r32(esi + 0x18u);
    eax = (u32)(eax + 0x34u);
    esi = e.r32(eax + 0x28u);
    { u32 A = esi, B = (u32)(e.r32(eax + 0x2cu)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    edi = eax + 0x24u;
    e.sw32(esp + 0x10u, 0x1u);
    e.sw32(esp + 0x18u, edi);
    if ((cf||zf)) goto L_58dab6;
    { e.retslot(esp - 4, 0x58dab6u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58dab6:;
    ebx = esi;
    e.sw32(esp + 0x44u, ebx);
L_58dac0:;
    esi = e.r32(edi + 0x8u);
    { u32 A = e.r32(edi + 0x4u), B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_58dacd;
    { e.retslot(esp - 4, 0x58dacdu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58dacd:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_58dad6;
    { e.retslot(esp - 4, 0x58dad6u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58dad6:;
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_58de17;
    { u32 A = ebx, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_58dae8;
    { e.retslot(esp - 4, 0x58dae8u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58dae8:;
    eax = e.sr32(esp + 0x14u);
    ecx = e.r32(eax + 0x314u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(eax + 0x114u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58dafeu); CallRet r = e.call(0xaab4c0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_CloneSubtree
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = eax;
    ebx = 0u;
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    e.sw32(esp + 0x24u, esi);
    e.sw32(esp + 0x28u, ebx);
    e.sw32(esp + 0x2cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58db1bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_58db39;
    edx = e.sr32(esp + 0x20u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xced1bcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58db36u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_58db39:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x11u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    e.sw32(esp + 0x94u, ebx);
    e.sw32(esp + 0x38u, ebx);
    e.sw32(esp + 0x3cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58db55u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x34u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_58db73;
    eax = e.sr32(esp + 0x30u);
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcefba4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58db70u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_58db73:;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x54u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    e.sw8(esp + 0x94u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58db8eu); CallRet r = e.call(0x4263b0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ConcatInt
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x4cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x94u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58dba7u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = e.r32(esi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x2cu);
    ecx = esi;
    e.sw8(esp + 0x90u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58dbb9u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.sr32(esp + 0x4cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x2u);
    if (zf) goto L_58dbe0;
    ecx = e.sr32(esp + 0x48u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58dbd9u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58dbe0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58dbe0:;
    ecx = e.sr32(esp + 0x54u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x1u);
    if (zf) goto L_58dc07;
    eax = e.sr32(esp + 0x50u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58dc00u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58dc07u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58dc07:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x0u);
    if (zf) goto L_58dc2a;
    eax = e.sr32(esp + 0x30u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58dc23u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58dc2au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58dc2a:;
    { u32 A = e.sr32(esp + 0x24u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x8cu, 0xffffffffu);
    if (zf) goto L_58dc56;
    eax = e.sr32(esp + 0x20u);
    ecx = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58dc4fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58dc56u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58dc56:;
    ebx = e.sr32(esp + 0x44u);
    ebx = (u32)(ebx + 0x6cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58dc65u); CallRet r = e.call(0xaa7dc0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_SetLocalPositionAndBounds
    esi = e.sr32(esp + 0x14u);
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x70u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58dc76u); CallRet r = e.call(0x43dca0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.r32(esi + 0x314u);
    ecx = e.r32(esi + 0x118u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58dc88u); CallRet r = e.call(0xaab4c0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_CloneSubtree
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    esi = eax;
    e.sw32(esp + 0x30u, edi);
    e.sw32(esp + 0x34u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58dca1u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x2cu);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_58dcbf;
    ecx = e.sr32(esp + 0x28u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xced1bcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58dcbcu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_58dcbf:;
    eax = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    e.sw32(esp + 0x94u, 0x4u);
    e.sw32(esp + 0x40u, eax);
    e.sw32(esp + 0x44u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58dce1u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x3cu);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_58dcff;
    edx = e.sr32(esp + 0x38u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcefb90u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58dcfcu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_58dcff:;
    eax = e.sr32(esp + 0x10u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    e.sw8(esp + 0x94u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58dd1au); CallRet r = e.call(0x4263b0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ConcatInt
    edx = esp + 0x28u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x94u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58dd33u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = e.r32(esi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x2cu);
    ecx = esi;
    e.sw8(esp + 0x90u, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58dd45u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.sr32(esp + 0x5cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x6u);
    if (zf) goto L_58dd6c;
    ecx = e.sr32(esp + 0x58u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58dd65u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58dd6cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58dd6c:;
    ecx = e.sr32(esp + 0x64u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x5u);
    if (zf) goto L_58dd93;
    eax = e.sr32(esp + 0x60u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58dd8cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58dd93u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58dd93:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x4u);
    if (zf) goto L_58ddb6;
    eax = e.sr32(esp + 0x38u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58ddafu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58ddb6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58ddb6:;
    { u32 A = e.sr32(esp + 0x2cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x8cu, 0xffffffffu);
    if (zf) goto L_58dde3;
    ecx = e.sr32(esp + 0x28u);
    edx = e.sr32(esp + 0x2cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58dddcu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58dde3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58dde3:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58ddebu); CallRet r = e.call(0xaa7dc0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_SetLocalPositionAndBounds
    eax = e.sr32(esp + 0x18u);
    ecx = e.sr32(esp + 0x44u);
    { u32 A = ecx, B = (u32)(e.r32(eax + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_58ddfd;
    { e.retslot(esp - 4, 0x58ddfdu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58ddfd:;
    e.sw32(esp + 0x44u, (u32)(e.sr32(esp + 0x44u) + 0x434u));
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) + 0x1u));
    edi = e.sr32(esp + 0x18u);
    ebx = e.sr32(esp + 0x44u);
    e.tick(); goto L_58dac0;
L_58de17:;
    edx = e.r32(0xe198acu);
    esi = e.r32(edx + 0x5cu);
    eax = e.r32(esi + 0x18u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_58de42;
    ecx = e.r32(esi + 0x1cu);
    ecx = (u32)(ecx - eax);
    eax = 0x4ec4ec4fu;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 4); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = eax, B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) goto L_58de47;
L_58de42:;
    { e.retslot(esp - 4, 0x58de47u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58de47:;
    eax = e.r32(esi + 0x18u);
    eax = (u32)(eax + 0x68u);
    esi = e.r32(eax + 0x28u);
    { u32 A = esi, B = (u32)(e.r32(eax + 0x2cu)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    edi = eax + 0x24u;
    e.sw32(esp + 0x10u, 0x1u);
    e.sw32(esp + 0x18u, edi);
    if ((cf||zf)) goto L_58de69;
    { e.retslot(esp - 4, 0x58de69u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58de69:;
    ebx = esi;
    e.sw32(esp + 0x44u, ebx);
L_58de70:;
    esi = e.r32(edi + 0x8u);
    { u32 A = e.r32(edi + 0x4u), B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_58de7d;
    { e.retslot(esp - 4, 0x58de7du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58de7d:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_58de86;
    { e.retslot(esp - 4, 0x58de86u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58de86:;
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_58e227;
    { u32 A = ebx, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_58de98;
    { e.retslot(esp - 4, 0x58de98u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58de98:;
    eax = e.sr32(esp + 0x14u);
    ecx = e.r32(eax + 0x310u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(eax + 0x114u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58deaeu); CallRet r = e.call(0xaab4c0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_CloneSubtree
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = eax;
    esi = 0u;
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    e.sw32(esp + 0x24u, edi);
    e.sw32(esp + 0x38u, esi);
    e.sw32(esp + 0x3cu, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58decbu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebx = e.sr32(esp + 0x34u);
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_58dee9;
    edx = e.sr32(esp + 0x30u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xced1bcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58dee6u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_58dee9:;
    eax = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x11u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    e.sw32(esp + 0x94u, 0x8u);
    e.sw32(esp + 0x40u, eax);
    e.sw32(esp + 0x44u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58df0bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x3cu);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_58df29;
    eax = e.sr32(esp + 0x38u);
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcefba4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58df26u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_58df29:;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x5cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    e.sw8(esp + 0x94u, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58df44u); CallRet r = e.call(0x4263b0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ConcatInt
    ecx = esp + 0x30u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x64u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x94u, 0xau);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58df5du); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = e.r32(edi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x2cu);
    ecx = edi;
    e.sw8(esp + 0x90u, 0xbu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58df6fu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.sr32(esp + 0x64u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0xau);
    if (zf) goto L_58df96;
    ecx = e.sr32(esp + 0x60u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58df8fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58df96u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58df96:;
    ecx = e.sr32(esp + 0x5cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x9u);
    if (zf) goto L_58dfbd;
    eax = e.sr32(esp + 0x58u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58dfb6u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58dfbdu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58dfbd:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x8u);
    if (zf) goto L_58dfe0;
    eax = e.sr32(esp + 0x38u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58dfd9u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58dfe0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58dfe0:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x8cu, 0xffffffffu);
    if (zf) goto L_58e006;
    eax = e.sr32(esp + 0x30u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58dfffu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e006u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58e006:;
    eax = e.sr32(esp + 0x44u);
    eax = (u32)(eax + 0x6cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58e015u); CallRet r = e.call(0xaa7dc0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_SetLocalPositionAndBounds
    ebx = e.sr32(esp + 0x14u);
    eax = e.r32(ebx + 0x94u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    esi = ebx + 0x90u;
    if (!zf) goto L_58e02d;
    edx = 0u;
    goto L_58e035;
L_58e02d:;
    edx = e.r32(esi + 0x8u);
    edx = (u32)(edx - eax);
    { u32 A = edx; u32 R = (u32)((i32)A >> 2); edx = R; }
L_58e035:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_58e052;
    ecx = e.r32(esi + 0xcu);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); ecx = R; }
    { u32 A = edx, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_58e052;
    eax = e.r32(esi + 0x8u);
    e.w32(eax, edi);
    eax = (u32)(eax + 0x4u);
    e.w32(esi + 0x8u, eax);
    goto L_58e074;
L_58e052:;
    edi = e.r32(esi + 0x8u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_58e05e;
    { e.retslot(esp - 4, 0x58e05eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58e05e:;
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x84u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x58e074u); CallRet r = e.call(0x43db60u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
L_58e074:;
    eax = e.r32(ebx + 0x310u);
    ecx = e.r32(ebx + 0x118u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58e086u); CallRet r = e.call(0xaab4c0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_CloneSubtree
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    esi = eax;
    e.sw32(esp + 0x28u, edi);
    e.sw32(esp + 0x2cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58e09fu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebx = e.sr32(esp + 0x24u);
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_58e0bd;
    ecx = e.sr32(esp + 0x20u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xced1bcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e0bau); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_58e0bd:;
    eax = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    e.sw32(esp + 0x94u, 0xcu);
    e.sw32(esp + 0x30u, eax);
    e.sw32(esp + 0x34u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58e0dfu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x2cu);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_58e0fd;
    edx = e.sr32(esp + 0x28u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcefb90u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e0fau); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_58e0fd:;
    eax = e.sr32(esp + 0x10u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    e.sw8(esp + 0x94u, 0xdu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58e118u); CallRet r = e.call(0x4263b0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ConcatInt
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x94u, 0xeu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58e131u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = e.r32(esi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x2cu);
    ecx = esi;
    e.sw8(esp + 0x90u, 0xfu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58e143u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.sr32(esp + 0x54u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0xeu);
    if (zf) goto L_58e16a;
    ecx = e.sr32(esp + 0x50u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e163u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e16au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58e16a:;
    ecx = e.sr32(esp + 0x4cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0xdu);
    if (zf) goto L_58e191;
    eax = e.sr32(esp + 0x48u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e18au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e191u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58e191:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0xcu);
    if (zf) goto L_58e1b4;
    eax = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e1adu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e1b4u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58e1b4:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x8cu, 0xffffffffu);
    if (zf) goto L_58e1da;
    ecx = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e1d3u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e1dau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58e1da:;
    edi = e.sr32(esp + 0x44u);
    eax = edi + 0x6cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58e1e9u); CallRet r = e.call(0xaa7dc0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_SetLocalPositionAndBounds
    s0 = 1.0;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x88u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e1ffu); CallRet r = e.call(eax, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // 
    ecx = e.sr32(esp + 0x18u);
    { u32 A = edi, B = (u32)(e.r32(ecx + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_58e20d;
    { e.retslot(esp - 4, 0x58e20du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58e20d:;
    edi = (u32)(edi + 0x434u);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) + 0x1u));
    e.sw32(esp + 0x44u, edi);
    ebx = edi;
    edi = e.sr32(esp + 0x18u);
    e.tick(); goto L_58de70;
L_58e227:;
    edx = e.r32(0xe198acu);
    esi = e.r32(edx + 0x5cu);
    eax = e.r32(esi + 0x18u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_58e24f;
    ecx = e.r32(esi + 0x1cu);
    ecx = (u32)(ecx - eax);
    eax = 0x4ec4ec4fu;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 4); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    { u32 A = eax, B = (u32)(edx); u32 R = (u32)(A + B); zf = R == 0; eax = R; (void)R; }
    if (!zf) goto L_58e254;
L_58e24f:;
    { e.retslot(esp - 4, 0x58e254u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58e254:;
    esi = e.r32(esi + 0x18u);
    edi = esi + 0x24u;
    esi = e.r32(edi + 0x4u);
    { u32 A = esi, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x10u, 0x1u);
    e.sw32(esp + 0x18u, edi);
    if ((cf||zf)) goto L_58e273;
    { e.retslot(esp - 4, 0x58e273u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58e273:;
    ebx = esi;
    e.sw32(esp + 0x44u, ebx);
L_58e280:;
    esi = e.r32(edi + 0x8u);
    { u32 A = e.r32(edi + 0x4u), B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_58e28d;
    { e.retslot(esp - 4, 0x58e28du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58e28d:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_58e296;
    { e.retslot(esp - 4, 0x58e296u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58e296:;
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_58e623;
    { u32 A = ebx, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_58e2a8;
    { e.retslot(esp - 4, 0x58e2a8u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58e2a8:;
    eax = e.sr32(esp + 0x14u);
    ecx = e.r32(eax + 0x320u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(eax + 0x114u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58e2beu); CallRet r = e.call(0xaab4c0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_CloneSubtree
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = eax;
    esi = 0u;
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    e.sw32(esp + 0x24u, edi);
    e.sw32(esp + 0x38u, esi);
    e.sw32(esp + 0x3cu, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58e2dbu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebx = e.sr32(esp + 0x34u);
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_58e2f9;
    edx = e.sr32(esp + 0x30u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xced1bcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e2f6u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_58e2f9:;
    eax = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x11u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    e.sw32(esp + 0x94u, 0x10u);
    e.sw32(esp + 0x40u, eax);
    e.sw32(esp + 0x44u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58e31bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x3cu);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_58e339;
    eax = e.sr32(esp + 0x38u);
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcefba4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e336u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_58e339:;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x5cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    e.sw8(esp + 0x94u, 0x11u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58e354u); CallRet r = e.call(0x4263b0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ConcatInt
    ecx = esp + 0x30u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x64u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x94u, 0x12u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58e36du); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = e.r32(edi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x2cu);
    ecx = edi;
    e.sw8(esp + 0x90u, 0x13u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58e37fu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.sr32(esp + 0x64u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x12u);
    if (zf) goto L_58e3a6;
    ecx = e.sr32(esp + 0x60u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e39fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e3a6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58e3a6:;
    ecx = e.sr32(esp + 0x5cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x11u);
    if (zf) goto L_58e3cd;
    eax = e.sr32(esp + 0x58u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e3c6u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e3cdu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58e3cd:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x10u);
    if (zf) goto L_58e3f0;
    eax = e.sr32(esp + 0x38u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e3e9u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e3f0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58e3f0:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x8cu, 0xffffffffu);
    if (zf) goto L_58e416;
    eax = e.sr32(esp + 0x30u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e40fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e416u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58e416:;
    eax = e.sr32(esp + 0x44u);
    eax = (u32)(eax + 0x6cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58e425u); CallRet r = e.call(0xaa7dc0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_SetLocalPositionAndBounds
    ebx = e.sr32(esp + 0x14u);
    eax = e.r32(ebx + 0xb4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    esi = ebx + 0xb0u;
    if (!zf) goto L_58e43d;
    edx = 0u;
    goto L_58e445;
L_58e43d:;
    edx = e.r32(esi + 0x8u);
    edx = (u32)(edx - eax);
    { u32 A = edx; u32 R = (u32)((i32)A >> 2); edx = R; }
L_58e445:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_58e462;
    ecx = e.r32(esi + 0xcu);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); ecx = R; }
    { u32 A = edx, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_58e462;
    eax = e.r32(esi + 0x8u);
    e.w32(eax, edi);
    eax = (u32)(eax + 0x4u);
    e.w32(esi + 0x8u, eax);
    goto L_58e484;
L_58e462:;
    edi = e.r32(esi + 0x8u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_58e46e;
    { e.retslot(esp - 4, 0x58e46eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58e46e:;
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x84u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x58e484u); CallRet r = e.call(0x43db60u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
L_58e484:;
    eax = e.r32(ebx + 0x320u);
    ecx = e.r32(ebx + 0x118u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58e496u); CallRet r = e.call(0xaab4c0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_CloneSubtree
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    esi = eax;
    e.sw32(esp + 0x28u, edi);
    e.sw32(esp + 0x2cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58e4afu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebx = e.sr32(esp + 0x24u);
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_58e4cd;
    ecx = e.sr32(esp + 0x20u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xced1bcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e4cau); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_58e4cd:;
    eax = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    e.sw32(esp + 0x94u, 0x14u);
    e.sw32(esp + 0x30u, eax);
    e.sw32(esp + 0x34u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58e4efu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x2cu);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_58e50d;
    edx = e.sr32(esp + 0x28u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcefb90u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e50au); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_58e50d:;
    eax = e.sr32(esp + 0x10u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    e.sw8(esp + 0x94u, 0x15u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58e528u); CallRet r = e.call(0x4263b0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ConcatInt
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x94u, 0x16u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58e541u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = e.r32(esi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x2cu);
    ecx = esi;
    e.sw8(esp + 0x90u, 0x17u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58e553u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.sr32(esp + 0x54u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x16u);
    if (zf) goto L_58e57a;
    ecx = e.sr32(esp + 0x50u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e573u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e57au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58e57a:;
    ecx = e.sr32(esp + 0x4cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x15u);
    if (zf) goto L_58e5a1;
    eax = e.sr32(esp + 0x48u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e59au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e5a1u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58e5a1:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x14u);
    if (zf) goto L_58e5c4;
    eax = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e5bdu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e5c4u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58e5c4:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x8cu, 0xffffffffu);
    if (zf) goto L_58e5ea;
    ecx = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e5e3u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e5eau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58e5ea:;
    edi = e.sr32(esp + 0x44u);
    eax = edi + 0x6cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58e5f9u); CallRet r = e.call(0xaa7dc0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_SetLocalPositionAndBounds
    edx = e.sr32(esp + 0x18u);
    { u32 A = edi, B = (u32)(e.r32(edx + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_58e607;
    { e.retslot(esp - 4, 0x58e607u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58e607:;
    edi = (u32)(edi + 0x434u);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) + 0x1u));
    e.sw32(esp + 0x44u, edi);
    edi = e.sr32(esp + 0x18u);
    ebx = e.sr32(esp + 0x44u);
    e.tick(); goto L_58e280;
L_58e623:;
    eax = e.r32(0xe198acu);
    esi = e.r32(eax + 0x5cu);
    eax = e.r32(esi + 0x18u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_58e64d;
    ecx = e.r32(esi + 0x1cu);
    ecx = (u32)(ecx - eax);
    eax = 0x4ec4ec4fu;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 4); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = eax, B = (u32)(0x3u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) goto L_58e652;
L_58e64d:;
    { e.retslot(esp - 4, 0x58e652u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58e652:;
    eax = e.r32(esi + 0x18u);
    eax = (u32)(eax + 0x9cu);
    esi = e.r32(eax + 0x28u);
    { u32 A = esi, B = (u32)(e.r32(eax + 0x2cu)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    edi = eax + 0x24u;
    e.sw32(esp + 0x10u, 0x1u);
    e.sw32(esp + 0x18u, edi);
    if ((cf||zf)) goto L_58e676;
    { e.retslot(esp - 4, 0x58e676u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58e676:;
    ebx = esi;
    e.sw32(esp + 0x44u, ebx);
L_58e680:;
    esi = e.r32(edi + 0x8u);
    { u32 A = e.r32(edi + 0x4u), B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_58e68d;
    { e.retslot(esp - 4, 0x58e68du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58e68d:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_58e696;
    { e.retslot(esp - 4, 0x58e696u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58e696:;
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_58ea23;
    { u32 A = ebx, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_58e6a8;
    { e.retslot(esp - 4, 0x58e6a8u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58e6a8:;
    eax = e.sr32(esp + 0x14u);
    ecx = e.r32(eax + 0x31cu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(eax + 0x114u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58e6beu); CallRet r = e.call(0xaab4c0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_CloneSubtree
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = eax;
    esi = 0u;
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    e.sw32(esp + 0x24u, edi);
    e.sw32(esp + 0x38u, esi);
    e.sw32(esp + 0x3cu, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58e6dbu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebx = e.sr32(esp + 0x34u);
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_58e6f9;
    edx = e.sr32(esp + 0x30u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xced1bcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e6f6u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_58e6f9:;
    eax = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x11u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    e.sw32(esp + 0x94u, 0x18u);
    e.sw32(esp + 0x40u, eax);
    e.sw32(esp + 0x44u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58e71bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x3cu);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_58e739;
    eax = e.sr32(esp + 0x38u);
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcefba4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e736u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_58e739:;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x5cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    e.sw8(esp + 0x94u, 0x19u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58e754u); CallRet r = e.call(0x4263b0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ConcatInt
    ecx = esp + 0x30u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x64u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x94u, 0x1au);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58e76du); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = e.r32(edi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x2cu);
    ecx = edi;
    e.sw8(esp + 0x90u, 0x1bu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58e77fu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.sr32(esp + 0x64u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x1au);
    if (zf) goto L_58e7a6;
    ecx = e.sr32(esp + 0x60u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e79fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e7a6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58e7a6:;
    ecx = e.sr32(esp + 0x5cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x19u);
    if (zf) goto L_58e7cd;
    eax = e.sr32(esp + 0x58u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e7c6u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e7cdu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58e7cd:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x18u);
    if (zf) goto L_58e7f0;
    eax = e.sr32(esp + 0x38u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e7e9u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e7f0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58e7f0:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x8cu, 0xffffffffu);
    if (zf) goto L_58e816;
    eax = e.sr32(esp + 0x30u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e80fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e816u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58e816:;
    eax = e.sr32(esp + 0x44u);
    eax = (u32)(eax + 0x6cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58e825u); CallRet r = e.call(0xaa7dc0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_SetLocalPositionAndBounds
    ebx = e.sr32(esp + 0x14u);
    eax = e.r32(ebx + 0xd4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    esi = ebx + 0xd0u;
    if (!zf) goto L_58e83d;
    edx = 0u;
    goto L_58e845;
L_58e83d:;
    edx = e.r32(esi + 0x8u);
    edx = (u32)(edx - eax);
    { u32 A = edx; u32 R = (u32)((i32)A >> 2); edx = R; }
L_58e845:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_58e862;
    ecx = e.r32(esi + 0xcu);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); ecx = R; }
    { u32 A = edx, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_58e862;
    eax = e.r32(esi + 0x8u);
    e.w32(eax, edi);
    eax = (u32)(eax + 0x4u);
    e.w32(esi + 0x8u, eax);
    goto L_58e884;
L_58e862:;
    edi = e.r32(esi + 0x8u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_58e86e;
    { e.retslot(esp - 4, 0x58e86eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58e86e:;
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x84u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x58e884u); CallRet r = e.call(0x43db60u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
L_58e884:;
    eax = e.r32(ebx + 0x31cu);
    ecx = e.r32(ebx + 0x118u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58e896u); CallRet r = e.call(0xaab4c0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_CloneSubtree
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    esi = eax;
    e.sw32(esp + 0x28u, edi);
    e.sw32(esp + 0x2cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58e8afu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebx = e.sr32(esp + 0x24u);
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_58e8cd;
    ecx = e.sr32(esp + 0x20u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xced1bcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e8cau); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_58e8cd:;
    eax = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    e.sw32(esp + 0x94u, 0x1cu);
    e.sw32(esp + 0x30u, eax);
    e.sw32(esp + 0x34u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58e8efu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x2cu);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_58e90d;
    edx = e.sr32(esp + 0x28u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcefb90u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e90au); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_58e90d:;
    eax = e.sr32(esp + 0x10u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    e.sw8(esp + 0x94u, 0x1du);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58e928u); CallRet r = e.call(0x4263b0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ConcatInt
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x94u, 0x1eu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58e941u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = e.r32(esi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x2cu);
    ecx = esi;
    e.sw8(esp + 0x90u, 0x1fu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58e953u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.sr32(esp + 0x54u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x1eu);
    if (zf) goto L_58e97a;
    ecx = e.sr32(esp + 0x50u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e973u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e97au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58e97a:;
    ecx = e.sr32(esp + 0x4cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x1du);
    if (zf) goto L_58e9a1;
    eax = e.sr32(esp + 0x48u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e99au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e9a1u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58e9a1:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x1cu);
    if (zf) goto L_58e9c4;
    eax = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e9bdu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e9c4u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58e9c4:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x8cu, 0xffffffffu);
    if (zf) goto L_58e9ea;
    ecx = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e9e3u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58e9eau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58e9ea:;
    edi = e.sr32(esp + 0x44u);
    eax = edi + 0x6cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58e9f9u); CallRet r = e.call(0xaa7dc0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_SetLocalPositionAndBounds
    edx = e.sr32(esp + 0x18u);
    { u32 A = edi, B = (u32)(e.r32(edx + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_58ea07;
    { e.retslot(esp - 4, 0x58ea07u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58ea07:;
    edi = (u32)(edi + 0x434u);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) + 0x1u));
    e.sw32(esp + 0x44u, edi);
    edi = e.sr32(esp + 0x18u);
    ebx = e.sr32(esp + 0x44u);
    e.tick(); goto L_58e680;
L_58ea23:;
    eax = e.r32(0xe198acu);
    esi = e.r32(eax + 0x5cu);
    eax = e.r32(esi + 0x18u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_58ea4d;
    ecx = e.r32(esi + 0x1cu);
    ecx = (u32)(ecx - eax);
    eax = 0x4ec4ec4fu;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 4); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = eax, B = (u32)(0x4u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) goto L_58ea52;
L_58ea4d:;
    { e.retslot(esp - 4, 0x58ea52u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58ea52:;
    eax = e.r32(esi + 0x18u);
    eax = (u32)(eax + 0xd0u);
    esi = e.r32(eax + 0x28u);
    { u32 A = esi, B = (u32)(e.r32(eax + 0x2cu)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    edi = eax + 0x24u;
    e.sw32(esp + 0x10u, 0x1u);
    e.sw32(esp + 0x18u, edi);
    if ((cf||zf)) goto L_58ea76;
    { e.retslot(esp - 4, 0x58ea76u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58ea76:;
    ebx = esi;
    e.sw32(esp + 0x44u, ebx);
L_58ea80:;
    esi = e.r32(edi + 0x8u);
    { u32 A = e.r32(edi + 0x4u), B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_58ea8d;
    { e.retslot(esp - 4, 0x58ea8du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58ea8d:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_58ea96;
    { e.retslot(esp - 4, 0x58ea96u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58ea96:;
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_58da4e; }
    { u32 A = ebx, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_58eaa8;
    { e.retslot(esp - 4, 0x58eaa8u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58eaa8:;
    eax = e.sr32(esp + 0x14u);
    ecx = e.r32(eax + 0x318u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(eax + 0x114u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58eabeu); CallRet r = e.call(0xaab4c0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_CloneSubtree
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = eax;
    esi = 0u;
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    e.sw32(esp + 0x24u, edi);
    e.sw32(esp + 0x38u, esi);
    e.sw32(esp + 0x3cu, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58eadbu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebx = e.sr32(esp + 0x34u);
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_58eaf9;
    edx = e.sr32(esp + 0x30u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xced1bcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58eaf6u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_58eaf9:;
    eax = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x11u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    e.sw32(esp + 0x94u, 0x20u);
    e.sw32(esp + 0x40u, eax);
    e.sw32(esp + 0x44u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58eb1bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x3cu);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_58eb39;
    eax = e.sr32(esp + 0x38u);
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcefba4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58eb36u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_58eb39:;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x5cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    e.sw8(esp + 0x94u, 0x21u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58eb54u); CallRet r = e.call(0x4263b0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ConcatInt
    ecx = esp + 0x30u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x64u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x94u, 0x22u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58eb6du); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = e.r32(edi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x2cu);
    ecx = edi;
    e.sw8(esp + 0x90u, 0x23u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58eb7fu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.sr32(esp + 0x64u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x22u);
    if (zf) goto L_58eba6;
    ecx = e.sr32(esp + 0x60u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58eb9fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58eba6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58eba6:;
    ecx = e.sr32(esp + 0x5cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x21u);
    if (zf) goto L_58ebcd;
    eax = e.sr32(esp + 0x58u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58ebc6u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58ebcdu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58ebcd:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x20u);
    if (zf) goto L_58ebf0;
    eax = e.sr32(esp + 0x38u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58ebe9u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58ebf0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58ebf0:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x8cu, 0xffffffffu);
    if (zf) goto L_58ec16;
    eax = e.sr32(esp + 0x30u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58ec0fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58ec16u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58ec16:;
    eax = e.sr32(esp + 0x44u);
    eax = (u32)(eax + 0x6cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58ec25u); CallRet r = e.call(0xaa7dc0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_SetLocalPositionAndBounds
    ebx = e.sr32(esp + 0x14u);
    eax = e.r32(ebx + 0xf4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    esi = ebx + 0xf0u;
    if (!zf) goto L_58ec3d;
    edx = 0u;
    goto L_58ec45;
L_58ec3d:;
    edx = e.r32(esi + 0x8u);
    edx = (u32)(edx - eax);
    { u32 A = edx; u32 R = (u32)((i32)A >> 2); edx = R; }
L_58ec45:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_58ec62;
    ecx = e.r32(esi + 0xcu);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); ecx = R; }
    { u32 A = edx, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_58ec62;
    eax = e.r32(esi + 0x8u);
    e.w32(eax, edi);
    eax = (u32)(eax + 0x4u);
    e.w32(esi + 0x8u, eax);
    goto L_58ec84;
L_58ec62:;
    edi = e.r32(esi + 0x8u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_58ec6e;
    { e.retslot(esp - 4, 0x58ec6eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58ec6e:;
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x84u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x58ec84u); CallRet r = e.call(0x43db60u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
L_58ec84:;
    eax = e.r32(ebx + 0x318u);
    ecx = e.r32(ebx + 0x118u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58ec96u); CallRet r = e.call(0xaab4c0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_CloneSubtree
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    esi = eax;
    e.sw32(esp + 0x28u, edi);
    e.sw32(esp + 0x2cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58ecafu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebx = e.sr32(esp + 0x24u);
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_58eccd;
    ecx = e.sr32(esp + 0x20u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xced1bcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58eccau); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_58eccd:;
    eax = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    e.sw32(esp + 0x94u, 0x24u);
    e.sw32(esp + 0x30u, eax);
    e.sw32(esp + 0x34u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58ecefu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x2cu);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_58ed0d;
    edx = e.sr32(esp + 0x28u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcefb90u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58ed0au); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_58ed0d:;
    eax = e.sr32(esp + 0x10u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    e.sw8(esp + 0x94u, 0x25u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58ed28u); CallRet r = e.call(0x4263b0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ConcatInt
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x6cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x94u, 0x26u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x58ed41u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = e.r32(esi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x2cu);
    ecx = esi;
    e.sw8(esp + 0x90u, 0x27u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58ed53u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.sr32(esp + 0x6cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x26u);
    if (zf) goto L_58ed7a;
    ecx = e.sr32(esp + 0x68u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58ed73u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58ed7au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58ed7a:;
    ecx = e.sr32(esp + 0x74u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x25u);
    if (zf) goto L_58eda1;
    eax = e.sr32(esp + 0x70u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58ed9au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58eda1u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58eda1:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x8cu, 0x24u);
    if (zf) goto L_58edc4;
    eax = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58edbdu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58edc4u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58edc4:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x8cu, 0xffffffffu);
    if (zf) goto L_58edea;
    ecx = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58ede3u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58edeau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_58edea:;
    edi = e.sr32(esp + 0x44u);
    eax = edi + 0x6cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x58edf9u); CallRet r = e.call(0xaa7dc0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_SetLocalPositionAndBounds
    s0 = 1.0;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x88u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x58ee0fu); CallRet r = e.call(eax, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // 
    ecx = e.sr32(esp + 0x18u);
    { u32 A = edi, B = (u32)(e.r32(ecx + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_58ee1d;
    { e.retslot(esp - 4, 0x58ee1du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_58ee1d:;
    edi = (u32)(edi + 0x434u);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) + 0x1u));
    e.sw32(esp + 0x44u, edi);
    edi = e.sr32(esp + 0x18u);
    ebx = e.sr32(esp + 0x44u);
    e.tick(); goto L_58ea80;
}

// 0x58ffe0 STL_MissionObjectiveTree_Assign_0058ffe0: 25 lenh exe, ret 0x4
template <int PC, class E> CallRet l_58ffe0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x14u);
    esi = ecx;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_59000c;
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x590004u); CallRet r = e.call(0x58f100u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // STL_MissionObjectiveTree_EraseRange
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x59000cu); CallRet r = e.call(0x58f1d0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_59000c:;
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x591190 STL_MissionScalarTree_DestroyAt10_00591190: 24 lenh exe, ret 0x4
template <int PC, class E> CallRet l_591190(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x10u);
    eax = e.r32(esi + 0x14u);
    ecx = e.r32(eax);
    esi = (u32)(esi + 0x10u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x5911b0u); CallRet r = e.call(0x58ad40u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // STL_MissionScalarTree_EraseRange_0058ad40
    ecx = e.r32(esi + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5911b9u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    eax = 0u;
    e.w32(esi + 0x4u, eax);
    e.w32(esi + 0x8u, eax);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x591f70 STL_MissionNestedCounterTree_Destroy_00591f70: 23 lenh exe, ret 0x0
template <int PC, class E> CallRet l_591f70(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(ecx + 0x8u);
    esp = (u32)(esp - 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx + 0x4u;
    ecx = e.r32(eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x591f8cu); CallRet r = e.call(0x591a30u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // STL_MissionNestedCounterTree_EraseRange_00591a30
    ecx = e.r32(esi + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x591f95u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    eax = 0u;
    e.w32(esi + 0x4u, eax);
    e.w32(esi + 0x8u, eax);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x5920b0 STL_MissionNestedCounterTree_Destroy_005920b0: 23 lenh exe, ret 0x0
template <int PC, class E> CallRet l_5920b0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(ecx + 0x8u);
    esp = (u32)(esp - 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx + 0x4u;
    ecx = e.r32(eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x5920ccu); CallRet r = e.call(0x591c00u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // STL_MissionNestedCounterTree_EraseRange_00591c00
    ecx = e.r32(esi + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5920d5u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    eax = 0u;
    e.w32(esi + 0x4u, eax);
    e.w32(esi + 0x8u, eax);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x592640 BSP_MainMenu_OnPlayMissionPromptResult: 66 lenh exe, ret 0x4
template <int PC, class E> CallRet l_592640(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.fs_r32(0u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc70988u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0x14u);
    { u32 A = e.sr32(esp + 0x24u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    if (!zf) goto L_59271e;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.w8(esi + 0x5cu, 0x1u);
    edi = e.r32(0xe188a8u);
    edi = (u32)(edi + 0x650u);
    { e.retslot(esp - 4, 0x59267cu); CallRet r = e.call(0x5806a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_MainMenu_GetSelectedMission
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x592689u); CallRet r = e.call(0x7fc490u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ProfileCheckpointMap_GetCopy
    ecx = e.sr32(esp + 0x8u);
    edx = e.r32(0xe188a8u);
    e.sw32(esp + 0x24u, 0x0u);
    e.w32(edx + 0x6acu, ecx);
    { e.retslot(esp - 4, 0x5926a6u); CallRet r = e.call(0x437f50u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_VehicleClassRegistry_GetSingleton
    ecx = 0u;
    eax = (u32)(eax + 0x2010u);
    edi = e.sr32(esp); esp += 4;
    edi = edi;
L_5926b0:;
    e.w32(eax - 0x2000u, ecx);
    e.w32(eax, ecx);
    ecx = (u32)(ecx + 0x1u);
    eax = (u32)(eax + 0x4u);
    { u32 A = ecx, B = (u32)(0x800u); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_5926b0; }
    { e.retslot(esp - 4, 0x5926cbu); CallRet r = e.call(0x437f50u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_VehicleClassRegistry_GetSingleton
    ecx = e.sr32(esp + 0xcu);
    edx = e.sr32(esp + 0x8u);
    e.w32(eax + edx * 4 + 0x10u, ecx);
    e.w32(eax + ecx * 4 + 0x2010u, edx);
    ecx = esi;
    { e.retslot(esp - 4, 0x5926e5u); CallRet r = e.call(0x5922f0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_MainMenu_PlaySelectedMission
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0xffffffffu);
    if (zf) goto L_592727;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x592705u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x59270cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    esi = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp + 0x14u);
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x20u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_59271e:;
    e.w8(esi + 0x5cu, 0x0u);
    { e.retslot(esp - 4, 0x592727u); CallRet r = e.call(0x58c010u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_MainMenu_BuildMissionDetailPage
L_592727:;
    ecx = e.sr32(esp + 0x18u);
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x20u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x592ae0 STL_MissionDamageCounterTree_Clear_00592ae0: 16 lenh exe, ret 0x0
template <int PC, class E> CallRet l_592ae0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(eax + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x592af1u); CallRet r = e.call(0x592a20u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_MissionDamageCounterTree_EraseSubtree
    eax = e.r32(esi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(esi + 0x4u);
    e.w32(esi + 0x8u, 0x0u);
    e.w32(eax, eax);
    esi = e.r32(esi + 0x4u);
    e.w32(esi + 0x8u, esi);
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x592f10 STL_MissionDamageCounterTree_EraseRange: 76 lenh exe, ret 0x14
template <int PC, class E> CallRet l_592f10(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x20u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    esi = ecx;
    eax = e.r32(esi + 0x4u);
    ebp = e.r32(eax);
    if (zf) goto L_592f2a;
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_592f2f;
L_592f2a:;
    { e.retslot(esp - 4, 0x592f2fu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_592f2f:;
    ebx = e.sr32(esp + 0x24u);
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_592f90;
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebp = e.r32(esi + 0x4u);
    if (zf) goto L_592f46;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_592f4b;
L_592f46:;
    { e.retslot(esp - 4, 0x592f4bu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_592f4b:;
    { u32 A = e.sr32(esp + 0x2cu), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_592f90;
    ecx = e.r32(esi + 0x4u);
    edx = e.r32(ecx + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x592f5fu); CallRet r = e.call(0x592a20u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_MissionDamageCounterTree_EraseSubtree
    eax = e.r32(esi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(esi + 0x4u);
    e.w32(esi + 0x8u, 0x0u);
    e.w32(eax, eax);
    eax = e.r32(esi + 0x4u);
    e.w32(eax + 0x8u, eax);
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(eax);
    eax = e.sr32(esp + 0x1cu);
    edi = e.sr32(esp); esp += 4;
    e.w32(eax, esi);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.w32(eax + 0x4u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
L_592f90:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_592f9a;
    { u32 A = edi, B = (u32)(e.sr32(esp + 0x28u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_592f9f;
L_592f9a:;
    { e.retslot(esp - 4, 0x592f9fu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_592f9f:;
    { u32 A = ebx, B = (u32)(e.sr32(esp + 0x2cu)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_592fc6;
    ecx = esp + 0x20u;
    { e.retslot(esp - 4, 0x592faeu); CallRet r = e.call(0x57f350u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x592fbcu); CallRet r = e.call(0x592740u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // 
    ebx = e.sr32(esp + 0x24u);
    edi = e.sr32(esp + 0x20u);
    e.tick(); goto L_592f90;
L_592fc6:;
    eax = e.sr32(esp + 0x1cu);
    e.w32(eax, edi);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.w32(eax + 0x4u, ebx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
}

// 0x593180 STL_MissionKillCounterTree_EraseRange: 76 lenh exe, ret 0x14
template <int PC, class E> CallRet l_593180(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x20u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    esi = ecx;
    eax = e.r32(esi + 0x4u);
    ebp = e.r32(eax);
    if (zf) goto L_59319a;
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_59319f;
L_59319a:;
    { e.retslot(esp - 4, 0x59319fu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_59319f:;
    ebx = e.sr32(esp + 0x24u);
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_593200;
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebp = e.r32(esi + 0x4u);
    if (zf) goto L_5931b6;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5931bb;
L_5931b6:;
    { e.retslot(esp - 4, 0x5931bbu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_5931bb:;
    { u32 A = e.sr32(esp + 0x2cu), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_593200;
    ecx = e.r32(esi + 0x4u);
    edx = e.r32(ecx + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5931cfu); CallRet r = e.call(0x592ea0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_MissionKillCounterTree_EraseSubtree
    eax = e.r32(esi + 0x4u);
    e.w32(eax + 0x4u, eax);
    eax = e.r32(esi + 0x4u);
    e.w32(esi + 0x8u, 0x0u);
    e.w32(eax, eax);
    eax = e.r32(esi + 0x4u);
    e.w32(eax + 0x8u, eax);
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(eax);
    eax = e.sr32(esp + 0x1cu);
    edi = e.sr32(esp); esp += 4;
    e.w32(eax, esi);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.w32(eax + 0x4u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
L_593200:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_59320a;
    { u32 A = edi, B = (u32)(e.sr32(esp + 0x28u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_59320f;
L_59320a:;
    { e.retslot(esp - 4, 0x59320fu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_59320f:;
    { u32 A = ebx, B = (u32)(e.sr32(esp + 0x2cu)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_593236;
    ecx = esp + 0x20u;
    { e.retslot(esp - 4, 0x59321eu); CallRet r = e.call(0x57f3c0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x59322cu); CallRet r = e.call(0x592bc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // 
    ebx = e.sr32(esp + 0x24u);
    edi = e.sr32(esp + 0x20u);
    e.tick(); goto L_593200;
L_593236:;
    eax = e.sr32(esp + 0x1cu);
    e.w32(eax, edi);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.w32(eax + 0x4u, ebx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
}

// 0x593ca0 BSP_MissionScoreRecord_Assign: 355 lenh exe, ret 0x4
template <int PC, class E> CallRet l_593ca0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc70e73u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x24u);
    eax = e.r32(edi);
    e.w32(esi, eax);
    ecx = e.r32(edi + 0x4u);
    e.w32(esi + 0x4u, ecx);
    edx = e.r32(edi + 0x8u);
    e.w32(esi + 0x8u, edx);
    s0 = ld(e.rf(edi + 0xcu));
    e.wf(esi + 0xcu, st32(s0));
    eax = edi + 0x18u;
    s0 = ld(e.rf(edi + 0x10u));
    ecx = esi + 0x18u;
    e.wf(esi + 0x10u, st32(s0));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(edi + 0x14u));
    e.sw32(esp + 0x14u, esi);
    e.wf(esi + 0x14u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x593cf2u); CallRet r = e.call(0x590080u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_Tree_CopyConstruct_00590080
    edx = edi + 0x24u;
    ecx = esi + 0x24u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x20u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x593d06u); CallRet r = e.call(0x590080u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_Tree_CopyConstruct_00590080
    eax = edi + 0x30u;
    ecx = esi + 0x30u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x593d17u); CallRet r = e.call(0x590080u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_Tree_CopyConstruct_00590080
    edx = edi + 0x3cu;
    ecx = esi + 0x3cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x593d28u); CallRet r = e.call(0x590080u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_Tree_CopyConstruct_00590080
    eax = edi + 0x48u;
    ecx = esi + 0x48u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x593d39u); CallRet r = e.call(0x590080u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_Tree_CopyConstruct_00590080
    edx = edi + 0x54u;
    ecx = esi + 0x54u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x593d4au); CallRet r = e.call(0x590080u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_Tree_CopyConstruct_00590080
    eax = edi + 0x60u;
    ecx = esi + 0x60u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x593d5bu); CallRet r = e.call(0x590080u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_Tree_CopyConstruct_00590080
    edx = edi + 0x6cu;
    ecx = esi + 0x6cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x593d6cu); CallRet r = e.call(0x590080u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_Tree_CopyConstruct_00590080
    eax = edi + 0x78u;
    ecx = esi + 0x78u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x593d7du); CallRet r = e.call(0x590080u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_Tree_CopyConstruct_00590080
    edx = edi + 0x84u;
    ecx = esi + 0x84u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x593d94u); CallRet r = e.call(0x590080u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_Tree_CopyConstruct_00590080
    e.sw8(esp + 0x1cu, 0x9u);
    ecx = esi + 0x90u;
    eax = edi + 0x90u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x593dabu); CallRet r = e.call(0x590080u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_Tree_CopyConstruct_00590080
    edx = edi + 0x9cu;
    ecx = esi + 0x9cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0xau);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x593dc2u); CallRet r = e.call(0x593310u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = edi + 0xa8u;
    ecx = esi + 0xa8u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0xbu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x593dd9u); CallRet r = e.call(0x593310u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = edi + 0xb4u;
    ecx = esi + 0xb4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0xcu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x593df0u); CallRet r = e.call(0x593480u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = edi + 0xc0u;
    ecx = esi + 0xc0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0xdu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x593e07u); CallRet r = e.call(0x593480u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = edi + 0xccu;
    ecx = esi + 0xccu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0xeu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x593e1eu); CallRet r = e.call(0x591d90u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = edi + 0xd8u;
    ecx = esi + 0xd8u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0xfu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x593e35u); CallRet r = e.call(0x58d4b0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = edi + 0xe4u;
    ecx = esi + 0xe4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0x10u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x593e4cu); CallRet r = e.call(0x58d4b0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = edi + 0xf0u;
    ecx = esi + 0xf0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0x11u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x593e63u); CallRet r = e.call(0x58d4b0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = edi + 0xfcu;
    ecx = esi + 0xfcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0x12u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x593e7au); CallRet r = e.call(0x58d4b0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = edi + 0x108u;
    ecx = esi + 0x108u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0x13u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x593e91u); CallRet r = e.call(0x58d4b0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = edi + 0x114u;
    ecx = esi + 0x114u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0x14u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x593ea8u); CallRet r = e.call(0x58d540u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = edi + 0x120u;
    ecx = esi + 0x120u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0x15u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x593ebfu); CallRet r = e.call(0x590080u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_Tree_CopyConstruct_00590080
    ecx = edi + 0x12cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x12cu;
    e.sw8(esp + 0x20u, 0x16u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x593ed6u); CallRet r = e.call(0x58aac0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_VectorU16_CopyConstruct_0058aac0
    edx = edi + 0x13cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x13cu;
    e.sw8(esp + 0x20u, 0x17u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x593eedu); CallRet r = e.call(0x58aac0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_VectorU16_CopyConstruct_0058aac0
    eax = edi + 0x14cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x14cu;
    e.sw8(esp + 0x20u, 0x18u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x593f04u); CallRet r = e.call(0x58b870u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_VectorPod8_CopyConstruct_0058b870
    edx = edi + 0x15cu;
    ecx = esi + 0x15cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0x19u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x593f1bu); CallRet r = e.call(0x58d5d0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.r32(edi + 0x168u);
    e.w32(esi + 0x168u, eax);
    ecx = e.r32(edi + 0x16cu);
    e.w32(esi + 0x16cu, ecx);
    edx = e.r32(edi + 0x170u);
    e.w32(esi + 0x170u, edx);
    eax = e.r32(edi + 0x174u);
    e.w32(esi + 0x174u, eax);
    ecx = e.r32(edi + 0x178u);
    e.w32(esi + 0x178u, ecx);
    edx = e.r32(edi + 0x17cu);
    e.w32(esi + 0x17cu, edx);
    eax = e.r32(edi + 0x180u);
    e.w32(esi + 0x180u, eax);
    ecx = e.r32(edi + 0x184u);
    e.w32(esi + 0x184u, ecx);
    edx = e.r32(edi + 0x188u);
    e.w32(esi + 0x188u, edx);
    eax = e.r32(edi + 0x18cu);
    e.w32(esi + 0x18cu, eax);
    ecx = e.r32(edi + 0x190u);
    e.w32(esi + 0x190u, ecx);
    edx = e.r32(edi + 0x194u);
    eax = edi + 0x198u;
    ecx = esi + 0x198u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0x1au);
    e.w32(esi + 0x194u, edx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x593fc2u); CallRet r = e.call(0x58d660u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = edi + 0x1a4u;
    ecx = esi + 0x1a4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0x1bu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x593fd9u); CallRet r = e.call(0x58d660u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = edi + 0x1b0u;
    ecx = esi + 0x1b0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0x1cu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x593ff0u); CallRet r = e.call(0x58d660u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = edi + 0x1bcu;
    ecx = esi + 0x1bcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0x1du);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x594007u); CallRet r = e.call(0x58d6f0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.r32(edi + 0x1c8u);
    e.w32(esi + 0x1c8u, eax);
    ecx = e.r32(edi + 0x1ccu);
    e.w32(esi + 0x1ccu, ecx);
    edx = e.r32(edi + 0x1d0u);
    e.w32(esi + 0x1d0u, edx);
    eax = e.r32(edi + 0x1d4u);
    e.w32(esi + 0x1d4u, eax);
    ecx = e.r32(edi + 0x1d8u);
    e.w32(esi + 0x1d8u, ecx);
    edx = e.r32(edi + 0x1dcu);
    e.w32(esi + 0x1dcu, edx);
    eax = e.r32(edi + 0x1e0u);
    e.sw8(esp + 0x1cu, 0x1eu);
    e.w32(esi + 0x1e0u, eax);
    ecx = e.r32(edi + 0x1e4u);
    e.w32(esi + 0x1e4u, ecx);
    edx = e.r32(edi + 0x1e8u);
    eax = edi + 0x1ecu;
    ecx = esi + 0x1ecu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x1e8u, edx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x59408au); CallRet r = e.call(0x590080u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_Tree_CopyConstruct_00590080
    edx = edi + 0x1f8u;
    ecx = esi + 0x1f8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0x1fu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5940a1u); CallRet r = e.call(0x590080u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // STL_Tree_CopyConstruct_00590080
    eax = edi + 0x204u;
    ecx = esi + 0x204u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0x20u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5940b8u); CallRet r = e.call(0x58f370u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = edi + 0x210u;
    ecx = esi + 0x210u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0x21u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5940cfu); CallRet r = e.call(0x58f370u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = edi + 0x21cu;
    ecx = esi + 0x21cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0x22u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5940e6u); CallRet r = e.call(0x58f370u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = edi + 0x228u;
    ecx = esi + 0x228u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0x23u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5940fdu); CallRet r = e.call(0x58f370u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = edi + 0x234u;
    ecx = esi + 0x234u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0x24u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x594114u); CallRet r = e.call(0x58f370u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = edi + 0x240u;
    ecx = esi + 0x240u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0x25u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x59412bu); CallRet r = e.call(0x58f370u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(edi + 0x24cu));
    e.w8(esi + 0x24cu, (u8)eax);
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(edi + 0x24du));
    e.w8(esi + 0x24du, (u8)ecx);
    edx = e.r32(edi + 0x250u);
    ebx = esi + 0x254u;
    ebp = edi + 0x254u;
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(esi + 0x250u, edx);
    e.sw8(esp + 0x1cu, 0x26u);
    e.w32(ebx, 0x0u);
    e.w32(ebx + 0x4u, 0x0u);
    if (zf) goto L_594197;
    eax = e.r32(ebp);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x59417eu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebp), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_594197;
    eax = e.r32(ebx);
    ecx = e.r32(ebx + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(ebp + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x594194u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_594197:;
    ebx = esi + 0x25cu;
    ebp = edi + 0x25cu;
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1cu, 0x27u);
    e.w32(ebx, 0x0u);
    e.w32(ebx + 0x4u, 0x0u);
    if (zf) goto L_5941df;
    eax = e.r32(ebp);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5941c6u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebp), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5941df;
    eax = e.r32(ebx);
    edx = e.r32(ebp + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(ebx + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5941dcu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5941df:;
    ebx = esi + 0x264u;
    ebp = edi + 0x264u;
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1cu, 0x28u);
    e.w32(ebx, 0x0u);
    e.w32(ebx + 0x4u, 0x0u);
    if (zf) goto L_594227;
    ecx = e.r32(ebp);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x59420eu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebp), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_594227;
    edx = e.r32(ebx);
    eax = e.r32(ebp + 0x4u);
    ecx = e.r32(ebx + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x594224u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_594227:;
    edx = e.r32(edi + 0x26cu);
    e.w32(esi + 0x26cu, edx);
    eax = e.r32(edi + 0x270u);
    e.w32(esi + 0x270u, eax);
    ecx = e.r32(edi + 0x274u);
    e.w32(esi + 0x274u, ecx);
    edx = e.r32(edi + 0x278u);
    eax = edi + 0x278u;
    e.w32(esi + 0x278u, edx);
    ecx = e.r32(eax + 0x4u);
    e.w32(esi + 0x27cu, ecx);
    edx = e.r32(eax + 0x8u);
    ecx = e.sr32(esp + 0x14u);
    edi = e.sr32(esp); esp += 4;
    e.w32(esi + 0x280u, edx);
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x5944a0 STL_Tree_Buynode_MissionScorePair_005944a0: 44 lenh exe, ret 0x14
template <int PC, class E> CallRet l_5944a0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc70ef1u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0xcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(ebp - 0x10u, esp);
    { u32 V = 0x2a0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5944cbu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(ebp - 0x14u, esi);
    e.sw32(ebp - 0x4u, 0x0u);
    e.sw32(ebp - 0x18u, esi);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(ebp - 0x4u, 0x1u);
    if (zf) goto L_594512;
    eax = e.sr32(ebp + 0x8u);
    ecx = e.sr32(ebp + 0xcu);
    edx = e.sr32(ebp + 0x10u);
    e.w32(esi, eax);
    eax = e.sr32(ebp + 0x14u);
    e.w32(esi + 0x4u, ecx);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0xcu;
    e.w32(esi + 0x8u, edx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x594502u); CallRet r = e.call(0x594340u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_MissionScorePair_CopyConstruct
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.sr8(ebp + 0x18u));
    e.w8(esi + 0x29cu, (u8)ecx);
    e.w8(esi + 0x29du, 0x0u);
L_594512:;
    ecx = e.sr32(ebp - 0xcu);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
}

// 0x5c0700 STL_HudMinimapIconMap_Subscript_005c0700: 49 lenh exe, ret 0x4
template <int PC, class E> CallRet l_5c0700(E& e, u32 ecx, u32 edx, u32 esp) {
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
    if (!zf) goto L_5c072c;
    esi = e.r32(ebx);
L_5c0718:;
    { u32 A = e.r32(eax + 0xcu), B = (u32)(esi); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_5c0722;
    eax = e.r32(eax + 0x8u);
    goto L_5c0726;
L_5c0722:;
    edx = eax;
    eax = e.r32(eax);
L_5c0726:;
    { u8 A = e.r8(eax + 0x15u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_5c0718; }
L_5c072c:;
    { u32 A = edx, B = (u32)(e.r32(ecx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = edx;
    esi = ecx;
    if (zf) goto L_5c073c;
    eax = e.r32(ebx);
    { u32 A = eax, B = (u32)(e.r32(edx + 0xcu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_5c0760;
L_5c073c:;
    edx = e.r32(ebx);
    eax = esp + 0xcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x14u, edx);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x20u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x5c075bu); CallRet r = e.call(0x5c01d0u, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    esi = e.r32(eax);
    edi = e.r32(eax + 0x4u);
L_5c0760:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_5c0769;
    { e.retslot(esp - 4, 0x5c0769u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_5c0769:;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_5c0773;
    { e.retslot(esp - 4, 0x5c0773u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_5c0773:;
    eax = edi + 0x10u;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x5c2840 BSP_MissionTreeScreen_OnListboxSelectionChangedNoOp: 1 lenh exe, ret 0x8
template <int PC, class E> CallRet l_5c2840(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x5c3de0 BSP_MissionTree_AdvanceToNextMission: 127 lenh exe, ret 0x0
template <int PC, class E> CallRet l_5c3de0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(0xe188a8u);
    esp = (u32)(esp - 0x8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x2198u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c3dfeu); CallRet r = e.call(0x5c3470u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_MissionTreeScreen_FindMissionByName
    ecx = e.r32(eax);
    e.w32(esi + 0xcu, ecx);
    edx = e.r32(eax + 0x4u);
    e.w32(esi + 0x10u, edx);
    eax = e.r32(esi + 0x18u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebp = ecx;
    edi = edx;
    if (zf) goto L_5c3e2e;
    ecx = e.r32(esi + 0x1cu);
    ecx = (u32)(ecx - eax);
    eax = 0x4ec4ec4fu;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 4); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_5c3e33;
L_5c3e2e:;
    { e.retslot(esp - 4, 0x5c3e33u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_5c3e33:;
    edi = edi * 0x34u;
    edi = (u32)(edi + e.r32(esi + 0x18u));
    eax = e.r32(edi + 0x28u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_5c3e56;
    ecx = e.r32(edi + 0x2cu);
    ecx = (u32)(ecx - eax);
    eax = 0x79d06a97u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 9); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
L_5c3e56:;
    ebx = e.r32(esi + 0xcu);
    eax = (u32)(eax + 0xffffffffu);
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_5c3ea8;
    eax = e.r32(edi + 0x28u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_5c3e81;
    ecx = e.r32(edi + 0x2cu);
    ecx = (u32)(ecx - eax);
    eax = 0x79d06a97u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 9); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_5c3e86;
L_5c3e81:;
    { e.retslot(esp - 4, 0x5c3e86u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_5c3e86:;
    eax = e.r32(0xe188a8u);
    ebx = ebx * 0x434u;
    ebx = (u32)(ebx + e.r32(edi + 0x28u));
    ecx = e.r32(eax + 0x6b4u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5c3ea0u); CallRet r = e.call(0x90c560u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_MissionProgress_IsCompleted
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_5c3ea8;
    e.w32(esi + 0xcu, (u32)(e.r32(esi + 0xcu) + 0x1u));
L_5c3ea8:;
    eax = e.r32(esi + 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    ecx = ebp + 0x1u;
    if ((sf==of)) goto L_5c3eb6;
    eax = 0u;
    goto L_5c3ebc;
L_5c3eb6:;
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_5c3ebc;
    eax = ecx;
L_5c3ebc:;
    e.w32(esi + 0xcu, eax);
    ebx = eax;
    eax = e.r32(edi + 0x28u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_5c3ee2;
    ecx = e.r32(edi + 0x2cu);
    ecx = (u32)(ecx - eax);
    eax = 0x79d06a97u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 9); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_5c3ee7;
L_5c3ee2:;
    { e.retslot(esp - 4, 0x5c3ee7u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_5c3ee7:;
    ebx = ebx * 0x434u;
    ebx = (u32)(ebx + e.r32(edi + 0x28u));
    edi = e.r32(0xe188a8u);
    edi = (u32)(edi + 0x6b8u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5c3f24;
    ecx = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c3f0cu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5c3f24;
    edx = e.r32(edi);
    eax = e.r32(ebx + 0x4u);
    ecx = e.r32(edi + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c3f21u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5c3f24:;
    edi = e.sr32(esp); esp += 4;
    eax = 0u;
    { u32 A = e.r32(esi + 0xcu), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    eax = (eax & 0xFFFFFF00u) | (u8)(((!zf&&sf==of)) ? 1 : 0);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x5c4d40 BSP_MissionSideBlock_Destruct: 371 lenh exe, ret 0x0
template <int PC, class E> CallRet l_5c4d40(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc72cb0u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0xcu, esi);
    ecx = e.r32(esi + 0x148u);
    edi = esi + 0x144u;
    ebx = 0u;
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, 0x13u);
    if (zf) goto L_5c4d93;
    eax = e.sr32(esp + 0xcu);
    edx = e.r32(edi + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c4d87u); CallRet r = e.call(0x432050u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // STL_NativeStringRange_Destroy_00432050
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5c4d90u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_5c4d93:;
    e.w32(edi + 0x4u, ebx);
    e.w32(edi + 0x8u, ebx);
    e.w32(edi + 0xcu, ebx);
    ecx = e.r32(esi + 0x138u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = esi + 0x134u;
    e.sw8(esp + 0x18u, 0x12u);
    if (zf) goto L_5c4dcb;
    eax = e.sr32(esp + 0xcu);
    edx = e.r32(edi + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c4dbfu); CallRet r = e.call(0x432050u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // STL_NativeStringRange_Destroy_00432050
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5c4dc8u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_5c4dcb:;
    e.w32(edi + 0x4u, ebx);
    e.w32(edi + 0x8u, ebx);
    e.w32(edi + 0xcu, ebx);
    ecx = e.r32(esi + 0x128u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = esi + 0x124u;
    e.sw8(esp + 0x18u, 0x11u);
    if (zf) goto L_5c4e03;
    eax = e.sr32(esp + 0xcu);
    edx = e.r32(edi + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c4df7u); CallRet r = e.call(0x432050u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // STL_NativeStringRange_Destroy_00432050
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5c4e00u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_5c4e03:;
    e.w32(edi + 0x4u, ebx);
    e.w32(edi + 0x8u, ebx);
    e.w32(edi + 0xcu, ebx);
    ecx = e.r32(esi + 0x118u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = esi + 0x114u;
    e.sw8(esp + 0x18u, 0x10u);
    if (zf) goto L_5c4e3b;
    eax = e.sr32(esp + 0xcu);
    edx = e.r32(edi + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c4e2fu); CallRet r = e.call(0x432050u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // STL_NativeStringRange_Destroy_00432050
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5c4e38u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_5c4e3b:;
    e.w32(edi + 0x4u, ebx);
    e.w32(edi + 0x8u, ebx);
    e.w32(edi + 0xcu, ebx);
    ecx = e.r32(esi + 0x108u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = esi + 0x104u;
    e.sw8(esp + 0x18u, 0xfu);
    if (zf) goto L_5c4e73;
    eax = e.sr32(esp + 0xcu);
    edx = e.r32(edi + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c4e67u); CallRet r = e.call(0x432050u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // STL_NativeStringRange_Destroy_00432050
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5c4e70u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_5c4e73:;
    e.w32(edi + 0x4u, ebx);
    e.w32(edi + 0x8u, ebx);
    e.w32(edi + 0xcu, ebx);
    ecx = e.r32(esi + 0xf8u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = esi + 0xf4u;
    e.sw8(esp + 0x18u, 0xeu);
    if (zf) goto L_5c4eab;
    eax = e.sr32(esp + 0xcu);
    edx = e.r32(edi + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c4e9fu); CallRet r = e.call(0x432050u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // STL_NativeStringRange_Destroy_00432050
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5c4ea8u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_5c4eab:;
    e.w32(edi + 0x4u, ebx);
    e.w32(edi + 0x8u, ebx);
    e.w32(edi + 0xcu, ebx);
    ecx = e.r32(esi + 0xe8u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = esi + 0xe4u;
    e.sw8(esp + 0x18u, 0xdu);
    if (zf) goto L_5c4ee3;
    eax = e.sr32(esp + 0xcu);
    edx = e.r32(edi + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c4ed7u); CallRet r = e.call(0x432050u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // STL_NativeStringRange_Destroy_00432050
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5c4ee0u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_5c4ee3:;
    e.w32(edi + 0x4u, ebx);
    e.w32(edi + 0x8u, ebx);
    e.w32(edi + 0xcu, ebx);
    ecx = e.r32(esi + 0xd8u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = esi + 0xd4u;
    e.sw8(esp + 0x18u, 0xcu);
    if (zf) goto L_5c4f1b;
    eax = e.sr32(esp + 0xcu);
    edx = e.r32(edi + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c4f0fu); CallRet r = e.call(0x432050u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // STL_NativeStringRange_Destroy_00432050
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5c4f18u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_5c4f1b:;
    e.w32(edi + 0x4u, ebx);
    e.w32(edi + 0x8u, ebx);
    e.w32(edi + 0xcu, ebx);
    ecx = e.r32(esi + 0xc8u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = esi + 0xc4u;
    e.sw8(esp + 0x18u, 0xbu);
    if (zf) goto L_5c4f53;
    eax = e.sr32(esp + 0xcu);
    edx = e.r32(edi + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c4f47u); CallRet r = e.call(0x432050u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // STL_NativeStringRange_Destroy_00432050
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5c4f50u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_5c4f53:;
    e.w32(edi + 0x4u, ebx);
    e.w32(edi + 0x8u, ebx);
    e.w32(edi + 0xcu, ebx);
    ecx = e.r32(esi + 0xb8u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = esi + 0xb4u;
    e.sw8(esp + 0x18u, 0xau);
    if (zf) goto L_5c4f8b;
    eax = e.sr32(esp + 0xcu);
    edx = e.r32(edi + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c4f7fu); CallRet r = e.call(0x432050u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // STL_NativeStringRange_Destroy_00432050
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5c4f88u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_5c4f8b:;
    e.w32(edi + 0x4u, ebx);
    e.w32(edi + 0x8u, ebx);
    e.w32(edi + 0xcu, ebx);
    ecx = e.r32(esi + 0xa8u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = esi + 0xa4u;
    e.sw8(esp + 0x18u, 0x9u);
    if (zf) goto L_5c4fc3;
    eax = e.sr32(esp + 0xcu);
    edx = e.r32(edi + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c4fb7u); CallRet r = e.call(0x432050u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // STL_NativeStringRange_Destroy_00432050
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5c4fc0u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_5c4fc3:;
    e.w32(edi + 0x4u, ebx);
    e.w32(edi + 0x8u, ebx);
    e.w32(edi + 0xcu, ebx);
    ecx = e.r32(esi + 0x98u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = esi + 0x94u;
    e.sw8(esp + 0x18u, 0x8u);
    if (zf) goto L_5c4ffb;
    eax = e.sr32(esp + 0xcu);
    edx = e.r32(edi + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c4fefu); CallRet r = e.call(0x432050u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // STL_NativeStringRange_Destroy_00432050
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5c4ff8u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_5c4ffb:;
    e.w32(edi + 0x4u, ebx);
    e.w32(edi + 0x8u, ebx);
    e.w32(edi + 0xcu, ebx);
    ecx = e.r32(esi + 0x88u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = esi + 0x84u;
    e.sw8(esp + 0x18u, 0x7u);
    if (zf) goto L_5c5033;
    eax = e.sr32(esp + 0xcu);
    edx = e.r32(edi + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c5027u); CallRet r = e.call(0x432050u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // STL_NativeStringRange_Destroy_00432050
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5c5030u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_5c5033:;
    e.w32(edi + 0x4u, ebx);
    e.w32(edi + 0x8u, ebx);
    e.w32(edi + 0xcu, ebx);
    ecx = e.r32(esi + 0x78u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = esi + 0x74u;
    e.sw8(esp + 0x18u, 0x6u);
    if (zf) goto L_5c5065;
    eax = e.sr32(esp + 0xcu);
    edx = e.r32(edi + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c5059u); CallRet r = e.call(0x432050u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // STL_NativeStringRange_Destroy_00432050
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5c5062u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_5c5065:;
    e.w32(edi + 0x4u, ebx);
    e.w32(edi + 0x8u, ebx);
    e.w32(edi + 0xcu, ebx);
    ecx = e.r32(esi + 0x68u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = esi + 0x64u;
    e.sw8(esp + 0x18u, 0x5u);
    if (zf) goto L_5c5097;
    eax = e.sr32(esp + 0xcu);
    edx = e.r32(edi + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c508bu); CallRet r = e.call(0x432050u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // STL_NativeStringRange_Destroy_00432050
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5c5094u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_5c5097:;
    e.w32(edi + 0x4u, ebx);
    e.w32(edi + 0x8u, ebx);
    e.w32(edi + 0xcu, ebx);
    ecx = e.r32(esi + 0x58u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = esi + 0x54u;
    e.sw8(esp + 0x18u, 0x4u);
    if (zf) goto L_5c50c9;
    eax = e.sr32(esp + 0xcu);
    edx = e.r32(edi + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c50bdu); CallRet r = e.call(0x432050u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // STL_NativeStringRange_Destroy_00432050
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5c50c6u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_5c50c9:;
    e.w32(edi + 0x4u, ebx);
    e.w32(edi + 0x8u, ebx);
    e.w32(edi + 0xcu, ebx);
    ecx = e.r32(esi + 0x48u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = esi + 0x44u;
    e.sw8(esp + 0x18u, 0x3u);
    if (zf) goto L_5c50fb;
    eax = e.sr32(esp + 0xcu);
    edx = e.r32(edi + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c50efu); CallRet r = e.call(0x432050u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // STL_NativeStringRange_Destroy_00432050
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5c50f8u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_5c50fb:;
    e.w32(edi + 0x4u, ebx);
    e.w32(edi + 0x8u, ebx);
    e.w32(edi + 0xcu, ebx);
    ecx = e.r32(esi + 0x38u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = esi + 0x34u;
    e.sw8(esp + 0x18u, 0x2u);
    if (zf) goto L_5c512d;
    eax = e.sr32(esp + 0xcu);
    edx = e.r32(edi + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c5121u); CallRet r = e.call(0x432050u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // STL_NativeStringRange_Destroy_00432050
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5c512au); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_5c512d:;
    e.w32(edi + 0x4u, ebx);
    e.w32(edi + 0x8u, ebx);
    e.w32(edi + 0xcu, ebx);
    ecx = e.r32(esi + 0x28u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = esi + 0x24u;
    e.sw8(esp + 0x18u, 0x1u);
    if (zf) goto L_5c515f;
    eax = e.sr32(esp + 0xcu);
    edx = e.r32(edi + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c5153u); CallRet r = e.call(0x432050u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // STL_NativeStringRange_Destroy_00432050
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5c515cu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_5c515f:;
    e.w32(edi + 0x4u, ebx);
    e.w32(edi + 0x8u, ebx);
    e.w32(edi + 0xcu, ebx);
    ecx = e.r32(esi + 0x18u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = esi + 0x14u;
    e.sw8(esp + 0x18u, (u8)ebx);
    if (zf) goto L_5c5190;
    eax = e.sr32(esp + 0xcu);
    edx = e.r32(edi + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c5184u); CallRet r = e.call(0x432050u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // STL_NativeStringRange_Destroy_00432050
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5c518du); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_5c5190:;
    e.w32(edi + 0x4u, ebx);
    e.w32(edi + 0x8u, ebx);
    e.w32(edi + 0xcu, ebx);
    eax = e.r32(esi + 0x8u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, 0xffffffffu);
    if (zf) goto L_5c51be;
    esi = e.r32(esi + 0x4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c51b7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c51beu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_5c51be:;
    ecx = e.sr32(esp + 0x10u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x5c7b80 BSP_MissionRecord_Assign_Provisional: 438 lenh exe, ret 0x4
template <int PC, class E> CallRet l_5c7b80(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x1cu);
    esi = ecx;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5c7bb3;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c7b9bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5c7bb3;
    ecx = e.r32(esi);
    edx = e.r32(edi + 0x4u);
    eax = e.r32(esi + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c7bb0u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5c7bb3:;
    ebx = edi + 0x8u;
    ebp = esi + 0x8u;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5c7be2;
    ecx = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c7bc9u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5c7be2;
    edx = e.r32(ebp);
    eax = e.r32(ebx + 0x4u);
    ecx = e.r32(ebp + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c7bdfu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5c7be2:;
    ebx = edi + 0x10u;
    ebp = esi + 0x10u;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5c7c11;
    edx = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c7bf8u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5c7c11;
    eax = e.r32(ebp);
    ecx = e.r32(ebx + 0x4u);
    edx = e.r32(ebp + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c7c0eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5c7c11:;
    ebx = edi + 0x18u;
    ebp = esi + 0x18u;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5c7c40;
    eax = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c7c27u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5c7c40;
    ecx = e.r32(ebp);
    edx = e.r32(ebx + 0x4u);
    eax = e.r32(ebp + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c7c3du); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5c7c40:;
    ebx = edi + 0x20u;
    ebp = esi + 0x20u;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5c7c6f;
    ecx = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c7c56u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5c7c6f;
    edx = e.r32(ebp);
    eax = e.r32(ebx + 0x4u);
    ecx = e.r32(ebp + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c7c6cu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5c7c6f:;
    ebx = edi + 0x28u;
    ebp = esi + 0x28u;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5c7c9e;
    edx = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c7c85u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5c7c9e;
    eax = e.r32(ebp);
    ecx = e.r32(ebx + 0x4u);
    edx = e.r32(ebp + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c7c9bu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5c7c9e:;
    ebx = edi + 0x30u;
    ebp = esi + 0x30u;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5c7ccd;
    eax = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c7cb4u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5c7ccd;
    ecx = e.r32(ebp);
    edx = e.r32(ebx + 0x4u);
    eax = e.r32(ebp + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c7ccau); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5c7ccd:;
    ebx = edi + 0x38u;
    ebp = esi + 0x38u;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5c7cfc;
    ecx = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c7ce3u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5c7cfc;
    edx = e.r32(ebp);
    eax = e.r32(ebx + 0x4u);
    ecx = e.r32(ebp + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c7cf9u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5c7cfc:;
    ebx = edi + 0x40u;
    ebp = esi + 0x40u;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5c7d2b;
    edx = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c7d12u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5c7d2b;
    eax = e.r32(ebp);
    ecx = e.r32(ebx + 0x4u);
    edx = e.r32(ebp + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c7d28u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5c7d2b:;
    ebx = edi + 0x48u;
    ebp = esi + 0x48u;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5c7d5a;
    eax = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c7d41u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5c7d5a;
    ecx = e.r32(ebp);
    edx = e.r32(ebx + 0x4u);
    eax = e.r32(ebp + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c7d57u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5c7d5a:;
    ebx = edi + 0x50u;
    ebp = esi + 0x50u;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5c7d89;
    ecx = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c7d70u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5c7d89;
    edx = e.r32(ebp);
    eax = e.r32(ebx + 0x4u);
    ecx = e.r32(ebp + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c7d86u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5c7d89:;
    ebx = edi + 0x58u;
    ebp = esi + 0x58u;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5c7db8;
    edx = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c7d9fu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5c7db8;
    eax = e.r32(ebp);
    ecx = e.r32(ebx + 0x4u);
    edx = e.r32(ebp + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c7db5u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5c7db8:;
    eax = e.r32(edi + 0x60u);
    e.w32(esi + 0x60u, eax);
    ecx = e.r32(edi + 0x64u);
    e.w32(esi + 0x64u, ecx);
    edx = e.r32(edi + 0x68u);
    e.w32(esi + 0x68u, edx);
    s0 = ld(e.rf(edi + 0x6cu));
    e.wf(esi + 0x6cu, st32(s0));
    eax = edi + 0x78u;
    s0 = ld(e.rf(edi + 0x70u));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.wf(esi + 0x70u, st32(s0));
    ecx = esi + 0x78u;
    s0 = ld(e.rf(edi + 0x74u));
    e.wf(esi + 0x74u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5c7de8u); CallRet r = e.call(0x506c80u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_StringVector_Assign
    ecx = edi + 0x88u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x88u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5c7dfau); CallRet r = e.call(0x4f60e0u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ebx = edi + 0x98u;
    ebp = esi + 0x98u;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5c7e2f;
    edx = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c7e16u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5c7e2f;
    eax = e.r32(ebp);
    ecx = e.r32(ebx + 0x4u);
    edx = e.r32(ebp + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c7e2cu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_5c7e2f:;
    eax = e.r32(edi + 0xa0u);
    ebx = e.r32(esi + 0xa0u);
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5c7e6d;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0xa0u, eax);
    if (zf) goto L_5c7e53;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5c7e53u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_5c7e53:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_5c7e6d;
    eax = ebx + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5c7e61u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_5c7e6d;
    edx = e.r32(ebx);
    eax = e.r32(edx);
    ecx = ebx;
    { e.retslot(esp - 4, 0x5c7e6du); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_5c7e6d:;
    ecx = e.r32(edi + 0xa4u);
    e.w32(esi + 0xa4u, ecx);
    edx = e.r32(edi + 0xa8u);
    e.w32(esi + 0xa8u, edx);
    eax = e.r32(edi + 0xacu);
    e.w32(esi + 0xacu, eax);
    ecx = e.r32(edi + 0xb0u);
    e.w32(esi + 0xb0u, ecx);
    edx = e.r32(edi + 0xb4u);
    ebp = edi;
    e.w32(esi + 0xb4u, edx);
    ebx = esi + 0xb8u;
    ebp = (u32)(ebp - esi);
    e.sw32(esp + 0x1cu, 0x2u);
    goto L_5c7ec0;
L_5c7ec0:;
    eax = ebx + ebp;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5c7ecbu); CallRet r = e.call(0x5c5470u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_MissionRecordHeader_Assign
    ebx = (u32)(ebx + 0x154u);
    { u32 A = e.sr32(esp + 0x1cu), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; e.sw32(esp + 0x1cu, R); (void)R; }
    if (!zf) { e.tick(); goto L_5c7ec0; }
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(edi + 0x360u));
    e.w8(esi + 0x360u, (u8)ecx);
    s0 = ld(e.rf(edi + 0x364u));
    e.wf(esi + 0x364u, st32(s0));
    s0 = ld(e.rf(edi + 0x368u));
    e.wf(esi + 0x368u, st32(s0));
    s0 = ld(e.rf(edi + 0x36cu));
    e.wf(esi + 0x36cu, st32(s0));
    s0 = ld(e.rf(edi + 0x370u));
    e.wf(esi + 0x370u, st32(s0));
    s0 = ld(e.rf(edi + 0x374u));
    e.wf(esi + 0x374u, st32(s0));
    s0 = ld(e.rf(edi + 0x378u));
    e.wf(esi + 0x378u, st32(s0));
    s0 = ld(e.rf(edi + 0x37cu));
    e.wf(esi + 0x37cu, st32(s0));
    s0 = ld(e.rf(edi + 0x380u));
    e.wf(esi + 0x380u, st32(s0));
    s0 = ld(e.rf(edi + 0x384u));
    e.wf(esi + 0x384u, st32(s0));
    s0 = ld(e.rf(edi + 0x388u));
    e.wf(esi + 0x388u, st32(s0));
    s0 = ld(e.rf(edi + 0x38cu));
    e.wf(esi + 0x38cu, st32(s0));
    s0 = ld(e.rf(edi + 0x390u));
    e.wf(esi + 0x390u, st32(s0));
    s0 = ld(e.rf(edi + 0x394u));
    e.wf(esi + 0x394u, st32(s0));
    s0 = ld(e.rf(edi + 0x398u));
    e.wf(esi + 0x398u, st32(s0));
    s0 = ld(e.rf(edi + 0x39cu));
    e.wf(esi + 0x39cu, st32(s0));
    s0 = ld(e.rf(edi + 0x3a0u));
    e.wf(esi + 0x3a0u, st32(s0));
    s0 = ld(e.rf(edi + 0x3a4u));
    e.wf(esi + 0x3a4u, st32(s0));
    s0 = ld(e.rf(edi + 0x3a8u));
    e.wf(esi + 0x3a8u, st32(s0));
    s0 = ld(e.rf(edi + 0x3acu));
    e.wf(esi + 0x3acu, st32(s0));
    s0 = ld(e.rf(edi + 0x3b0u));
    e.wf(esi + 0x3b0u, st32(s0));
    s0 = ld(e.rf(edi + 0x3b4u));
    e.wf(esi + 0x3b4u, st32(s0));
    s0 = ld(e.rf(edi + 0x3b8u));
    e.wf(esi + 0x3b8u, st32(s0));
    s0 = ld(e.rf(edi + 0x3bcu));
    e.wf(esi + 0x3bcu, st32(s0));
    s0 = ld(e.rf(edi + 0x3c0u));
    e.wf(esi + 0x3c0u, st32(s0));
    s0 = ld(e.rf(edi + 0x3c4u));
    e.wf(esi + 0x3c4u, st32(s0));
    s0 = ld(e.rf(edi + 0x3c8u));
    e.wf(esi + 0x3c8u, st32(s0));
    s0 = ld(e.rf(edi + 0x3ccu));
    e.wf(esi + 0x3ccu, st32(s0));
    s0 = ld(e.rf(edi + 0x3d0u));
    e.wf(esi + 0x3d0u, st32(s0));
    s0 = ld(e.rf(edi + 0x3d4u));
    e.wf(esi + 0x3d4u, st32(s0));
    s0 = ld(e.rf(edi + 0x3d8u));
    e.wf(esi + 0x3d8u, st32(s0));
    s0 = ld(e.rf(edi + 0x3dcu));
    e.wf(esi + 0x3dcu, st32(s0));
    s0 = ld(e.rf(edi + 0x3e0u));
    e.wf(esi + 0x3e0u, st32(s0));
    s0 = ld(e.rf(edi + 0x3e4u));
    e.wf(esi + 0x3e4u, st32(s0));
    s0 = ld(e.rf(edi + 0x3e8u));
    e.wf(esi + 0x3e8u, st32(s0));
    s0 = ld(e.rf(edi + 0x3ecu));
    e.wf(esi + 0x3ecu, st32(s0));
    s0 = ld(e.rf(edi + 0x3f0u));
    e.wf(esi + 0x3f0u, st32(s0));
    s0 = ld(e.rf(edi + 0x3f4u));
    e.wf(esi + 0x3f4u, st32(s0));
    s0 = ld(e.rf(edi + 0x3f8u));
    e.wf(esi + 0x3f8u, st32(s0));
    s0 = ld(e.rf(edi + 0x3fcu));
    e.wf(esi + 0x3fcu, st32(s0));
    s0 = ld(e.rf(edi + 0x400u));
    e.wf(esi + 0x400u, st32(s0));
    ebx = edi + 0x428u;
    s0 = ld(e.rf(edi + 0x404u));
    e.wf(esi + 0x404u, st32(s0));
    s0 = ld(e.rf(edi + 0x408u));
    e.wf(esi + 0x408u, st32(s0));
    s0 = ld(e.rf(edi + 0x40cu));
    e.wf(esi + 0x40cu, st32(s0));
    s0 = ld(e.rf(edi + 0x410u));
    e.wf(esi + 0x410u, st32(s0));
    s0 = ld(e.rf(edi + 0x414u));
    e.wf(esi + 0x414u, st32(s0));
    s0 = ld(e.rf(edi + 0x418u));
    e.wf(esi + 0x418u, st32(s0));
    s0 = ld(e.rf(edi + 0x41cu));
    e.wf(esi + 0x41cu, st32(s0));
    s0 = ld(e.rf(edi + 0x420u));
    e.wf(esi + 0x420u, st32(s0));
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(edi + 0x424u));
    edi = esi + 0x428u;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w8(esi + 0x424u, (u8)edx);
    if (zf) goto L_5c815d;
    eax = e.r32(edi + 0x4u);
    ecx = e.r32(eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x5c8155u); CallRet r = e.call(0x576740u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // 
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5c815du); CallRet r = e.call(0x5c6790u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_5c815d:;
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x5c8ae0 BSP_MissionRecord_Destroy_Provisional: 240 lenh exe, ret 0x0
template <int PC, class E> CallRet l_5c8ae0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc73161u; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    esp = (u32)(esp - 0xcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0xcu, esi);
    eax = e.r32(esi + 0x42cu);
    ecx = e.r32(eax);
    edi = esi + 0x428u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x34u, 0x10u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x5c8b27u); CallRet r = e.call(0x576740u, ecx, A, 5, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 20; }   // 
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5c8b30u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    { u32 V = 0x5c4d40u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x154u; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0xb8u;
    ebx = 0u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.w32(edi + 0x4u, ebx);
    e.w32(edi + 0x8u, ebx);
    e.sw8(esp + 0x30u, 0xfu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x5c8b58u); CallRet r = e.call(0xbf7c6eu, ecx, A, 4, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 16; }   // 
    edi = e.r32(esi + 0xa0u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x20u, 0xeu);
    if (zf) goto L_5c8b83;
    edx = edi + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5c8b71u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_5c8b7d;
    eax = e.r32(edi);
    edx = e.r32(eax);
    ecx = edi;
    { e.retslot(esp - 4, 0x5c8b7du); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
L_5c8b7d:;
    e.w32(esi + 0xa0u, ebx);
L_5c8b83:;
    eax = e.r32(esi + 0x9cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x20u, 0xdu);
    if (zf) goto L_5c8bab;
    ecx = e.r32(esi + 0x98u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c8ba4u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c8babu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_5c8bab:;
    eax = e.r32(esi + 0x8cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5c8bbe;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5c8bbbu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_5c8bbe:;
    edi = esi + 0x78u;
    e.w32(esi + 0x8cu, ebx);
    e.w32(esi + 0x90u, ebx);
    e.w32(esi + 0x94u, ebx);
    ecx = e.r32(edi + 0x4u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x20u, 0xbu);
    if (zf) goto L_5c8bf9;
    eax = e.sr32(esp + 0xcu);
    edx = e.r32(edi + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5c8bedu); CallRet r = e.call(0x432050u, ecx, A, 2, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 8; }   // STL_NativeStringRange_Destroy_00432050
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5c8bf6u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_5c8bf9:;
    e.w32(edi + 0x4u, ebx);
    e.w32(edi + 0x8u, ebx);
    e.w32(edi + 0xcu, ebx);
    eax = e.r32(esi + 0x5cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x20u, 0xau);
    if (zf) goto L_5c8c24;
    ecx = e.r32(esi + 0x58u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c8c1du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c8c24u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_5c8c24:;
    eax = e.r32(esi + 0x54u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x20u, 0x9u);
    if (zf) goto L_5c8c46;
    ecx = e.r32(esi + 0x50u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c8c3fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c8c46u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_5c8c46:;
    eax = e.r32(esi + 0x4cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x20u, 0x8u);
    if (zf) goto L_5c8c68;
    ecx = e.r32(esi + 0x48u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c8c61u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c8c68u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_5c8c68:;
    eax = e.r32(esi + 0x44u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x20u, 0x7u);
    if (zf) goto L_5c8c8a;
    ecx = e.r32(esi + 0x40u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c8c83u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c8c8au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_5c8c8a:;
    eax = e.r32(esi + 0x3cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x20u, 0x6u);
    if (zf) goto L_5c8cac;
    ecx = e.r32(esi + 0x38u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c8ca5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c8cacu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_5c8cac:;
    eax = e.r32(esi + 0x34u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x20u, 0x5u);
    if (zf) goto L_5c8cce;
    ecx = e.r32(esi + 0x30u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c8cc7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c8cceu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_5c8cce:;
    eax = e.r32(esi + 0x2cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x20u, 0x4u);
    if (zf) goto L_5c8cf0;
    ecx = e.r32(esi + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c8ce9u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c8cf0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_5c8cf0:;
    eax = e.r32(esi + 0x24u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x20u, 0x3u);
    if (zf) goto L_5c8d12;
    ecx = e.r32(esi + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c8d0bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c8d12u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_5c8d12:;
    eax = e.r32(esi + 0x1cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x20u, 0x2u);
    if (zf) goto L_5c8d34;
    ecx = e.r32(esi + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c8d2du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c8d34u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_5c8d34:;
    eax = e.r32(esi + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x20u, 0x1u);
    if (zf) goto L_5c8d56;
    ecx = e.r32(esi + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c8d4fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c8d56u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_5c8d56:;
    eax = e.r32(esi + 0xcu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x20u, (u8)ebx);
    if (zf) goto L_5c8d77;
    ecx = e.r32(esi + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c8d70u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c8d77u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_5c8d77:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0xffffffffu);
    if (zf) goto L_5c8d9b;
    esi = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c8d94u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x5c8d9bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_5c8d9b:;
    ecx = e.sr32(esp + 0x18u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x5c9b10 BSP_MissionGroup_Clear: 21 lenh exe, ret 0x0
template <int PC, class E> CallRet l_5c9b10(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc7328eu; esp -= 4; e.sw32(esp, V); }
    eax = e.fs_r32(0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.fs_w32(0u, esp);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = ecx;
    ecx = 0u;
    e.w32(eax, ecx);
    e.w32(eax + 0x4u, ecx);
    e.w32(eax + 0x8u, ecx);
    e.w32(eax + 0xcu, ecx);
    e.w32(eax + 0x10u, ecx);
    e.w32(eax + 0x14u, ecx);
    e.w32(eax + 0x28u, ecx);
    e.w32(eax + 0x2cu, ecx);
    e.w32(eax + 0x30u, ecx);
    ecx = e.sr32(esp + 0x4u);
    e.fs_w32(0u, ecx);
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

}  // namespace lua_lift
