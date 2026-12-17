// xsharedcd8a80_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd8a80_lc4_types.h"

namespace game::xsharedcd8a80_lc4 {
constexpr u32 kFunction_CE1050 = game::exe::fn::shared::fn_CE1050;
constexpr u32 kFunction_CE1080 = game::exe::fn::shared::fn_CE1080;
constexpr u32 kFunction_LegacySboString_Destroy = game::exe::fn::other::BSP_LegacySboString_Destroy;
constexpr u32 kFunction_STL_StringAt4_InitEmpty = game::exe::fn::app::STL_StringAt4_InitEmpty;
constexpr u32 kText_filelog__txt = game::exe::var::text::filelog_txt;   // "_filelog_.txt"
inline String& g_109CEF4 = global<String>(game::exe::var::data::data_109CEF4);
namespace exe {
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
}
}
