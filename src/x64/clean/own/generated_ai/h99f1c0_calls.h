#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h99f1c0_types.h"

namespace game::h99f1c0 {
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(game::exe::var::theGame);
namespace exe {
inline s32 PilotAvoidBands_Insert(Word self, Word a1, Word a2) { return call<s32>(game::exe::fn::planes::BSP_PilotAvoidBands_Insert, self, {a1, a2}); }
inline s32 PilotBot_ShapeTerrainBand(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(game::exe::fn::planes::BSP_PilotBot_ShapeTerrainBand, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(game::exe::fn::entity::refreshWorld, self); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline s32 Vector3f_Normalize(Word self, Word edx_) { return callRegisters<s32>(game::exe::fn::other::BSP_Vector3f_Normalize, self, edx_); }
inline float AvoidZoneLayer_SampleBilinear(Word self, Word a1, Word a2) { return callFloat(game::exe::fn::planes::groundForPilots, self, {a1, a2}); }
inline Object_9* GameTuning_GetSingleton(Word self) { return call<Object_9*>(game::exe::fn::settings::tuning, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(game::exe::fn::math::addWrappedAngle, 0, {a1, a2}); }
inline Vec3* Math_HeadingToDirectionXZ(Word self, Word a1) { return call<Vec3*>(game::exe::fn::other::BSP_Math_HeadingToDirectionXZ, self, {a1}); }
inline float PlaneClass_MinControlSpeed(Word self) { return callFloatVia(k3_007C4810, game::exe::fn::planes::BSP_PlaneClass_MinControlSpeed, self); }
inline float PlaneClass_StallRangeSpeed(Word self) { return callFloatVia(k3_007C4830, game::exe::fn::planes::BSP_PlaneClass_StallRangeSpeed, self); }
inline float PlaneFlight_ForwardSpeed(Word self) { return callFloatVia(k3_007D99C0, game::exe::fn::planes::forwardSpeed, self); }
inline bool World_GroundHeightAt(Word self, Word a1, Word a2) { return call<bool>(game::exe::fn::planes::groundHeight, self, {a1, a2}); }
inline bool World_SegmentBlockedByGround(Word self, Word a1, Word a2) { return callVia<bool>(k3_00903BC0, game::exe::fn::planes::groundBetween, self, {a1, a2}); }
}
}
