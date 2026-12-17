// xnetwork56bda0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork56bda0f_types.h"

namespace game::xnetwork56bda0f {
constexpr u32 kText_FE_serverbrowser = game::exe::var::text::FE_serverbrowser;   // "FE_serverbrowser"
constexpr u32 kText_FE_serverbrowser_filters = game::exe::var::text::FE_serverbrowser_filters;   // "FE_serverbrowser_filters"
constexpr u32 kText_New_FrameBox = game::exe::var::text::New_FrameBox;   // "New_FrameBox"
constexpr u32 kText_ScrollDown_Icon = game::exe::var::text::ScrollDown_Icon;   // "ScrollDown_Icon"
constexpr u32 kText_ScrollUp_Icon = game::exe::var::text::ScrollUp_Icon;   // "ScrollUp_Icon"
constexpr u32 kText_Settings_Listbox = game::exe::var::text::Settings_Listbox;   // "Settings_Listbox"
constexpr u32 kText_back_Icon = game::exe::var::text::back_Icon;   // "back_Icon"
constexpr u32 kText_cucc_Group = game::exe::var::text::cucc_Group;   // "cucc_Group"
constexpr u32 kText_filters_Group = game::exe::var::text::filters_Group;   // "filters_Group"
constexpr u32 kText_game_mode_var_Text = game::exe::var::text::game_mode_var_Text;   // "game_mode_var_Text"
constexpr u32 kText_listbox1_Group = game::exe::var::text::listbox1_Group;   // "listbox1_Group"
constexpr u32 kText_map_Icon = game::exe::var::text::map_Icon;   // "map_Icon"
constexpr u32 kText_menu_line_Group = game::exe::var::text::menu_line_Group;   // "menu_line_Group"
constexpr u32 kText_moving_Group = game::exe::var::text::moving_Group;   // "moving_Group"
constexpr u32 kText_noserver_Text = game::exe::var::text::noserver_Text;   // "noserver_Text"
constexpr u32 kText_rank_Icon = game::exe::var::text::rank_Icon;   // "rank_Icon"
constexpr u32 kText_realation_connect_Icon = game::exe::var::text::realation_connect_Icon;   // "realation_connect_Icon"
constexpr u32 kText_realation_mode_Icon = game::exe::var::text::realation_mode_Icon;   // "realation_mode_Icon"
constexpr u32 kText_realation_player_Icon = game::exe::var::text::realation_player_Icon;   // "realation_player_Icon"
constexpr u32 kText_realation_server_Icon = game::exe::var::text::realation_server_Icon;   // "realation_server_Icon"
constexpr u32 kText_scroll_back2_Icon = game::exe::var::text::scroll_back2_Icon;   // "scroll_back2_Icon"
constexpr u32 kText_scroll_down2_Icon = game::exe::var::text::scroll_down2_Icon;   // "scroll_down2_Icon"
constexpr u32 kText_scroll_slider2_FrameBox = game::exe::var::text::scroll_slider2_FrameBox;   // "scroll_slider2_FrameBox"
constexpr u32 kText_scroll_up2_Icon = game::exe::var::text::scroll_up2_Icon;   // "scroll_up2_Icon"
constexpr u32 kText_servers_Clipbox = game::exe::var::text::servers_Clipbox;   // "servers_Clipbox"
constexpr u32 kText_servers_FrameBox = game::exe::var::text::servers_FrameBox;   // "servers_FrameBox"
constexpr u32 kText_servers_Listbox = game::exe::var::text::servers_Listbox;   // "servers_Listbox"
constexpr u32 kText_servers_fix_Group = game::exe::var::text::servers_fix_Group;   // "servers_fix_Group"
constexpr u32 kText_setting_Clipbox = game::exe::var::text::setting_Clipbox;   // "setting_Clipbox"
constexpr u32 kText_setting_Text = game::exe::var::text::setting_Text;   // "setting_Text"
constexpr u32 kText_setting_template_Group = game::exe::var::text::setting_template_Group;   // "setting_template_Group"
constexpr u32 kText_setting_template_next_line_Group = game::exe::var::text::setting_template_next_line_Group;   // "setting_template_next_line_Group"
constexpr u32 kText_setting_var_Text = game::exe::var::text::setting_var_Text;   // "setting_var_Text"
constexpr u32 kText_settings_FrameBox = game::exe::var::text::settings_FrameBox;   // "settings_FrameBox"
constexpr u32 kText_settings_Group = game::exe::var::text::settings_Group;   // "settings_Group"
constexpr u32 kText_slider_FrameBox = game::exe::var::text::slider_FrameBox;   // "slider_FrameBox"
constexpr u32 kText_slider_Group = game::exe::var::text::slider_Group;   // "slider_Group"
constexpr u32 kText_slider_pos_Group = game::exe::var::text::slider_pos_Group;   // "slider_pos_Group"
constexpr u32 kText_textbox_Group = game::exe::var::text::textbox_Group;   // "textbox_Group"
constexpr u32 kText_tilt_Icon = game::exe::var::text::tilt_Icon;   // "tilt_Icon"
namespace exe {
inline s32 GuiListbox_SetField124(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A9CEB0, game::exe::fn::hud::BSP_GuiListbox_SetField124, self, {a1, a2}); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Object_6* GuiWidget_GetSize(Word self) { return callVia<Object_6*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, game::exe::fn::menu::setListener, self, {a1, a2}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 GuiScroller_AttachScrollBar(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00683380, game::exe::fn::hud::BSP_GuiScroller_AttachScrollBar, self, {a1, a2, a3, a4}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, game::exe::fn::hud::BSP_GuiScroller_AttachContent, self, {a1}); }
}
}
