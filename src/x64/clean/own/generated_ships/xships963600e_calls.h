// xships963600e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships963600e_types.h"

namespace game::xships963600e {
constexpr u32 kFunction_9560F0 = 0x9560F0;
constexpr u32 kTable_ShipClass = 0xD1ACC4;   // table of functions
constexpr u32 kTable_ShipClass_ = 0xD1ACC0;   // table of functions
constexpr u32 kTable_VehicleClass = 0xD1AD78;   // table of functions
constexpr u32 kTable_VehicleClass_ = 0xD1AD74;   // table of functions
constexpr u32 kText_MCruiser = 0xD1AD68;   // "MCruiser"
constexpr u32 kText_MDestroyer = 0xD1AD28;   // "MDestroyer"
constexpr u32 kText_MLandingShip = 0xD1ADA8;   // "MLandingShip"
inline s32& g_CE2220 = global<s32>(0xCE2220);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 PodPointerArray_Resize(Word self, Word a1) { return call<s32>(0x468050, self, {a1}); }
inline s32 ReferencePointerRange_Release(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CC760, 0x4CC760, self, edx_, {a1, a2}); }
inline s32 PointsArray_ReserveCapacity(Word self, Word a1) { return callVia<s32>(k3_0074D190, 0x74D190, self, {a1}); }
inline s32 ShipIndexedPointArray_ReserveCapacity(Word self, Word a1) { return call<s32>(0x829180, self, {a1}); }
inline s32 STL_DestroyRangeRefPtr(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x82B5A0, self, edx_, {a1, a2}); }
inline s32 function_82C830(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x82C830, self, edx_, {a1, a2}); }
inline s32 function_956150(Word self) { return call<s32>(0x956150, self); }
inline s32 VehicleClass_DestructBase(Word self) { return callVia<s32>(k3_0095F1C0, 0x95F1C0, self); }
inline s32 function_9632C0(Word self) { return callVia<s32>(k3_009632C0, 0x9632C0, self); }
inline s32 function_963320(Word self) { return callVia<s32>(k3_00963320, 0x963320, self); }
inline s32 ShipClass_ConstructBase(Word self) { return callVia<s32>(k3_00963380, 0x963380, self); }
}
}
