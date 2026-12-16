// xships6f9c40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xships6f9c40e_types.h"

namespace game::xships6f9c40e {
constexpr u32 kTable_ConvexHullArrays = game::exe::vtable::Corner;   // table of functions
constexpr u32 kTable_ConvexHullArrays2 = game::exe::vtable::Side;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
}
}
