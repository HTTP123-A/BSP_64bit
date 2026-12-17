// xships963600e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships963600e_types.h"

namespace game::xships963600e {
constexpr u32 kFunction_9560F0 = game::exe::fn::shared::fn_9560F0;
constexpr u32 kTable_ShipClass = game::exe::var::rdata::rdata_D1ACC4;   // table of functions
constexpr u32 kTable_ShipClass_ = game::exe::var::rdata::rdata_D1ACC0;   // table of functions
constexpr u32 kTable_VehicleClass = game::exe::var::rdata::rdata_D1AD78;   // table of functions
constexpr u32 kTable_VehicleClass_ = game::exe::var::rdata::rdata_D1AD74;   // table of functions
constexpr u32 kText_MCruiser = game::exe::var::text::MCruiser;   // "MCruiser"
constexpr u32 kText_MDestroyer = game::exe::var::text::MDestroyer;   // "MDestroyer"
constexpr u32 kText_MLandingShip = game::exe::var::text::MLandingShip;   // "MLandingShip"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 PodPointerArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00468050, game::exe::fn::other::BSP_PodPointerArray_Resize, self, {a1}); }
inline s32 ReferencePointerRange_Release(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CC760, game::exe::fn::other::BSP_ReferencePointerRange_Release, self, edx_, {a1, a2}); }
inline s32 PointsArray_ReserveCapacity(Word self, Word a1) { return callVia<s32>(k3_0074D190, game::exe::fn::other::BSP_PointsArray_ReserveCapacity, self, {a1}); }
inline s32 ShipIndexedPointArray_ReserveCapacity(Word self, Word a1) { return callVia<s32>(k3_00829180, game::exe::fn::ships::BSP_ShipIndexedPointArray_ReserveCapacity, self, {a1}); }
inline s32 STL_DestroyRangeRefPtr(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0082B5A0, game::exe::fn::other::STL_DestroyRangeRefPtr_0082B5A0, self, edx_, {a1, a2}); }
inline s32 function_82C830(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0082C830, game::exe::fn::ships::fn_82C830, self, edx_, {a1, a2}); }
inline s32 function_956150(Word self) { return callVia<s32>(k3_00956150, game::exe::fn::ships::fn_956150, self); }
inline s32 VehicleClass_DestructBase(Word self) { return callVia<s32>(k3_0095F1C0, game::exe::fn::other::BSP_VehicleClass_DestructBase, self); }
inline s32 function_9632C0(Word self) { return callVia<s32>(k3_009632C0, game::exe::fn::ships::fn_9632C0, self); }
inline s32 function_963320(Word self) { return callVia<s32>(k3_00963320, game::exe::fn::ships::fn_963320, self); }
inline s32 ShipClass_ConstructBase(Word self) { return callVia<s32>(k3_00963380, game::exe::fn::shipClass::construct, self); }
}
}
