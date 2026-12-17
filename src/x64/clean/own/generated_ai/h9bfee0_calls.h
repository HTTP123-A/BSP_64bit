#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9bfee0_types.h"

namespace game::h9bfee0 {
inline u8& g_E0E2F8 = global<u8>(game::exe::var::data::data_E0E2F8);
inline u8& g_E0E2F9 = global<u8>(game::exe::var::data::data_E0E2F9);
inline u8& g_E0E2FA = global<u8>(game::exe::var::data::data_E0E2FA);
inline u8& g_E0E2FB = global<u8>(game::exe::var::data::data_E0E2FB);
namespace exe {
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B63D50, game::exe::fn::math::invertAffine, self, edx_); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, self); }
inline s32 EntityPose_RefreshWorld(Word self) { return callVia<s32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415510, game::exe::fn::other::BSP_Math_MinFloatByRef, self, edx_); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415550, game::exe::fn::other::BSP_Math_MaxFloatByRef, self, edx_); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline float Vector2f_ReciprocalLength(Word self) { return callFloatVia(k3_00419260, game::exe::fn::other::BSP_Vector2f_ReciprocalLength, self); }
inline Vec3* Vector3f_Normalize(Word self, Word edx_) { return callRegistersVia<Vec3*>(k3_00419510, game::exe::fn::other::BSP_Vector3f_Normalize, self, edx_); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline float Math_AbsFloatByRef_Provisional(Word self) { return callFloatVia(k3_0042BE90, game::exe::fn::other::BSP_Math_AbsFloatByRef_Provisional, self); }
inline float Geometry_AsinClamped(Word a1) { return callFloatVia(k3_0042CF10, game::exe::fn::other::BSP_Geometry_AsinClamped, 0, {a1}); }
inline Object_14* Vector3f_TransformDirectionOptionalNormalize(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<Object_14*>(k3_0042D0D0, game::exe::fn::entity::intoWorld, self, edx_, {a1, a2}); }
inline Object_15* GameTuning_GetSingleton(Word self) { return callVia<Object_15*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline s32 Circle2D_TangentPointsFrom(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_004F4840, game::exe::fn::other::BSP_Circle2D_TangentPointsFrom, self, edx_, {a1, a2, a3}); }
inline float PlaneFlightController_LeaderTurnRate(Word self) { return callFloatVia(k3_007D7DA0, game::exe::fn::render::BSP_PlaneFlightController_LeaderTurnRate, self); }
}
}
