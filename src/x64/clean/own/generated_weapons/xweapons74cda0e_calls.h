// xweapons74cda0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons74cda0e_types.h"

namespace game::xweapons74cda0e {
constexpr u32 kTable_FiringGunRegistry = game::exe::var::rdata::rdata_D05A80;   // table of functions
namespace exe {
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, game::exe::fn::effects::newLock, 0); }
inline s32 RawStringTree_Increment(Word self) { return callVia<s32>(k3_004BE730, game::exe::fn::other::BSP_RawStringTree_Increment_004be730, self); }
inline s32 NativeStringSet_EraseSubtree(Word self, Word a1) { return callVia<s32>(k3_004CEC60, game::exe::fn::other::BSP_NativeStringSet_EraseSubtree, self, {a1}); }
inline s32 STL_NativeStringSetCI_Insert(Word self, Word a1, Word a2) { return callVia<s32>(k3_004D0640, game::exe::fn::stl::nativeStringSetCIInsert, self, {a1, a2}); }
}
}
