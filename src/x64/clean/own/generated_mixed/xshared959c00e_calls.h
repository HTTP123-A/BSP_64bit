// xshared959c00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared959c00e_types.h"

namespace game::xshared959c00e {
constexpr u32 kTable_KillSubscription = game::exe::var::rdata::subscriptionVtable;   // table of functions
constexpr u32 kText_MBattleship = game::exe::var::text::MBattleship;   // "MBattleship"
constexpr u32 kText_MLandVehicle = game::exe::var::text::MLandVehicle;   // "MLandVehicle"
constexpr u32 kText_MMothership = game::exe::var::text::MMothership;   // "MMothership"
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline Object_5* VehicleClassRegistry_GetSingleton(Word self) { return callVia<Object_5*>(k3_00437F50, game::exe::fn::mission::unitClasses, self); }
inline s32 PointsArray_ReserveCapacity(Word self, Word a1) { return callVia<s32>(k3_0074D190, game::exe::fn::other::BSP_PointsArray_ReserveCapacity, self, {a1}); }
inline s32 UnitGameObject_ScalarDeletingDtor(Word self, Word a1) { return callVia<s32>(k3_0095A860, game::exe::fn::other::BSP_UnitGameObject_ScalarDeletingDtor, self, {a1}); }
inline s32 VehicleClass_DestructBase(Word self) { return callVia<s32>(k3_0095F1C0, game::exe::fn::other::BSP_VehicleClass_DestructBase, self); }
inline s32 function_96D9F0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0096D9F0, game::exe::fn::shared::fn_96D9F0, self, {a1, a2, a3, a4, a5}); }
}
}
