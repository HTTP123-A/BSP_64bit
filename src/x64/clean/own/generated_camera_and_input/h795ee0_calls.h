#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h795ee0_types.h"

namespace game::h795ee0 {

namespace exe {
inline void Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { callRegisters(0xB63D50, self, edx_); }
inline void Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { call(0x4142E0, self, {a1, a2}); }
inline void EntityPose_RefreshWorld(Word self) { call(0x414DB0, self); }
inline void Camera_SetAngles(Word self, float a1, float a2, Word a3) { callVia<u32>(k3_0042AA00, 0x42AA00, self, {a1, a2, a3}); }
inline float MovieCamera_EaseInOutQuad(float a1) { return callFloat(0x78FCF0, 0, {a1}); }
inline float GameCameraModifier_ResolveThetaKey(Word self, Word a1) { return callFloatVia(k3_00792500, 0x792500, self, {a1}); }
inline float GameCameraModifier_ResolveRhoKey(Word self, Word a1) { return callFloatVia(k3_00792610, 0x792610, self, {a1}); }
inline void Plane_SyncCockpitCameraGunShake(Word self, Word a1) { callVia<u32>(k3_007C7800, 0x7C7800, self, {a1}); }
}
}
