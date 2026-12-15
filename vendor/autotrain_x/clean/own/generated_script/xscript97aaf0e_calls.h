// xscript97aaf0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscript97aaf0e_types.h"

namespace game::xscript97aaf0e {
constexpr u32 kTable_FireSubscription = 0xD1B6DC;   // table of functions
constexpr u32 kTable_KillSubscription = 0xD1B670;   // table of functions
constexpr u32 kTable_KillSubscription_ = 0xD1AF88;   // table of functions
constexpr u32 kTable_LeakSubscription = 0xD1AF44;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline Object_4* function_96BA00() { return call<Object_4*>(0x96BA00, 0); }
inline s32 function_971840(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x971840, self, {a1, a2, a3, a4, a5}); }
}
}
