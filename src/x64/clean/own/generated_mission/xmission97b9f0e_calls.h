// xmission97b9f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission97b9f0e_types.h"

namespace game::xmission97b9f0e {
constexpr u32 kTable_CommandEventSubscription = game::exe::var::rdata::rdata_D1B770;   // table of functions
constexpr u32 kTable_HitSubscription = game::exe::var::rdata::rdata_D1B73C;   // table of functions
constexpr u32 kTable_KillSubscription = game::exe::var::rdata::rdata_D1B670;   // table of functions
namespace exe {
inline s32 STL_Tree_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004990B0, game::exe::fn::other::STL_Tree_CopyConstruct_004990B0, self, {a1}); }
inline Object_11* RawTreeNode_Allocate18() { return callVia<Object_11*>(k3_004C26B0, game::exe::fn::other::BSP_RawTreeNode_Allocate18_004c26b0, 0); }
inline Object_9* function_96BA00() { return callVia<Object_9*>(k3_0096BA00, game::exe::fn::other::fn_96BA00, 0); }
inline s32 function_978EF0(Word self, Word a1) { return callVia<s32>(k3_00978EF0, game::exe::fn::other::fn_978EF0, self, {a1}); }
}
}
