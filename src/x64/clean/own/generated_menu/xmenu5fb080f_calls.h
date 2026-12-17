// xmenu5fb080f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5fb080f_types.h"

namespace game::xmenu5fb080f {
constexpr u32 kText_ORDER1STUSE = game::exe::var::text::ORDER1STUSE;   // "ORDER1STUSE"
constexpr u32 kText_ingame_orders_aggressive = game::exe::var::text::ingame_orders_aggressive;   // "ingame.orders_aggressive"
constexpr u32 kText_ingame_orders_cancel = game::exe::var::text::ingame_orders_cancel;   // "ingame.orders_cancel"
constexpr u32 kText_ingame_orders_defensive = game::exe::var::text::ingame_orders_defensive;   // "ingame.orders_defensive"
constexpr u32 kText_ingame_orders_planeattack = game::exe::var::text::ingame_orders_planeattack;   // "ingame.orders_planeattack"
constexpr u32 kText_ingame_orders_planelanding = game::exe::var::text::ingame_orders_planelanding;   // "ingame.orders_planelanding"
constexpr u32 kText_ingame_orders_planeregroup = game::exe::var::text::ingame_orders_planeregroup;   // "ingame.orders_planeregroup"
constexpr u32 kText_ingame_orders_planeretreat = game::exe::var::text::ingame_orders_planeretreat;   // "ingame.orders_planeretreat"
constexpr u32 kText_ingame_orders_shipattack = game::exe::var::text::ingame_orders_shipattack;   // "ingame.orders_shipattack"
constexpr u32 kText_ingame_orders_shipformation = game::exe::var::text::ingame_orders_shipformation;   // "ingame.orders_shipformation"
constexpr u32 kText_ingame_orders_shipleaveformation = game::exe::var::text::ingame_orders_shipleaveformation;   // "ingame.orders_shipleaveformation"
constexpr u32 kText_ingame_orders_shipplanemove = game::exe::var::text::ingame_orders_shipplanemove;   // "ingame.orders_shipplanemove"
constexpr u32 kText_ingame_orders_shipsell = game::exe::var::text::ingame_orders_shipsell;   // "ingame.orders_shipsell"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Unit>& g_E188D8 = global<Ref<Unit>>(game::exe::var::playerObject);
inline Ref<InGameInterface>& g_E198C4 = global<Ref<InGameInterface>>(game::exe::var::view);
inline s32& g_F8898C = global<s32>(game::exe::var::data::data_F8898C);
namespace exe {
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline u8 NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<u8>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline Object_11* MenuPromptScreen_GetSingleton(Word self) { return callVia<Object_11*>(k3_00425D10, game::exe::fn::mission::promptScreen, self); }
inline float Math_AbsFloatByRef_Provisional(Word self) { return callFloatVia(k3_0042BE90, game::exe::fn::other::BSP_Math_AbsFloatByRef_Provisional, self); }
inline s32 FrontEndScreen_MarkVisibleAndRefresh(Word self) { return callVia<s32>(k3_004B6E30, game::exe::fn::other::BSP_FrontEndScreen_MarkVisibleAndRefresh, self); }
inline s32 FrontEndScreen_Close(Word self) { return callVia<s32>(k3_004B6E50, game::exe::fn::other::BSP_FrontEndScreen_Close, self); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, game::exe::fn::session::gameMode, self); }
inline bool InputAction_WasPressedThisFrame(Word a1) { return callVia<bool>(k3_004C43C0, game::exe::fn::input::actionPressed, 0, {a1}); }
inline float InputManager_GetActionHoldTime(Word a1) { return callFloatVia(k3_004C5070, game::exe::fn::camera::BSP_InputManager_GetActionHoldTime, 0, {a1}); }
inline bool InputManager_WasActionPressed(Word a1) { return callVia<bool>(k3_004C50D0, game::exe::fn::camera::BSP_InputManager_WasActionPressed, 0, {a1}); }
template <class... A> s32 GameInputContexts_PushLevel(A... a) { return callVia<s32>(k3_004D8B70, game::exe::fn::screens::openList, 0, {Word(a)...}); }
inline AwardTracker* AwardTracker_GetSingleton(Word self) { return callVia<AwardTracker*>(k3_004E1CA0, game::exe::fn::hud::awards, self); }
inline bool PointerVector_IsEmpty(Word self) { return callVia<bool>(k3_004F7230, game::exe::fn::other::BSP_PointerVector_IsEmpty, self); }
inline s32 FrontEndScreens_SetLevel3Set(Word a1, Word a2) { return callVia<s32>(k3_004F8670, game::exe::fn::screens::showOnLevel3, 0, {a1, a2}); }
inline bool InputAction_WasReleasedThisFrame(Word a1) { return call<bool>(game::exe::fn::camera::BSP_InputAction_WasReleasedThisFrame, 0, {a1}); }
inline s32 HudWeaponGroupScreen_Resume(Word self, Word edi_) { return callWith<s32>(game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Resume, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline s32 HudHintsScreen_Dismiss(Word self) { return callVia<s32>(k3_0054E610, game::exe::fn::hudHintsScreen::dismiss, self); }
inline s32 HudLimboScreen_PollRespawnInput() { return callVia<s32>(k3_00565D80, game::exe::fn::limbo::askReturnKey, 0); }
inline bool Unit_IsRoleOpenToSlot(Word self, Word a1, Word a2) { return callVia<bool>(k3_0059BBD0, game::exe::fn::unit::roleOpenToSlot, self, {a1, a2}); }
inline bool HudOrderScreen_HasPendingOrder(Word self) { return callVia<bool>(k3_005F9410, game::exe::fn::hud::BSP_HudOrderScreen_HasPendingOrder, self); }
inline s32 HudOrderScreen_HideAll(Word self) { return callVia<s32>(k3_005F9490, game::exe::fn::hud::BSP_HudOrderScreen_HideAll, self); }
inline s32 HudOrderScreen_Close(Word self) { return callVia<s32>(k3_005F9520, game::exe::fn::hud::BSP_HudOrderScreen_Close, self); }
inline s32 HudOrderScreen_TogglePermanentOrder(Word self) { return callVia<s32>(k3_005F9580, game::exe::fn::hud::BSP_HudOrderScreen_TogglePermanentOrder, self); }
inline bool Unit_IsKind9Or45Or46(Word self) { return callVia<bool>(k3_005F9710, game::exe::fn::models::BSP_Unit_IsKind9Or45Or46, self); }
inline bool Clock_F88C28AheadOfFixedStep() { return callVia<bool>(k3_005F9820, game::exe::fn::app::BSP_Clock_F88C28AheadOfFixedStep, 0); }
inline bool HudOrder_CanAttackMove() { return callVia<bool>(k3_005F9840, game::exe::fn::ai::BSP_HudOrder_CanAttackMove, 0); }
inline s32 HudOrder_OpenSubmenu() { return callVia<s32>(k3_005F98B0, game::exe::fn::hud::BSP_HudOrder_OpenSubmenu, 0); }
inline bool Unit_WithinFriendlyCaptureRadius(Word self) { return callVia<bool>(k3_005F98F0, game::exe::fn::unit::withinFriendlyCaptureRadius, self); }
inline Object_16* Unit_CastToSquadron(Word self) { return callVia<Object_16*>(k3_005F9A30, game::exe::fn::ai::BSP_Unit_CastToSquadron, self); }
inline s32 HudOrder_IssueReturnToBase() { return callVia<s32>(k3_005F9AA0, game::exe::fn::hud::BSP_HudOrder_IssueReturnToBase, 0); }
inline s32 HudOrder_IssueMoveToEntity(Word a1) { return callVia<s32>(k3_005F9B20, game::exe::fn::hud::BSP_HudOrder_IssueMoveToEntity, 0, {a1}); }
inline s32 HudOrder_ReleaseAndReturnToBase() { return callVia<s32>(k3_005F9BB0, game::exe::fn::hud::BSP_HudOrder_ReleaseAndReturnToBase, 0); }
inline s32 HudOrder_LeaveOrDisband() { return callVia<s32>(k3_005F9C40, game::exe::fn::hud::BSP_HudOrder_LeaveOrDisband, 0); }
inline s32 HudOrder_ResolveReturnToBase(Word a1) { return callVia<s32>(k3_005F9CF0, game::exe::fn::hud::BSP_HudOrder_ResolveReturnToBase, 0, {a1}); }
inline s32 HudOrder_Regroup() { return callVia<s32>(k3_005FA9F0, game::exe::fn::hud::BSP_HudOrder_Regroup, 0); }
inline s32 HudOrder_Attack() { return callVia<s32>(k3_005FAAE0, game::exe::fn::ai::BSP_HudOrder_Attack, 0); }
inline s32 HudOrder_LeaveUnit() { return callVia<s32>(k3_005FACB0, game::exe::fn::hud::BSP_HudOrder_LeaveUnit, 0); }
inline s32 HudShipScreen45_ClearTimedEntry(Word self) { return callVia<s32>(k3_00644240, game::exe::fn::ships::BSP_HudShipScreen45_ClearTimedEntry, self); }
inline s32 function_6529B0(Word self, Word a1) { return callVia<s32>(k3_006529B0, game::exe::fn::menu::fn_6529B0, self, {a1}); }
inline bool function_6529E0(Word self) { return callVia<bool>(k3_006529E0, game::exe::fn::shared::fn_6529E0, self); }
inline bool HudSupportManagerScreen_IsMode2(Word self) { return callVia<bool>(k3_00652A00, game::exe::fn::hud::BSP_HudSupportManagerScreen_IsMode2, self); }
inline bool InGameInterface_IsBaseScreenActive(Word self) { return callVia<bool>(k3_0068A140, game::exe::fn::other::BSP_InGameInterface_IsBaseScreenActive, self); }
inline s32 InGameInterface_RequestSceneForScreen54(Word self) { return callVia<s32>(k3_0068AA90, game::exe::fn::other::BSP_InGameInterface_RequestSceneForScreen54, self); }
inline s32 InGameInterface_PushControlledUnitRequest(Word self) { return callVia<s32>(k3_0068AAD0, game::exe::fn::other::BSP_InGameInterface_PushControlledUnitRequest, self); }
inline s32 InGameInterface_LeaveUnitRequestLevel(Word self) { return callVia<s32>(k3_0068AB30, game::exe::fn::hud::stopBeforeLeaving, self); }
inline s32 InGameInterface_CollapseOverlays(Word self, Word a1, Word a2) { return callVia<s32>(k3_0068AB80, game::exe::fn::hud::collapseOverlays, self, {a1, a2}); }
inline s32 AwardTracker_FinishActiveHint(Word self) { return callVia<s32>(k3_0068E420, game::exe::fn::other::BSP_AwardTracker_FinishActiveHint, self); }
inline String* AwardTracker_CopyActiveHintName(Word self, Word a1) { return callVia<String*>(k3_0068E5B0, game::exe::fn::awardTracker::copyActiveHintName, self, {a1}); }
inline bool AwardTracker_HasHintBeenShown(Word self, Word a1) { return callVia<bool>(k3_0068E600, game::exe::fn::awardTracker::hasHintBeenShown, self, {a1}); }
inline s32 AwardTracker_TriggerHint(Word self, Word a1, Word a2) { return callVia<s32>(k3_00690FD0, game::exe::fn::awardTracker::triggerHint, self, {a1, a2}); }
inline bool Unit_DirectorFlagsAllow(Word self, Word edx_) { return callRegistersVia<bool>(k3_0071C060, game::exe::fn::unit::directorAllows, self, edx_); }
inline s32 MapPing_SendLocal(Word self, Word a1, Word a2) { return callVia<s32>(k3_008E2EE0, game::exe::fn::other::BSP_MapPing_SendLocal, self, {a1, a2}); }
inline u32 ControlledTarget(Word self) { return callVia<u32>(k3_00927880, game::exe::fn::ai::BSP_ControlledTarget, self); }
inline bool UnitInstance_IsLocalPlayerRole(Word self, Word a1) { return callVia<bool>(k3_00927F30, game::exe::fn::unit::isLocalPlayersRole, self, {a1}); }
}
}
