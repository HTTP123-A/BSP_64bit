// xmenu65daa0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu65daa0f_types.h"

namespace game::xmenu65daa0f {
constexpr u32 kText_GUI_support_infopanel = game::exe::var::text::GUI_support_infopanel;   // "GUI_support_infopanel"
constexpr u32 kText_SpawnThing_Icon = game::exe::var::text::SpawnThing_Icon;   // "SpawnThing_Icon"
constexpr u32 kText_Unit_Icon = game::exe::var::text::Unit_Icon;   // "Unit_Icon"
constexpr u32 kText_center_Group = game::exe::var::text::center_Group;   // "center_Group"
constexpr u32 kText_circle_full_Section = game::exe::var::text::circle_full_Section;   // "circle_full_Section"
constexpr u32 kText_circle_large_Group = game::exe::var::text::circle_large_Group;   // "circle_large_Group"
constexpr u32 kText_circle_left_Section = game::exe::var::text::circle_left_Section;   // "circle_left_Section"
constexpr u32 kText_circle_right_Section = game::exe::var::text::circle_right_Section;   // "circle_right_Section"
constexpr u32 kText_icon_L_Icon = game::exe::var::text::icon_L_Icon;   // "icon_L_Icon"
constexpr u32 kText_keret_FrameBox = game::exe::var::text::keret_FrameBox;   // "keret_FrameBox"
constexpr u32 kText_map_Group = game::exe::var::text::map_Group;   // "map_Group"
constexpr u32 kText_minimap_FrameBox = game::exe::var::text::minimap_FrameBox;   // "minimap_FrameBox"
constexpr u32 kText_minimap_map_Icon = game::exe::var::text::minimap_map_Icon;   // "minimap_map_Icon"
constexpr u32 kText_nagykep_Icon = game::exe::var::text::nagykep_Icon;   // "nagykep_Icon"
constexpr u32 kText_piros_Icon = game::exe::var::text::piros_Icon;   // "piros_Icon"
constexpr u32 kText_pload_Group = game::exe::var::text::pload_Group;   // "pload_Group"
constexpr u32 kText_powerup_tip_FrameBox = game::exe::var::text::powerup_tip_FrameBox;   // "powerup_tip_FrameBox"
constexpr u32 kText_pum_info_Text = game::exe::var::text::pum_info_Text;   // "pum_info_Text"
constexpr u32 kText_resource_Text = game::exe::var::text::resource_Text;   // "resource_Text"
constexpr u32 kText_sm_close_Group = game::exe::var::text::sm_close_Group;   // "sm_close_Group"
constexpr u32 kText_sotet_Icon = game::exe::var::text::sotet_Icon;   // "sotet_Icon"
constexpr u32 kText_support_Icon = game::exe::var::text::support_Icon;   // "support_Icon"
constexpr u32 kText_unit_name_Text = game::exe::var::text::unit_name_Text;   // "unit_name_Text"
constexpr u32 kText_up_1_Icon = game::exe::var::text::up_1_Icon;   // "up_1_Icon"
constexpr u32 kText_up_2_Icon = game::exe::var::text::up_2_Icon;   // "up_2_Icon"
constexpr u32 kText_up_3_Icon = game::exe::var::text::up_3_Icon;   // "up_3_Icon"
constexpr u32 kText_up_4_Icon = game::exe::var::text::up_4_Icon;   // "up_4_Icon"
constexpr u32 kText_vilagos_Icon = game::exe::var::text::vilagos_Icon;   // "vilagos_Icon"
constexpr u32 kText_without_pload_Group = game::exe::var::text::without_pload_Group;   // "without_pload_Group"
namespace exe {
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<Vec3*>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 function_AA86B0(Word self, Word a1) { return callVia<s32>(k3_00AA86B0, game::exe::fn::other::fn_AA86B0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 HudSupportManager_RebindSlots(Word self) { return callVia<s32>(k3_0065D220, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots, self); }
}
}
