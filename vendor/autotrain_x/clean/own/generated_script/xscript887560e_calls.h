// xscript887560e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscript887560e_types.h"

namespace game::xscript887560e {

namespace exe {
inline s32 LuaVariantVector_Reserve(Word self, Word a1) { return call<s32>(0x6B87F0, self, {a1}); }
inline s32 LuaVariantVector_Resize(Word self, Word a1) { return call<s32>(0x6B88E0, self, {a1}); }
inline s32 LuaVariantVector_PushBack(Word self, Word a1) { return call<s32>(0x6EDF00, self, {a1}); }
}
}
