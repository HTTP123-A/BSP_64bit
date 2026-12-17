// xshared9ce2c0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared9ce2c0f_types.h"

namespace game::xshared9ce2c0f {
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(game::exe::var::theGame);
namespace exe {
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B63D50, game::exe::fn::math::invertAffine, self, edx_); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline Object_15* GameTuning_GetSingleton(Word self) { return callVia<Object_15*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline Object_13* AirOpsBlock_TrafficRunwayEndPoint(Word self, Word a1) { return callVia<Object_13*>(k3_006BC890, game::exe::fn::other::BSP_AirOpsBlock_TrafficRunwayEndPoint, self, {a1}); }
inline Vec3* AirOpsHolder_TakeoffLocalPoint(Word self, Word a1, Word a2) { return callVia<Vec3*>(k3_006BEFF0, game::exe::fn::airOpsHolder::takeoffLocalPoint, self, {a1, a2}); }
inline s32 PilotPlan_SetDirectThrottle(Word self, Word a1) { return callVia<s32>(k3_007B4ED0, game::exe::fn::planes::BSP_PilotPlan_SetDirectThrottle, self, {a1}); }
inline bool Plane_ActuatorCAtOne(Word self) { return callVia<bool>(k3_007B8D10, game::exe::fn::models::BSP_Plane_ActuatorCAtOne, self); }
inline s32 Plane_ActuatorCExtend(Word self) { return callVia<s32>(k3_007B8DC0, game::exe::fn::models::BSP_Plane_ActuatorCExtend, self); }
inline s32 function_7B9000(Word self) { return callVia<s32>(k3_007B9000, game::exe::fn::AI::fn_7B9000, self); }
inline s32 function_7B9010(Word self) { return callVia<s32>(k3_007B9010, game::exe::fn::shared::fn_7B9010, self); }
inline bool Unit_CanDropOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B9140, game::exe::fn::planes::canDrop, self, {a1}); }
inline s32 Plane_FlightStateFiveToFour(Word self) { return callVia<s32>(k3_007C1680, game::exe::fn::render::BSP_Plane_FlightStateFiveToFour, self); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, game::exe::fn::planes::levelSpeed, self); }
inline float PlaneClass_MinControlSpeed(Word self) { return callFloatVia(k3_007C4810, game::exe::fn::planes::BSP_PlaneClass_MinControlSpeed, self); }
inline float PlaneClass_StallRangeSpeed(Word self) { return callFloatVia(k3_007C4830, game::exe::fn::planes::BSP_PlaneClass_StallRangeSpeed, self); }
inline s32 Unit_ClampPointToHullBox(Word self, Word a1, Word a2) { return callVia<s32>(k3_00816410, game::exe::fn::ships::BSP_Unit_ClampPointToHullBox, self, {a1, a2}); }
inline float UnitController_GetBodyAxisSpeed(Word self) { return callFloatVia(k3_0092D730, game::exe::fn::body::axisSpeed, self); }
}
}
