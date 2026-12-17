// xscript6b7ea0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript6b7ea0e_types.h"

namespace game::xscript6b7ea0e {

namespace exe {
inline s32 function_A67430(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67430, game::exe::fn::other::fn_A67430, self, edx_); }
inline s32 function_A675A0(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A675A0, game::exe::fn::other::fn_A675A0, self, edx_); }
inline float lua_tonumber(Word self, Word edx_) { return callFloatRegistersVia(k3_00A67770, game::exe::fn::other::lua_tonumber, self, edx_); }
}
}
