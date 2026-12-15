// xships64c0f0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xships64c0f0f_types.h"

namespace game::xships64c0f0f {
constexpr u32 kText_GUI_repair = 0xCF6024;   // "GUI_repair"
constexpr u32 kText_GUI_ship = 0xCF60E8;   // "GUI_ship"
constexpr u32 kText_GUI_ship_damage = 0xCF5F4C;   // "GUI_ship_damage"
constexpr u32 kText_GUI_ship_effects = 0xCF5F5C;   // "GUI_ship_effects"
constexpr u32 kText_Hl_1_Icon = 0xCF5F04;   // "Hl_1_Icon"
constexpr u32 kText_Hl_2_Icon = 0xCF5EF8;   // "Hl_2_Icon"
constexpr u32 kText_Hl_3_Icon = 0xCF5EEC;   // "Hl_3_Icon"
constexpr u32 kText_Hl_4_Icon = 0xCF5EE0;   // "Hl_4_Icon"
constexpr u32 kText_Icon_1_Icon = 0xCF5F40;   // "Icon_1_Icon"
constexpr u32 kText_Icon_2_Icon = 0xCF5F34;   // "Icon_2_Icon"
constexpr u32 kText_Icon_3_Icon = 0xCF5F28;   // "Icon_3_Icon"
constexpr u32 kText_Icon_4_Icon = 0xCF5F1C;   // "Icon_4_Icon"
constexpr u32 kText_Icon_5_Icon = 0xCF5F10;   // "Icon_5_Icon"
constexpr u32 kText_VillanasAlso_Icon = 0xCF46F0;   // "VillanasAlso_Icon"
constexpr u32 kText_VillanasBal_Icon = 0xCF46DC;   // "VillanasBal_Icon"
constexpr u32 kText_VillanasFelso_Icon = 0xCF4704;   // "VillanasFelso_Icon"
constexpr u32 kText_VillanasJobb_Icon = 0xCF46C8;   // "VillanasJobb_Icon"
constexpr u32 kText_circle_1_Section = 0xCF5ECC;   // "circle_1_Section"
constexpr u32 kText_circle_2_Section = 0xCF5EB8;   // "circle_2_Section"
constexpr u32 kText_circle_3_Section = 0xCF5EA4;   // "circle_3_Section"
constexpr u32 kText_circle_4_Section = 0xCF5E90;   // "circle_4_Section"
constexpr u32 kText_repair_Text = 0xCF5F70;   // "repair_Text"
constexpr u32 kText_repair_hl_east_Icon = 0xCED8B0;   // "repair_hl_east_Icon"
constexpr u32 kText_repair_hl_middle_Icon = 0xCED868;   // "repair_hl_middle_Icon"
constexpr u32 kText_repair_hl_north_Icon = 0xCED898;   // "repair_hl_north_Icon"
constexpr u32 kText_repair_hl_south_Icon = 0xCED880;   // "repair_hl_south_Icon"
constexpr u32 kText_repair_hl_west_Icon = 0xCED8C4;   // "repair_hl_west_Icon"
constexpr u32 kText_repair_ikons_engine_Icon = 0xCF5FEC;   // "repair_ikons_engine_Icon"
constexpr u32 kText_repair_ikons_periscope_Icon = 0xCF6008;   // "repair_ikons_periscope_Icon"
constexpr u32 kText_repair_warning_east_Icon = 0xCF5FB4;   // "repair_warning_east_Icon"
constexpr u32 kText_repair_warning_north_Icon = 0xCF5F98;   // "repair_warning_north_Icon"
constexpr u32 kText_repair_warning_south_Icon = 0xCF5F7C;   // "repair_warning_south_Icon"
constexpr u32 kText_repair_warning_west_Icon = 0xCF5FD0;   // "repair_warning_west_Icon"
constexpr u32 kText_ship_dir_Icon = 0xCF60C8;   // "ship_dir_Icon"
constexpr u32 kText_ship_recon_Icon = 0xCF6044;   // "ship_recon_Icon"
constexpr u32 kText_ship_recon_num1_Icon = 0xCF60B0;   // "ship_recon_num1_Icon"
constexpr u32 kText_ship_recon_num2_Icon = 0xCF6098;   // "ship_recon_num2_Icon"
constexpr u32 kText_ship_relation_Icon = 0xCF6054;   // "ship_relation_Icon"
constexpr u32 kText_ship_speed_num1_Icon = 0xCF460C;   // "ship_speed_num1_Icon"
constexpr u32 kText_ship_speed_num2_Icon = 0xCF45F4;   // "ship_speed_num2_Icon"
constexpr u32 kText_ship_stick_Icon = 0xCF60D8;   // "ship_stick_Icon"
constexpr u32 kText_ship_torpedo_Icon = 0xCF6030;   // "ship_torpedo_Icon"
constexpr u32 kText_ship_torpedo_num1_Icon = 0xCF6080;   // "ship_torpedo_num1_Icon"
constexpr u32 kText_ship_torpedo_num2_Icon = 0xCF6068;   // "ship_torpedo_num2_Icon"
namespace exe {
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Object_6* GuiWidget_GetLocalPosition(Word self) { return call<Object_6*>(0xAA67F0, self); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
}
}
