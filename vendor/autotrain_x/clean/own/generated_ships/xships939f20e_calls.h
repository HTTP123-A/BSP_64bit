// xships939f20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xships939f20e_types.h"

namespace game::xships939f20e {
constexpr u32 kTable_UnitController = 0xD196F0;   // table of functions
constexpr u32 kTable_UnitController_ = 0xD196F4;   // table of functions
namespace exe {
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 UnitController_Construct(Word self, Word a1) { return call<s32>(0x939CB0, self, {a1}); }
inline Object_2* named_row_find(Word self, Word edx_, Word a1) { return callRegisters<Object_2*>(0x93A8B0, self, edx_, {a1}); }
}
}
