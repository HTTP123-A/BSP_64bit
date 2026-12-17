// xships64c0f0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships64c0f0f_types.h"

namespace game::xships64c0f0f {
constexpr u32 kText_GUI_repair = game::exe::var::text::GUI_repair;   // "GUI_repair"
constexpr u32 kText_GUI_ship = game::exe::var::text::GUI_ship;   // "GUI_ship"
constexpr u32 kText_GUI_ship_damage = game::exe::var::text::GUI_ship_damage;   // "GUI_ship_damage"
constexpr u32 kText_GUI_ship_effects = game::exe::var::text::GUI_ship_effects;   // "GUI_ship_effects"
constexpr u32 kText_Hl_1_Icon = game::exe::var::text::Hl_1_Icon;   // "Hl_1_Icon"
constexpr u32 kText_Hl_2_Icon = game::exe::var::text::Hl_2_Icon;   // "Hl_2_Icon"
constexpr u32 kText_Hl_3_Icon = game::exe::var::text::Hl_3_Icon;   // "Hl_3_Icon"
constexpr u32 kText_Hl_4_Icon = game::exe::var::text::Hl_4_Icon;   // "Hl_4_Icon"
constexpr u32 kText_Icon_1_Icon = game::exe::var::text::Icon_1_Icon;   // "Icon_1_Icon"
constexpr u32 kText_Icon_2_Icon = game::exe::var::text::Icon_2_Icon;   // "Icon_2_Icon"
constexpr u32 kText_Icon_3_Icon = game::exe::var::text::Icon_3_Icon;   // "Icon_3_Icon"
constexpr u32 kText_Icon_4_Icon = game::exe::var::text::Icon_4_Icon;   // "Icon_4_Icon"
constexpr u32 kText_Icon_5_Icon = game::exe::var::text::Icon_5_Icon;   // "Icon_5_Icon"
constexpr u32 kText_VillanasAlso_Icon = game::exe::var::text::VillanasAlso_Icon;   // "VillanasAlso_Icon"
constexpr u32 kText_VillanasBal_Icon = game::exe::var::text::VillanasBal_Icon;   // "VillanasBal_Icon"
constexpr u32 kText_VillanasFelso_Icon = game::exe::var::text::VillanasFelso_Icon;   // "VillanasFelso_Icon"
constexpr u32 kText_VillanasJobb_Icon = game::exe::var::text::VillanasJobb_Icon;   // "VillanasJobb_Icon"
constexpr u32 kText_circle_1_Section = game::exe::var::text::circle_1_Section;   // "circle_1_Section"
constexpr u32 kText_circle_2_Section = game::exe::var::text::circle_2_Section;   // "circle_2_Section"
constexpr u32 kText_circle_3_Section = game::exe::var::text::circle_3_Section;   // "circle_3_Section"
constexpr u32 kText_circle_4_Section = game::exe::var::text::circle_4_Section;   // "circle_4_Section"
constexpr u32 kText_repair_Text = game::exe::var::text::repair_Text;   // "repair_Text"
constexpr u32 kText_repair_hl_east_Icon = game::exe::var::text::repair_hl_east_Icon;   // "repair_hl_east_Icon"
constexpr u32 kText_repair_hl_middle_Icon = game::exe::var::text::repair_hl_middle_Icon;   // "repair_hl_middle_Icon"
constexpr u32 kText_repair_hl_north_Icon = game::exe::var::text::repair_hl_north_Icon;   // "repair_hl_north_Icon"
constexpr u32 kText_repair_hl_south_Icon = game::exe::var::text::repair_hl_south_Icon;   // "repair_hl_south_Icon"
constexpr u32 kText_repair_hl_west_Icon = game::exe::var::text::repair_hl_west_Icon;   // "repair_hl_west_Icon"
constexpr u32 kText_repair_ikons_engine_Icon = game::exe::var::text::repair_ikons_engine_Icon;   // "repair_ikons_engine_Icon"
constexpr u32 kText_repair_ikons_periscope_Icon = game::exe::var::text::repair_ikons_periscope_Icon;   // "repair_ikons_periscope_Icon"
constexpr u32 kText_repair_warning_east_Icon = game::exe::var::text::repair_warning_east_Icon;   // "repair_warning_east_Icon"
constexpr u32 kText_repair_warning_north_Icon = game::exe::var::text::repair_warning_north_Icon;   // "repair_warning_north_Icon"
constexpr u32 kText_repair_warning_south_Icon = game::exe::var::text::repair_warning_south_Icon;   // "repair_warning_south_Icon"
constexpr u32 kText_repair_warning_west_Icon = game::exe::var::text::repair_warning_west_Icon;   // "repair_warning_west_Icon"
constexpr u32 kText_ship_dir_Icon = game::exe::var::text::ship_dir_Icon;   // "ship_dir_Icon"
constexpr u32 kText_ship_recon_Icon = game::exe::var::text::ship_recon_Icon;   // "ship_recon_Icon"
constexpr u32 kText_ship_recon_num1_Icon = game::exe::var::text::ship_recon_num1_Icon;   // "ship_recon_num1_Icon"
constexpr u32 kText_ship_recon_num2_Icon = game::exe::var::text::ship_recon_num2_Icon;   // "ship_recon_num2_Icon"
constexpr u32 kText_ship_relation_Icon = game::exe::var::text::ship_relation_Icon;   // "ship_relation_Icon"
constexpr u32 kText_ship_speed_num1_Icon = game::exe::var::text::ship_speed_num1_Icon;   // "ship_speed_num1_Icon"
constexpr u32 kText_ship_speed_num2_Icon = game::exe::var::text::ship_speed_num2_Icon;   // "ship_speed_num2_Icon"
constexpr u32 kText_ship_stick_Icon = game::exe::var::text::ship_stick_Icon;   // "ship_stick_Icon"
constexpr u32 kText_ship_torpedo_Icon = game::exe::var::text::ship_torpedo_Icon;   // "ship_torpedo_Icon"
constexpr u32 kText_ship_torpedo_num1_Icon = game::exe::var::text::ship_torpedo_num1_Icon;   // "ship_torpedo_num1_Icon"
constexpr u32 kText_ship_torpedo_num2_Icon = game::exe::var::text::ship_torpedo_num2_Icon;   // "ship_torpedo_num2_Icon"
namespace exe {
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Object_6* GuiWidget_GetLocalPosition(Word self) { return callVia<Object_6*>(k3_00AA67F0, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, self); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
}
}
