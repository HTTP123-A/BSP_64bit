// xships825f20z_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships825f20z_types.h"

namespace game::xships825f20z {
inline u8& g_E0C978 = global<u8>(game::exe::var::modifiersOn);
inline Ref<Object_14>& g_E188A8 = global<Ref<Object_14>>(game::exe::var::theGame);
inline Ref<GameplayModifiers>& g_F88C30 = global<Ref<GameplayModifiers>>(game::exe::var::modifiers);
namespace exe {
inline Object_7* function_C31DC0(Word self) { return callVia<Object_7*>(k3_00C31DC0, game::exe::fn::hullBody::firstShape, self); }
inline s32 function_C47F60(Word self, Word edi_, Word a1) { return callWith<s32>(game::exe::fn::hullBody::removeGroups, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_11* GameSettings_GetSingleton(Word self) { return callVia<Object_11*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return callVia<s32>(k3_0042ED50, game::exe::fn::entity::forgetWorld, self); }
inline s32 UnitGroup_SwapSlotsByDistance(Word self) { return callVia<s32>(k3_0070DB60, game::exe::fn::formation::step, self); }
inline bool UnitInstance_IsOccupantOwner(Word self) { return callVia<bool>(k3_00778890, game::exe::fn::entity::isOccupantOwner, self); }
inline s32 UnitInstance_ExpireAtScheduledTime(Word self) { return callVia<s32>(k3_0077A650, game::exe::fn::unitInstance::expireAtScheduledTime, self); }
inline float GameWorld_SampleWaterHeight(Word self, Word a1, Word a2) { return callFloatVia(k3_0078CF20, game::exe::fn::sea::waveHeight, self, {a1, a2}); }
inline float UnitInstance_GetReferenceSpeed(Word self) { return callFloatVia(k3_0080FC30, game::exe::fn::hullBody::referenceSpeed, self); }
inline s32 UnitWake_AppendSample(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00810190, game::exe::fn::unitWake::appendSample, self, {a1, a2, a3}); }
inline float UnitInstance_ComputeYawRateFromRudder(Word self, Word a1) { return callFloatVia(k3_00811890, game::exe::fn::ship::yawRateNow, self, {a1}); }
inline s32 UnitAiOrderSlot_Copy(Word self, Word a1) { return callVia<s32>(k3_00811D10, game::exe::fn::unitAiOrderSlot::copy, self, {a1}); }
inline s32 UnitOrderRing_Tick(Word self, Word a1) { return callVia<s32>(k3_00813020, game::exe::fn::helm::step, self, {a1}); }
inline s32 UnitInstance_RouteShipyardLaunch(Word self) { return callVia<s32>(k3_00813830, game::exe::fn::unitInstance::routeShipyardLaunch, self); }
inline s32 ShipUnit_TickRepairZone(Word self, Word a1) { return callVia<s32>(k3_00825450, game::exe::fn::ship::stepDock, self, {a1}); }
inline float GameplayModifiers_ProductForUnit(Word self, Word a1, Word a2) { return callFloatVia(k3_008E6430, game::exe::fn::sea::modifierProduct, self, {a1, a2}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
inline s32 UnitController_ClearHullShapeFields(Word self) { return callVia<s32>(k3_0092BD30, game::exe::fn::hullBody::clearHullShape, self); }
inline s32 UnitController_UpdateStub(Word a1) { return callVia<s32>(k3_0092BE80, game::exe::fn::other::BSP_UnitController_UpdateStub, 0, {a1}); }
inline s32 UnitController_ApproachAxialSpeed(Word self, Word a1, Word a2) { return callVia<s32>(k3_0092D300, game::exe::fn::ship::drive, self, {a1, a2}); }
inline s32 UnitController_ApplyNetworkCorrection(Word self, Word a1) { return callVia<s32>(k3_0092E5B0, game::exe::fn::network::BSP_UnitController_ApplyNetworkCorrection, self, {a1}); }
inline s32 UnitController_ApplySteering(Word self, Word a1, Word a2) { return callVia<s32>(k3_0092E8C0, game::exe::fn::unitController::applySteering, self, {a1, a2}); }
inline s32 ShipSystems_SinkSprayEffect(Word self) { return callVia<s32>(k3_00933BB0, game::exe::fn::shipSystems::sinkSprayEffect, self); }
inline s32 ShipSystems_SinkGridEffects(Word self) { return callVia<s32>(k3_00933DA0, game::exe::fn::shipSystems::sinkGridEffects, self); }
inline s32 UnitGameObject_TickAdvance(Word self, Word a1) { return callVia<s32>(k3_00953CC0, game::exe::fn::ship::stepShip, self, {a1}); }
}
}
