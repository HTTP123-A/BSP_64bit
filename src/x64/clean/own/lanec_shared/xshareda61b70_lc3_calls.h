// xshareda61b70_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshareda61b70_lc3_types.h"

namespace game::xshareda61b70_lc3 {
constexpr u32 kText_FILE = game::exe::var::text::FILE;   // "FILE*"
namespace exe {
inline s32 aux_close(Word esi_) { return callWith<s32>(game::exe::fn::other::aux_close, {{&Cpu::esi, esi_}}, {}); }
inline s32 function_A673D0(Word self) { return callVia<s32>(k3_00A673D0, game::exe::fn::other::fn_A673D0, self); }
inline s32 function_A679D0(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A679D0, game::exe::fn::other::fn_A679D0, self, {a1, a2}); }
inline s32* luaL_checkudata(Word self, Word edx_, Word a1) { return callRegistersVia<s32*>(k3_00A6A3C0, game::exe::fn::other::luaL_checkudata, self, edx_, {a1}); }
inline float luaL_checknumber(Word self, Word edx_) { return callFloatRegistersVia(k3_00A6A5A0, game::exe::fn::other::luaL_checknumber, self, edx_); }
inline s32 function_BFE3F8() { return call<s32>(game::exe::fn::other::fn_BFE3F8, 0); }
}
}
