// xshareda61970_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xshareda61970_lc3_types.h"

namespace game::xshareda61970_lc3 {

namespace exe {
inline s32 function_A679D0(Word self, Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_A679D0, self, {a1, a2}); }
inline float luaL_checknumber(Word self, Word edx_) { return callFloatRegisters(game::exe::fn::other::luaL_checknumber, self, edx_); }
inline s32 CRT_PowDispatchCurrentControls() { return call<s32>(game::exe::fn::other::BSP_CRT_PowDispatchCurrentControls, 0); }
}
}
