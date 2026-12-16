// xsounda86670e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda86670e_types.h"

namespace game::xsounda86670e {

namespace exe {
inline s32 DialogTable_FindRecordByName(Word self, Word a1) { return callVia<s32>(k3_00A865F0, game::exe::fn::other::BSP_DialogTable_FindRecordByName, self, {a1}); }
}
}
