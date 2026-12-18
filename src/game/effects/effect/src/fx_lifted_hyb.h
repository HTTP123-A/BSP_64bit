#pragma once
// SINH TU DONG boi tools\fxlift.py --hyb, tu bsp_hybrid.exe (theo code cave) - khong sua tay
#include "fx_lift.h"
namespace fx {

// 0x60abd0 BSP_HudPlaneEffectsScreen_Update: 1580 lenh exe, ret 0x4
template <int PC, class E> CallRet lh_60abd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false, sf = false, of = false, pf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = 0xc77557u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x1b8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { e.retslot(esp - 4, 0x60abf5u); e.callx(0x60abf5u + e.r32(0x60abf1u) /* the call as patched now: asm 1251000 or wpn HudThunk */, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); }   // cave stub 0x1251000 (pushfd/pushal; call 0x1251010; popal/popfd; movs; ret) - L 12/12: call the stub like the exe
    ecx = e.r32(esi + 0xb8u);   // cave 0x1251009 mov ecx, dword ptr [esi + 0xb8]
    ebx = 0u;
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    if (!zf) goto L_60ac0f;
L_60abfd:;
    eax = e.r32(0xe198c4u);
    ecx = e.r32(eax + 0x40u);
    { e.retslot(esp - 4, 0x60ac0au); CallRet r = e.call(0x6485a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60ac0au, 0); eax = r.eax; edx = r.edx; }   // BSP_InGameHudRoot_ForceSelectUnit
    goto L_60c591;
L_60ac0f:;
    s0 = ld(e.srf(esp + 0x1d8u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60ac1fu); CallRet r = e.call(0x7c3cb0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60ac1fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Plane_StepCountdown964
    { u32 A = e.r32(esi + 0x98u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_60ac4d;
    ecx = e.r32(esi + 0xb8u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x1c0u);
    { e.retslot(esp - 4, 0x60ac37u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60ac37u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60ac4d;
    ecx = e.r32(esi + 0x98u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0xb8u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60ac4du); CallRet r = e.call(0x7c7800u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60ac4du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Plane_SyncCockpitCameraGunShake
L_60ac4d:;
    ecx = e.r32(esi + 0xb8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60ac5au); CallRet r = e.call(0x927f30u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60ac5au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_UnitInstance_IsLocalPlayerRole
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    x0 = X{{0u, 0u, 0u, 0u}};
    if (zf) goto L_60acb5;
    edx = e.r32(0xe188a8u);
    { u8 A = e.r8(edx + 0x19c4u), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_60acb5;
    eax = e.r32(esi + 0xe8u);
    e.w8(eax, (u8)ebx);
    e.w32(eax + 0x8u, x0.u[0]);
    e.w32(eax + 0xcu, x0.u[0]);
    e.w32(eax + 0x10u, x0.u[0]);
    e.w32(eax + 0x4u, x0.u[0]);
    eax = e.r32(esi + 0xecu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    e.w8(eax, (u8)ebx);
    e.w32(eax + 0x8u, x0.u[0]);
    e.w32(eax + 0xcu, x0.u[0]);
    e.w32(eax + 0x10u, x0.u[0]);
    e.w32(eax + 0x4u, x0.u[0]);
    ecx = e.r32(esi + 0xb8u);
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x60acb5u); CallRet r = e.call(0x77c470u, ecx, A, 2, RET_EAX, edx); e.popchk(0x60acb5u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_UnitInstance_SendRoleTransfer
L_60acb5:;
    ecx = e.r32(esi + 0xb8u);
    { e.retslot(esp - 4, 0x60acc0u); CallRet r = e.call(0x7bb9a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60acc0u, 0); edx = r.edx; eax = r.eax; }   // BSP_Plane_IsLocalInputEnabled
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    eax = e.r32(esi + 0xb8u);
    if (!zf) goto L_60acf8;
    ecx = e.r32(eax + 0x9d4u);
    edx = e.r32(0xe198c4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(edx + 0x40u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60acdfu); CallRet r = e.call(0x647300u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60acdfu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_InGameHudRoot_SetSpectatedUnit
    eax = e.r32(esi + 0xb8u);
    ecx = e.r32(0xe198c4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x24u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x60acf3u); CallRet r = e.call(0x4cc460u, ecx, A, 2, RET_EAX, edx); e.popchk(0x60acf3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_FrontEndManager_PushInterfaceRequest
    goto L_60c591;
L_60acf8:;
    ecx = e.r32(eax + 0x900u);
    { u32 A = ecx, B = (u32)(0x7u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_60ad5f;
    { u32 A = ecx, B = (u32)(0x6u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_60ad5f;
    { u32 A = ecx, B = (u32)(0x3u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_60ad5f;
    { u32 A = ecx, B = (u32)(0x4u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_60ad1a;
    { u8 A = e.r8(eax + 0x904u), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_60ad5f;
L_60ad1a:;
    { u8 A = e.r8(eax + 0xbf8u), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_60c591;
    eax = e.r32(eax + 0xbf4u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_60c591;
    ecx = e.r32(eax + 0x4u);
    esi = e.r32(ecx + 0x7cu);
    edx = (edx & 0xFFFFFF00u) | (u8)(0x1u);
    ecx = esi;
    { e.retslot(esp - 4, 0x60ad43u); CallRet r = e.call(0x645160u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60ad43u, 0); eax = r.eax; edx = r.edx; }   // BSP_Unit_IsSelectableForCurrentPlayer
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_60abfd; }
    edx = e.r32(0xe198c4u);
    ecx = e.r32(edx + 0x40u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60ad5au); CallRet r = e.call(0x647300u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60ad5au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_InGameHudRoot_SetSpectatedUnit
    goto L_60c591;
L_60ad5f:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax + 0xc24u));
    e.sw8(esp + 0x34u, (u8)ecx);
    ecx = e.r32(0xe188a8u);
    { u32 V = 0xdfu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60ad79u); CallRet r = e.call(0x4c43c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60ad79u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_InputAction_WasPressedThisFrame
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60adb7;
    ecx = e.r32(esi + 0xb8u);
    { e.retslot(esp - 4, 0x60ad88u); CallRet r = e.call(0x47b850u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60ad88u, 0); eax = r.eax; edx = r.edx; }   // BSP_UnitClass_IsParkBomber
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_60adb7;
    ecx = esi;
    { e.retslot(esp - 4, 0x60ad93u); CallRet r = e.call(0x604f30u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60ad93u, 0); eax = r.eax; edx = r.edx; }   // BSP_PlaneHudScreen_GetCockpitViewFlag
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_60ad9f;
    { u8 A = e.r8(0xf88a32u), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_60adb7;
L_60ad9f:;
    edx = 0x1u;
    edx = (u32)(edx - e.r32(esi + 0xfcu));
    ecx = esi;
    e.w32(esi + 0xfcu, edx);
    { e.retslot(esp - 4, 0x60adb7u); CallRet r = e.call(0x608280u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60adb7u, 0); eax = r.eax; edx = r.edx; }   // BSP_PlaneHudScreen_ApplyViewMode
L_60adb7:;
    ecx = esi;
    { e.retslot(esp - 4, 0x60adbeu); CallRet r = e.call(0x6068a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60adbeu, 0); eax = r.eax; edx = r.edx; }   // BSP_PlaneHudScreen_UpdateViewFov
    ecx = e.r32(esi + 0xb8u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_60add0;
    e.w8(esi + 0x4u, (u8)ebx);
    goto L_60c591;
L_60add0:;
    { u8 A = e.r8(ecx + 0x5du), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_60b457;
    s0 = ld(e.rf(esi + 0x7cu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x1d8u)));
    e.wf(esi + 0x7cu, st32(s0));
    { e.retslot(esp - 4, 0x60adebu); CallRet r = e.call(0x604a50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60adebu, 0); eax = r.eax; edx = r.edx; }   // BSP_Entity_IsKind17AndReady
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60af2b;
    eax = e.r32(esi + 0xb8u);
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax + 0x9f8u));
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60af05;
    edx = e.r32(esi + 0x6cu);
    ebp = esi + 0x6cu;
    { u32 A = edx; u32 R = (u32)(0u - A); cf = A != 0; edx = R; }
    edx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = edx, B = (u32)(0xe186ecu); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_60af01;
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x70u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esi + 0x68u;
    ecx = esp;
    e.sw32(esp + 0x34u, esp);
    e.sw32(esp + 0x78u, x1.u[0]);
    e.sw32(esp + 0x7cu, x0.u[0]);
    e.sw32(esp + 0x80u, x0.u[0]);
    e.sw32(esp + 0x84u, x0.u[0]);
    e.sw32(esp + 0x88u, x0.u[0]);
    e.sw32(esp + 0x8cu, x1.u[0]);
    e.sw32(esp + 0x90u, x0.u[0]);
    e.sw32(esp + 0x94u, x0.u[0]);
    e.sw32(esp + 0x98u, x0.u[0]);
    e.sw32(esp + 0x9cu, x0.u[0]);
    e.sw32(esp + 0xa0u, x1.u[0]);
    e.sw32(esp + 0xa4u, x0.u[0]);
    e.sw32(esp + 0xa8u, x0.u[0]);
    e.sw32(esp + 0xacu, x0.u[0]);
    e.sw32(esp + 0xb0u, x0.u[0]);
    e.sw32(esp + 0xb4u, x1.u[0]);
    edi = e.r32(eax + 0x4a4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60aed1u); CallRet r = e.call(0x440490u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60aed1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = edi;
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x60aedcu); CallRet r = e.call(0x8687c0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x60aedcu, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_PointEffect_CreateWithParentMatrix
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.sw32(esp + 0x1d4u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60aeebu); CallRet r = e.call(0x4845d0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60aeebu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RetainedReference_Assign_004845D0
    ecx = esp + 0x10u;
    e.sw32(esp + 0x1d0u, 0xffffffffu);
    { e.retslot(esp - 4, 0x60aeffu); CallRet r = e.call(0x440a30u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60aeffu, 0); eax = r.eax; edx = r.edx; }   // BSP_RefPtrSlot_Release
    goto L_60af2b;
L_60af01:;
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_60af2b;
L_60af05:;
    edi = e.r32(esi + 0x6cu);
    ebp = esi + 0x6cu;
    eax = edi;
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = eax, B = (u32)(0xe186ecu); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60af2b;
    ecx = edi;
    { e.retslot(esp - 4, 0x60af1fu); CallRet r = e.call(0x867b10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60af1fu, 0); eax = r.eax; edx = r.edx; }   // BSP_PointEffect_StopChildren
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.w8(edi + 0x9u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60af2bu); CallRet r = e.call(0x484620u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60af2bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_EffectReference_AdoptWithoutRetain
L_60af2b:;
    { e.retslot(esp - 4, 0x60af30u); e.callx(0x60af30u + e.r32(0x60af2cu) /* the call as patched now: asm 122F940 or engine_fx BoostStub */, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); }   // cave stub 0x122f940 (pushfd/pushal; call 0x122f968; popal/popfd; movs; ret) - L 12/12: call the stub like the exe
    eax = e.r32(esi + 0xb8u);   // cave 0x122f949 mov eax, dword ptr [esi + 0xb8]
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax + 0x9f8u));
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60b071;
    edx = e.r32(esi + 0x70u);
    edi = esi + 0x70u;
    { u32 A = edx; u32 R = (u32)(0u - A); cf = A != 0; edx = R; }
    edx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = edx, B = (u32)(0xe186ecu); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_60b06d;
    x0 = X{{0u, 0u, 0u, 0u}};
    ecx = e.r32(eax + 0x538u);
    { u8 A = e.r8(ecx + 0x144u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x6cu;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x78u, x1.u[0]);
    e.sw32(esp + 0x8cu, x1.u[0]);
    e.sw32(esp + 0xa0u, x1.u[0]);
    e.sw32(esp + 0xb4u, x1.u[0]);
    e.sw32(esp + 0x7cu, x0.u[0]);
    e.sw32(esp + 0x80u, x0.u[0]);
    e.sw32(esp + 0x84u, x0.u[0]);
    e.sw32(esp + 0x88u, x0.u[0]);
    e.sw32(esp + 0x90u, x0.u[0]);
    e.sw32(esp + 0x94u, x0.u[0]);
    e.sw32(esp + 0x98u, x0.u[0]);
    e.sw32(esp + 0x9cu, x0.u[0]);
    e.sw32(esp + 0xa4u, x0.u[0]);
    e.sw32(esp + 0xa8u, x0.u[0]);
    e.sw32(esp + 0xacu, x0.u[0]);
    e.sw32(esp + 0xb0u, x0.u[0]);
    ebp = e.r32(eax + 0x4a4u);
    ecx = esp;
    e.sw32(esp + 0x34u, esp);
    if (zf) goto L_60b030;
    edx = esi + 0x78u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60b018u); CallRet r = e.call(0x440490u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60b018u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = ebp;
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x60b023u); CallRet r = e.call(0x8687c0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x60b023u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_PointEffect_CreateWithParentMatrix
    e.sw32(esp + 0x1d0u, 0x1u);
    goto L_60b04f;
L_60b030:;
    edx = esi + 0x74u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60b039u); CallRet r = e.call(0x440490u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60b039u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = ebp;
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x60b044u); CallRet r = e.call(0x8687c0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x60b044u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_PointEffect_CreateWithParentMatrix
    e.sw32(esp + 0x1d0u, 0x2u);
L_60b04f:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60b057u); CallRet r = e.call(0x4845d0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60b057u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RetainedReference_Assign_004845D0
    ecx = esp + 0x10u;
    e.sw32(esp + 0x1d0u, 0xffffffffu);
    { e.retslot(esp - 4, 0x60b06bu); CallRet r = e.call(0x440a30u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60b06bu, 0); eax = r.eax; edx = r.edx; }   // BSP_RefPtrSlot_Release
    goto L_60b097;
L_60b06d:;
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_60b097;
L_60b071:;
    edi = e.r32(esi + 0x70u);
    ebp = esi + 0x70u;
    eax = edi;
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = eax, B = (u32)(0xe186ecu); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60b097;
    ecx = edi;
    { e.retslot(esp - 4, 0x60b08bu); CallRet r = e.call(0x867b10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60b08bu, 0); eax = r.eax; edx = r.edx; }   // BSP_PointEffect_StopChildren
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.w8(edi + 0x9u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60b097u); CallRet r = e.call(0x484620u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60b097u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_EffectReference_AdoptWithoutRetain
L_60b097:;
    ecx = e.r32(esi + 0xb8u);
    { u8 A = e.r8(ecx + 0x9f8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_60b112;
    { u32 A = e.r32(esi + 0x94u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_60b112;
    s0 = ld(e.rf(0xd7a238u));
    edi = e.r32(esi + 0x94u);
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = 0x1u;
    s0 = ld(e.rf(0xd7a300u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x60b0d4u); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x60b0d4u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    s0 = xadd<PC>(s0, ld(e.rf(edi + 0x3b4u)));
    esp = (u32)(esp - 0x8u);
    ecx = 0x1u;
    e.wf(edi + 0x3b4u, st32(s0));
    edi = e.r32(esi + 0x94u);
    s0 = ld(e.rf(0xd7a238u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xd7a300u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x60b106u); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x60b106u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    s0 = xadd<PC>(s0, ld(e.rf(edi + 0x3b8u)));
    e.wf(edi + 0x3b8u, st32(s0));
L_60b112:;
    ecx = e.r32(esi + 0xb8u);
    e.sw32(esp + 0x1c4u, ebx);
    { e.retslot(esp - 4, 0x60b124u); CallRet r = e.call(0x42d7e0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60b124u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_GetWorldMatrix
    s0 = ld(e.rf(eax + 0x20u));
    s1 = e.r64f(0xcf01d0u);
    ecx = e.r32(esi + 0xb8u);
    s0 = xmul<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.rf(eax + 0x24u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x14u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(eax + 0x28u)));
    e.swf(esp + 0x1cu, st32(s0));
    { e.retslot(esp - 4, 0x60b150u); CallRet r = e.call(0x427eb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60b150u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_GetWorldPositionRefreshed
    s0 = ld(e.srf(esp + 0x10u));
    ecx = e.r32(esi + 0xb8u);
    s0 = xadd<PC>(s0, ld(e.rf(eax)));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.swf(esp + 0x28u, st32(s0));
    { e.retslot(esp - 4, 0x60b193u); CallRet r = e.call(0x42d7e0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60b193u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_GetWorldMatrix
    s0 = ld(e.rf(eax + 0x20u));
    ecx = e.r32(esi + 0xb8u);
    s1 = e.r64f(0xce3938u);
    s0 = xmul<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.rf(eax + 0x24u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x14u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(eax + 0x28u)));
    e.swf(esp + 0x1cu, st32(s0));
    { e.retslot(esp - 4, 0x60b1bfu); CallRet r = e.call(0x427eb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60b1bfu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_GetWorldPositionRefreshed
    s0 = ld(e.srf(esp + 0x10u));
    edx = esp + 0x20u;
    s0 = xadd<PC>(s0, ld(e.rf(eax)));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x108u;
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    eax = esp + 0x44u;
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x20u)));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.swf(esp + 0x48u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp + 0x50u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x60b20du); CallRet r = e.call(0x42b570u, ecx, A, 2, RET_EAX, edx); e.popchk(0x60b20du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ContactPointList_Append
    ecx = esp + 0xb0u;
    { e.retslot(esp - 4, 0x60b219u); CallRet r = e.call(0x470470u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60b219u, 0); edx = r.edx; eax = r.eax; }   // BSP_HitRecord_Reset
    e.sw32(esp + 0x1d0u, 0x3u);
    { e.retslot(esp - 4, 0x60b229u); CallRet r = e.call(0x42e630u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60b229u, 0); eax = r.eax; edx = r.edx; }   // BSP_SpatialIndex_GetSingleton
    ecx = esp + 0xb0u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x10cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x60b241u); CallRet r = e.call(0x98b370u, ecx, A, 3, RET_EAX, edx); e.popchk(0x60b241u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SpatialIndex_SweepSegments
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60b254;
    ecx = e.r32(esi + 0xb8u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x38u);
    { e.retslot(esp - 4, 0x60b252u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x60b252u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
L_60b254:;
    ecx = e.r32(esi + 0xb8u);
    eax = e.r32(ecx);
    eax = e.r32(eax + 0x34u);
    edx = esp + 0x40u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60b266u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x60b266u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = eax;
    { e.retslot(esp - 4, 0x60b26du); CallRet r = e.call(0x419440u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x60b26du, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector3f_Length
    s0 = xmul<PC>(s0, e.r64f(0xcf48a8u));
    s1 = e.r64f(0xce4d70u);
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_60b417;
    ecx = e.r32(esi + 0x64u);
    edi = esi + 0x64u;
    { u32 A = ecx; u32 R = (u32)(0u - A); cf = A != 0; ecx = R; }
    ecx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = ecx, B = (u32)(0xe186ecu); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_60b39f;
    x0 = X{{0u, 0u, 0u, 0u}};
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x48u, x0.u[0]);
    e.sw32(esp + 0x4cu, x0.u[0]);
    x0 = X{{e.r32(0xce685cu), 0u, 0u, 0u}};
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x4cu;
    ecx = esp + 0x70u;
    e.sw32(esp + 0x54u, x0.u[0]);
    { e.retslot(esp - 4, 0x60b2c9u); CallRet r = e.call(0x47c240u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60b2c9u, 0); edx = r.edx; eax = r.eax; }   // BSP_Transform_InitTranslation_0047c240
    edx = e.r32(esi + 0xb8u);
    ebp = e.r32(edx + 0x4a4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = esi + 0x60u;
    ecx = esp;
    e.sw32(esp + 0x50u, esp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60b2e6u); CallRet r = e.call(0x440490u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60b2e6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = ebp;
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x60b2f1u); CallRet r = e.call(0x8687c0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x60b2f1u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_PointEffect_CreateWithParentMatrix
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x1d4u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60b301u); CallRet r = e.call(0x4845d0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60b301u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RetainedReference_Assign_004845D0
    ecx = esp + 0x10u;
    e.sw8(esp + 0x1d0u, 0x3u);
    { e.retslot(esp - 4, 0x60b312u); CallRet r = e.call(0x440a30u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60b312u, 0); eax = r.eax; edx = r.edx; }   // BSP_RefPtrSlot_Release
    ecx = e.r32(edi);
    { u32 A = ecx; u32 R = (u32)(0u - A); cf = A != 0; ecx = R; }
    ecx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = ecx, B = (u32)(0xe186ecu); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60b43e;
    ecx = e.r32(esi + 0xb8u);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x34u);
    eax = esp + 0xa4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60b339u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x60b339u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    x2 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    edi = e.r32(edi);
    x0 = x2;
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.r32(eax)));
    x1 = x2;
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(e.r32(eax + 0x4u)));
    x2.u[0] = bitsf(fbits(x2.u[0]) - fbits(e.r32(eax + 0x8u)));
    edx = esp + 0x40u;
    ecx = esp + 0x20u;
    e.sw32(esp + 0x40u, x0.u[0]);
    e.sw32(esp + 0x44u, x1.u[0]);
    e.sw32(esp + 0x48u, x2.u[0]);
    { e.retslot(esp - 4, 0x60b376u); CallRet r = e.call(0x419510u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60b376u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vector3f_Normalize
    x0 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
    e.w32(edi + 0x5cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x24u), 0u, 0u, 0u}};
    e.w32(edi + 0x60u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
    e.w32(edi + 0x64u, x0.u[0]);
    e.w32(edi + 0x28u, ebx);
    goto L_60b43e;
L_60b39f:;
    ecx = e.r32(esi + 0xb8u);
    eax = e.r32(ecx);
    eax = e.r32(eax + 0x34u);
    edx = esp + 0xa4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60b3b4u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x60b3b4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    x2 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    edi = e.r32(edi);
    x0 = x2;
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.r32(eax)));
    x1 = x2;
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(e.r32(eax + 0x4u)));
    x2.u[0] = bitsf(fbits(x2.u[0]) - fbits(e.r32(eax + 0x8u)));
    edx = esp + 0x40u;
    ecx = esp + 0x20u;
    e.sw32(esp + 0x40u, x0.u[0]);
    e.sw32(esp + 0x44u, x1.u[0]);
    e.sw32(esp + 0x48u, x2.u[0]);
    { e.retslot(esp - 4, 0x60b3f1u); CallRet r = e.call(0x419510u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60b3f1u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vector3f_Normalize
    x0 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
    e.w32(edi + 0x5cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x24u), 0u, 0u, 0u}};
    e.w32(edi + 0x60u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
    e.w32(edi + 0x64u, x0.u[0]);
    e.w32(edi + 0x28u, ebx);
    goto L_60b43e;
L_60b417:;
    edi = e.r32(esi + 0x64u);
    ebp = esi + 0x64u;
    ecx = edi;
    { u32 A = ecx; u32 R = (u32)(0u - A); cf = A != 0; ecx = R; }
    ecx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = ecx, B = (u32)(0xe186ecu); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60b43e;
    ecx = edi;
    { e.retslot(esp - 4, 0x60b432u); CallRet r = e.call(0x867b10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60b432u, 0); eax = r.eax; edx = r.edx; }   // BSP_PointEffect_StopChildren
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.w8(edi + 0x9u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60b43eu); CallRet r = e.call(0x484620u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60b43eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_EffectReference_AdoptWithoutRetain
L_60b43e:;
    ecx = esp + 0xb0u;
    e.sw32(esp + 0x1d0u, 0xffffffffu);
    { e.retslot(esp - 4, 0x60b455u); CallRet r = e.call(0x4704b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60b455u, 0); eax = r.eax; edx = r.edx; }   // BSP_HitRecord_Destroy
    goto L_60b47e;
L_60b457:;
    edi = e.r32(esi + 0x64u);
    ebp = esi + 0x64u;
    edx = edi;
    { u32 A = edx; u32 R = (u32)(0u - A); cf = A != 0; edx = R; }
    edx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = edx, B = (u32)(0xe186ecu); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60b47e;
    ecx = edi;
    { e.retslot(esp - 4, 0x60b472u); CallRet r = e.call(0x867b10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60b472u, 0); eax = r.eax; edx = r.edx; }   // BSP_PointEffect_StopChildren
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.w8(edi + 0x9u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60b47eu); CallRet r = e.call(0x484620u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60b47eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_EffectReference_AdoptWithoutRetain
L_60b47e:;
    { u8 A = e.r8(esi + 0x9cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_60b4a8;
    { u8 A = e.r8(esi + 0xbdu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_60b4a8;
    ecx = e.r32(0xe188a8u);
    { u32 V = 0xa0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60b4a0u); CallRet r = e.call(0x4c5090u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60b4a0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_InputManager_IsActionHeld
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60b4a8;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
    goto L_60b4aa;
L_60b4a8:;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0u);
L_60b4aa:;
    { u8 A = e.r8(esi + 0x9cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_60b4cb;
    ecx = e.r32(0xe188a8u);
    { u32 V = 0xa0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60b4c3u); CallRet r = e.call(0x4c5090u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60b4c3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_InputManager_IsActionHeld
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_60b4cb;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    goto L_60b4cd;
L_60b4cb:;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
L_60b4cd:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    s0 = 0.0;
    if (zf) goto L_60b601;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w8(esi + 0x9cu, 0x1u);
    e.w32(esi + 0xa0u, x0.u[0]);
    e.w32(esi + 0xa4u, x0.u[0]);
L_60b4f1:;
L_60b4f3:;
    { u8 A = e.r8(esi + 0x9cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_60ba10;
    eax = e.r32(esi + 0xb8u);
    ecx = e.r32(eax + 0x9d4u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x114u);
    { e.retslot(esp - 4, 0x60b516u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60b516u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = eax;
    { e.retslot(esp - 4, 0x60b51du); CallRet r = e.call(0x71eb60u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60b51du, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityCommand_ActiveTargetDescriptor
    ecx = eax;
    { e.retslot(esp - 4, 0x60b524u); CallRet r = e.call(0x521ea0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60b524u, 0); eax = r.eax; edx = r.edx; }   // BSP_CommandTarget_ResolveObject
    { u32 A = e.r32(esi + 0x94u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = eax;
    if (zf) goto L_60b7d7;
    { u8 A = e.r8(esi + 0xbdu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_60b651;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60b651;
    eax = e.r32(esi + 0xb8u);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_60b651;
    { u32 A = edi, B = (u32)(e.r32(eax + 0x9d4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_60b651;
    edx = e.r32(edi);
    eax = e.r32(edx + 0x5cu);
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60b56du); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x60b56du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_60b584;
    edx = e.r32(edi);
    eax = e.r32(edx + 0x5cu);
    { u32 V = 0x18u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60b57cu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x60b57cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60b651;
L_60b584:;
    edx = e.r32(edi);
    eax = e.r32(edx + 0x5cu);
    { u32 V = 0x18u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60b58fu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x60b58fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60b599;
    edi = e.r32(edi + 0x3d0u);
L_60b599:;
    ecx = e.r32(esi + 0xb8u);
    { e.retslot(esp - 4, 0x60b5a4u); CallRet r = e.call(0x427eb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60b5a4u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_GetWorldPositionRefreshed
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x44u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { e.retslot(esp - 4, 0x60b5b1u); CallRet r = e.call(0x427eb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60b5b1u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_GetWorldPositionRefreshed
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x60b5b8u); CallRet r = e.call(0x427c90u, ecx, A, 2, RET_EAX, edx); e.popchk(0x60b5b8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Vector3f_SubtractTo
    ecx = esp + 0x40u;
    { e.retslot(esp - 4, 0x60b5c1u); CallRet r = e.call(0x42b260u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60b5c1u, 0); eax = r.eax; edx = r.edx; }   // BSP_Geometry_NormalizeVectorWithFloor
    ecx = e.r32(esi + 0xb8u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x60b5ceu); CallRet r = e.call(0x414e10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60b5ceu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_GetDerivedAffineInverse
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x48u;
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x60b5dcu); CallRet r = e.call(0x42d0d0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x60b5dcu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Vector3f_TransformDirectionOptionalNormalize
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60b5eeu); CallRet r = e.call(0x521370u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60b5eeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Direction_ToPitchYaw
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x10u)));
    goto L_60b7b6;
L_60b601:;
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_60b4f1; }
    ecx = e.r32(esi + 0x98u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60b626;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x60b624u); CallRet r = e.call(0x42aa00u, ecx, A, 3, RET_EAX, edx); e.popchk(0x60b624u, 3); edx = r.edx; eax = r.eax; esp += 12; }   // BSP_Camera_SetAngles
    goto L_60b628;
L_60b626:;
L_60b628:;
    eax = e.r32(esi + 0x94u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60b645;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(eax + 0x3e8u, x0.u[0]);
    e.w32(eax + 0x3e4u, x0.u[0]);
L_60b645:;
    e.w8(esi + 0x9cu, 0x0u);
    e.tick(); goto L_60b4f3;
L_60b651:;
    { u32 A = e.r32(esi + 0x94u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_60b7d7;
    { u8 A = e.r8(esi + 0xbdu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_60b7d7;
    ecx = e.r32(0xe188a8u);
    { u32 V = 0xb0u; esp -= 4; e.sw32(esp, V); }
    edi = esi + 0xa0u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60b681u); CallRet r = e.call(0x4c5070u, ecx, A, 1, RET_ST0, edx); e.popchk(0x60b681u, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_InputManager_GetActionHoldTime
    s0 = xadd<PC>(s0, ld(e.rf(edi)));
    ebp = esi + 0xa4u;
    { u32 V = 0xb1u; esp -= 4; e.sw32(esp, V); }
    e.wf(edi, st32(s0));
    ecx = e.r32(0xe188a8u);
    s0 = ld(e.rf(ebp));
    e.sw64f(esp + 0x24u, s0);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60b6a2u); CallRet r = e.call(0x4c5070u, ecx, A, 1, RET_ST0, edx); e.popchk(0x60b6a2u, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_InputManager_GetActionHoldTime
    x0 = X{{e.r32(0xd7a264u), 0u, 0u, 0u}};
    s0 = xsub<PC>(e.sr64f(esp + 0x20u), s0);
    eax = esp + 0x10u;
    e.sw32(esp + 0x10u, x0.u[0]);
    x0 = X{{e.r32(0xce684cu), 0u, 0u, 0u}};
    e.wf(ebp, st32(s0));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x18u;
    ecx = edi;
    e.sw32(esp + 0x18u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60b6d5u); CallRet r = e.call(0x415690u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60b6d5u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Math_ClampInPlace
    x0 = X{{e.r32(0xce3c64u), 0u, 0u, 0u}};
    ecx = esp + 0x10u;
    e.sw32(esp + 0x10u, x0.u[0]);
    x0 = X{{e.r32(0xce3cccu), 0u, 0u, 0u}};
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x18u;
    ecx = ebp;
    e.sw32(esp + 0x18u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60b701u); CallRet r = e.call(0x415690u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60b701u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Math_ClampInPlace
    ecx = e.r32(0xe188a8u);
    { u32 V = 0xa1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60b711u); CallRet r = e.call(0x4c5070u, ecx, A, 1, RET_ST0, edx); e.popchk(0x60b711u, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_InputManager_GetActionHoldTime
    s0 = xmul<PC>(s0, e.r64f(0xce3d28u));
    ecx = e.r32(0xe188a8u);
    { u32 V = 0xa2u; esp -= 4; e.sw32(esp, V); }
    s0 = xadd<PC>(s0, ld(e.rf(edi)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(ebp));
    e.sw64f(esp + 0x24u, s0);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60b734u); CallRet r = e.call(0x4c5070u, ecx, A, 1, RET_ST0, edx); e.popchk(0x60b734u, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_InputManager_GetActionHoldTime
    s0 = xmul<PC>(s0, e.r64f(0xce3830u));
    ecx = e.r32(esi + 0xb8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    s0 = xsub<PC>(e.sr64f(esp + 0x24u), s0);
    e.swf(esp + 0x30u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60b74fu); CallRet r = e.call(0x923810u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60b74fu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_EntityAncestor
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60b76d;
    x0 = X{{0u, 0u, 0u, 0u}};
    edx = esp + 0x10u;
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x10u, x0.u[0]);
    { e.retslot(esp - 4, 0x60b769u); CallRet r = e.call(0x415550u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x60b769u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_MaxFloatByRef
    e.swf(esp + 0x2cu, st32(s0));
L_60b76d:;
    ecx = e.r32(esi + 0xb8u);
    { e.retslot(esp - 4, 0x60b778u); CallRet r = e.call(0x427eb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60b778u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_GetWorldPositionRefreshed
    s0 = ld(e.rf(eax + 0x4u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = e.r64f(0xce3938u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_60b7ac;
    s0 = xdiv<PC>(s0, s1);
    edx = esp + 0x10u;
    ecx = esp + 0x2cu;
    s0 = xmul<PC>(s0, e.r64f(0xcf48a0u));
    e.swf(esp + 0x10u, st32(s0));
    { e.retslot(esp - 4, 0x60b7a6u); CallRet r = e.call(0x415550u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x60b7a6u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_MaxFloatByRef
    e.swf(esp + 0x2cu, st32(s0));
    goto L_60b7b0;
L_60b7ac:;
    s0 = s1;
L_60b7b0:;
    x0 = X{{e.sr32(esp + 0x2cu), 0u, 0u, 0u}};
L_60b7b6:;
    eax = e.r32(esi + 0x94u);
    e.w32(eax + 0x3e8u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    e.w32(eax + 0x3e4u, x0.u[0]);
    goto L_60ba10;
L_60b7d7:;
    { u32 A = e.r32(esi + 0x98u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_60ba10;
    ecx = e.r32(esi + 0xb8u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x1c0u);
    { e.retslot(esp - 4, 0x60b7f4u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60b7f4u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60ba10;
    { e.retslot(esp - 4, 0x60b801u); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60b801u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    x0 = X{{e.r32(eax + 0xa0u), 0u, 0u, 0u}};
    e.sw32(esp + 0x2cu, x0.u[0]);
    { e.retslot(esp - 4, 0x60b814u); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60b814u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    x0 = X{{e.r32(eax + 0xa8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x0.u[0]);
    { e.retslot(esp - 4, 0x60b827u); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60b827u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    x0 = X{{e.r32(eax + 0xa4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x10u, x0.u[0]);
    if (zf) goto L_60b8b3;
    ecx = e.r32(esi + 0xb8u);
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_60b8b3;
    { u32 A = edi, B = (u32)(e.r32(ecx + 0x9d4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_60b8b3;
    { e.retslot(esp - 4, 0x60b850u); CallRet r = e.call(0x427eb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60b850u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_GetWorldPositionRefreshed
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x44u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { e.retslot(esp - 4, 0x60b85du); CallRet r = e.call(0x427eb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60b85du, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_GetWorldPositionRefreshed
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x60b864u); CallRet r = e.call(0x427c90u, ecx, A, 2, RET_EAX, edx); e.popchk(0x60b864u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Vector3f_SubtractTo
    ecx = esp + 0x40u;
    { e.retslot(esp - 4, 0x60b86du); CallRet r = e.call(0x42b260u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60b86du, 0); eax = r.eax; edx = r.edx; }   // BSP_Geometry_NormalizeVectorWithFloor
    ecx = e.r32(esi + 0xb8u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x60b87au); CallRet r = e.call(0x414e10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60b87au, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_GetDerivedAffineInverse
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x48u;
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x60b888u); CallRet r = e.call(0x42d0d0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x60b888u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Vector3f_TransformDirectionOptionalNormalize
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60b89au); CallRet r = e.call(0x521370u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60b89au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Direction_ToPitchYaw
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x18u)));
    e.sw32(esp + 0x18u, x0.u[0]);
    goto L_60b9a5;
L_60b8b3:;
    ecx = e.r32(0xe188a8u);
    { u32 V = 0xb1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60b8c3u); CallRet r = e.call(0x4c5070u, ecx, A, 1, RET_ST0, edx); e.popchk(0x60b8c3u, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_InputManager_GetActionHoldTime
    e.swf(esp + 0x18u, st32(s0));
    ecx = e.r32(0xe188a8u);
    { u32 V = 0xb0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60b8d7u); CallRet r = e.call(0x4c5070u, ecx, A, 1, RET_ST0, edx); e.popchk(0x60b8d7u, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_InputManager_GetActionHoldTime
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(esi + 0xa0u));
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x1cu)));
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x2cu)));
    edi = esi + 0xa0u;
    ebp = esi + 0xa4u;
    e.wf(edi, st32(s0));
    eax = esp + 0x2cu;
    s0 = ld(e.rf(ebp));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x1cu)));
    edx = esp + 0x20u;
    ecx = edi;
    e.sw32(esp + 0x20u, x0.u[0]);
    e.wf(ebp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60b921u); CallRet r = e.call(0x415690u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60b921u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Math_ClampInPlace
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x10u)));
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    ecx = ebp;
    e.sw32(esp + 0x24u, x0.u[0]);
    e.sw32(esp + 0x20u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60b94bu); CallRet r = e.call(0x415690u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60b94bu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Math_ClampInPlace
    ecx = e.r32(0xe188a8u);
    { u32 V = 0xa1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60b95bu); CallRet r = e.call(0x4c5070u, ecx, A, 1, RET_ST0, edx); e.popchk(0x60b95bu, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_InputManager_GetActionHoldTime
    e.swf(esp + 0x1cu, st32(s0));
    ecx = e.r32(0xe188a8u);
    { u32 V = 0xa2u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60b96fu); CallRet r = e.call(0x4c5070u, ecx, A, 1, RET_ST0, edx); e.popchk(0x60b96fu, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_InputManager_GetActionHoldTime
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    x0 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x2cu)));
    edx = esp + 0x20u;
    ecx = esp + 0x14u;
    e.sw32(esp + 0x20u, x0.u[0]);
    s0 = xadd<PC>(s0, ld(e.rf(edi)));
    e.swf(esp + 0x1cu, st32(s0));
    { e.retslot(esp - 4, 0x60b99au); CallRet r = e.call(0x415510u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x60b99au, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_MinFloatByRef
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x18u)));
    s0 = xadd<PC>(s0, ld(e.rf(ebp)));
    e.swf(esp + 0x18u, st32(s0));
L_60b9a5:;
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x2cu)));
    edx = esp + 0x2cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x24u;
    ecx = esp + 0x20u;
    e.sw32(esp + 0x24u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60b9cbu); CallRet r = e.call(0x415690u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60b9cbu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Math_ClampInPlace
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x10u)));
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x24u;
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x24u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60b9f1u); CallRet r = e.call(0x415690u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60b9f1u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Math_ClampInPlace
    s0 = ld(e.srf(esp + 0x18u));
    ecx = e.r32(esi + 0x98u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x60ba10u); CallRet r = e.call(0x42aa00u, ecx, A, 3, RET_EAX, edx); e.popchk(0x60ba10u, 3); edx = r.edx; eax = r.eax; esp += 12; }   // BSP_Camera_SetAngles
L_60ba10:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    eax = 0u;
    e.sw32(esp + 0x58u, eax);
    e.sw32(esp + 0x4cu, eax);
    e.sw32(esp + 0x50u, eax);
    e.sw32(esp + 0x54u, eax);
    e.sw32(esp + 0x5cu, eax);
    e.sw32(esp + 0x60u, eax);
    e.sw32(esp + 0x58u, x0.u[0]);
    { e.retslot(esp - 4, 0x60ba3du); CallRet r = e.call(0x4bec00u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60ba3du, 0); eax = r.eax; edx = r.edx; }   // BSP_InputManager_GetSingleton
    ecx = e.r32(eax + 0x4u);
    x0 = X{{e.r32(ecx + 0x20c4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x10u, x0.u[0]);
    { e.retslot(esp - 4, 0x60ba53u); CallRet r = e.call(0x4bec00u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60ba53u, 0); eax = r.eax; edx = r.edx; }   // BSP_InputManager_GetSingleton
    edx = e.r32(eax + 0x4u);
    x0 = X{{e.r32(edx + 0x20f4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x0.u[0]);
    { e.retslot(esp - 4, 0x60ba69u); CallRet r = e.call(0x4bec00u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60ba69u, 0); eax = r.eax; edx = r.edx; }   // BSP_InputManager_GetSingleton
    eax = e.r32(eax + 0x4u);
    x0 = X{{e.r32(eax + 0x1f14u), 0u, 0u, 0u}};
    e.sw32(esp + 0x20u, x0.u[0]);
    { e.retslot(esp - 4, 0x60ba7fu); CallRet r = e.call(0x4bec00u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60ba7fu, 0); eax = r.eax; edx = r.edx; }   // BSP_InputManager_GetSingleton
    { u8 A = e.r8(esi + 0x9cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    ecx = e.r32(eax + 0x4u);
    x0 = X{{e.r32(ecx + 0x1f44u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1cu, x0.u[0]);
    if (zf) goto L_60bace;
    ecx = e.r32(0xe188d8u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60bace;
    { e.retslot(esp - 4, 0x60baa8u); CallRet r = e.call(0x927880u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60baa8u, 0); eax = r.eax; edx = r.edx; }   // BSP_ControlledTarget
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60bace;
    ecx = e.r32(0xe188d8u);
    { e.retslot(esp - 4, 0x60bab7u); CallRet r = e.call(0x927880u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60bab7u, 0); eax = r.eax; edx = r.edx; }   // BSP_ControlledTarget
    { u32 A = eax, B = (u32)(e.r32(0xe188d8u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_60bace;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x0.u[0]);
    e.sw32(esp + 0x10u, x0.u[0]);
L_60bace:;
    s0 = ld(e.srf(esp + 0x1d8u));
    ecx = e.r32(esi + 0xe8u);
    esp = (u32)(esp - 0xcu);
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x60baf6u); CallRet r = e.call(0x6062b0u, ecx, A, 3, RET_ST0, edx); e.popchk(0x60baf6u, 3); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 12; }   // BSP_AxisFilter_Step
    ecx = e.r32(esi + 0xecu);
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x1d8u));
    esp = (u32)(esp - 0xcu);
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x60bb22u); CallRet r = e.call(0x6062b0u, ecx, A, 3, RET_ST0, edx); e.popchk(0x60bb22u, 3); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 12; }   // BSP_AxisFilter_Step
    ecx = e.r32(esi + 0xb8u);
    e.swf(esp + 0x1cu, st32(s0));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60bb33u); CallRet r = e.call(0x7b9140u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60bb33u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Unit_CanDropOrdnance
    ecx = esi;
    { e.retslot(esp - 4, 0x60bb3au); CallRet r = e.call(0x604f30u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60bb3au, 0); eax = r.eax; edx = r.edx; }   // BSP_PlaneHudScreen_GetCockpitViewFlag
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_60bb48;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    goto L_60bb55;
L_60bb48:;
    { e.retslot(esp - 4, 0x60bb4du); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60bb4du, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    x0 = X{{e.r32(eax + 0x680u), 0u, 0u, 0u}};
L_60bb55:;
    ecx = esi;
    e.sw32(esp + 0x10u, x0.u[0]);
    { e.retslot(esp - 4, 0x60bb62u); CallRet r = e.call(0x604f30u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60bb62u, 0); eax = r.eax; edx = r.edx; }   // BSP_PlaneHudScreen_GetCockpitViewFlag
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_60bb70;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    goto L_60bb7d;
L_60bb70:;
    { e.retslot(esp - 4, 0x60bb75u); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60bb75u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    x0 = X{{e.r32(eax + 0x67cu), 0u, 0u, 0u}};
L_60bb7d:;
    s0 = ld(e.srf(esp + 0x10u));
    e.sw32(esp + 0x14u, x0.u[0]);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x54u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x50u, st32(s0));
    { e.retslot(esp - 4, 0x60bba0u); CallRet r = e.call(0x4f7740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60bba0u, 0); eax = r.eax; edx = r.edx; }   // BSP_PriorityLists_GetTopPopulatedLevel
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_60bbae;
    e.w8(0xe19694u, 0x1u);
    goto L_60bbdc;
L_60bbae:;
    { u8 A = e.r8(0xe19694u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_60bbdc;
    ecx = e.r32(0xe188a8u);
    { u32 V = 0xa3u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60bbc7u); CallRet r = e.call(0x4c5070u, ecx, A, 1, RET_ST0, edx); e.popchk(0x60bbc7u, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_InputManager_GetActionHoldTime
    s1 = 0.0;
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (pf) goto L_60bbdc;
    e.w8(0xe19694u, 0x0u);
L_60bbdc:;
    { e.retslot(esp - 4, 0x60bbe1u); CallRet r = e.call(0x4bec00u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60bbe1u, 0); eax = r.eax; edx = r.edx; }   // BSP_InputManager_GetSingleton
    ecx = e.r32(eax + 0x4u);
    ecx = (u32)(ecx + 0x1e90u);
    { e.retslot(esp - 4, 0x60bbefu); CallRet r = e.call(0xa92050u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60bbefu, 0); eax = r.eax; edx = r.edx; }   // BSP_InputAction_AnyBindingForcesUnitScale
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0x3bu, (u8)ebx);
    { e.retslot(esp - 4, 0x60bbfau); CallRet r = e.call(0x4bec00u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60bbfau, 0); eax = r.eax; edx = r.edx; }   // BSP_InputManager_GetSingleton
    ecx = e.r32(eax + 0x4u);
    ecx = (u32)(ecx + 0x1e90u);
    { e.retslot(esp - 4, 0x60bc08u); CallRet r = e.call(0xa92090u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60bc08u, 0); eax = r.eax; edx = r.edx; }   // BSP_InputAction_HasDeviceQuery1C
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_60bc48;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_60bc48;
    e.sw8(esp + 0x33u, (u8)eax);
L_60bc14:;
    ecx = e.r32(0xe188a8u);
    { u32 V = 0xa3u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60bc24u); CallRet r = e.call(0x606250u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60bc24u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_InputManager_IsActionEnabled
    e.sw8(esp + 0x10u, (u8)eax);
L_60bc28:;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(0xe19694u));
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)((!zf) ? 1 : 0);
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)((u8)ebx - 0x1u));
    ebx = (u32)(ebx & e.sr32(esp + 0x10u));
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60bc58;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x2cu, x0.u[0]);
    goto L_60bc6c;
L_60bc48:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x33u, 0x1u);
    if (zf) { e.tick(); goto L_60bc14; }
    e.sw8(esp + 0x10u, 0x1u);
    e.tick(); goto L_60bc28;
L_60bc58:;
    ecx = e.r32(0xe188a8u);
    { u32 V = 0xa3u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60bc68u); CallRet r = e.call(0x4c5070u, ecx, A, 1, RET_ST0, edx); e.popchk(0x60bc68u, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_InputManager_GetActionHoldTime
    e.swf(esp + 0x2cu, st32(s0));
L_60bc6c:;
    { u8 A = e.r8(esi + 0x10cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_60bccc;
    { u8 A = e.sr8(esp + 0x3bu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_60bccc;
    s0 = ld(e.rf(esi + 0x108u));
    s1 = ld(e.srf(esp + 0x2cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (pf) goto L_60bc94;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0u);
    goto L_60bccc;
L_60bc94:;
    ecx = e.r32(esi + 0xb8u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    e.w8(esi + 0x10cu, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60bca8u); CallRet r = e.call(0x927f30u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60bca8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_UnitInstance_IsLocalPlayerRole
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60bccc;
    ecx = e.r32(esi + 0xb8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60bcb9u); CallRet r = e.call(0x927f30u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60bcb9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_UnitInstance_IsLocalPlayerRole
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_60bccc;
    ecx = e.r32(esi + 0xb8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x60bcccu); CallRet r = e.call(0x77c470u, ecx, A, 2, RET_EAX, edx); e.popchk(0x60bcccu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_UnitInstance_SendRoleTransfer
L_60bccc:;
    edx = e.r32(esi + 0xb8u);
    s0 = ld(e.rf(edx + 0x9f0u));
    eax = e.r32(0xe188a8u);
    { u8 A = e.r8(eax + 0x634u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s0 = xmul<PC>(s0, s0);
    e.swf(esp + 0x18u, st32(s0));
    if (!zf) goto L_60bd04;
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x2cu)));
    goto L_60bd07;
L_60bd04:;
    x0 = X{{0u, 0u, 0u, 0u}};
L_60bd07:;
    { u8 A = e.r8(esi + 0x9cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1cu, x0.u[0]);
    if (zf) goto L_60bd7c;
    ecx = e.r32(0xe188d8u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60bef0;
    { e.retslot(esp - 4, 0x60bd29u); CallRet r = e.call(0x927880u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60bd29u, 0); eax = r.eax; edx = r.edx; }   // BSP_ControlledTarget
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60bef0;
    ecx = e.r32(0xe188d8u);
    { e.retslot(esp - 4, 0x60bd3cu); CallRet r = e.call(0x927880u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60bd3cu, 0); eax = r.eax; edx = r.edx; }   // BSP_ControlledTarget
    ecx = e.r32(0xe188d8u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_60bef0;
    { e.retslot(esp - 4, 0x60bd4fu); CallRet r = e.call(0x927880u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60bd4fu, 0); eax = r.eax; edx = r.edx; }   // BSP_ControlledTarget
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x5cu);
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60bd5au); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x60bd5au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_60bd7c;
    ecx = e.r32(0xe188d8u);
    { e.retslot(esp - 4, 0x60bd69u); CallRet r = e.call(0x927880u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60bd69u, 0); eax = r.eax; edx = r.edx; }   // BSP_ControlledTarget
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x5cu);
    { u32 V = 0x18u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60bd74u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x60bd74u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60bef0;
L_60bd7c:;
    ecx = e.r32(0xe188a8u);
    { u32 V = 0xa4u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60bd8cu); CallRet r = e.call(0x4c5070u, ecx, A, 1, RET_ST0, edx); e.popchk(0x60bd8cu, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_InputManager_GetActionHoldTime
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x14u)));
    eax = e.r32(0xe198c4u);
    ecx = e.r32(eax + 0xc0u);
    { u8 A = e.r8(ecx + 0x4u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.swf(esp + 0x20u, st32(s0));
    if (!zf) goto L_60bdb4;
    ecx = e.r32(eax + 0xbcu);
    { e.retslot(esp - 4, 0x60bdb0u); CallRet r = e.call(0x6529e0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60bdb0u, 0); edx = r.edx; eax = r.eax; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60bdd6;
L_60bdb4:;
    eax = e.r32(0xe198b8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60bdd6;
    { u32 A = e.r32(eax + 0x40u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_60bdd6;
    ecx = e.r32(eax + 0x40u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60bdcdu); CallRet r = e.call(0x608c00u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60bdcdu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_BitFlagSet_TestFlag
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60bdd6;
    x0 = X{{0u, 0u, 0u, 0u}};
    goto L_60bddc;
L_60bdd6:;
    x0 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
L_60bddc:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.sr8(esp + 0x33u));
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_60be6e;
    x2 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x20u, x0.u[0]);
    edx = e.sr32(esp + 0x20u);
    edx = (u32)(edx & 0x7fffffffu);
    e.sw32(esp + 0x20u, edx);
    { float A = fbits(x2.u[0]), B = fbits(e.sr32(esp + 0x20u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_60be6e;
    x1 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x20u, x1.u[0]);
    eax = e.sr32(esp + 0x20u);
    eax = (u32)(eax & 0x7fffffffu);
    e.sw32(esp + 0x20u, eax);
    { float A = fbits(x2.u[0]), B = fbits(e.sr32(esp + 0x20u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_60be6e;
    e.sw32(esp + 0x20u, x0.u[0]);
    edx = e.sr32(esp + 0x20u);
    e.sw32(esp + 0x20u, x1.u[0]);
    eax = e.sr32(esp + 0x20u);
    eax = (u32)(eax & 0x7fffffffu);
    edx = (u32)(edx & 0x7fffffffu);
    e.sw32(esp + 0x20u, eax);
    s0 = ld(e.srf(esp + 0x20u));
    e.sw32(esp + 0x10u, edx);
    s1 = ld(e.srf(esp + 0x10u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_60be6b;
    x1 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x1cu, x1.u[0]);
    goto L_60be6e;
L_60be6b:;
    x0 = X{{0u, 0u, 0u, 0u}};
L_60be6e:;
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x4cu, x0.u[0]);
    if (!zf) goto L_60be89;
    s0 = ld(e.srf(esp + 0x1cu));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x1d8u)));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x18u)));
    goto L_60beec;
L_60be89:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60bef0;
    { u8 A = e.sr8(esp + 0x3bu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_60bea6;
    s0 = ld(e.srf(esp + 0x2cu));
    s0 = xmul<PC>(s0, e.r64f(0xcec9e0u));
    s0 = xadd<PC>(s0, e.r64f(0xd7a280u));
    goto L_60beec;
L_60bea6:;
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x2cu)));
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xce69d0u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x20u, x0.u[0]);
    if ((cf||zf)) goto L_60bf28;
    s0 = ld(e.srf(esp + 0x20u));
    esp = (u32)(esp - 0x14u);
    e.swf(esp + 0x10u, st32(s0));
    s0 = 1.0;
    e.swf(esp + 0xcu, st32(s0));
    e.swf(esp + 0x8u, st32(s0));
    s0 = 0.0;
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xce69d0u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x60beecu); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x60beecu, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
L_60beec:;
    e.swf(esp + 0x18u, st32(s0));
L_60bef0:;
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    x1 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_60bf4b;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.sr8(esp + 0x33u));
L_60bf02:;
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, x1.u[0]);
    if (!zf) goto L_60bf2d;
    x0 = X{{e.sr32(esp + 0x2cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x20u, x0.u[0]);
    ecx = e.sr32(esp + 0x20u);
    ecx = (u32)(ecx & 0x7fffffffu);
    e.sw32(esp + 0x5cu, ecx);
    goto L_60bf64;
L_60bf28:;
    x1 = X{{0u, 0u, 0u, 0u}};
    e.tick(); goto L_60bf02;
L_60bf2d:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60bf64;
    s0 = ld(e.srf(esp + 0x2cu));
    s0 = xadd<PC>(s0, s0);
    e.swf(esp + 0x20u, st32(s0));
    edx = e.sr32(esp + 0x20u);
    edx = (u32)(edx & 0x7fffffffu);
    e.sw32(esp + 0x5cu, edx);
    goto L_60bf64;
L_60bf4b:;
    e.sw32(esp + 0x5cu, x1.u[0]);
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_60bf64;
    e.sw32(esp + 0x18u, x1.u[0]);
L_60bf64:;
    s0 = ld(e.srf(esp + 0x18u));
    s0 = std::sqrt(s0);
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    ecx = e.r32(0xe188a8u);
    { u32 V = 0xaau; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x5cu, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60bf89u); CallRet r = e.call(0x4c5090u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60bf89u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_InputManager_IsActionHeld
    ecx = e.r32(esi + 0xb8u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x64u, (u8)eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60bf9au); CallRet r = e.call(0x927f30u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60bf9au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_UnitInstance_IsLocalPlayerRole
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60c0a1;
    ecx = e.r32(esi + 0xb8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60bfafu); CallRet r = e.call(0x927f30u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60bfafu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_UnitInstance_IsLocalPlayerRole
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_60c0a1;
    ecx = e.r32(0xe188a8u);
    { u32 V = 0xaeu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60bfc7u); CallRet r = e.call(0x4c50d0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60bfc7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_InputManager_WasActionPressed
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_60c08b;
    ecx = e.r32(0xe188a8u);
    { u32 V = 0xafu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60bfdfu); CallRet r = e.call(0x4c50d0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60bfdfu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_InputManager_WasActionPressed
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_60c08b;
    ecx = e.r32(0xe188a8u);
    { u32 V = 0xa5u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60bff7u); CallRet r = e.call(0x4c50d0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60bff7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_InputManager_WasActionPressed
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_60c08b;
    ecx = e.r32(0xe188a8u);
    { u32 V = 0xa6u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60c00fu); CallRet r = e.call(0x4c50d0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60c00fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_InputManager_WasActionPressed
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_60c08b;
    ecx = e.r32(0xe188a8u);
    { u32 V = 0xa3u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60c023u); CallRet r = e.call(0x4c50d0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60c023u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_InputManager_WasActionPressed
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_60c08b;
    ecx = e.r32(0xe188a8u);
    { u32 V = 0xaau; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60c037u); CallRet r = e.call(0x4c50d0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60c037u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_InputManager_WasActionPressed
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_60c08b;
    ecx = e.r32(0xe188a8u);
    { u32 V = 0xa4u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60c04bu); CallRet r = e.call(0x4c50d0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60c04bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_InputManager_WasActionPressed
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_60c08b;
    ecx = e.r32(0xe188a8u);
    { u32 V = 0xa9u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60c05fu); CallRet r = e.call(0x4c50d0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60c05fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_InputManager_WasActionPressed
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_60c08b;
    ecx = e.r32(0xe188a8u);
    { u32 V = 0xa8u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60c073u); CallRet r = e.call(0x4c50d0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60c073u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_InputManager_WasActionPressed
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_60c08b;
    ecx = e.r32(0xe188a8u);
    { u32 V = 0xa7u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60c087u); CallRet r = e.call(0x4c50d0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60c087u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_InputManager_WasActionPressed
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60c0a1;
L_60c08b:;
    ecx = e.r32(esi + 0xb8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x60c09au); CallRet r = e.call(0x77c470u, ecx, A, 2, RET_EAX, edx); e.popchk(0x60c09au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_UnitInstance_SendRoleTransfer
    e.w8(esi + 0x10cu, 0x0u);
L_60c0a1:;
    ecx = e.r32(esi + 0xb8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60c0aeu); CallRet r = e.call(0x927f30u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60c0aeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_UnitInstance_IsLocalPlayerRole
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60c0c0;
    eax = esp + 0x4cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60c0beu); CallRet r = e.call(0x6082d0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60c0beu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PlaneHudScreen_UpdateBombFire
    goto L_60c0cc;
L_60c0c0:;
    e.w8(esi + 0xbcu, 0x0u);
    e.sw8(esp + 0x62u, 0x0u);
L_60c0cc:;
    ecx = e.r32(esi + 0xb8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60c0d9u); CallRet r = e.call(0x927f30u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60c0d9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_UnitInstance_IsLocalPlayerRole
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60c230;
    x0 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    ecx = e.r32(esi + 0xb8u);
    e.sw32(esp + 0x10u, x0.u[0]);
    { e.retslot(esp - 4, 0x60c0fau); CallRet r = e.call(0x427eb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60c0fau, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_GetWorldPositionRefreshed
    x0 = X{{e.r32(0xce3850u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(eax + 0x4u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_60c152;
    { e.retslot(esp - 4, 0x60c10du); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60c10du, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    ecx = e.r32(esi + 0xb8u);
    s0 = ld(e.rf(ecx + 0xc64u));
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.r32(eax + 0x2b8u)));
    esp = (u32)(esp - 0x14u);
    e.swf(esp + 0x10u, st32(s0));
    s0 = 0.0;
    e.swf(esp + 0xcu, st32(s0));
    s1 = ld(e.rf(0xd7a260u));
    e.sw32(esp + 0x8u, x0.u[0]);
    e.swf(esp + 0x4u, st32(s1));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x60c14eu); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x60c14eu, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    e.swf(esp + 0x10u, st32(s0));
L_60c152:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    edx = esp + 0x20u;
    e.sw32(esp + 0x20u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x18u;
    ecx = esp + 0x5cu;
    e.sw32(esp + 0x18u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60c17bu); CallRet r = e.call(0x415690u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60c17bu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Math_ClampInPlace
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    eax = esp + 0x20u;
    e.sw32(esp + 0x20u, x0.u[0]);
    x0 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x18u;
    ecx = esp + 0x50u;
    e.sw32(esp + 0x18u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60c1a9u); CallRet r = e.call(0x415690u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60c1a9u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Math_ClampInPlace
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, x0.u[0]);
    x0 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x18u;
    ecx = esp + 0x58u;
    e.sw32(esp + 0x18u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60c1d7u); CallRet r = e.call(0x415690u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60c1d7u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Math_ClampInPlace
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    ecx = esp + 0x54u;
    e.sw32(esp + 0x24u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60c1f7u); CallRet r = e.call(0x415690u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60c1f7u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Math_ClampInPlace
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    eax = esp + 0x20u;
    e.sw32(esp + 0x20u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    ecx = esp + 0x60u;
    e.sw32(esp + 0x14u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60c220u); CallRet r = e.call(0x415690u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60c220u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Math_ClampInPlace
    ecx = esp + 0x4cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0xb8u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60c230u); CallRet r = e.call(0x7b8c90u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60c230u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Plane_SetPilotCommandBlock
L_60c230:;
    x0 = X{{e.r32(esi + 0xccu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x20u, x0.u[0]);
    if ((cf||zf)) goto L_60c33e;
    s0 = ld(e.srf(esp + 0x20u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x1d8u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    e.wf(esi + 0xccu, st32(s0));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_60c33e;
    { u32 A = e.r32(esi + 0xe4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_60c33e;
    ecx = e.r32(esi + 0xb8u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x5cu);
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60c28cu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x60c28cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60c2de;
    ecx = e.r32(esi + 0xb8u);
    { e.retslot(esp - 4, 0x60c29bu); CallRet r = e.call(0x7b9510u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60c29bu, 0); eax = r.eax; edx = r.edx; }   // BSP_WeaponController_FirstBombClass
    edi = eax;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60c2de;
    { u8 A = e.r8(edi + 0x5cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_60c2de;
    ecx = e.r32(esi + 0xb8u);
    { e.retslot(esp - 4, 0x60c2b2u); CallRet r = e.call(0x7bc8c0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x60c2b2u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_WeaponController_TotalBombRounds
    s1 = ld(e.rf(0xce3e18u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_60c2de;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0xd0u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60c2ccu); CallRet r = e.call(0x42eca0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60c2ccu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ObserverRef_Set_0042ECA0
    x0 = X{{e.r32(0xd7a238u), 0u, 0u, 0u}};
    e.w32(esi + 0xccu, x0.u[0]);
    goto L_60c33e;
L_60c2de:;
    ecx = e.r32(esi + 0xe4u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x108u);
    { e.retslot(esp - 4, 0x60c2eeu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60c2eeu, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60c32d;
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x38u);
    { e.retslot(esp - 4, 0x60c2fbu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60c2fbu, 0); eax = r.eax; edx = r.edx; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60c32d;
    ecx = e.r32(0xe198c4u);
    edx = e.r32(ecx + 0xbcu);
    { u8 A = e.r8(edx + 0x5u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_60c32d;
    eax = e.r32(ecx + 0xc0u);
    { u8 A = e.r8(eax + 0x5u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_60c32d;
    edx = e.r32(esi + 0xe4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x26u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x60c32bu); CallRet r = e.call(0x4cc460u, ecx, A, 2, RET_EAX, edx); e.popchk(0x60c32bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_FrontEndManager_PushInterfaceRequest
    goto L_60c33e;
L_60c32d:;
    { e.retslot(esp - 4, 0x60c332u); CallRet r = e.call(0x424c40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60c332u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameSettings_GetSingleton
    s0 = ld(e.rf(eax + 0x460u));
    e.wf(esi + 0xccu, st32(s0));
L_60c33e:;
    ecx = (u32)e.r8(esi + 0xbdu);
    s0 = ld(e.srf(esp + 0x1d8u));
    eax = e.sr32(esp + 0x34u);
    edx = e.r32(0xe198c4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(edx + 0x68u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x60c364u); CallRet r = e.call(0x609bd0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x60c364u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_HudPlaneScreen_UpdateInstruments
    ecx = e.r32(esi + 0xb8u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60c591;
    eax = e.r32(0xe188a8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60c591;
    { u32 A = e.r32(eax + 0x19fcu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_60c591;
    x0 = X{{e.sr32(esp + 0x1d8u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_60c591;
    eax = e.r32(eax + 0x19fcu);
    x0 = X{{e.r32(eax + 0x1c4u), 0u, 0u, 0u}};
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x204u);
    e.sw32(esp + 0x10u, x0.u[0]);
    { e.retslot(esp - 4, 0x60c3c0u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x60c3c0u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    ecx = e.r32(esi + 0x5cu);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.wf(esi + ecx * 4 + 0x1cu, st32(s0));
    edx = e.r32(esi + 0x5cu);
    eax = e.r32(esi + 0xb8u);
    edx = (u32)(edx + 0x1u);
    edx = (u32)(edx & 0xfu);
    e.w32(esi + 0x5cu, edx);
    { u8 A = e.r8(eax + 0x9f8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, x0.u[0]);
    if (zf) goto L_60c413;
    eax = esi + 0x1cu;
    ecx = 0x10u;
L_60c3f3:;
    s0 = ld(e.rf(eax));
    eax = (u32)(eax + 0x4u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x18u, st32(s0));
    if (!zf) { e.tick(); goto L_60c3f3; }
    s0 = ld(e.srf(esp + 0x18u));
    s0 = xmul<PC>(s0, e.r64f(0xcef290u));
    e.swf(esp + 0x18u, st32(s0));
L_60c413:;
    { e.retslot(esp - 4, 0x60c418u); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60c418u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    edi = eax;
    { e.retslot(esp - 4, 0x60c41fu); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60c41fu, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    edi = (u32)(edi + 0xbcu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = eax + 0xb8u;
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60c435u); CallRet r = e.call(0x4155b0u, ecx, A, 1, RET_ST0, edx); e.popchk(0x60c435u, 1); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 4; }   // BSP_Float_ClampByPointer
    e.swf(esp + 0x18u, st32(s0));
    { e.retslot(esp - 4, 0x60c43eu); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60c43eu, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    edi = eax;
    { e.retslot(esp - 4, 0x60c445u); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60c445u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    ebp = eax;
    { e.retslot(esp - 4, 0x60c44cu); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60c44cu, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    s0 = ld(e.srf(esp + 0x18u));
    s0 = xsub<PC>(s0, ld(e.rf(edi + 0xb8u)));
    s0 = xmul<PC>(s0, e.r64f(0xce3d28u));
    s1 = ld(e.rf(ebp + 0xbcu));
    s1 = xsub<PC>(s1, ld(e.rf(eax + 0xb8u)));
    s0 = xdiv<PC>(s0, s1);
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x3cu, st32(s0));
    { e.retslot(esp - 4, 0x60c47du); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60c47du, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    ebp = eax;
    { e.retslot(esp - 4, 0x60c484u); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60c484u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    ebx = eax;
    { e.retslot(esp - 4, 0x60c48bu); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60c48bu, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    e.sw32(esp + 0x34u, eax);
    { e.retslot(esp - 4, 0x60c494u); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x60c494u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    s0 = ld(e.srf(esp + 0x1d8u));
    ecx = e.sr32(esp + 0x34u);
    esp = (u32)(esp - 0x18u);
    e.swf(esp + 0x14u, st32(s0));
    edi = esi + 0x84u;
    s0 = ld(e.srf(esp + 0x30u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(ebp + 0xc4u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(ebx + 0xbcu));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(ecx + 0xc0u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(eax + 0xb8u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x60c4e0u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x60c4e0u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x14u)));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x60c4f7u); CallRet r = e.call(0x42ac60u, ecx, A, 2, RET_EAX, edx); e.popchk(0x60c4f7u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Math_StepTowards
    s0 = ld(e.rf(esi + 0x80u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.rf(edi));
    s1 = ld(e.srf(esp + 0x38u));
    s2 = s1;
    s0 = xsub<PC>(s0, s2);
    s2 = ld(e.srf(esp + 0x1dcu));
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    e.wf(esi + 0x80u, st32(s0));
    edx = e.r32(0xe188a8u);
    ecx = e.r32(edx + 0x19fcu);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x60c539u); CallRet r = e.call(0xb6fbb0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x60c539u, 1); edx = r.edx; esp += 4; }   // BSP_Camera_SetFieldOfView
    edi = e.r32(esi + 0x94u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_60c591;
    s0 = ld(e.rf(esi + 0x80u));
    s0 = xmul<PC>(s0, e.r64f(0xd7a280u));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s0 = e.x87crt(0xbfa020u, s0);
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s0 = xmul<PC>(s0, e.r64f(0xd7a280u));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s0 = e.x87crt(0xbfa020u, s0);
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s0 = xdiv<PC>(ld(e.srf(esp + 0x34u)), s0);
    e.wf(edi + 0x384u, st32(s0));
L_60c591:;
    ecx = e.sr32(esp + 0x1c8u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x1c4u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x872790 BSP_RegisteredType4Effect_Update_Provisional: 315 lenh exe, ret 0x8
template <int PC, class E> CallRet lh_872790(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc9617bu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x98u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = ecx;
    s0 = ld(e.rf(ebp + 0x24u));
    eax = e.r32(ebp + 0x10u);
    s1 = ld(e.srf(esp + 0xb0u));
    ebx = e.r32(ebp + 0x14u);
    s2 = s1;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    s0 = xadd<PC>(s0, s2);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { double T = s1; s1 = s0; s0 = T; }
    edi = 0u;
    { u32 A = e.r32(ebp + 0x1cu), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.wf(ebp + 0x24u, st32(s1));
    x0 = X{{e.r32(eax + 0x68u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1cu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x6cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x20u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x70u), 0u, 0u, 0u}};
    e.sw32(esp + 0x24u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x54u), 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x0.u[0]);
    s1 = ld(e.srf(esp + 0x14u));
    x0 = X{{0u, 0u, 0u, 0u}};
    if (zf) goto L_872a31;
    { u8 A = e.r8(ebp + 0xcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_872a31;
    s2 = ld(e.rf(ebx + 0x7cu));
    { double T = s2; s2 = s1; s1 = T; }
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s1 = s2;
    if ((cf||zf)) goto L_872867;
    s2 = e.r64f(0xd7a3a0u);
    { double T = s2; s2 = s1; s1 = T; }
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s1 = s2;
    if ((cf||zf)) goto L_872847;
    { u32 A = e.r32(ebx + 0x20u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_872867;
    { float A = fbits(x0.u[0]), B = fbits(e.r32(ebp + 0x2cu)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_87283b;
    e.w32(ebp + 0x2cu, x0.u[0]);
L_87283b:;
    s2 = ld(e.rf(ebp + 0x2cu));
    s0 = xadd<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.wf(ebp + 0x2cu, st32(s1));
    goto L_87286e;
L_872847:;
    { u32 A = e.r32(ebx + 0x24u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_872867;
    x1 = X{{e.r32(ebp + 0x2cu), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_87285b;
    e.w32(ebp + 0x2cu, x0.u[0]);
L_87285b:;
    s2 = ld(e.rf(ebp + 0x2cu));
    s0 = xsub<PC>(s2, s0);
    { double T = s1; s1 = s0; s0 = T; }
    e.wf(ebp + 0x2cu, st32(s1));
    goto L_87286e;
L_872867:;
    s0 = s1;
    e.w32(ebp + 0x2cu, x0.u[0]);
L_87286e:;
    x1 = X{{e.r32(ebp + 0x2cu), 0u, 0u, 0u}};
    s1 = ld(e.rf(ebx + 0x78u));
    e.sw32(esp + 0x10u, x1.u[0]);
    eax = e.sr32(esp + 0x10u);
    eax = (u32)(eax & 0x7fffffffu);
    e.sw32(esp + 0x10u, eax);
    s2 = ld(e.srf(esp + 0x10u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_872a33;
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_8728a2;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    goto L_8728a4;
L_8728a2:;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
L_8728a4:;
    ecx = (u32)(u8)eax;
    { u32 V = 0xf87684u; esp -= 4; e.sw32(esp, V); }
    e.w32(ebp + 0x20u, ecx);
    e.w32(ebp + 0x1cu, edi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8728b8u); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0x8728b8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    esi = 0x1u;
    e.w32(0xf8769cu, (u32)(e.r32(0xf8769cu) + esi));
    ecx = 0x7acu;
    { e.retslot(esp - 4, 0x8728cdu); CallRet r = e.call(0xbac660u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8728cdu, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeTracerPool_AllocateStaticRawSlot
    e.sw32(esp + 0x18u, eax);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xb0u, edi);
    if (zf) goto L_872914;
    edi = e.r32(ebx + 0xa4u);
    ecx = e.r32(0xe188a8u);
    edx = e.r32(ecx + 0x19f0u);
    ecx = e.r32(ecx + 0x19ecu);
    edx = e.r32(edx + 0xa8u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(ebx + 0x9cu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(ebx + 0x98u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x872912u); CallRet r = e.call(0xbad6f0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x872912u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_NativeTracer_Construct
    goto L_872916;
L_872914:;
    eax = 0u;
L_872916:;
    e.w32(ebp + 0x34u, eax);
    e.w32(0xf8769cu, (u32)(e.r32(0xf8769cu) - esi));
    { u32 V = 0xf87684u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0xb4u, 0xffffffffu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x872935u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0x872935u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    s0 = ld(e.rf(ebx + 0xb8u));
    edx = e.r32(ebp + 0x10u);
    s1 = ld(e.rf(edx + 0x50u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s2 = 1.0;
    ecx = e.r32(ebp + 0x34u);
    s1 = xdiv<PC>(s2, s1);
    s0 = xdiv<PC>(s0, s1);
    s0 = xadd<PC>(s0, e.r64f(0xd7a280u));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x872961u); CallRet r = e.call(0xba9900u, ecx, A, 1, RET_EAX, edx); e.popchk(0x872961u, 1); edx = r.edx; esp += 4; }   // BSP_RegisteredType4Tracer_SetReciprocal
    eax = (u32)e.r8(ebx + 0xa0u);
    ecx = e.r32(ebp + 0x34u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x872971u); CallRet r = e.call(0xba9a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x872971u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_RegisteredType4Tracer_SetLocalSpace
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(ebx + 0x44u));
    ecx = e.r32(ebp + 0x34u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x872980u); CallRet r = e.call(0xba9920u, ecx, A, 1, RET_EAX, edx); e.popchk(0x872980u, 1); edx = r.edx; esp += 4; }   // BSP_RegisteredType4Tracer_SetTextureRate
    s0 = ld(e.rf(ebx + 0x58u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(ebp + 0x34u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x87298fu); CallRet r = e.call(0xba9940u, ecx, A, 1, RET_EAX, edx); e.popchk(0x87298fu, 1); edx = r.edx; esp += 4; }   // BSP_RegisteredType4Tracer_SetAlphaScale
    s0 = ld(e.rf(ebx + 0x5cu));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(ebp + 0x34u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x87299eu); CallRet r = e.call(0xba99c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x87299eu, 1); edx = r.edx; esp += 4; }   // BSP_RegisteredType4Tracer_SetWidthScale
    s0 = ld(e.rf(ebx + 0xacu));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(ebp + 0x34u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8729b0u); CallRet r = e.call(0xba99e0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8729b0u, 1); edx = r.edx; esp += 4; }   // BSP_RegisteredType4Tracer_SetWidthScaler
    s0 = ld(e.rf(ebx + 0xa8u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(ebp + 0x34u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8729c2u); CallRet r = e.call(0xba9a00u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8729c2u, 1); edx = r.edx; esp += 4; }   // BSP_RegisteredType4Tracer_SetWidthOffset
    s0 = ld(e.rf(ebx + 0xb0u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(ebp + 0x34u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8729d4u); CallRet r = e.call(0xba9a20u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8729d4u, 1); edx = r.edx; esp += 4; }   // BSP_RegisteredType4Tracer_SetBoneLength
    s0 = ld(e.rf(ebx + 0x60u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(ebp + 0x34u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8729e3u); CallRet r = e.call(0xba9a40u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8729e3u, 1); edx = r.edx; esp += 4; }   // BSP_RegisteredType4Tracer_SetHeightScale
    s0 = ld(e.rf(ebx + 0x74u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(ebp + 0x34u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8729f2u); CallRet r = e.call(0xba9a70u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8729f2u, 1); edx = r.edx; esp += 4; }   // BSP_RegisteredType4Tracer_SetFadeIn
    s0 = 1.0;
    esi = e.r32(ebx + 0x8cu);
    edx = e.r32(esi);
    eax = e.r32(edx + 0x8u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x872a07u); CallRet r = e.call(eax, ecx, A, 1, RET_ST0, edx); e.popchk(0x872a07u, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // 
    edx = e.r32(esi);
    eax = e.r32(edx + 0x8u);
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = esi;
    s0 = 0.0;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x872a1cu); CallRet r = e.call(eax, ecx, A, 1, RET_ST0, edx); e.popchk(0x872a1cu, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // 
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(ebp + 0x34u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x872a28u); CallRet r = e.call(0xba9a90u, ecx, A, 2, RET_EAX, edx); e.popchk(0x872a28u, 2); edx = r.edx; esp += 8; }   // BSP_RegisteredType4Tracer_SetWidthEndpoints
    s0 = ld(e.srf(esp + 0x14u));
    x0 = X{{0u, 0u, 0u, 0u}};
    goto L_872a33;
L_872a31:;
    s0 = s1;
L_872a33:;
    { u32 A = e.r32(ebp + 0x1cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_872ba4;
    ecx = e.r32(ebp + 0x10u);
    s1 = ld(e.rf(ecx + 0x50u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x10u, st32(s1));
    s1 = 1.0;
    s2 = ld(e.srf(esp + 0x10u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_872a5f;
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    goto L_872a65;
L_872a5f:;
    x1 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
L_872a65:;
    { u32 A = e.r32(ebp + 0x34u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, x1.u[0]);
    if (zf) goto L_872b04;
    esi = e.r32(ecx + 0x110u);
    { u8 A = e.r8(esi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    x0 = X{{e.r32(ecx + 0x58u), 0u, 0u, 0u}};
    e.sw32(esp + 0x18u, x0.u[0]);
    if (!zf) goto L_872a95;
    ecx = esi;
    { e.retslot(esp - 4, 0x872a95u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x872a95u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_872a95:;
    esi = (u32)(esi + 0xf0u);
    ecx = 0x10u;
    edi = esp + 0x28u;
    for (; ecx; --ecx, esi += 4, edi += 4) e.w32(edi, e.r32(esi));
    ecx = e.r32(ebp + 0x10u);
    esi = e.r32(ecx + 0x110u);
    { u8 A = e.r8(esi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_872abc;
    ecx = esi;
    { e.retslot(esp - 4, 0x872abcu); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x872abcu, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_872abc:;
    s0 = ld(e.srf(esp + 0x18u));
    esi = (u32)(esi + 0xf0u);
    ecx = 0x10u;
    edi = esp + 0x68u;
    for (; ecx; --ecx, esi += 4, edi += 4) e.w32(edi, e.r32(esi));
    esp = (u32)(esp - 0x8u);
    edx = esp + 0x24u;
    eax = esp + 0x60u;
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.swf(esp, st32(s0));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(ebp + 0x24u));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x7cu;
    e.swf(esp, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(ebp + 0x34u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x872afdu); CallRet r = e.call(0xbaabb0u, ecx, A, 6, RET_EAX, edx); e.popchk(0x872afdu, 6); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_SkinedWaterTracer_Update
    s0 = ld(e.srf(esp + 0x14u));
    x0 = X{{0u, 0u, 0u, 0u}};
L_872b04:;
    { u8 A = e.r8(ebp + 0xcu), B = (u8)(0x1u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_872b79;
    s1 = ld(e.rf(ebx + 0x84u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_872b23;
    s1 = ld(e.rf(ebp + 0x30u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0xb8u)));
    e.wf(ebp + 0x30u, st32(s1));
    goto L_872b28;
L_872b23:;
    e.w32(ebp + 0x30u, x0.u[0]);
L_872b28:;
    s1 = ld(e.rf(ebx + 0x80u));
    s2 = ld(e.rf(ebp + 0x30u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_872b67;
    s1 = e.r64f(0xd7a3a0u);
    { double A = s1, B = s0; bool U = A != A || B != B; (void)U; }
    goto L_872b47;
L_872b47:;
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_872b7b;
    { u32 A = e.r32(ebp + 0x20u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_872b7b;
    edx = e.r32(ebp);
    eax = e.r32(edx + 0x30u);
    ecx = ebp;
    e.w8(ebp + 0xcu, 0x0u);
    { e.retslot(esp - 4, 0x872b63u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x872b63u, 0); eax = r.eax; edx = r.edx; }   // 
    goto L_872b7b;
L_872b67:;
    edx = e.r32(ebp);
    eax = e.r32(edx + 0x30u);
    ecx = ebp;
    e.w8(ebp + 0xcu, 0x0u);
    { e.retslot(esp - 4, 0x872b77u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x872b77u, 0); eax = r.eax; edx = r.edx; }   // 
    goto L_872b7b;
L_872b79:;
L_872b7b:;
    ecx = e.r32(ebp + 0x34u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_872b95;
    { e.retslot(esp - 4, 0x872b87u); CallRet r = e.call(0xbaa510u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x872b87u, 0); eax = r.eax; edx = r.edx; }   // BSP_SkinedWaterTracer_IsComplete
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_872b95;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(ebp + 0x28u, x0.u[0]);
    goto L_872ba6;
L_872b95:;
    s0 = ld(e.rf(ebp + 0x28u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0xb8u)));
    e.wf(ebp + 0x28u, st32(s0));
    goto L_872ba6;
L_872ba4:;
L_872ba6:;
    ecx = e.sr32(esp + 0xa8u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0xa4u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

}  // namespace fx
