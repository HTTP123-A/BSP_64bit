#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h606c60_types.h"

namespace game::h606c60 {
constexpr u32 kText_cross_F2_Icon = 0xCEDE30;   // "cross_F2_Icon"
constexpr u32 kText_cross_L_Icon = 0xCEDE40;   // "cross_L_Icon"
constexpr u32 kText_cross_HF_Icon = 0xCEDE50;   // "cross_HF_Icon"
constexpr u32 kText_cross_H_Icon = 0xCEDE60;   // "cross_H_Icon"
constexpr u32 kText_cross_F_Icon = 0xCEDE70;   // "cross_F_Icon"
constexpr u32 kText_cross__Icon = 0xCEDE80;   // "cross__Icon"
constexpr u32 kText_payload_type_Icon = 0xCF4578;   // "payload_type_Icon"
constexpr u32 kText_ship_payload_2_Icon = 0xCF458C;   // "ship_payload_2_Icon"
constexpr u32 kText_ship_payload_1_Icon = 0xCF45A0;   // "ship_payload_1_Icon"
constexpr u32 kText_plane_payload_Group = 0xCF45B4;   // "plane_payload_Group"
constexpr u32 kText_muhorizont_Model = 0xCF45C8;   // "muhorizont_Model"
constexpr u32 kText_ship_speed_num3_Icon = 0xCF45DC;   // "ship_speed_num3_Icon"
constexpr u32 kText_ship_speed_num2_Icon = 0xCF45F4;   // "ship_speed_num2_Icon"
constexpr u32 kText_ship_speed_num1_Icon = 0xCF460C;   // "ship_speed_num1_Icon"
constexpr u32 kText_plane_warning_Icon = 0xCF4624;   // "plane_warning_Icon"
constexpr u32 kText_plane_arrow_red_Icon = 0xCF4638;   // "plane_arrow_red_Icon"
constexpr u32 kText_plane_arrow_blue_Icon = 0xCF4650;   // "plane_arrow_blue_Icon"
constexpr u32 kText_plane_turbo_warning_Icon = 0xCF4668;   // "plane_turbo_warning_Icon"
constexpr u32 kText_plane_turbo_arrow_Icon = 0xCF4684;   // "plane_turbo_arrow_Icon"
constexpr u32 kText_turbo_Group = 0xCF469C;   // "turbo_Group"
constexpr u32 kText_plane_stick_Icon = 0xCF46A8;   // "plane_stick_Icon"
constexpr u32 kText_GUI_plane = 0xCF46BC;   // "GUI_plane"
constexpr u32 kText_VillanasJobb_Icon = 0xCF46C8;   // "VillanasJobb_Icon"
constexpr u32 kText_VillanasBal_Icon = 0xCF46DC;   // "VillanasBal_Icon"
constexpr u32 kText_VillanasAlso_Icon = 0xCF46F0;   // "VillanasAlso_Icon"
constexpr u32 kText_VillanasFelso_Icon = 0xCF4704;   // "VillanasFelso_Icon"
constexpr u32 kText_RepairZone_Text = 0xCF4718;   // "RepairZone_Text"
constexpr u32 kText_AttackRun_Text = 0xCF4728;   // "AttackRun_Text"
constexpr u32 kText_GUI_plane_effects = 0xCF4738;   // "GUI_plane_effects"
constexpr u32 kText_payload_template_Section = 0xCF474C;   // "payload_template_Section"
constexpr u32 kText_payload_template_Icon = 0xCF4768;   // "payload_template_Icon"
constexpr u32 kText_plane_parat_Group = 0xCF4780;   // "plane_parat_Group"
constexpr u32 kText_plane_DC_Group = 0xCF4794;   // "plane_DC_Group"
constexpr u32 kText_plane_torpedo_Group = 0xCF47A4;   // "plane_torpedo_Group"
constexpr u32 kText_plane_bomb_Group = 0xCF47B8;   // "plane_bomb_Group"
constexpr u32 kText_plane_rocket_Group = 0xCF47CC;   // "plane_rocket_Group"
constexpr u32 kText_plane_AA_Group = 0xCF47E0;   // "plane_AA_Group"
constexpr u32 kText_cross_tilt_Icon = 0xCF47F0;   // "cross_tilt_Icon"
constexpr u32 kText_GUI_cross_all = 0xCF4800;   // "GUI_cross_all"
namespace exe {
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline u32 GuiManager_GetOrCreate() { return call<u32>(0x4C12B0, 0); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word a1, Word a2, Word a3) { return call<GuiWidget*>(0xAA5840, self, {a1, a2, a3}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline const float* GuiWidget_GetSize(Word self) { return call<const float*>(0xAA6740, self); }
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return call<s32>(0xAA7DC0, self, {a1}); }
inline s32 HudWidgetQuadFade_Bind(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0064A540, 0x64A540, self, {a1, a2, a3, a4}); }
}
}
