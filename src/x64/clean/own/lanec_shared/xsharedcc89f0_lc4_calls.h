// xsharedcc89f0_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcc89f0_lc4_types.h"

namespace game::xsharedcc89f0_lc4 {
constexpr u32 kFunction_CD9250 = game::exe::fn::shared::fn_CD9250;
namespace exe {
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
inline s32 Mit_PoolAllocator_20_128_Construct() { return callVia<s32>(k3_0040F910, game::exe::fn::other::Mit_PoolAllocator_20_128_Construct_0040F910, 0); }
}
}
