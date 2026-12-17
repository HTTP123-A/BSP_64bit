// xnetwork564220f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork564220f_types.h"

namespace game::xnetwork564220f {
constexpr u32 kText_FE_leaderboards = game::exe::var::text::FE_leaderboards;   // "FE_leaderboards"
constexpr u32 kText_back_Icon = game::exe::var::text::back_Icon;   // "back_Icon"
constexpr u32 kText_clipbox_2_Clipbox = game::exe::var::text::clipbox_2_Clipbox;   // "clipbox_2_Clipbox"
constexpr u32 kText_clipbox_Clipbox = game::exe::var::text::clipbox_Clipbox;   // "clipbox_Clipbox"
constexpr u32 kText_data_Group = game::exe::var::text::data_Group;   // "data_Group"
constexpr u32 kText_data_Listbox = game::exe::var::text::data_Listbox;   // "data_Listbox"
constexpr u32 kText_data_misc_Group = game::exe::var::text::data_misc_Group;   // "data_misc_Group"
constexpr u32 kText_filter_Text = game::exe::var::text::filter_Text;   // "filter_Text"
constexpr u32 kText_filters_Listbox = game::exe::var::text::filters_Listbox;   // "filters_Listbox"
constexpr u32 kText_info_Group = game::exe::var::text::info_Group;   // "info_Group"
constexpr u32 kText_info_Text = game::exe::var::text::info_Text;   // "info_Text"
constexpr u32 kText_listbox_Group = game::exe::var::text::listbox_Group;   // "listbox_Group"
constexpr u32 kText_rank_Text = game::exe::var::text::rank_Text;   // "rank_Text"
constexpr u32 kText_scroll_down2_Icon = game::exe::var::text::scroll_down2_Icon;   // "scroll_down2_Icon"
constexpr u32 kText_scroll_down_Icon = game::exe::var::text::scroll_down_Icon;   // "scroll_down_Icon"
constexpr u32 kText_scroll_up2_Icon = game::exe::var::text::scroll_up2_Icon;   // "scroll_up2_Icon"
constexpr u32 kText_scroll_up_Icon = game::exe::var::text::scroll_up_Icon;   // "scroll_up_Icon"
constexpr u32 kText_slider2_FrameBox = game::exe::var::text::slider2_FrameBox;   // "slider2_FrameBox"
constexpr u32 kText_slider2_Group = game::exe::var::text::slider2_Group;   // "slider2_Group"
constexpr u32 kText_slider_FrameBox = game::exe::var::text::slider_FrameBox;   // "slider_FrameBox"
constexpr u32 kText_slider_Group = game::exe::var::text::slider_Group;   // "slider_Group"
constexpr u32 kText_value_Text = game::exe::var::text::value_Text;   // "value_Text"
namespace exe {
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Object_6* GuiWidget_GetSize(Word self) { return callVia<Object_6*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, game::exe::fn::menu::setListener, self, {a1, a2}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline s32 LeaderboardsScreen_ReadTable() { return callVia<s32>(k3_005638F0, game::exe::fn::other::BSP_LeaderboardsScreen_ReadTable, 0); }
inline s32 GuiScroller_AttachScrollBar(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00683380, game::exe::fn::hud::BSP_GuiScroller_AttachScrollBar, self, {a1, a2, a3, a4}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, game::exe::fn::hud::BSP_GuiScroller_AttachContent, self, {a1}); }
}
}
