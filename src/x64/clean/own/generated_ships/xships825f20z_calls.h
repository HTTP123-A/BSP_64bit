// xships825f20z_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships825f20z_types.h"

namespace game::xships825f20z {
inline u8& g_E0C978 = global<u8>(0xE0C978);
inline Ref<Object_14>& g_E188A8 = global<Ref<Object_14>>(0xE188A8);
inline Ref<GameplayModifiers>& g_F88C30 = global<Ref<GameplayModifiers>>(0xF88C30);
namespace exe {
inline Object_7* function_C31DC0(Word self) { return callVia<Object_7*>(k3_00C31DC0, 0xC31DC0, self); }
inline s32 function_C47F60(Word self, Word edi_, Word a1) { return callWith<s32>(0xC47F60, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_11* GameSettings_GetSingleton(Word self) { return call<Object_11*>(0x424C40, self); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return call<s32>(0x42ED50, self); }
inline s32 UnitGroup_SwapSlotsByDistance(Word self) { return call<s32>(0x70DB60, self); }
inline bool UnitInstance_IsOccupantOwner(Word self) { return callVia<bool>(k3_00778890, 0x778890, self); }
inline s32 UnitInstance_ExpireAtScheduledTime(Word self) { return callVia<s32>(k3_0077A650, 0x77A650, self); }
inline float GameWorld_SampleWaterHeight(Word self, Word a1, Word a2) { return callFloat(0x78CF20, self, {a1, a2}); }
inline float UnitInstance_GetReferenceSpeed(Word self) { return callFloatVia(k3_0080FC30, 0x80FC30, self); }
inline s32 UnitWake_AppendSample(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x810190, self, {a1, a2, a3}); }
inline float UnitInstance_ComputeYawRateFromRudder(Word self, Word a1) { return callFloat(0x811890, self, {a1}); }
inline s32 UnitAiOrderSlot_Copy(Word self, Word a1) { return callVia<s32>(k3_00811D10, 0x811D10, self, {a1}); }
inline s32 UnitOrderRing_Tick(Word self, Word a1) { return callVia<s32>(k3_00813020, 0x813020, self, {a1}); }
inline s32 UnitInstance_RouteShipyardLaunch(Word self) { return callVia<s32>(k3_00813830, 0x813830, self); }
inline s32 ShipUnit_TickRepairZone(Word self, Word a1) { return callVia<s32>(k3_00825450, 0x825450, self, {a1}); }
inline float GameplayModifiers_ProductForUnit(Word self, Word a1, Word a2) { return callFloatVia(k3_008E6430, 0x8E6430, self, {a1, a2}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, 0x926D90, self, {a1}); }
inline s32 UnitController_ClearHullShapeFields(Word self) { return callVia<s32>(k3_0092BD30, 0x92BD30, self); }
inline s32 UnitController_UpdateStub(Word a1) { return call<s32>(0x92BE80, 0, {a1}); }
inline s32 UnitController_ApproachAxialSpeed(Word self, Word a1, Word a2) { return call<s32>(0x92D300, self, {a1, a2}); }
inline s32 UnitController_ApplyNetworkCorrection(Word self, Word a1) { return callVia<s32>(k3_0092E5B0, 0x92E5B0, self, {a1}); }
inline s32 UnitController_ApplySteering(Word self, Word a1, Word a2) { return call<s32>(0x92E8C0, self, {a1, a2}); }
inline s32 ShipSystems_SinkSprayEffect(Word self) { return callVia<s32>(k3_00933BB0, 0x933BB0, self); }
inline s32 ShipSystems_SinkGridEffects(Word self) { return call<s32>(0x933DA0, self); }
inline s32 UnitGameObject_TickAdvance(Word self, Word a1) { return callVia<s32>(k3_00953CC0, 0x953CC0, self, {a1}); }
}
}
