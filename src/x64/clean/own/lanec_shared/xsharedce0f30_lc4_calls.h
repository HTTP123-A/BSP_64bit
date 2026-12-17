// xsharedce0f30_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedce0f30_lc4_types.h"

namespace game::xsharedce0f30_lc4 {
constexpr u32 kTable_ResourceInterface = game::exe::var::rdata::rdata_D63208;   // table of functions
inline s32& g_E130A8 = global<s32>(game::exe::var::constant::value2);
namespace exe {
inline s32 Mit_PoolAllocator_404_32_Destruct(Word self) { return callVia<s32>(k3_00B8FF60, game::exe::fn::other::Mit_PoolAllocator_404_32_Destruct, self); }
}
}
