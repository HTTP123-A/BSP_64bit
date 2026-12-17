// xmenu5eadc0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5eadc0f_types.h"

namespace game::xmenu5eadc0f {
constexpr u32 kText_Connection_Group = game::exe::var::text::Connection_Group;   // "Connection_Group"
constexpr u32 kText_FE_createserver = game::exe::var::text::FE_createserver;   // "FE_createserver"
constexpr u32 kText_FE_multimode = game::exe::var::text::FE_multimode;   // "FE_multimode"
constexpr u32 kText_FE_multimode_listbox = game::exe::var::text::FE_multimode_listbox;   // "FE_multimode_listbox"
constexpr u32 kText_Main_Listbox = game::exe::var::text::Main_Listbox;   // "Main_Listbox"
constexpr u32 kText_arrow_bottom_scroll_Icon = game::exe::var::text::arrow_bottom_scroll_Icon;   // "arrow_bottom_scroll_Icon"
constexpr u32 kText_arrow_top_scroll_Icon = game::exe::var::text::arrow_top_scroll_Icon;   // "arrow_top_scroll_Icon"
constexpr u32 kText_cs_popup_Group = game::exe::var::text::cs_popup_Group;   // "cs_popup_Group"
constexpr u32 kText_description_Text = game::exe::var::text::description_Text;   // "description_Text"
constexpr u32 kText_ingamemap_Group = game::exe::var::text::ingamemap_Group;   // "ingamemap_Group"
constexpr u32 kText_max_rank_Group = game::exe::var::text::max_rank_Group;   // "max_rank_Group"
constexpr u32 kText_max_rank_t_Text = game::exe::var::text::max_rank_t_Text;   // "max_rank_t_Text"
constexpr u32 kText_min_rank_Group = game::exe::var::text::min_rank_Group;   // "min_rank_Group"
constexpr u32 kText_min_rank_t_Text = game::exe::var::text::min_rank_t_Text;   // "min_rank_t_Text"
constexpr u32 kText_missionpicture_Icon = game::exe::var::text::missionpicture_Icon;   // "missionpicture_Icon"
constexpr u32 kText_mode_Text = game::exe::var::text::mode_Text;   // "mode_Text"
constexpr u32 kText_players_t_Text = game::exe::var::text::players_t_Text;   // "players_t_Text"
constexpr u32 kText_popup_Listbox = game::exe::var::text::popup_Listbox;   // "popup_Listbox"
constexpr u32 kText_private_slot_Text = game::exe::var::text::private_slot_Text;   // "private_slot_Text"
constexpr u32 kText_private_t_Text = game::exe::var::text::private_t_Text;   // "private_t_Text"
constexpr u32 kText_rank_Icon = game::exe::var::text::rank_Icon;   // "rank_Icon"
constexpr u32 kText_scroll_left_Icon = game::exe::var::text::scroll_left_Icon;   // "scroll_left_Icon"
constexpr u32 kText_scroll_right_Icon = game::exe::var::text::scroll_right_Icon;   // "scroll_right_Icon"
constexpr u32 kText_test_Clipbox = game::exe::var::text::test_Clipbox;   // "test_Clipbox"
constexpr u32 kText_textbox_Group = game::exe::var::text::textbox_Group;   // "textbox_Group"
constexpr u32 kText_textx_scroll_FrameBox = game::exe::var::text::textx_scroll_FrameBox;   // "textx_scroll_FrameBox"
constexpr u32 kText_textx_scroll_bg_Icon = game::exe::var::text::textx_scroll_bg_Icon;   // "textx_scroll_bg_Icon"
namespace exe {
inline s32 GuiListbox_SetField124(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A9CEB0, game::exe::fn::hud::BSP_GuiListbox_SetField124, self, {a1, a2}); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, game::exe::fn::guiListbox::insertRow, self, {a1, a2, a3}); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Object_8* GuiWidget_GetSize(Word self) { return callVia<Object_8*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, game::exe::fn::menu::setListener, self, {a1, a2}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 GuiScroller_AttachScrollBar(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00683380, game::exe::fn::hud::BSP_GuiScroller_AttachScrollBar, self, {a1, a2, a3, a4}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, game::exe::fn::hud::BSP_GuiScroller_AttachContent, self, {a1}); }
}
}
