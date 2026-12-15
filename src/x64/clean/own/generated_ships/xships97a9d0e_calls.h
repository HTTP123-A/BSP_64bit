// xships97a9d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xships97a9d0e_types.h"

namespace game::xships97a9d0e {
constexpr u32 kTable_KillSubscription = 0xD1B670;   // table of functions
constexpr u32 kTable_KillSubscription_ = 0xD1AF88;   // table of functions
constexpr u32 kTable_KillSubscription__ = 0xD1B674;   // table of functions
constexpr u32 kTable_LeakSubscription = 0xD1B6CC;   // table of functions
constexpr u32 kTable_LeakSubscription_ = 0xD1AF44;   // table of functions
constexpr u32 kTable_RepairSubscription = 0xD1B6EC;   // table of functions
constexpr u32 kTable_ShipLandedSubscription = 0xD1B72C;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline Object_4* function_96BA00() { return call<Object_4*>(0x96BA00, 0); }
inline Object_7* function_96BA50() { return call<Object_7*>(0x96BA50, 0); }
inline s32 function_971840(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x971840, self, {a1, a2, a3, a4, a5}); }
inline s32 function_971910(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x971910, self, {a1, a2, a3, a4, a5}); }
}
}
