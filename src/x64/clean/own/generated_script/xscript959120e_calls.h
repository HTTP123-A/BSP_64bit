// xscript959120e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript959120e_types.h"

namespace game::xscript959120e {

namespace exe {
inline s32 copy_backward_14(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00958910, game::exe::fn::other::copy_backward_14_00958910, 0, {a1, a2, a3}); }
}
}
