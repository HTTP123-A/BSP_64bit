// xships9b3030e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships9b3030e_types.h"

namespace game::xships9b3030e {

namespace exe {
inline s32 CG_scalar_deleting_dtor(Word self, Word a1) { return callVia<s32>(k3_009B3220, game::exe::fn::other::CG_scalar_deleting_dtor_009b3220, self, {a1}); }
}
}
