// xsharedcd89f0_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsharedcd89f0_lc4_types.h"

namespace game::xsharedcd89f0_lc4 {
constexpr u32 kFunction_CE1000 = 0xCE1000;
constexpr u32 kFunction_CE1010 = 0xCE1010;
namespace exe {
inline s32 LightningModelPool_Construct(Word self) { return call<s32>(0xBC7190, self); }
inline s32 RandomState_Seed(Word self, Word a1) { return call<s32>(0xBF0CF0, self, {a1}); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(0xBF6FF5, 0, {a1}); }
}
}
