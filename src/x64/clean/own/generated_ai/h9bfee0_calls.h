#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9bfee0_types.h"

namespace game::h9bfee0 {
inline u8& g_E0E2F8 = global<u8>(0xE0E2F8);
inline u8& g_E0E2F9 = global<u8>(0xE0E2F9);
inline u8& g_E0E2FA = global<u8>(0xE0E2FA);
inline u8& g_E0E2FB = global<u8>(0xE0E2FB);
namespace exe {
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegisters<s32>(0xB63D50, self, edx_); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, 0x414C60, self); }
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(0x414DB0, self); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415510, self, edx_); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415550, self, edx_); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline float Vector2f_ReciprocalLength(Word self) { return callFloat(0x419260, self); }
inline Vec3* Vector3f_Normalize(Word self, Word edx_) { return callRegisters<Vec3*>(0x419510, self, edx_); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline float Math_AbsFloatByRef_Provisional(Word self) { return callFloatVia(k3_0042BE90, 0x42BE90, self); }
inline float Geometry_AsinClamped(Word a1) { return callFloat(0x42CF10, 0, {a1}); }
inline Object_14* Vector3f_TransformDirectionOptionalNormalize(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<Object_14*>(k3_0042D0D0, 0x42D0D0, self, edx_, {a1, a2}); }
inline Object_15* GameTuning_GetSingleton(Word self) { return call<Object_15*>(0x42E740, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 Circle2D_TangentPointsFrom(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_004F4840, 0x4F4840, self, edx_, {a1, a2, a3}); }
inline float PlaneFlightController_LeaderTurnRate(Word self) { return callFloatVia(k3_007D7DA0, 0x7D7DA0, self); }
}
}
