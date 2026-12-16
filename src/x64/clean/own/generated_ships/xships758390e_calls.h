// xships758390e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships758390e_types.h"

namespace game::xships758390e {

namespace exe {
inline s32 ShipInstance_OnHealthChanged(Word self) { return callVia<s32>(k3_00827A90, game::exe::fn::ships::BSP_ShipInstance_OnHealthChanged, self); }
}
}
