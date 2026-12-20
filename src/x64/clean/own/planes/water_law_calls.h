#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "water_law_types.h"

namespace game::planes_water {
inline Ref<Game>& g_E188A8 = owners::game<Ref<Game>>();
inline float& g_liftHeight = global<float>(game::exe::var::data::data_F873E0);           // above the water, as part of the plane's height
inline float& g_mostLift = global<float>(game::exe::var::data::data_F873E4);
inline float& g_depthPower = global<float>(game::exe::var::data::data_F873E8);
inline float& g_tiltPower = global<float>(game::exe::var::data::data_F873EC);
namespace exe {
inline s32 EntityPose_RefreshWorld(Word self) { return callVia<s32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline Vec3* Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<Vec3*>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline Vec3* Vector3f_TransformDirectionOptionalNormalize(Word result, Word direction, Word a1, Word a2) { return callWith<Vec3*>(game::exe::fn::entity::intoWorld, {{&Cpu::ecx, result}, {&Cpu::edx, direction}}, {a1, a2}); }
inline float GameWorld_SampleWaterHeight(Word self, float x, float z) { return callFloatVia(k3_0078CF20, game::exe::fn::sea::waveHeight, self, {x, z}); }
inline const Vec3* water_surface_normal(Word self, Word result, float x, float z) { return callVia<const Vec3*>(k3_0078D3D0, game::exe::fn::render::water_surface_normal_0078d3d0, self, {result, x, z}); }
inline float Vector2f_ReciprocalLength(Word self) { return callFloatVia(k3_00419260, game::exe::fn::other::BSP_Vector2f_ReciprocalLength, self); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, self); }
inline float Vector3f_Length(Word self) { return callFloatVia(k3_00419440, game::exe::fn::other::BSP_Vector3f_Length, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline s32 PlaneFlight_CoreLaw(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007DB680, game::exe::fn::planes::coreLaw, self, {a1, a2, a3, a4}); }
inline s32 PlaneFlightController_ApplyForceAtPoint(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_007DAFD0, game::exe::fn::planes::pushAt, self, {a1, a2, a3, a4, a5}); }
}
}
