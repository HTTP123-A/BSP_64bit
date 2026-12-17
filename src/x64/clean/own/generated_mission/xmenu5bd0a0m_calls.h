// xmenu5bd0a0m_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5bd0a0m_types.h"

namespace game::xmenu5bd0a0m {
constexpr u32 kFunction_MissionSideBlock_CopyConstruct = game::exe::fn::script::BSP_MissionSideBlock_CopyConstruct;
constexpr u32 kFunction_MissionSideBlock_Destruct = game::exe::fn::script::BSP_MissionSideBlock_Destruct;
constexpr u32 kText_player_name_Text = game::exe::var::text::player_name_Text;   // "player_name_Text"
inline s32& g_E08958 = global<s32>(game::exe::var::data::data_E08958);
inline String& g_E195D4 = global<String>(game::exe::var::data::data_E195D4);
namespace exe {
inline s32 GuiListbox_GetSelectedIndex(Word self) { return callVia<s32>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline s32 GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 function_BF9A96(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(game::exe::fn::other::fn_BF9A96, 0, {a1, a2, a3, a4, a5, a6}); }
inline s32 STL_CheckedDwordVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004F6210, game::exe::fn::other::STL_CheckedDwordVector_CopyConstruct_004F6210, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00557BC0, game::exe::fn::other::STL_CheckedNativeStringVector_CopyConstruct_0055, self, {a1}); }
inline s32 function_5C69A0(Word self, Word a1) { return callVia<s32>(k3_005C69A0, game::exe::fn::other::fn_5C69A0, self, {a1}); }
}
}
