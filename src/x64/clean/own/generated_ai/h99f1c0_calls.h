#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h99f1c0_types.h"

namespace game::h99f1c0 {
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(0xE188A8);
namespace exe {
inline s32 PilotAvoidBands_Insert(Word self, Word a1, Word a2) { return call<s32>(0x99B790, self, {a1, a2}); }
inline s32 PilotBot_ShapeTerrainBand(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0x99CAB0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(0x414DB0, self); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline s32 Vector3f_Normalize(Word self, Word edx_) { return callRegisters<s32>(0x419510, self, edx_); }
inline float AvoidZoneLayer_SampleBilinear(Word self, Word a1, Word a2) { return callFloat(0x41BC20, self, {a1, a2}); }
inline Object_9* GameTuning_GetSingleton(Word self) { return call<Object_9*>(0x42E740, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline Vec3* Math_HeadingToDirectionXZ(Word self, Word a1) { return call<Vec3*>(0x7BA2E0, self, {a1}); }
inline float PlaneClass_MinControlSpeed(Word self) { return callFloatVia(k3_007C4810, 0x7C4810, self); }
inline float PlaneClass_StallRangeSpeed(Word self) { return callFloatVia(k3_007C4830, 0x7C4830, self); }
inline float PlaneFlight_ForwardSpeed(Word self) { return callFloatVia(k3_007D99C0, 0x7D99C0, self); }
inline bool World_GroundHeightAt(Word self, Word a1, Word a2) { return call<bool>(0x903860, self, {a1, a2}); }
inline bool World_SegmentBlockedByGround(Word self, Word a1, Word a2) { return callVia<bool>(k3_00903BC0, 0x903BC0, self, {a1, a2}); }
}
}
