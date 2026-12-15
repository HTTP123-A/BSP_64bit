// xmenu5bd0a0m_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xmenu5bd0a0m_types.h"

namespace game::xmenu5bd0a0m {
constexpr u32 kFunction_MissionSideBlock_CopyConstruct = 0x5C51F0;
constexpr u32 kFunction_MissionSideBlock_Destruct = 0x5C4D40;
constexpr u32 kText_player_name_Text = 0xCF2108;   // "player_name_Text"
inline s32& g_E08958 = global<s32>(0xE08958);
inline String& g_E195D4 = global<String>(0xE195D4);
namespace exe {
inline s32 GuiListbox_GetSelectedIndex(Word self) { return call<s32>(0xA9C920, self); }
inline s32 GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<s32>(0xAA7E00, self, {a1, a2}); }
inline s32 function_BF9A96(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0xBF9A96, 0, {a1, a2, a3, a4, a5, a6}); }
inline s32 STL_CheckedDwordVector_CopyConstruct(Word self, Word a1) { return call<s32>(0x4F6210, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_CopyConstruct(Word self, Word a1) { return call<s32>(0x557BC0, self, {a1}); }
inline s32 function_5C69A0(Word self, Word a1) { return call<s32>(0x5C69A0, self, {a1}); }
}
}
