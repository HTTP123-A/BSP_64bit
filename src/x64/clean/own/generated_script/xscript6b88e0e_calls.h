// xscript6b88e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscript6b88e0e_types.h"

namespace game::xscript6b88e0e {

namespace exe {
inline s32 LuaVariantVector_Reserve(Word self, Word a1) { return call<s32>(0x6B87F0, self, {a1}); }
inline s32 LuaVariantVector_Resize(Word self, Word a1) { return call<s32>(0x6B88E0, self, {a1}); }
inline s32 LuaMachine_RunChunk(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0x6B89F0, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 MissionLuaVariant_InitializeRaw20(Word self) { return call<s32>(0x8849B0, self); }
}
}
