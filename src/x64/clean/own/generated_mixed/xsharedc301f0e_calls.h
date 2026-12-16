// xsharedc301f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsharedc301f0e_types.h"

namespace game::xsharedc301f0e {
inline s32& g_109E9D4 = global<s32>(game::exe::var::ocean::firstType);
inline s32& g_109E9E4 = global<s32>(game::exe::var::ocean::endType);
inline Ref<s32>& g_109EA00 = global<Ref<s32>>(game::exe::var::data::data_109EA00);
namespace exe {
inline s32 DYN_ConvexHull_SpliceBackToBack(Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::ships::DYN_ConvexHull_SpliceBackToBack_00C38F90, {{&Cpu::ebx, ebx_}}, {a1}); }
inline s32 Mit_PoolAllocator_36_128_Free(Word eax_) { return callWith<s32>(game::exe::fn::other::Mit_PoolAllocator_36_128_Free_00407960, {{&Cpu::eax, eax_}}, {}); }
}
}
