// xmenuaad9a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenuaad9a0e_types.h"

namespace game::xmenuaad9a0e {
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_MovieName = game::exe::var::text::MovieName;   // "MovieName"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
namespace exe {
inline s32 GuiWidget_Update(Word self, Word a1) { return callVia<s32>(k3_00AA87B0, game::exe::fn::menu::updateWidget, self, {a1}); }
inline s32 GuiWidget_DescribeProperties(Word self, Word a1) { return callVia<s32>(k3_00AAAED0, game::exe::fn::menu::writeWidget, self, {a1}); }
inline s32 GuiMovie_BindVideoTextures(Word self) { return callVia<s32>(k3_00AAC820, game::exe::fn::render::BSP_GuiMovie_BindVideoTextures, self); }
inline s32 GuiMovie_UpdateSubtitles(Word self) { return callVia<s32>(k3_00AADBA0, game::exe::fn::hud::BSP_GuiMovie_UpdateSubtitles, self); }
inline String* function_AAE230(Word a1, Word a2, Word a3) { return callVia<String*>(k3_00AAE230, game::exe::fn::menu::fn_AAE230, 0, {a1, a2, a3}); }
inline String* function_AAE2A0(Word a1, Word a2, Word a3) { return callVia<String*>(k3_00AAE2A0, game::exe::fn::menu::fn_AAE2A0, 0, {a1, a2, a3}); }
inline bool TaggedValue_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD5680, game::exe::fn::taggedValue::equals, self, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
}
}
