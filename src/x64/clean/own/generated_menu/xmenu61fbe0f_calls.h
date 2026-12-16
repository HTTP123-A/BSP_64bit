// xmenu61fbe0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu61fbe0f_types.h"

namespace game::xmenu61fbe0f {
constexpr u32 kText_A_Text = 0xCF4F10;   // "A_Text"
constexpr u32 kText_awards_Clipbox = 0xCF4F24;   // "awards_Clipbox"
constexpr u32 kText_back_Icon = 0xCEE5B0;   // "back_Icon"
constexpr u32 kText_clipbox_Clipbox = 0xCED284;   // "clipbox_Clipbox"
constexpr u32 kText_debriefing_Clipbox = 0xCF5030;   // "debriefing_Clipbox"
constexpr u32 kText_header_template_Group = 0xCF4F60;   // "header_template_Group"
constexpr u32 kText_hidden_FrameBox = 0xCF4FB8;   // "hidden_FrameBox"
constexpr u32 kText_hidden_header_Text = 0xCF4F78;   // "hidden_header_Text"
constexpr u32 kText_key_template_Group = 0xCF4F4C;   // "key_template_Group"
constexpr u32 kText_move_Group = 0xCF5024;   // "move_Group"
constexpr u32 kText_multiscore_var_Text = 0xCF27F0;   // "multiscore_var_Text"
constexpr u32 kText_next_page_Icon = 0xCF5044;   // "next_page_Icon"
constexpr u32 kText_obj_template_Group = 0xCF4FF0;   // "obj_template_Group"
constexpr u32 kText_player_Group = 0xCF2814;   // "player_Group"
constexpr u32 kText_playername_var_Text = 0xCF27CC;   // "playername_var_Text"
constexpr u32 kText_players_Listbox = 0xCF5014;   // "players_Listbox"
constexpr u32 kText_pop_Group = 0xCF4F18;   // "pop_Group"
constexpr u32 kText_prev_page_Icon = 0xCF5054;   // "prev_page_Icon"
constexpr u32 kText_primary_FrameBox = 0xCF4FDC;   // "primary_FrameBox"
constexpr u32 kText_primary_header_Text = 0xCF4FA4;   // "primary_header_Text"
constexpr u32 kText_rank_Icon = 0xCEEE30;   // "rank_Icon"
constexpr u32 kText_rank_prog_Icon = 0xCF27AC;   // "rank_prog_Icon"
constexpr u32 kText_rank_prog_new_Icon = 0xCF2798;   // "rank_prog_new_Icon"
constexpr u32 kText_rank_var_Text = 0xCF27BC;   // "rank_var_Text"
constexpr u32 kText_rankgraf_FrameBox = 0xCF2784;   // "rankgraf_FrameBox"
constexpr u32 kText_scroll_down_Icon = 0xCEE5CC;   // "scroll_down_Icon"
constexpr u32 kText_scroll_up_Icon = 0xCEE5E0;   // "scroll_up_Icon"
constexpr u32 kText_secondary_FrameBox = 0xCF4FC8;   // "secondary_FrameBox"
constexpr u32 kText_secondary_header_Text = 0xCF4F8C;   // "secondary_header_Text"
constexpr u32 kText_slider_FrameBox = 0xCEE5BC;   // "slider_FrameBox"
constexpr u32 kText_slider_Group = 0xCEE5F0;   // "slider_Group"
constexpr u32 kText_template_Group = 0xCF5004;   // "template_Group"
constexpr u32 kText_value_template_Group = 0xCF4F34;   // "value_template_Group"
inline s32& g_E08C70 = global<s32>(0xE08C70);
inline s32& g_E08C74 = global<s32>(0xE08C74);
inline s32& g_E08C78 = global<s32>(0xE08C78);
inline s32& g_E08C7C = global<s32>(0xE08C7C);
inline s32& g_E08C80 = global<s32>(0xE08C80);
inline s32& g_E08C84 = global<s32>(0xE08C84);
namespace exe {
inline Object_4* GuiWidget_GetSize(Word self) { return call<Object_4*>(0xAA6740, self); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, 0xAA6BC0, self, {a1, a2}); }
inline s32 GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<s32>(0xAA7E00, self, {a1, a2}); }
inline s32 TextContext_ClearGlyphChildren(Word self) { return callVia<s32>(k3_00AB80C0, 0xAB80C0, self); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 WideString_ConstructFromCString(Word self, Word a1) { return call<s32>(0x4C5E60, self, {a1}); }
inline Object_5* NativeString_ConstructByte(Word self, Word a1) { return callVia<Object_5*>(k3_00531030, 0x531030, self, {a1}); }
inline s32 TextContext_SetGlyphReference(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00531130, 0x531130, self, {a1, a2, a3}); }
inline s32 GuiScroller_AttachScrollBar(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00683380, 0x683380, self, {a1, a2, a3, a4}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, 0x683790, self, {a1}); }
}
}
