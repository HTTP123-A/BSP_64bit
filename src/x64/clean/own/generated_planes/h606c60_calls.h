#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h606c60_types.h"

namespace game::h606c60 {
constexpr u32 kText_cross_F2_Icon = game::exe::var::text::cross_F2_Icon;   // "cross_F2_Icon"
constexpr u32 kText_cross_L_Icon = game::exe::var::text::cross_L_Icon;   // "cross_L_Icon"
constexpr u32 kText_cross_HF_Icon = game::exe::var::text::cross_HF_Icon;   // "cross_HF_Icon"
constexpr u32 kText_cross_H_Icon = game::exe::var::text::cross_H_Icon;   // "cross_H_Icon"
constexpr u32 kText_cross_F_Icon = game::exe::var::text::cross_F_Icon;   // "cross_F_Icon"
constexpr u32 kText_cross__Icon = game::exe::var::text::cross_Icon;   // "cross__Icon"
constexpr u32 kText_payload_type_Icon = game::exe::var::text::payload_type_Icon;   // "payload_type_Icon"
constexpr u32 kText_ship_payload_2_Icon = game::exe::var::text::ship_payload_2_Icon;   // "ship_payload_2_Icon"
constexpr u32 kText_ship_payload_1_Icon = game::exe::var::text::ship_payload_1_Icon;   // "ship_payload_1_Icon"
constexpr u32 kText_plane_payload_Group = game::exe::var::text::plane_payload_Group;   // "plane_payload_Group"
constexpr u32 kText_muhorizont_Model = game::exe::var::text::muhorizont_Model;   // "muhorizont_Model"
constexpr u32 kText_ship_speed_num3_Icon = game::exe::var::text::ship_speed_num3_Icon;   // "ship_speed_num3_Icon"
constexpr u32 kText_ship_speed_num2_Icon = game::exe::var::text::ship_speed_num2_Icon;   // "ship_speed_num2_Icon"
constexpr u32 kText_ship_speed_num1_Icon = game::exe::var::text::ship_speed_num1_Icon;   // "ship_speed_num1_Icon"
constexpr u32 kText_plane_warning_Icon = game::exe::var::text::plane_warning_Icon;   // "plane_warning_Icon"
constexpr u32 kText_plane_arrow_red_Icon = game::exe::var::text::plane_arrow_red_Icon;   // "plane_arrow_red_Icon"
constexpr u32 kText_plane_arrow_blue_Icon = game::exe::var::text::plane_arrow_blue_Icon;   // "plane_arrow_blue_Icon"
constexpr u32 kText_plane_turbo_warning_Icon = game::exe::var::text::plane_turbo_warning_Icon;   // "plane_turbo_warning_Icon"
constexpr u32 kText_plane_turbo_arrow_Icon = game::exe::var::text::plane_turbo_arrow_Icon;   // "plane_turbo_arrow_Icon"
constexpr u32 kText_turbo_Group = game::exe::var::text::turbo_Group;   // "turbo_Group"
constexpr u32 kText_plane_stick_Icon = game::exe::var::text::plane_stick_Icon;   // "plane_stick_Icon"
constexpr u32 kText_GUI_plane = game::exe::var::text::GUI_plane;   // "GUI_plane"
constexpr u32 kText_VillanasJobb_Icon = game::exe::var::text::VillanasJobb_Icon;   // "VillanasJobb_Icon"
constexpr u32 kText_VillanasBal_Icon = game::exe::var::text::VillanasBal_Icon;   // "VillanasBal_Icon"
constexpr u32 kText_VillanasAlso_Icon = game::exe::var::text::VillanasAlso_Icon;   // "VillanasAlso_Icon"
constexpr u32 kText_VillanasFelso_Icon = game::exe::var::text::VillanasFelso_Icon;   // "VillanasFelso_Icon"
constexpr u32 kText_RepairZone_Text = game::exe::var::text::RepairZone_Text;   // "RepairZone_Text"
constexpr u32 kText_AttackRun_Text = game::exe::var::text::AttackRun_Text;   // "AttackRun_Text"
constexpr u32 kText_GUI_plane_effects = game::exe::var::text::GUI_plane_effects;   // "GUI_plane_effects"
constexpr u32 kText_payload_template_Section = game::exe::var::text::payload_template_Section;   // "payload_template_Section"
constexpr u32 kText_payload_template_Icon = game::exe::var::text::payload_template_Icon;   // "payload_template_Icon"
constexpr u32 kText_plane_parat_Group = game::exe::var::text::plane_parat_Group;   // "plane_parat_Group"
constexpr u32 kText_plane_DC_Group = game::exe::var::text::plane_DC_Group;   // "plane_DC_Group"
constexpr u32 kText_plane_torpedo_Group = game::exe::var::text::plane_torpedo_Group;   // "plane_torpedo_Group"
constexpr u32 kText_plane_bomb_Group = game::exe::var::text::plane_bomb_Group;   // "plane_bomb_Group"
constexpr u32 kText_plane_rocket_Group = game::exe::var::text::plane_rocket_Group;   // "plane_rocket_Group"
constexpr u32 kText_plane_AA_Group = game::exe::var::text::plane_AA_Group;   // "plane_AA_Group"
constexpr u32 kText_cross_tilt_Icon = game::exe::var::text::cross_tilt_Icon;   // "cross_tilt_Icon"
constexpr u32 kText_GUI_cross_all = game::exe::var::text::GUI_cross_all;   // "GUI_cross_all"
namespace exe {
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline u32 GuiManager_GetOrCreate() { return callVia<u32>(k3_004C12B0, game::exe::fn::gui::managerOf, 0); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word a1, Word a2, Word a3) { return callVia<GuiWidget*>(k3_00AA5840, game::exe::fn::weaponGroups::loadPage, self, {a1, a2, a3}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline const float* GuiWidget_GetSize(Word self) { return callVia<const float*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return callVia<s32>(k3_00AA7DC0, game::exe::fn::widget::setLocalPlace, self, {a1}); }
inline s32 HudWidgetQuadFade_Bind(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0064A540, game::exe::fn::hud::BSP_HudWidgetQuadFade_Bind, self, {a1, a2, a3, a4}); }
}
}
