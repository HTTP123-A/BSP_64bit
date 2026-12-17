// xsounda7abf0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda7abf0e_types.h"

namespace game::xsounda7abf0e {

namespace exe {
inline SoundManager* SoundManager_DirtyClassEntries(Word self, Word a1) { return callVia<SoundManager*>(k3_00A7A3F0, game::exe::fn::sound::BSP_SoundManager_DirtyClassEntries, self, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
}
}
