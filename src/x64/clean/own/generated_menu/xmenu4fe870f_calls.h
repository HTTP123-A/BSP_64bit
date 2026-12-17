// xmenu4fe870f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu4fe870f_types.h"

namespace game::xmenu4fe870f {
constexpr u32 kFunction_FrontEnd_ReadNavigationActions = game::exe::fn::other::BSP_FrontEnd_ReadNavigationActions;
constexpr u32 kText_Bonus_Text = game::exe::var::text::Bonus_Text;   // "Bonus_Text"
constexpr u32 kText_Changeable_Text = game::exe::var::text::Changeable_Text;   // "Changeable_Text"
constexpr u32 kText_Difficulty_Listbox = game::exe::var::text::Difficulty_Listbox;   // "Difficulty_Listbox"
constexpr u32 kText_Fixed_Text = game::exe::var::text::Fixed_Text;   // "Fixed_Text"
constexpr u32 kText_INFO_box_Group = game::exe::var::text::INFO_box_Group;   // "INFO_box_Group"
constexpr u32 kText_MainOOB_Listbox = game::exe::var::text::MainOOB_Listbox;   // "MainOOB_Listbox"
constexpr u32 kText_Main_Listbox = game::exe::var::text::Main_Listbox;   // "Main_Listbox"
constexpr u32 kText_achievment_Group = game::exe::var::text::achievment_Group;   // "achievment_Group"
constexpr u32 kText_arrow_botton_scroll_Icon = game::exe::var::text::arrow_botton_scroll_Icon;   // "arrow_botton_scroll_Icon"
constexpr u32 kText_arrow_left_Icon = game::exe::var::text::arrow_left_Icon;   // "arrow_left_Icon"
constexpr u32 kText_arrow_right_Icon = game::exe::var::text::arrow_right_Icon;   // "arrow_right_Icon"
constexpr u32 kText_arrow_top_scroll_Icon = game::exe::var::text::arrow_top_scroll_Icon;   // "arrow_top_scroll_Icon"
constexpr u32 kText_background_Group = game::exe::var::text::background_Group;   // "background_Group"
constexpr u32 kText_content_main_Text = game::exe::var::text::content_main_Text;   // "content_main_Text"
constexpr u32 kText_hajnal_Group = game::exe::var::text::hajnal_Group;   // "hajnal_Group"
constexpr u32 kText_homaly_Clipbox = game::exe::var::text::homaly_Clipbox;   // "homaly_Clipbox"
constexpr u32 kText_left_big_Icon = game::exe::var::text::left_big_Icon;   // "left_big_Icon"
constexpr u32 kText_movies_Group = game::exe::var::text::movies_Group;   // "movies_Group"
constexpr u32 kText_noseart_Group = game::exe::var::text::noseart_Group;   // "noseart_Group"
constexpr u32 kText_powerups_Group = game::exe::var::text::powerups_Group;   // "powerups_Group"
constexpr u32 kText_right_big_Icon = game::exe::var::text::right_big_Icon;   // "right_big_Icon"
constexpr u32 kText_test_Clipbox = game::exe::var::text::test_Clipbox;   // "test_Clipbox"
constexpr u32 kText_textbox_Group = game::exe::var::text::textbox_Group;   // "textbox_Group"
constexpr u32 kText_textx_scroll_Framebox = game::exe::var::text::textx_scroll_Framebox;   // "textx_scroll_Framebox"
constexpr u32 kText_tutorial_Group = game::exe::var::text::tutorial_Group;   // "tutorial_Group"
constexpr u32 kText_units_Group = game::exe::var::text::units_Group;   // "units_Group"
namespace exe {
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, game::exe::fn::hud::BSP_GuiListbox_SetListener, self, {a1}); }
inline s32 GuiListbox_SetInputFilter(Word self, Word a1) { return callVia<s32>(k3_00A9AC70, game::exe::fn::camera::BSP_GuiListbox_SetInputFilter, self, {a1}); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, game::exe::fn::menu::setListener, self, {a1, a2}); }
inline GuiListbox* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiListbox*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiScroller_AttachScrollBar(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00683380, game::exe::fn::hud::BSP_GuiScroller_AttachScrollBar, self, {a1, a2, a3, a4}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, game::exe::fn::hud::BSP_GuiScroller_AttachContent, self, {a1}); }
}
}
