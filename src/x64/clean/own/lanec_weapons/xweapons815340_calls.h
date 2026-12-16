// xweapons815340_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons815340_types.h"

namespace game::xweapons815340 {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kText_aaEnabled = 0xD09E00;   // "aaEnabled"
constexpr u32 kText_artilleryEnabled = 0xD09E0C;   // "artilleryEnabled"
constexpr u32 kText_depthChargeEnabled = 0xD09DDC;   // "depthChargeEnabled"
constexpr u32 kText_fireTargetID = 0xD09DCC;   // "fireTargetID"
constexpr u32 kText_fireTargetIsPrimary = 0xD09DB8;   // "fireTargetIsPrimary"
constexpr u32 kText_gameUnit = 0xD09E20;   // "_gameUnit"
constexpr u32 kText_kotel = 0xD0949C;   // "kotel"
constexpr u32 kText_rope = 0xD09494;   // "rope"
constexpr u32 kText_torpedoEnabled = 0xD09DF0;   // "torpedoEnabled"
namespace exe {
inline Object_6* Node_GetNameHeader(Word self) { return call<Object_6*>(0xB6D800, self); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline Vec3* Node_CopyLocalPosition(Word self, Word a1) { return call<Vec3*>(0xB6E0A0, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return call<s32>(0xBF9440, 0, {a1, a2}); }
inline s32 AvoidZoneManager_GroupForLayerOrBelow(Word self, Word a1) { return callVia<s32>(k3_004120D0, 0x4120D0, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline AvoidZoneManager* AvoidZoneManager_GetSingleton(Word self) { return call<AvoidZoneManager*>(0x4218E0, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 STL_StringScalarTree_EraseRange_N1C(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x444B10, self, {a1, a2, a3, a4, a5}); }
inline s32 function_48D080(Word self, Word a1) { return call<s32>(0x48D080, self, {a1}); }
inline s32 function_492A00(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x492A00, self, {a1, a2, a3, a4, a5}); }
inline s32 function_499680(Word self, Word a1) { return call<s32>(0x499680, self, {a1}); }
inline s32 Math_WrapAngleInPlace_Provisional(Word self) { return call<s32>(0x605070, self); }
inline s32 function_71BDD0(Word a1) { return call<s32>(0x71BDD0, 0, {a1}); }
inline float Vector3_CompassHeading(Word self) { return callFloatVia(k3_007B4E90, 0x7B4E90, self); }
inline s32 Recon_FilterUndetectedUnit(Word self, Word edx_) { return callRegisters<s32>(0x803D40, self, edx_); }
inline s32 SceneNode_ToggleKotelRopeNodes(Word self, Word a1, Word a2) { return call<s32>(0x815D20, self, {a1, a2}); }
inline s32 UnitVehicleBase_ScalarDeletingDtor(Word self, Word edi_, Word a1) { return callWith<s32>(0x822700, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1}); }
inline s32 ShipIndexedPointArray_ReserveCapacity(Word self, Word a1) { return call<s32>(0x829180, self, {a1}); }
inline s32 TrafficRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_0082DF00, 0x82DF00, self, {a1}); }
inline s32 STL_CopyBackwardIdleRecords(Word a1, Word a2, Word a3) { return call<s32>(0x82E060, 0, {a1, a2, a3}); }
inline s32 STL_CopyBackwardTrafficRecords(Word a1, Word a2, Word a3) { return call<s32>(0x82E810, 0, {a1, a2, a3}); }
inline s32 ShipWeaponDirector_Destruct(Word self) { return callVia<s32>(k3_00835F10, 0x835F10, self); }
inline Object_21* VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<Object_21*>(0x964790, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
