// xships4d1ce0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships4d1ce0e_types.h"

namespace game::xships4d1ce0e {

namespace exe {
inline s32 STL_StringRange_Destroy_1C(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CE520, game::exe::fn::other::STL_StringRange_Destroy_1C, self, edx_, {a1, a2}); }
inline s32 function_4D17C0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004D17C0, game::exe::fn::network::fn_4D17C0, self, {a1, a2, a3, a4, a5}); }
}
}
