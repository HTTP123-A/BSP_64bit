// xshared80fae0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared80fae0e_types.h"

namespace game::xshared80fae0e {
constexpr u32 kTable_UnitPoseHistoryRing = game::exe::var::rdata::rdata_D09480;   // table of functions
namespace exe {
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline Object_5* operator_new(Word a1) { return call<Object_5*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, game::exe::fn::effects::endLock, self); }
inline s32 PointsArray_ReserveCapacity(Word self, Word a1) { return callVia<s32>(k3_0074D190, game::exe::fn::other::BSP_PointsArray_ReserveCapacity, self, {a1}); }
inline s32 FloatArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_008153E0, game::exe::fn::other::BSP_FloatArray_Reserve, self, {a1}); }
inline s32 NativeStringPair_Destruct(Word self) { return callVia<s32>(k3_0082AD20, game::exe::fn::other::BSP_NativeStringPair_Destruct, self); }
inline s32 function_82CAD0(Word self) { return callVia<s32>(k3_0082CAD0, game::exe::fn::shared::fn_82CAD0, self); }
}
}
