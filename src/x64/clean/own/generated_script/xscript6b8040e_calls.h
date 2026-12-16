// xscript6b8040e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscript6b8040e_types.h"

namespace game::xscript6b8040e {

namespace exe {
inline float lua_tonumber(Word self, Word edx_) { return callFloatRegisters(game::exe::fn::other::lua_tonumber, self, edx_); }
inline s32 function_A67810(Word self, Word edx_, Word a1) { return callRegisters<s32>(game::exe::fn::other::fn_A67810, self, edx_, {a1}); }
inline s32 function_A67910(Word self, Word edx_) { return callRegisters<s32>(game::exe::fn::script::luaToUserDataCall, self, edx_); }
}
}
