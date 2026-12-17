// xships519340e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships519340e_types.h"

namespace game::xships519340e {
constexpr u32 kText_GUI_cross_gunstate = game::exe::var::text::GUI_cross_gunstate;   // "GUI_cross_gunstate"
constexpr u32 kText_GUI_cross_ship = game::exe::var::text::GUI_cross_ship;   // "GUI_cross_ship"
inline float& g_E08CAC = global<float>(game::exe::var::data::data_E08CAC);
inline Ref<Object_8>& g_E188D8 = global<Ref<Object_8>>(game::exe::var::playerObject);
inline float& g_E197E8 = global<float>(game::exe::var::data::data_E197E8);
inline float& g_E197F0 = global<float>(game::exe::var::data::data_E197F0);
inline float& g_E197F4 = global<float>(game::exe::var::data::data_E197F4);
inline float& g_E197F8 = global<float>(game::exe::var::data::data_E197F8);
inline Ref<InGameInterface>& g_E198C4 = global<Ref<InGameInterface>>(game::exe::var::view);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(game::exe::var::missionEvents);
namespace exe {
inline s32 GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 HudObserverSet_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_0043DF90, game::exe::fn::hud::BSP_HudObserverSet_Construct_0043df90, self, {a1, a2}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline s32 HudWeaponGroupScreen_HideSlotWidgets(Word self) { return callVia<s32>(k3_005452F0, game::exe::fn::weaponGroups::hideSlots, self); }
inline s32 HudWeaponGroupScreen_Suspend(Word self) { return callVia<s32>(k3_00545360, game::exe::fn::weaponGroups::suspend, self); }
inline s32 HudShipScreen45_ApplyUnit(Word self) { return callVia<s32>(k3_0064AE20, game::exe::fn::ships::BSP_HudShipScreen45_ApplyUnit, self); }
inline s32 InGameInterface_LeaveUnitRequestLevel(Word self) { return callVia<s32>(k3_0068AB30, game::exe::fn::hud::stopBeforeLeaving, self); }
inline s32 InGameInterface_CollapseOverlays(Word self, Word a1, Word a2) { return callVia<s32>(k3_0068AB80, game::exe::fn::hud::collapseOverlays, self, {a1, a2}); }
inline s32 WarningManager_DispatchRepairChannel(Word self, Word a1, Word a2) { return callVia<s32>(k3_00983C10, game::exe::fn::events::reportRepairChoice, self, {a1, a2}); }
}
}
