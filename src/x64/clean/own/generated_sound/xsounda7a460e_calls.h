// xsounda7a460e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda7a460e_types.h"

namespace game::xsounda7a460e {

namespace exe {
inline s32 SoundManager_DirtyClassEntries(Word self, Word a1) { return callVia<s32>(k3_00A7A3F0, game::exe::fn::sound::BSP_SoundManager_DirtyClassEntries, self, {a1}); }
inline s32 function_C2DDEE(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_C2DDEE, 0, {a1, a2}); }
}
}
