// xscriptb66bd0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscriptb66bd0e_types.h"

namespace game::xscriptb66bd0e {

namespace exe {
inline s32 function_A680E0(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00A680E0, game::exe::fn::other::fn_A680E0, self, edx_, {a1, a2}); }
inline s32 function_A6A190(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A6A190, game::exe::fn::other::fn_A6A190, self, edx_); }
}
}
