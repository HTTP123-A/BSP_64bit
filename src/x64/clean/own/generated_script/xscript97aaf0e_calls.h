// xscript97aaf0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript97aaf0e_types.h"

namespace game::xscript97aaf0e {
constexpr u32 kTable_FireSubscription = game::exe::var::rdata::rdata_D1B6DC;   // table of functions
constexpr u32 kTable_KillSubscription = game::exe::var::rdata::rdata_D1B670;   // table of functions
constexpr u32 kTable_KillSubscription_ = game::exe::var::rdata::subscriptionVtable;   // table of functions
constexpr u32 kTable_LeakSubscription = game::exe::var::rdata::rdata_D1AF44;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline Object_4* function_96BA00() { return callVia<Object_4*>(k3_0096BA00, game::exe::fn::other::fn_96BA00, 0); }
inline s32 function_971840(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00971840, game::exe::fn::other::fn_971840, self, {a1, a2, a3, a4, a5}); }
}
}
