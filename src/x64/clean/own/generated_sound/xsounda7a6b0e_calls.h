// xsounda7a6b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda7a6b0e_types.h"

namespace game::xsounda7a6b0e {

namespace exe {
inline s32 SoundSample_GetPcmLength(Word self) { return callVia<s32>(k3_00A81870, game::exe::fn::sound::BSP_SoundSample_GetPcmLength, self); }
inline s32 function_C2DE18(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::other::fn_C2DE18, 0, {a1, a2, a3}); }
}
}
