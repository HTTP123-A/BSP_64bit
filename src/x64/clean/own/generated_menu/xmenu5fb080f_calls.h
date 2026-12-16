// xmenu5fb080f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5fb080f_types.h"

namespace game::xmenu5fb080f {
constexpr u32 kText_ORDER1STUSE = 0xCF3DB4;   // "ORDER1STUSE"
constexpr u32 kText_ingame_orders_aggressive = 0xCED660;   // "ingame.orders_aggressive"
constexpr u32 kText_ingame_orders_cancel = 0xCED5FC;   // "ingame.orders_cancel"
constexpr u32 kText_ingame_orders_defensive = 0xCED67C;   // "ingame.orders_defensive"
constexpr u32 kText_ingame_orders_planeattack = 0xCF3D24;   // "ingame.orders_planeattack"
constexpr u32 kText_ingame_orders_planelanding = 0xCF3D80;   // "ingame.orders_planelanding"
constexpr u32 kText_ingame_orders_planeregroup = 0xCF3CB4;   // "ingame.orders_planeregroup"
constexpr u32 kText_ingame_orders_planeretreat = 0xCF3D64;   // "ingame.orders_planeretreat"
constexpr u32 kText_ingame_orders_shipattack = 0xCF3D08;   // "ingame.orders_shipattack"
constexpr u32 kText_ingame_orders_shipformation = 0xCF3CD0;   // "ingame.orders_shipformation"
constexpr u32 kText_ingame_orders_shipleaveformation = 0xCF3D40;   // "ingame.orders_shipleaveformation"
constexpr u32 kText_ingame_orders_shipplanemove = 0xCF3CEC;   // "ingame.orders_shipplanemove"
constexpr u32 kText_ingame_orders_shipsell = 0xCF3D9C;   // "ingame.orders_shipsell"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<Unit>& g_E188D8 = global<Ref<Unit>>(0xE188D8);
inline Ref<InGameInterface>& g_E198C4 = global<Ref<InGameInterface>>(0xE198C4);
inline s32& g_F8898C = global<s32>(0xF8898C);
namespace exe {
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline u8 NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<u8>(k3_00425850, 0x425850, self, {a1}); }
inline Object_11* MenuPromptScreen_GetSingleton(Word self) { return call<Object_11*>(0x425D10, self); }
inline float Math_AbsFloatByRef_Provisional(Word self) { return callFloatVia(k3_0042BE90, 0x42BE90, self); }
inline s32 FrontEndScreen_MarkVisibleAndRefresh(Word self) { return call<s32>(0x4B6E30, self); }
inline s32 FrontEndScreen_Close(Word self) { return call<s32>(0x4B6E50, self); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, 0x4BCA50, self); }
inline bool InputAction_WasPressedThisFrame(Word a1) { return call<bool>(0x4C43C0, 0, {a1}); }
inline float InputManager_GetActionHoldTime(Word a1) { return callFloatVia(k3_004C5070, 0x4C5070, 0, {a1}); }
inline bool InputManager_WasActionPressed(Word a1) { return call<bool>(0x4C50D0, 0, {a1}); }
template <class... A> s32 GameInputContexts_PushLevel(A... a) { return callVia<s32>(k3_004D8B70, 0x4D8B70, 0, {Word(a)...}); }
inline AwardTracker* AwardTracker_GetSingleton(Word self) { return call<AwardTracker*>(0x4E1CA0, self); }
inline bool PointerVector_IsEmpty(Word self) { return callVia<bool>(k3_004F7230, 0x4F7230, self); }
inline s32 FrontEndScreens_SetLevel3Set(Word a1, Word a2) { return callVia<s32>(k3_004F8670, 0x4F8670, 0, {a1, a2}); }
inline bool InputAction_WasReleasedThisFrame(Word a1) { return call<bool>(0x535EE0, 0, {a1}); }
inline s32 HudWeaponGroupScreen_Resume(Word self, Word edi_) { return callWith<s32>(0x545AC0, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline s32 HudHintsScreen_Dismiss(Word self) { return callVia<s32>(k3_0054E610, 0x54E610, self); }
inline s32 HudLimboScreen_PollRespawnInput() { return call<s32>(0x565D80, 0); }
inline bool Unit_IsRoleOpenToSlot(Word self, Word a1, Word a2) { return callVia<bool>(k3_0059BBD0, 0x59BBD0, self, {a1, a2}); }
inline bool HudOrderScreen_HasPendingOrder(Word self) { return call<bool>(0x5F9410, self); }
inline s32 HudOrderScreen_HideAll(Word self) { return callVia<s32>(k3_005F9490, 0x5F9490, self); }
inline s32 HudOrderScreen_Close(Word self) { return call<s32>(0x5F9520, self); }
inline s32 HudOrderScreen_TogglePermanentOrder(Word self) { return callVia<s32>(k3_005F9580, 0x5F9580, self); }
inline bool Unit_IsKind9Or45Or46(Word self) { return callVia<bool>(k3_005F9710, 0x5F9710, self); }
inline bool Clock_F88C28AheadOfFixedStep() { return callVia<bool>(k3_005F9820, 0x5F9820, 0); }
inline bool HudOrder_CanAttackMove() { return callVia<bool>(k3_005F9840, 0x5F9840, 0); }
inline s32 HudOrder_OpenSubmenu() { return call<s32>(0x5F98B0, 0); }
inline bool Unit_WithinFriendlyCaptureRadius(Word self) { return callVia<bool>(k3_005F98F0, 0x5F98F0, self); }
inline Object_16* Unit_CastToSquadron(Word self) { return call<Object_16*>(0x5F9A30, self); }
inline s32 HudOrder_IssueReturnToBase() { return call<s32>(0x5F9AA0, 0); }
inline s32 HudOrder_IssueMoveToEntity(Word a1) { return call<s32>(0x5F9B20, 0, {a1}); }
inline s32 HudOrder_ReleaseAndReturnToBase() { return callVia<s32>(k3_005F9BB0, 0x5F9BB0, 0); }
inline s32 HudOrder_LeaveOrDisband() { return callVia<s32>(k3_005F9C40, 0x5F9C40, 0); }
inline s32 HudOrder_ResolveReturnToBase(Word a1) { return callVia<s32>(k3_005F9CF0, 0x5F9CF0, 0, {a1}); }
inline s32 HudOrder_Regroup() { return callVia<s32>(k3_005FA9F0, 0x5FA9F0, 0); }
inline s32 HudOrder_Attack() { return callVia<s32>(k3_005FAAE0, 0x5FAAE0, 0); }
inline s32 HudOrder_LeaveUnit() { return callVia<s32>(k3_005FACB0, 0x5FACB0, 0); }
inline s32 HudShipScreen45_ClearTimedEntry(Word self) { return call<s32>(0x644240, self); }
inline s32 function_6529B0(Word self, Word a1) { return callVia<s32>(k3_006529B0, 0x6529B0, self, {a1}); }
inline bool function_6529E0(Word self) { return callVia<bool>(k3_006529E0, 0x6529E0, self); }
inline bool HudSupportManagerScreen_IsMode2(Word self) { return call<bool>(0x652A00, self); }
inline bool InGameInterface_IsBaseScreenActive(Word self) { return call<bool>(0x68A140, self); }
inline s32 InGameInterface_RequestSceneForScreen54(Word self) { return call<s32>(0x68AA90, self); }
inline s32 InGameInterface_PushControlledUnitRequest(Word self) { return callVia<s32>(k3_0068AAD0, 0x68AAD0, self); }
inline s32 InGameInterface_LeaveUnitRequestLevel(Word self) { return callVia<s32>(k3_0068AB30, 0x68AB30, self); }
inline s32 InGameInterface_CollapseOverlays(Word self, Word a1, Word a2) { return callVia<s32>(k3_0068AB80, 0x68AB80, self, {a1, a2}); }
inline s32 AwardTracker_FinishActiveHint(Word self) { return call<s32>(0x68E420, self); }
inline String* AwardTracker_CopyActiveHintName(Word self, Word a1) { return call<String*>(0x68E5B0, self, {a1}); }
inline bool AwardTracker_HasHintBeenShown(Word self, Word a1) { return call<bool>(0x68E600, self, {a1}); }
inline s32 AwardTracker_TriggerHint(Word self, Word a1, Word a2) { return call<s32>(0x690FD0, self, {a1, a2}); }
inline bool Unit_DirectorFlagsAllow(Word self, Word edx_) { return callRegistersVia<bool>(k3_0071C060, 0x71C060, self, edx_); }
inline s32 MapPing_SendLocal(Word self, Word a1, Word a2) { return call<s32>(0x8E2EE0, self, {a1, a2}); }
inline u32 ControlledTarget(Word self) { return call<u32>(0x927880, self); }
inline bool UnitInstance_IsLocalPlayerRole(Word self, Word a1) { return callVia<bool>(k3_00927F30, 0x927F30, self, {a1}); }
}
}
