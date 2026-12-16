// xsounda77730e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsounda77730e_types.h"

namespace game::xsounda77730e {
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
namespace exe {
inline s32 SoundStream_SetPaused(Word self, Word a1) { return call<s32>(game::exe::fn::files::BSP_SoundStream_SetPaused, self, {a1}); }
}
}
