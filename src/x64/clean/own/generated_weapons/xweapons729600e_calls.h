// xweapons729600e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xweapons729600e_types.h"

namespace game::xweapons729600e {
constexpr u32 kTable_GunBarrelTable = 0xCFDC0C;   // table of functions
constexpr u32 kTable_GunShotDecision = 0xCFDEA0;   // table of functions
namespace exe {
inline Object_4* operator_new(Word a1) { return call<Object_4*>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
}
}
