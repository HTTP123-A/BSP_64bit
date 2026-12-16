// xships484f10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships484f10e_types.h"

namespace game::xships484f10e {

namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 Record18_Copy(Word self, Word a1) { return callVia<s32>(k3_0047F0C0, game::exe::fn::other::BSP_Record18_Copy_0047f0c0, self, {a1}); }
}
}
