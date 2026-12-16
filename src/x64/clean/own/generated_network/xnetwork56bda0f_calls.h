// xnetwork56bda0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork56bda0f_types.h"

namespace game::xnetwork56bda0f {
constexpr u32 kText_FE_serverbrowser = 0xCEEF88;   // "FE_serverbrowser"
constexpr u32 kText_FE_serverbrowser_filters = 0xCEEFB8;   // "FE_serverbrowser_filters"
constexpr u32 kText_New_FrameBox = 0xCEED70;   // "New_FrameBox"
constexpr u32 kText_ScrollDown_Icon = 0xCEEE88;   // "ScrollDown_Icon"
constexpr u32 kText_ScrollUp_Icon = 0xCEEE98;   // "ScrollUp_Icon"
constexpr u32 kText_Settings_Listbox = 0xCEE604;   // "Settings_Listbox"
constexpr u32 kText_back_Icon = 0xCEE5B0;   // "back_Icon"
constexpr u32 kText_cucc_Group = 0xCEEFAC;   // "cucc_Group"
constexpr u32 kText_filters_Group = 0xCEEDBC;   // "filters_Group"
constexpr u32 kText_game_mode_var_Text = 0xCEEDF8;   // "game_mode_var_Text"
constexpr u32 kText_listbox1_Group = 0xCEEEBC;   // "listbox1_Group"
constexpr u32 kText_map_Icon = 0xCEEDEC;   // "map_Icon"
constexpr u32 kText_menu_line_Group = 0xCEEF9C;   // "menu_line_Group"
constexpr u32 kText_moving_Group = 0xCED274;   // "moving_Group"
constexpr u32 kText_noserver_Text = 0xCEEF50;   // "noserver_Text"
constexpr u32 kText_rank_Icon = 0xCEEE30;   // "rank_Icon"
constexpr u32 kText_realation_connect_Icon = 0xCEEEF4;   // "realation_connect_Icon"
constexpr u32 kText_realation_mode_Icon = 0xCEEF24;   // "realation_mode_Icon"
constexpr u32 kText_realation_player_Icon = 0xCEEF0C;   // "realation_player_Icon"
constexpr u32 kText_realation_server_Icon = 0xCEEF38;   // "realation_server_Icon"
constexpr u32 kText_scroll_back2_Icon = 0xCEEDCC;   // "scroll_back2_Icon"
constexpr u32 kText_scroll_down2_Icon = 0xCEEA70;   // "scroll_down2_Icon"
constexpr u32 kText_scroll_slider2_FrameBox = 0xCEED80;   // "scroll_slider2_FrameBox"
constexpr u32 kText_scroll_up2_Icon = 0xCEEA84;   // "scroll_up2_Icon"
constexpr u32 kText_servers_Clipbox = 0xCEEEE4;   // "servers_Clipbox"
constexpr u32 kText_servers_FrameBox = 0xCEEF60;   // "servers_FrameBox"
constexpr u32 kText_servers_Listbox = 0xCEEED4;   // "servers_Listbox"
constexpr u32 kText_servers_fix_Group = 0xCEEF74;   // "servers_fix_Group"
constexpr u32 kText_setting_Clipbox = 0xCEEE54;   // "setting_Clipbox"
constexpr u32 kText_setting_Text = 0xCEEE20;   // "setting_Text"
constexpr u32 kText_setting_template_Group = 0xCEEE3C;   // "setting_template_Group"
constexpr u32 kText_setting_template_next_line_Group = 0xCEED98;   // "setting_template_next_line_Group"
constexpr u32 kText_setting_var_Text = 0xCEEE0C;   // "setting_var_Text"
constexpr u32 kText_settings_FrameBox = 0xCEEE64;   // "settings_FrameBox"
constexpr u32 kText_settings_Group = 0xCEEE78;   // "settings_Group"
constexpr u32 kText_slider_FrameBox = 0xCEE5BC;   // "slider_FrameBox"
constexpr u32 kText_slider_Group = 0xCEE5F0;   // "slider_Group"
constexpr u32 kText_slider_pos_Group = 0xCEEEA8;   // "slider_pos_Group"
constexpr u32 kText_textbox_Group = 0xCEB200;   // "textbox_Group"
constexpr u32 kText_tilt_Icon = 0xCEEDE0;   // "tilt_Icon"
namespace exe {
inline s32 GuiListbox_SetField124(Word self, Word a1, Word a2) { return call<s32>(0xA9CEB0, self, {a1, a2}); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Object_6* GuiWidget_GetSize(Word self) { return call<Object_6*>(0xAA6740, self); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, 0xAA6BC0, self, {a1, a2}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 GuiScroller_AttachScrollBar(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00683380, 0x683380, self, {a1, a2, a3, a4}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, 0x683790, self, {a1}); }
}
}
