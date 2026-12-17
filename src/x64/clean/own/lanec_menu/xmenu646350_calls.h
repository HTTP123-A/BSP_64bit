// xmenu646350_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu646350_types.h"

namespace game::xmenu646350 {
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
inline Ref<Object_9>& g_E198C4 = global<Ref<Object_9>>(game::exe::var::view);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 SubmarineCamera_SelectMode(Word self, Word a1) { return callVia<s32>(k3_0042CB70, game::exe::fn::ships::BSP_SubmarineCamera_SelectMode, self, {a1}); }
inline s32 CommandTarget_FromEntity(Word self, Word a1, Word a2) { return callVia<s32>(k3_00465080, game::exe::fn::planes::targetOfUnit, self, {a1, a2}); }
inline bool InputAction_WasPressedThisFrame(Word a1) { return callVia<bool>(k3_004C43C0, game::exe::fn::input::actionPressed, 0, {a1}); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline s32 HudBinoculars_UpdateView(Word self, Word a1) { return callVia<s32>(k3_0051F330, game::exe::fn::binoculars::update, self, {a1}); }
inline s32 HudScreen2E_SetViewCentre(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_005454B0, game::exe::fn::weaponGroups::centre, self, {a1, a2, a3}); }
inline s32 HudWeaponGroupScreen_Release(Word self) { return callVia<s32>(k3_005470C0, game::exe::fn::weaponGroups::release, self); }
inline s32 HudWeaponGroupScreen_Update(Word self) { return callVia<s32>(k3_005484F0, game::exe::fn::weaponGroups::update, self); }
inline s32 HudWeaponGroupScreen_BindUnit(Word self, Word a1, Word a2) { return callVia<s32>(k3_00549260, game::exe::fn::weaponGroups::bind, self, {a1, a2}); }
inline s32 function_644680(Word self) { return callVia<s32>(k3_00644680, game::exe::fn::menu::fn_644680, self); }
inline s32 NativeStringPair_DestroyStorage(Word self) { return callVia<s32>(k3_00645FC0, game::exe::fn::other::BSP_NativeStringPair_DestroyStorage_00645FC0, self); }
inline s32 STL_Copy_NativeStringPair(Word a1, Word a2, Word a3) { return callVia<s32>(k3_006462A0, game::exe::fn::other::STL_Copy_NativeStringPair_006462A0, 0, {a1, a2, a3}); }
inline s32 STL_CopyBackward_NativeStringPair(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00646350, game::exe::fn::other::STL_CopyBackward_NativeStringPair_00646350, 0, {a1, a2, a3}); }
inline s32 NativeStringPair_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00646E20, game::exe::fn::other::BSP_NativeStringPair_CopyConstruct_00646E20, self, {a1}); }
inline s32 STL_Fill_NativeStringPair(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00646F20, game::exe::fn::other::STL_Fill_NativeStringPair_00646F20, 0, {a1, a2, a3}); }
inline s32 function_647270(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00647270, game::exe::fn::other::fn_647270, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_6473E0() { return callVia<s32>(k3_006473E0, game::exe::fn::menu::fn_6473E0, 0); }
inline s32 function_6474C0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_006474C0, game::exe::fn::menu::fn_6474C0, 0, {a1, a2, a3}); }
inline s32 function_647AA0(Word a1, Word a2) { return callVia<s32>(k3_00647AA0, game::exe::fn::menu::fn_647AA0, 0, {a1, a2}); }
inline s32 function_647B20(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00647B20, game::exe::fn::menu::fn_647B20, self, {a1, a2, a3}); }
inline s32 function_647D80(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00647D80, game::exe::fn::other::fn_647D80, self, {a1, a2, a3}); }
inline s32 HudShipView_UpdateViewInput(Word self, Word a1) { return callVia<s32>(k3_0064A400, game::exe::fn::ships::BSP_HudShipView_UpdateViewInput, self, {a1}); }
inline s32 SessionMessage148_Construct(Word self) { return callVia<s32>(k3_0064A820, game::exe::fn::sessionMessage148::construct, self); }
inline s32 HudUnitOrder_UpdateIntegratedControls(Word self, Word a1) { return callVia<s32>(k3_0064B870, game::exe::fn::hud::BSP_HudUnitOrder_UpdateIntegratedControls, self, {a1}); }
inline s32 HudPeriscopeScreen_AttachUnit(Word self) { return callVia<s32>(k3_00650210, game::exe::fn::ships::BSP_HudPeriscopeScreen_AttachUnit, self); }
inline s32 SubmarineCamera_ScalarDeletingDtor(Word self, Word a1) { return callVia<s32>(k3_006508F0, game::exe::fn::ships::BSP_SubmarineCamera_ScalarDeletingDtor, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline bool Observer_IsPairRegistered(Word self, Word edx_) { return callRegistersVia<bool>(k3_00694AF0, game::exe::fn::entity::isWatching, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline s32 UnitInstance_SendRoleTransfer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C470, game::exe::fn::message::sendRole, self, {a1, a2}); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, game::exe::fn::unit::orderGiven, self, {a1, a2, a3}); }
inline s32 function_812960(Word self) { return callVia<s32>(k3_00812960, game::exe::fn::other::fn_812960, self); }
inline s32 Unit_TorpedoStockTotal(Word self) { return callVia<s32>(k3_00815850, game::exe::fn::weapons::BSP_Unit_TorpedoStockTotal, self); }
inline bool UnitInstance_IsLocalPlayerRole(Word self, Word a1) { return callVia<bool>(k3_00927F30, game::exe::fn::unit::isLocalPlayersRole, self, {a1}); }
}
}
