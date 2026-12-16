// xscriptb65ef0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscriptb65ef0e_types.h"

namespace game::xscriptb65ef0e {
constexpr u32 kText_DoBuffer = game::exe::var::text::DoBuffer;   // "DoBuffer"
namespace exe {
inline s32 function_A673D0(Word self) { return call<s32>(game::exe::fn::other::fn_A673D0, self); }
inline s32 function_A680E0(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(game::exe::fn::other::fn_A680E0, self, edx_, {a1, a2}); }
inline s32 function_A6A160(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(game::exe::fn::other::fn_A6A160, self, edx_, {a1, a2}); }
}
}
