// xscriptb672f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscriptb672f0e_types.h"

namespace game::xscriptb672f0e {

namespace exe {
inline s32 lua_checkstack(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A672F0, game::exe::fn::other::lua_checkstack, self, edx_); }
inline s32 function_A679D0(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A679D0, game::exe::fn::other::fn_A679D0, self, {a1, a2}); }
inline s32 function_A67A10(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67A10, game::exe::fn::other::fn_A67A10, self, edx_, {a1}); }
inline s32 function_A67BC0(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67BC0, game::exe::fn::other::fn_A67BC0, self, edx_); }
inline s32 function_A67E10(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67E10, game::exe::fn::other::fn_A67E10, self, edx_); }
}
}
