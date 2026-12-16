// xsharedcd8890_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd8890_lc4_types.h"

namespace game::xsharedcd8890_lc4 {
constexpr u32 kFunction_CE0F70 = game::exe::fn::shared::fn_CE0F70;
namespace exe {
inline s32 RandomState_Seed(Word self, Word a1) { return callVia<s32>(k3_00BF0CF0, game::exe::fn::other::BSP_RandomState_Seed, self, {a1}); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
}
}
