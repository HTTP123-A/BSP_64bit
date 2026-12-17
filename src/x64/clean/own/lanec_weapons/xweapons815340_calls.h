// xweapons815340_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons815340_types.h"

namespace game::xweapons815340 {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kText_aaEnabled = game::exe::var::text::aaEnabled;   // "aaEnabled"
constexpr u32 kText_artilleryEnabled = game::exe::var::text::artilleryEnabled;   // "artilleryEnabled"
constexpr u32 kText_depthChargeEnabled = game::exe::var::text::depthChargeEnabled;   // "depthChargeEnabled"
constexpr u32 kText_fireTargetID = game::exe::var::text::fireTargetID;   // "fireTargetID"
constexpr u32 kText_fireTargetIsPrimary = game::exe::var::text::fireTargetIsPrimary;   // "fireTargetIsPrimary"
constexpr u32 kText_gameUnit = game::exe::var::text::gameUnit_D09E20;   // "_gameUnit"
constexpr u32 kText_kotel = game::exe::var::text::kotel;   // "kotel"
constexpr u32 kText_rope = game::exe::var::text::rope;   // "rope"
constexpr u32 kText_torpedoEnabled = game::exe::var::text::torpedoEnabled;   // "torpedoEnabled"
namespace exe {
inline Object_6* Node_GetNameHeader(Word self) { return callVia<Object_6*>(k3_00B6D800, game::exe::fn::node::nameOf, self); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline Vec3* Node_CopyLocalPosition(Word self, Word a1) { return callVia<Vec3*>(k3_00B6E0A0, game::exe::fn::planes::placeOfPart, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return callVia<s32>(k3_00BF9440, game::exe::fn::other::strstr, 0, {a1, a2}); }
inline s32 AvoidZoneManager_GroupForLayerOrBelow(Word self, Word a1) { return callVia<s32>(k3_004120D0, game::exe::fn::zones::ofKind, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline AvoidZoneManager* AvoidZoneManager_GetSingleton(Word self) { return callVia<AvoidZoneManager*>(k3_004218E0, game::exe::fn::zones::all, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline s32 STL_StringScalarTree_EraseRange_N1C(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00444B10, game::exe::fn::stl::stringScalarTreeEraseRangeN1C, self, {a1, a2, a3, a4, a5}); }
inline s32 function_48D080(Word self, Word a1) { return callVia<s32>(k3_0048D080, game::exe::fn::other::fn_48D080, self, {a1}); }
inline s32 function_492A00(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00492A00, game::exe::fn::other::fn_492A00, self, {a1, a2, a3, a4, a5}); }
inline s32 function_499680(Word self, Word a1) { return callVia<s32>(k3_00499680, game::exe::fn::other::fn_499680, self, {a1}); }
inline s32 Math_WrapAngleInPlace_Provisional(Word self) { return callVia<s32>(k3_00605070, game::exe::fn::other::BSP_Math_WrapAngleInPlace_Provisional, self); }
inline s32 function_71BDD0(Word a1) { return callVia<s32>(k3_0071BDD0, game::exe::fn::save::fn_71BDD0, 0, {a1}); }
inline float Vector3_CompassHeading(Word self) { return callFloatVia(k3_007B4E90, game::exe::fn::other::BSP_Vector3_CompassHeading, self); }
inline s32 Recon_FilterUndetectedUnit(Word self, Word edx_) { return callRegistersVia<s32>(k3_00803D40, game::exe::fn::other::BSP_Recon_FilterUndetectedUnit, self, edx_); }
inline s32 SceneNode_ToggleKotelRopeNodes(Word self, Word a1, Word a2) { return callVia<s32>(k3_00815D20, game::exe::fn::other::BSP_SceneNode_ToggleKotelRopeNodes, self, {a1, a2}); }
inline s32 UnitVehicleBase_ScalarDeletingDtor(Word self, Word edi_, Word a1) { return callWith<s32>(game::exe::fn::other::BSP_UnitVehicleBase_ScalarDeletingDtor, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1}); }
inline s32 ShipIndexedPointArray_ReserveCapacity(Word self, Word a1) { return callVia<s32>(k3_00829180, game::exe::fn::ships::BSP_ShipIndexedPointArray_ReserveCapacity, self, {a1}); }
inline s32 TrafficRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_0082DF00, game::exe::fn::other::BSP_TrafficRecord_Assign, self, {a1}); }
inline s32 STL_CopyBackwardIdleRecords(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082E060, game::exe::fn::other::STL_CopyBackwardIdleRecords_0082E060, 0, {a1, a2, a3}); }
inline s32 STL_CopyBackwardTrafficRecords(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082E810, game::exe::fn::other::STL_CopyBackwardTrafficRecords_0082E810, 0, {a1, a2, a3}); }
inline s32 ShipWeaponDirector_Destruct(Word self) { return callVia<s32>(k3_00835F10, game::exe::fn::weapons::BSP_ShipWeaponDirector_Destruct, self); }
inline Object_21* VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<Object_21*>(game::exe::fn::unitClass::byNumber, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
