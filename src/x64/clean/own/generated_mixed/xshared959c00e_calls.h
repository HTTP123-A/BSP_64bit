// xshared959c00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared959c00e_types.h"

namespace game::xshared959c00e {
constexpr u32 kTable_KillSubscription = 0xD1AF88;   // table of functions
constexpr u32 kText_MBattleship = 0xD1AE28;   // "MBattleship"
constexpr u32 kText_MLandVehicle = 0xD1AA44;   // "MLandVehicle"
constexpr u32 kText_MMothership = 0xD1AEEC;   // "MMothership"
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline Object_5* VehicleClassRegistry_GetSingleton(Word self) { return call<Object_5*>(0x437F50, self); }
inline s32 PointsArray_ReserveCapacity(Word self, Word a1) { return callVia<s32>(k3_0074D190, 0x74D190, self, {a1}); }
inline s32 UnitGameObject_ScalarDeletingDtor(Word self, Word a1) { return call<s32>(0x95A860, self, {a1}); }
inline s32 VehicleClass_DestructBase(Word self) { return callVia<s32>(k3_0095F1C0, 0x95F1C0, self); }
inline s32 function_96D9F0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x96D9F0, self, {a1, a2, a3, a4, a5}); }
}
}
