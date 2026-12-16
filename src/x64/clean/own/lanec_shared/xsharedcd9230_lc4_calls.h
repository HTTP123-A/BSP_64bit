// xsharedcd9230_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd9230_lc4_types.h"

namespace game::xsharedcd9230_lc4 {
constexpr u32 kImport_DeleteCriticalSection = game::exe::var::scene::endLock;   // import
namespace exe {
inline s32 Mit_PoolAllocator_20_128_DestroyGlobal() { return callVia<s32>(k3_0040FA10, game::exe::fn::other::Mit_PoolAllocator_20_128_DestroyGlobal_0040FA10, 0); }
}
}
