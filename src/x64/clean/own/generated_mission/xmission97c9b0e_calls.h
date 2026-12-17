// xmission97c9b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission97c9b0e_types.h"

namespace game::xmission97c9b0e {
constexpr u32 kTable_KillSubscription = game::exe::var::rdata::subscriptionVtable;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 RawStringTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004D1A50, game::exe::fn::rawStringTree::eraseRange, self, {a1, a2, a3, a4, a5}); }
inline s32 function_971840(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00971840, game::exe::fn::other::fn_971840, self, {a1, a2, a3, a4, a5}); }
}
}
