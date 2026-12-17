// xsound93fd00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound93fd00e_types.h"

namespace game::xsound93fd00e {

namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 SoundSampleParameters_Reserve(Word self, Word a1) { return callVia<s32>(k3_0093F6E0, game::exe::fn::sound::BSP_SoundSampleParameters_Reserve, self, {a1}); }
inline s32 SoundSampleParameters_Resize(Word self, Word a1) { return callVia<s32>(k3_0093F950, game::exe::fn::sound::BSP_SoundSampleParameters_Resize, self, {a1}); }
}
}
