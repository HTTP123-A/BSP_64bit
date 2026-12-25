// xsounda82c60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda82c60e_types.h"

namespace game::xsounda82c60e {
namespace exe {
inline s32 STL_SoundSampleTree_EraseIterator(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A839C0, game::exe::fn::sound::STL_SoundSampleTree_EraseIterator, self, {a1, a2, a3}); }
}
}
