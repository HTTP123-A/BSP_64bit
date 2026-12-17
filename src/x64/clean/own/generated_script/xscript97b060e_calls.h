// xscript97b060e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript97b060e_types.h"

namespace game::xscript97b060e {
constexpr u32 kTable_FailureSubscription = game::exe::var::rdata::rdata_D1B750;   // table of functions
constexpr u32 kTable_HitSubscription = game::exe::var::rdata::rdata_D1B740;   // table of functions
constexpr u32 kTable_HitSubscription_ = game::exe::var::rdata::rdata_D1B73C;   // table of functions
constexpr u32 kTable_KillSubscription = game::exe::var::rdata::rdata_D1B670;   // table of functions
constexpr u32 kTable_KillSubscription_ = game::exe::var::rdata::rdata_D1B674;   // table of functions
constexpr u32 kTable_KillSubscription__ = game::exe::var::rdata::subscriptionVtable;   // table of functions
constexpr u32 kTable_LeakSubscription = game::exe::var::rdata::rdata_D1AF44;   // table of functions
constexpr u32 kTable_StockSubscription = game::exe::var::rdata::rdata_D1B71C;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline Object_14* RawTreeNode_Allocate18() { return callVia<Object_14*>(k3_004C26B0, game::exe::fn::other::BSP_RawTreeNode_Allocate18_004c26b0, 0); }
inline s32 RawStringTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004D1A50, game::exe::fn::rawStringTree::eraseRange, self, {a1, a2, a3, a4, a5}); }
inline Object_5* function_96BA00() { return callVia<Object_5*>(k3_0096BA00, game::exe::fn::other::fn_96BA00, 0); }
inline Object_6* function_96BA50() { return callVia<Object_6*>(k3_0096BA50, game::exe::fn::other::fn_96BA50, 0); }
inline s32 function_971840(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00971840, game::exe::fn::other::fn_971840, self, {a1, a2, a3, a4, a5}); }
inline s32 function_971910(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00971910, game::exe::fn::other::fn_971910, self, {a1, a2, a3, a4, a5}); }
inline s32 function_9719E0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_009719E0, game::exe::fn::other::fn_9719E0, self, {a1, a2, a3, a4, a5}); }
}
}
