// xmenu4fe870f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu4fe870f_types.h"

namespace game::xmenu4fe870f {
constexpr u32 kFunction_FrontEnd_ReadNavigationActions = 0x4F90D0;
constexpr u32 kText_Bonus_Text = 0xCEB2F8;   // "Bonus_Text"
constexpr u32 kText_Changeable_Text = 0xCEB304;   // "Changeable_Text"
constexpr u32 kText_Difficulty_Listbox = 0xCEB320;   // "Difficulty_Listbox"
constexpr u32 kText_Fixed_Text = 0xCEB314;   // "Fixed_Text"
constexpr u32 kText_INFO_box_Group = 0xCEB220;   // "INFO_box_Group"
constexpr u32 kText_MainOOB_Listbox = 0xCEB344;   // "MainOOB_Listbox"
constexpr u32 kText_Main_Listbox = 0xCEB334;   // "Main_Listbox"
constexpr u32 kText_achievment_Group = 0xCEB2C4;   // "achievment_Group"
constexpr u32 kText_arrow_botton_scroll_Icon = 0xCEB1B8;   // "arrow_botton_scroll_Icon"
constexpr u32 kText_arrow_left_Icon = 0xCEB278;   // "arrow_left_Icon"
constexpr u32 kText_arrow_right_Icon = 0xCEB264;   // "arrow_right_Icon"
constexpr u32 kText_arrow_top_scroll_Icon = 0xCEB1D4;   // "arrow_top_scroll_Icon"
constexpr u32 kText_background_Group = 0xCEB230;   // "background_Group"
constexpr u32 kText_content_main_Text = 0xCEB1EC;   // "content_main_Text"
constexpr u32 kText_hajnal_Group = 0xCEB2E8;   // "hajnal_Group"
constexpr u32 kText_homaly_Clipbox = 0xCEB354;   // "homaly_Clipbox"
constexpr u32 kText_left_big_Icon = 0xCEB254;   // "left_big_Icon"
constexpr u32 kText_movies_Group = 0xCEB2B4;   // "movies_Group"
constexpr u32 kText_noseart_Group = 0xCEB288;   // "noseart_Group"
constexpr u32 kText_powerups_Group = 0xCEB2D8;   // "powerups_Group"
constexpr u32 kText_right_big_Icon = 0xCEB244;   // "right_big_Icon"
constexpr u32 kText_test_Clipbox = 0xCEB210;   // "test_Clipbox"
constexpr u32 kText_textbox_Group = 0xCEB200;   // "textbox_Group"
constexpr u32 kText_textx_scroll_Framebox = 0xCEB1A0;   // "textx_scroll_Framebox"
constexpr u32 kText_tutorial_Group = 0xCEB2A4;   // "tutorial_Group"
constexpr u32 kText_units_Group = 0xCEB298;   // "units_Group"
namespace exe {
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, 0xA9AC40, self, {a1}); }
inline s32 GuiListbox_SetInputFilter(Word self, Word a1) { return callVia<s32>(k3_00A9AC70, 0xA9AC70, self, {a1}); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, 0xAA6BC0, self, {a1, a2}); }
inline GuiListbox* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiListbox*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiScroller_AttachScrollBar(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00683380, 0x683380, self, {a1, a2, a3, a4}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, 0x683790, self, {a1}); }
}
}
