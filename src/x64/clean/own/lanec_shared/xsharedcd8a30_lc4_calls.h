// xsharedcd8a30_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsharedcd8a30_lc4_types.h"

namespace game::xsharedcd8a30_lc4 {
constexpr u32 kFunction_CE1020 = 0xCE1020;
constexpr u32 kFunction_RandomState_ConstructDefault = 0xBD2E00;
constexpr u32 kFunction_TaggedLeaf_NoOp = 0xB94B20;
namespace exe {
inline s32 function_BF6FF5(Word a1) { return call<s32>(0xBF6FF5, 0, {a1}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
}
}
