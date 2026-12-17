// xmenu61fbe0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu61fbe0f_types.h"

namespace game::xmenu61fbe0f {
constexpr u32 kText_A_Text = game::exe::var::text::A_Text;   // "A_Text"
constexpr u32 kText_awards_Clipbox = game::exe::var::text::awards_Clipbox;   // "awards_Clipbox"
constexpr u32 kText_back_Icon = game::exe::var::text::back_Icon;   // "back_Icon"
constexpr u32 kText_clipbox_Clipbox = game::exe::var::text::clipbox_Clipbox;   // "clipbox_Clipbox"
constexpr u32 kText_debriefing_Clipbox = game::exe::var::text::debriefing_Clipbox;   // "debriefing_Clipbox"
constexpr u32 kText_header_template_Group = game::exe::var::text::header_template_Group;   // "header_template_Group"
constexpr u32 kText_hidden_FrameBox = game::exe::var::text::hidden_FrameBox;   // "hidden_FrameBox"
constexpr u32 kText_hidden_header_Text = game::exe::var::text::hidden_header_Text;   // "hidden_header_Text"
constexpr u32 kText_key_template_Group = game::exe::var::text::key_template_Group;   // "key_template_Group"
constexpr u32 kText_move_Group = game::exe::var::text::move_Group;   // "move_Group"
constexpr u32 kText_multiscore_var_Text = game::exe::var::text::multiscore_var_Text;   // "multiscore_var_Text"
constexpr u32 kText_next_page_Icon = game::exe::var::text::next_page_Icon;   // "next_page_Icon"
constexpr u32 kText_obj_template_Group = game::exe::var::text::obj_template_Group;   // "obj_template_Group"
constexpr u32 kText_player_Group = game::exe::var::text::player_Group;   // "player_Group"
constexpr u32 kText_playername_var_Text = game::exe::var::text::playername_var_Text;   // "playername_var_Text"
constexpr u32 kText_players_Listbox = game::exe::var::text::players_Listbox;   // "players_Listbox"
constexpr u32 kText_pop_Group = game::exe::var::text::pop_Group;   // "pop_Group"
constexpr u32 kText_prev_page_Icon = game::exe::var::text::prev_page_Icon;   // "prev_page_Icon"
constexpr u32 kText_primary_FrameBox = game::exe::var::text::primary_FrameBox;   // "primary_FrameBox"
constexpr u32 kText_primary_header_Text = game::exe::var::text::primary_header_Text;   // "primary_header_Text"
constexpr u32 kText_rank_Icon = game::exe::var::text::rank_Icon;   // "rank_Icon"
constexpr u32 kText_rank_prog_Icon = game::exe::var::text::rank_prog_Icon;   // "rank_prog_Icon"
constexpr u32 kText_rank_prog_new_Icon = game::exe::var::text::rank_prog_new_Icon;   // "rank_prog_new_Icon"
constexpr u32 kText_rank_var_Text = game::exe::var::text::rank_var_Text;   // "rank_var_Text"
constexpr u32 kText_rankgraf_FrameBox = game::exe::var::text::rankgraf_FrameBox;   // "rankgraf_FrameBox"
constexpr u32 kText_scroll_down_Icon = game::exe::var::text::scroll_down_Icon;   // "scroll_down_Icon"
constexpr u32 kText_scroll_up_Icon = game::exe::var::text::scroll_up_Icon;   // "scroll_up_Icon"
constexpr u32 kText_secondary_FrameBox = game::exe::var::text::secondary_FrameBox;   // "secondary_FrameBox"
constexpr u32 kText_secondary_header_Text = game::exe::var::text::secondary_header_Text;   // "secondary_header_Text"
constexpr u32 kText_slider_FrameBox = game::exe::var::text::slider_FrameBox;   // "slider_FrameBox"
constexpr u32 kText_slider_Group = game::exe::var::text::slider_Group;   // "slider_Group"
constexpr u32 kText_template_Group = game::exe::var::text::template_Group;   // "template_Group"
constexpr u32 kText_value_template_Group = game::exe::var::text::value_template_Group;   // "value_template_Group"
inline s32& g_E08C70 = global<s32>(game::exe::var::data::data_E08C70);
inline s32& g_E08C74 = global<s32>(game::exe::var::data::data_E08C74);
inline s32& g_E08C78 = global<s32>(game::exe::var::data::data_E08C78);
inline s32& g_E08C7C = global<s32>(game::exe::var::data::data_E08C7C);
inline s32& g_E08C80 = global<s32>(game::exe::var::data::data_E08C80);
inline s32& g_E08C84 = global<s32>(game::exe::var::data::data_E08C84);
namespace exe {
inline Object_4* GuiWidget_GetSize(Word self) { return callVia<Object_4*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, game::exe::fn::menu::setListener, self, {a1, a2}); }
inline s32 GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 TextContext_ClearGlyphChildren(Word self) { return callVia<s32>(k3_00AB80C0, game::exe::fn::menu::removeButtons, self); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 WideString_ConstructFromCString(Word self, Word a1) { return callVia<s32>(k3_004C5E60, game::exe::fn::other::BSP_WideString_ConstructFromCString, self, {a1}); }
inline Object_5* NativeString_ConstructByte(Word self, Word a1) { return callVia<Object_5*>(k3_00531030, game::exe::fn::other::BSP_NativeString_ConstructByte, self, {a1}); }
inline s32 TextContext_SetGlyphReference(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00531130, game::exe::fn::hud::BSP_TextContext_SetGlyphReference, self, {a1, a2, a3}); }
inline s32 GuiScroller_AttachScrollBar(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00683380, game::exe::fn::hud::BSP_GuiScroller_AttachScrollBar, self, {a1, a2, a3, a4}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, game::exe::fn::hud::BSP_GuiScroller_AttachContent, self, {a1}); }
}
}
