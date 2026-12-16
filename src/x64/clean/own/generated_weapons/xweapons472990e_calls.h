// xweapons472990e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xweapons472990e_types.h"

namespace game::xweapons472990e {
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
inline s32& g_E18690 = global<s32>(game::exe::var::data::data_E18690);
namespace exe {
inline Object_4* function_4736C0(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_4*>(game::exe::fn::other::fn_4736C0, self, {a1, a2, a3, a4}); }
}
}
