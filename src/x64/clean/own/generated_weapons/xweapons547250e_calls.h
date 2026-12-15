// xweapons547250e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xweapons547250e_types.h"

namespace game::xweapons547250e {

namespace exe {
inline Object_2* STL_IntSet_Find_N14(Word self, Word a1, Word a2) { return call<Object_2*>(0x546840, self, {a1, a2}); }
inline s32 RefCountedPointerArray_Resize(Word self, Word a1) { return call<s32>(0x5471B0, self, {a1}); }
}
}
