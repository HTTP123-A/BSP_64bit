// xsound5b9eb0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound5b9eb0e_types.h"

namespace game::xsound5b9eb0e {

namespace exe {
inline s32 function_5B62D0(Word self) { return callVia<s32>(k3_005B62D0, game::exe::fn::other::fn_5B62D0, self); }
inline s32 function_5B9C60() { return callVia<s32>(k3_005B9C60, game::exe::fn::sound::fn_5B9C60, 0); }
}
}
