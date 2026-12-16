// xships4d1840e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships4d1840e_types.h"

namespace game::xships4d1840e {

namespace exe {
inline s32 function_4B8960(Word self) { return callVia<s32>(k3_004B8960, game::exe::fn::other::fn_4B8960, self); }
inline s32 function_4CF5B0() { return callVia<s32>(k3_004CF5B0, game::exe::fn::ships::fn_4CF5B0, 0); }
}
}
