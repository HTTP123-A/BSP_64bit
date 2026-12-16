// xmenu5eadc0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5eadc0f_types.h"

namespace game::xmenu5eadc0f {
constexpr u32 kText_Connection_Group = 0xCEF170;   // "Connection_Group"
constexpr u32 kText_FE_createserver = 0xCF2C24;   // "FE_createserver"
constexpr u32 kText_FE_multimode = 0xCF2C64;   // "FE_multimode"
constexpr u32 kText_FE_multimode_listbox = 0xCF2C74;   // "FE_multimode_listbox"
constexpr u32 kText_Main_Listbox = 0xCEB334;   // "Main_Listbox"
constexpr u32 kText_arrow_bottom_scroll_Icon = 0xCF2C34;   // "arrow_bottom_scroll_Icon"
constexpr u32 kText_arrow_top_scroll_Icon = 0xCEB1D4;   // "arrow_top_scroll_Icon"
constexpr u32 kText_cs_popup_Group = 0xCF2C14;   // "cs_popup_Group"
constexpr u32 kText_description_Text = 0xCF2C50;   // "description_Text"
constexpr u32 kText_ingamemap_Group = 0xCF2BF0;   // "ingamemap_Group"
constexpr u32 kText_max_rank_Group = 0xCF2BC0;   // "max_rank_Group"
constexpr u32 kText_max_rank_t_Text = 0xCF2B80;   // "max_rank_t_Text"
constexpr u32 kText_min_rank_Group = 0xCF2BD0;   // "min_rank_Group"
constexpr u32 kText_min_rank_t_Text = 0xCF2B90;   // "min_rank_t_Text"
constexpr u32 kText_missionpicture_Icon = 0xCEF9FC;   // "missionpicture_Icon"
constexpr u32 kText_mode_Text = 0xCEF194;   // "mode_Text"
constexpr u32 kText_players_t_Text = 0xCF2BB0;   // "players_t_Text"
constexpr u32 kText_popup_Listbox = 0xCF2BE0;   // "popup_Listbox"
constexpr u32 kText_private_slot_Text = 0xCF2C00;   // "private_slot_Text"
constexpr u32 kText_private_t_Text = 0xCF2BA0;   // "private_t_Text"
constexpr u32 kText_rank_Icon = 0xCEEE30;   // "rank_Icon"
constexpr u32 kText_scroll_left_Icon = 0xCEF0BC;   // "scroll_left_Icon"
constexpr u32 kText_scroll_right_Icon = 0xCEF0D0;   // "scroll_right_Icon"
constexpr u32 kText_test_Clipbox = 0xCEB210;   // "test_Clipbox"
constexpr u32 kText_textbox_Group = 0xCEB200;   // "textbox_Group"
constexpr u32 kText_textx_scroll_FrameBox = 0xCEFAA4;   // "textx_scroll_FrameBox"
constexpr u32 kText_textx_scroll_bg_Icon = 0xCEFA8C;   // "textx_scroll_bg_Icon"
namespace exe {
inline s32 GuiListbox_SetField124(Word self, Word a1, Word a2) { return call<s32>(0xA9CEB0, self, {a1, a2}); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, 0xA9D750, self, {a1, a2, a3}); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Object_8* GuiWidget_GetSize(Word self) { return call<Object_8*>(0xAA6740, self); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, 0xAA6BC0, self, {a1, a2}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 GuiScroller_AttachScrollBar(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00683380, 0x683380, self, {a1, a2, a3, a4}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, 0x683790, self, {a1}); }
}
}
