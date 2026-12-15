// xsound93f590e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsound93f590e_types.h"

namespace game::xsound93f590e {

namespace exe {
inline Object_2* operator_new(Word a1) { return call<Object_2*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 array12_reserve(Word self, Word a1) { return call<s32>(0x93F590, self, {a1}); }
}
}
