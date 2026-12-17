// xsound7787c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound7787c0e_types.h"

namespace game::xsound7787c0e {

namespace exe {
inline s32 Math_StepTowards(Word self, Word a1, Word a2) { return callVia<s32>(k3_0042AC60, game::exe::fn::math::stepTowards, self, {a1, a2}); }
inline s32 VoiceMuteTable_Find(Word self, Word a1, Word a2) { return callVia<s32>(k3_007785D0, game::exe::fn::sound::BSP_VoiceMuteTable_Find, self, {a1, a2}); }
}
}
