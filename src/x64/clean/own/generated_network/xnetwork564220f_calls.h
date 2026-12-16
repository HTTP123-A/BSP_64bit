// xnetwork564220f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork564220f_types.h"

namespace game::xnetwork564220f {
constexpr u32 kText_FE_leaderboards = 0xCEEB10;   // "FE_leaderboards"
constexpr u32 kText_back_Icon = 0xCEE5B0;   // "back_Icon"
constexpr u32 kText_clipbox_2_Clipbox = 0xCEEAC4;   // "clipbox_2_Clipbox"
constexpr u32 kText_clipbox_Clipbox = 0xCED284;   // "clipbox_Clipbox"
constexpr u32 kText_data_Group = 0xCEEAD8;   // "data_Group"
constexpr u32 kText_data_Listbox = 0xCEEAB4;   // "data_Listbox"
constexpr u32 kText_data_misc_Group = 0xCEEAA4;   // "data_misc_Group"
constexpr u32 kText_filter_Text = 0xCEE938;   // "filter_Text"
constexpr u32 kText_filters_Listbox = 0xCEEB00;   // "filters_Listbox"
constexpr u32 kText_info_Group = 0xCEEAE4;   // "info_Group"
constexpr u32 kText_info_Text = 0xCED834;   // "info_Text"
constexpr u32 kText_listbox_Group = 0xCEEAF0;   // "listbox_Group"
constexpr u32 kText_rank_Text = 0xCEE964;   // "rank_Text"
constexpr u32 kText_scroll_down2_Icon = 0xCEEA70;   // "scroll_down2_Icon"
constexpr u32 kText_scroll_down_Icon = 0xCEE5CC;   // "scroll_down_Icon"
constexpr u32 kText_scroll_up2_Icon = 0xCEEA84;   // "scroll_up2_Icon"
constexpr u32 kText_scroll_up_Icon = 0xCEE5E0;   // "scroll_up_Icon"
constexpr u32 kText_slider2_FrameBox = 0xCEEA5C;   // "slider2_FrameBox"
constexpr u32 kText_slider2_Group = 0xCEEA94;   // "slider2_Group"
constexpr u32 kText_slider_FrameBox = 0xCEE5BC;   // "slider_FrameBox"
constexpr u32 kText_slider_Group = 0xCEE5F0;   // "slider_Group"
constexpr u32 kText_value_Text = 0xCEE958;   // "value_Text"
namespace exe {
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Object_6* GuiWidget_GetSize(Word self) { return call<Object_6*>(0xAA6740, self); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, 0xAA6BC0, self, {a1, a2}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline s32 LeaderboardsScreen_ReadTable() { return callVia<s32>(k3_005638F0, 0x5638F0, 0); }
inline s32 GuiScroller_AttachScrollBar(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00683380, 0x683380, self, {a1, a2, a3, a4}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, 0x683790, self, {a1}); }
}
}
