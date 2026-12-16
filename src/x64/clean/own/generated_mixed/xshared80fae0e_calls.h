// xshared80fae0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared80fae0e_types.h"

namespace game::xshared80fae0e {
constexpr u32 kTable_UnitPoseHistoryRing = 0xD09480;   // table of functions
namespace exe {
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline Object_5* operator_new(Word a1) { return call<Object_5*>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, 0x41CC80, self); }
inline s32 PointsArray_ReserveCapacity(Word self, Word a1) { return callVia<s32>(k3_0074D190, 0x74D190, self, {a1}); }
inline s32 FloatArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_008153E0, 0x8153E0, self, {a1}); }
inline s32 NativeStringPair_Destruct(Word self) { return call<s32>(0x82AD20, self); }
inline s32 function_82CAD0(Word self) { return callVia<s32>(k3_0082CAD0, 0x82CAD0, self); }
}
}
