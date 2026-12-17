// xmenu66cc80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu66cc80e_types.h"

namespace game::xmenu66cc80e {
constexpr u32 kTable_FrontEndManager = game::exe::vtable::EntityWatcherC;   // table of functions
constexpr u32 kTable_HudSupportManagerScreen = game::exe::var::rdata::rdata_CF6B44;   // table of functions
constexpr u32 kTable_HudSupportManagerScreen_ = game::exe::var::rdata::rdata_CF6544;   // table of functions
constexpr u32 kTable_ObserverHandleDerived = game::exe::vtable::EntityWatcherB;   // table of functions
constexpr u32 kText_FE_initial = game::exe::var::text::FE_initial;   // "FE_initial"
constexpr u32 kText_GUI_binoculars = game::exe::var::text::GUI_binoculars;   // "GUI_binoculars"
constexpr u32 kText_Main_Listbox = game::exe::var::text::Main_Listbox;   // "Main_Listbox"
constexpr u32 kText_TacticalSheetGui = game::exe::var::text::TacticalSheetGui;   // "TacticalSheetGui"
inline Ref<Object_62>& g_E188A8 = global<Ref<Object_62>>(game::exe::var::theGame);
inline Ref<InGameInterface>& g_E198C4 = global<Ref<InGameInterface>>(game::exe::var::view);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
inline Ref<Object_58>& g_F8BBF4 = global<Ref<Object_58>>(game::exe::var::inputDevices);
inline Ref<RenderService>& g_F8D39C = global<Ref<RenderService>>(game::exe::var::ship::updateSubmarine);
namespace exe {
inline bool InputAction_HasDeviceQuery1C(Word self) { return callVia<bool>(k3_00A92090, game::exe::fn::camera::BSP_InputAction_HasDeviceQuery1C, self); }
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, game::exe::fn::hud::BSP_GuiListbox_SetListener, self, {a1}); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline GuiListbox* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiListbox*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiWidget_SetAlphaRecursive(Word self, Word a1) { return callVia<s32>(k3_00AA8610, game::exe::fn::hud::BSP_GuiWidget_SetAlphaRecursive, self, {a1}); }
inline s32 RenderService_GetTransition(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B0CFC0, game::exe::fn::render::BSP_RenderService_GetTransition, self, {a1, a2, a3}); }
inline s32 RenderService_SetTransition(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00B0D6A0, game::exe::fn::render::BSP_RenderService_SetTransition, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline InGameInterface* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<InGameInterface*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 Math_ClampInPlace(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00415690, game::exe::fn::other::BSP_Math_ClampInPlace, self, edx_, {a1}); }
inline s32 GameSettings_GetSingleton(Word self) { return callVia<s32>(k3_00424C40, game::exe::fn::settings::get, self); }
inline InGameInterface* GameTuning_GetSingleton(Word self) { return callVia<InGameInterface*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline s32 function_4870F0() { return callVia<s32>(k3_004870F0, game::exe::fn::other::makeRowListHead, 0); }
inline s32 ControlledListener_Publish(Word self) { return callVia<s32>(k3_004BCA80, game::exe::fn::shipUnit::endControl, self); }
inline Object_48* InputManager_GetSingleton(Word self) { return callVia<Object_48*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline s32 Singleton_Destroy(Word self) { return callVia<s32>(k3_004C0EF0, game::exe::fn::app::BSP_Singleton_Destroy_00f8753c, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 function_4C1630() { return callVia<s32>(k3_004C1630, game::exe::fn::other::fn_4C1630, 0); }
inline s32 function_4E79F0() { return callVia<s32>(k3_004E79F0, game::exe::fn::other::fn_4E79F0, 0); }
inline s32 FrontEndScreen_Construct(Word self) { return callVia<s32>(k3_004F7180, game::exe::fn::other::BSP_FrontEndScreen_Construct, self); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline s32 HudWeaponGroupScreen_Update(Word self) { return callVia<s32>(k3_005484F0, game::exe::fn::weaponGroups::update, self); }
inline Object_38* function_5828E0() { return callVia<Object_38*>(k3_005828E0, game::exe::fn::other::fn_5828E0, 0); }
inline s32 function_59FD60() { return callVia<s32>(k3_0059FD60, game::exe::fn::other::fn_59FD60, 0); }
inline bool InputManager_IsActionEnabled(Word a1) { return callVia<bool>(k3_00606250, game::exe::fn::camera::BSP_InputManager_IsActionEnabled, 0, {a1}); }
inline InGameInterface* InGameHudRoot_ForceSelectUnit(Word self, Word edi_) { return callWith<InGameInterface*>(game::exe::fn::inGameHudRoot::forceSelectUnit, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline s32 function_659350() { return callVia<s32>(k3_00659350, game::exe::fn::other::fn_659350, 0); }
inline s32 function_6593A0() { return callVia<s32>(k3_006593A0, game::exe::fn::other::fn_6593A0, 0); }
inline s32 function_659480() { return callVia<s32>(k3_00659480, game::exe::fn::other::fn_659480, 0); }
inline s32 function_659550() { return callVia<s32>(k3_00659550, game::exe::fn::other::fn_659550, 0); }
inline s32 function_6595C0() { return callVia<s32>(k3_006595C0, game::exe::fn::other::fn_6595C0, 0); }
inline s32 function_659630() { return callVia<s32>(k3_00659630, game::exe::fn::other::fn_659630, 0); }
inline s32 function_6596A0() { return callVia<s32>(k3_006596A0, game::exe::fn::other::fn_6596A0, 0); }
inline s32 function_6596C0() { return callVia<s32>(k3_006596C0, game::exe::fn::other::fn_6596C0, 0); }
inline s32 function_659760() { return callVia<s32>(k3_00659760, game::exe::fn::other::fn_659760, 0); }
inline Object_35* function_659B40() { return callVia<Object_35*>(k3_00659B40, game::exe::fn::other::fn_659B40, 0); }
inline Object_34* function_659B90() { return callVia<Object_34*>(k3_00659B90, game::exe::fn::other::fn_659B90, 0); }
inline Object_36* function_659EB0() { return callVia<Object_36*>(k3_00659EB0, game::exe::fn::other::fn_659EB0, 0); }
inline Object_37* function_659F40() { return callVia<Object_37*>(k3_00659F40, game::exe::fn::other::fn_659F40, 0); }
inline Object_39* function_659F90() { return callVia<Object_39*>(k3_00659F90, game::exe::fn::other::fn_659F90, 0); }
inline s32 function_6641B0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006641B0, game::exe::fn::other::fn_6641B0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_664450(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00664450, game::exe::fn::other::fn_664450, self, {a1, a2, a3, a4, a5}); }
inline s32 function_66CC80(Word self, Word a1) { return callVia<s32>(k3_0066CC80, game::exe::fn::menu::fn_66CC80, self, {a1}); }
inline s32 function_66DC90(Word self, Word a1) { return callVia<s32>(k3_0066DC90, game::exe::fn::menu::fn_66DC90, self, {a1}); }
inline s32 HudSupportManagerScreen_RefreshView(Word self) { return callVia<s32>(k3_00670020, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshView, self); }
inline s32 HudBinoculars_UpdateViewAndRecentre(Word self, Word a1) { return callVia<s32>(k3_0067C0E0, game::exe::fn::hud::BSP_HudBinoculars_UpdateViewAndRecentre, self, {a1}); }
inline bool InGameInterface_ApplyPendingLevelChange(Word self) { return callVia<bool>(k3_0068A9C0, game::exe::fn::other::BSP_InGameInterface_ApplyPendingLevelChange, self); }
inline s32 UnitInstance_SendRoleTransfer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C470, game::exe::fn::message::sendRole, self, {a1, a2}); }
inline s32 UnitInstance_IssueOrder(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00816A40, game::exe::fn::other::BSP_UnitInstance_IssueOrder, self, {a1, a2, a3}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
inline bool UnitInstance_IsLocalPlayerRole(Word self, Word a1) { return callVia<bool>(k3_00927F30, game::exe::fn::unit::isLocalPlayersRole, self, {a1}); }
}
}
