// xsounda8a2e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsounda8a2e0e_types.h"

namespace game::xsounda8a2e0e {
constexpr u32 kTable_SpatialSoundChannel = 0xD5B510;   // table of functions
namespace exe {
inline s32 SoundChannel_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xA7D560, self, {a1, a2, a3, a4}); }
}
}
