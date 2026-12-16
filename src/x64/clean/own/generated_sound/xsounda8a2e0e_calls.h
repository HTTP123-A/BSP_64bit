// xsounda8a2e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda8a2e0e_types.h"

namespace game::xsounda8a2e0e {
constexpr u32 kTable_SpatialSoundChannel = game::exe::var::rdata::rdata_D5B510;   // table of functions
namespace exe {
inline s32 SoundChannel_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A7D560, game::exe::fn::sound::BSP_SoundChannel_Construct, self, {a1, a2, a3, a4}); }
}
}
