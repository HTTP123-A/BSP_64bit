// xmenu645f10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu645f10e_types.h"

namespace game::xmenu645f10e {
constexpr u32 kTable_InGameHudRootScreen = game::exe::var::rdata::inGameHudRootScreenVtable;   // table of functions
constexpr u32 kTable_InGameHudRootScreen_ = game::exe::var::rdata::hudRootListenerVtable;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_ClosedUnitHUD_Group = game::exe::var::text::ClosedUnitHUD_Group;   // "ClosedUnitHUD_Group"
constexpr u32 kText_FlagJP_Icon = game::exe::var::text::FlagJP_Icon;   // "FlagJP_Icon"
constexpr u32 kText_FlagUS_Icon = game::exe::var::text::FlagUS_Icon;   // "FlagUS_Icon"
constexpr u32 kText_GUI_powerups = game::exe::var::text::GUI_powerups;   // "GUI_powerups"
constexpr u32 kText_GUI_selector = game::exe::var::text::GUI_selector;   // "GUI_selector"
constexpr u32 kText_GUI_unit = game::exe::var::text::GUI_unit;   // "GUI_unit"
constexpr u32 kText_Medal_Icon = game::exe::var::text::Medal_Icon;   // "Medal_Icon"
constexpr u32 kText_Medal_Text = game::exe::var::text::Medal_Text;   // "Medal_Text"
constexpr u32 kText_Units_Group = game::exe::var::text::Units_Group;   // "Units_Group"
constexpr u32 kText_WeaponInfo_Text = game::exe::var::text::WeaponInfo_Text;   // "WeaponInfo_Text"
constexpr u32 kText_circletemplate_Section = game::exe::var::text::circletemplate_Section;   // "circletemplate_Section"
constexpr u32 kText_puptemplate_Icon = game::exe::var::text::puptemplate_Icon;   // "puptemplate_Icon"
constexpr u32 kText_unit_HP_damage_Icon = game::exe::var::text::unit_HP_damage_Icon;   // "unit_HP_damage_Icon"
constexpr u32 kText_unit_HP_healthy_Icon = game::exe::var::text::unit_HP_healthy_Icon;   // "unit_HP_healthy_Icon"
constexpr u32 kText_unit_command_Icon = game::exe::var::text::unit_command_Icon;   // "unit_command_Icon"
constexpr u32 kText_unit_name_Text = game::exe::var::text::unit_name_Text;   // "unit_name_Text"
constexpr u32 kText_unit_payload_Icon = game::exe::var::text::unit_payload_Icon;   // "unit_payload_Icon"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<Object_12>& g_E188A8 = global<Ref<Object_12>>(game::exe::var::theGame);
inline Ref<Object_11>& g_E188D8 = global<Ref<Object_11>>(game::exe::var::playerObject);
inline Ref<FrontEndManager>& g_E198C4 = global<Ref<FrontEndManager>>(game::exe::var::view);
namespace exe {
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline char* memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<char*>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, game::exe::fn::ai::BSP_TargetObserver_Destruct, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, game::exe::fn::screen::open, self, {a1, a2}); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline bool Unit_IsSelectableForControl(Word self, Word edx_, Word a1) { return callRegistersVia<bool>(k3_00645060, game::exe::fn::entity::isSelectable, self, edx_, {a1}); }
inline s32 InGameHudRoot_SetControlledUnit(Word self, Word a1) { return callVia<s32>(k3_00645600, game::exe::fn::hud::BSP_InGameHudRoot_SetControlledUnit, self, {a1}); }
inline s32 NativeStringPair_DestroyStorage(Word self) { return callVia<s32>(k3_00645FC0, game::exe::fn::other::BSP_NativeStringPair_DestroyStorage_00645FC0, self); }
inline s32 InGameHudRoot_PushControlledUnitInterface() { return callVia<s32>(k3_00647040, game::exe::fn::hud::BSP_InGameHudRoot_PushControlledUnitInterface, 0); }
inline s32 function_647540(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00647540, game::exe::fn::other::fn_647540, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_647AD0(Word self) { return callVia<s32>(k3_00647AD0, game::exe::fn::menu::fn_647AD0, self); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
}
}
