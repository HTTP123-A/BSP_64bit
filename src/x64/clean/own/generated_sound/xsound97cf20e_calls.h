// xsound97cf20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound97cf20e_types.h"

namespace game::xsound97cf20e {
constexpr u32 kTable_HitSubscription = game::exe::var::rdata::rdata_D1B73C;   // table of functions
constexpr u32 kTable_MusicOverSubscription = game::exe::var::rdata::rdata_D1B7B0;   // table of functions
namespace exe {
inline Object_3* RawTreeNode_Allocate18() { return callVia<Object_3*>(k3_004C26B0, game::exe::fn::other::BSP_RawTreeNode_Allocate18_004c26b0, 0); }
}
}
