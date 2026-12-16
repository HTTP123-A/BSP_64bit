// xsharedcd8a30_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsharedcd8a30_lc4_types.h"

namespace game::xsharedcd8a30_lc4 {
constexpr u32 kFunction_CE1020 = game::exe::fn::shared::fn_CE1020;
constexpr u32 kFunction_RandomState_ConstructDefault = game::exe::fn::other::BSP_RandomState_ConstructDefault;
constexpr u32 kFunction_TaggedLeaf_NoOp = game::exe::fn::other::BSP_TaggedLeaf_NoOp_00b94b20;
namespace exe {
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
}
}
