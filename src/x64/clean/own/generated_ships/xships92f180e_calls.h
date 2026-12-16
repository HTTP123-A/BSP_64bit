// xships92f180e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships92f180e_types.h"

namespace game::xships92f180e {

namespace exe {
inline s32 function_92F010(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0092F010, game::exe::fn::ships::fn_92F010, 0, {a1, a2, a3}); }
}
}
