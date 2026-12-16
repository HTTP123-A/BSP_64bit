// xmenu65daa0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu65daa0f_types.h"

namespace game::xmenu65daa0f {
constexpr u32 kText_GUI_support_infopanel = 0xCF661C;   // "GUI_support_infopanel"
constexpr u32 kText_SpawnThing_Icon = 0xCF65A0;   // "SpawnThing_Icon"
constexpr u32 kText_Unit_Icon = 0xCF6594;   // "Unit_Icon"
constexpr u32 kText_center_Group = 0xCF4CD4;   // "center_Group"
constexpr u32 kText_circle_full_Section = 0xCF66D8;   // "circle_full_Section"
constexpr u32 kText_circle_large_Group = 0xCF6638;   // "circle_large_Group"
constexpr u32 kText_circle_left_Section = 0xCF66C4;   // "circle_left_Section"
constexpr u32 kText_circle_right_Section = 0xCF66AC;   // "circle_right_Section"
constexpr u32 kText_icon_L_Icon = 0xCF4DDC;   // "icon_L_Icon"
constexpr u32 kText_keret_FrameBox = 0xCF65D4;   // "keret_FrameBox"
constexpr u32 kText_map_Group = 0xCF4C40;   // "map_Group"
constexpr u32 kText_minimap_FrameBox = 0xCF6580;   // "minimap_FrameBox"
constexpr u32 kText_minimap_map_Icon = 0xCF65B0;   // "minimap_map_Icon"
constexpr u32 kText_nagykep_Icon = 0xCF669C;   // "nagykep_Icon"
constexpr u32 kText_piros_Icon = 0xCF6600;   // "piros_Icon"
constexpr u32 kText_pload_Group = 0xCF667C;   // "pload_Group"
constexpr u32 kText_powerup_tip_FrameBox = 0xCF6568;   // "powerup_tip_FrameBox"
constexpr u32 kText_pum_info_Text = 0xCF66FC;   // "pum_info_Text"
constexpr u32 kText_resource_Text = 0xCF660C;   // "resource_Text"
constexpr u32 kText_sm_close_Group = 0xCF66EC;   // "sm_close_Group"
constexpr u32 kText_sotet_Icon = 0xCF65E4;   // "sotet_Icon"
constexpr u32 kText_support_Icon = 0xCF65C4;   // "support_Icon"
constexpr u32 kText_unit_name_Text = 0xCED824;   // "unit_name_Text"
constexpr u32 kText_up_1_Icon = 0xCF6670;   // "up_1_Icon"
constexpr u32 kText_up_2_Icon = 0xCF6658;   // "up_2_Icon"
constexpr u32 kText_up_3_Icon = 0xCF664C;   // "up_3_Icon"
constexpr u32 kText_up_4_Icon = 0xCF6664;   // "up_4_Icon"
constexpr u32 kText_vilagos_Icon = 0xCF65F0;   // "vilagos_Icon"
constexpr u32 kText_without_pload_Group = 0xCF6688;   // "without_pload_Group"
namespace exe {
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<Vec3*>(0xAA6750, self, {a1}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline s32 function_AA86B0(Word self, Word a1) { return call<s32>(0xAA86B0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 HudSupportManager_RebindSlots(Word self) { return call<s32>(0x65D220, self); }
}
}
