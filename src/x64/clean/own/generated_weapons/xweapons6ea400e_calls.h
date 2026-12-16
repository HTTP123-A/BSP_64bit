// xweapons6ea400e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons6ea400e_types.h"

namespace game::xweapons6ea400e {

namespace exe {
inline s32 BombClass_DestructBody(Word self) { return callVia<s32>(k3_006EA2C0, game::exe::fn::weapons::BSP_BombClass_DestructBody, self); }
}
}
