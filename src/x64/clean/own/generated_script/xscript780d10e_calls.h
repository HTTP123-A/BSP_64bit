// xscript780d10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript780d10e_types.h"

namespace game::xscript780d10e {

namespace exe {
inline s32 lua_key_copy(Word self, Word a1) { return callVia<s32>(k3_00884EF0, 0x884EF0, self, {a1}); }
inline s32 variant_copy_construct(Word self, Word a1) { return callVia<s32>(k3_00886DA0, 0x886DA0, self, {a1}); }
}
}
