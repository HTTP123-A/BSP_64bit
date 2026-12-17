#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h795ee0_types.h"

namespace game::h795ee0 {

namespace exe {
inline void Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { callRegistersVia<u32>(k3_00B63D50, game::exe::fn::math::invertAffine, self, edx_); }
inline void Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { callVia<u32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline void EntityPose_RefreshWorld(Word self) { callVia<u32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline void Camera_SetAngles(Word self, float a1, float a2, Word a3) { callVia<u32>(k3_0042AA00, game::exe::fn::camera::BSP_Camera_SetAngles, self, {a1, a2, a3}); }
inline float MovieCamera_EaseInOutQuad(float a1) { return callFloatVia(k3_0078FCF0, game::exe::fn::menu::ease, 0, {a1}); }
inline float GameCameraModifier_ResolveThetaKey(Word self, Word a1) { return callFloatVia(k3_00792500, game::exe::fn::camera::BSP_GameCameraModifier_ResolveThetaKey, self, {a1}); }
inline float GameCameraModifier_ResolveRhoKey(Word self, Word a1) { return callFloatVia(k3_00792610, game::exe::fn::camera::BSP_GameCameraModifier_ResolveRhoKey, self, {a1}); }
inline void Plane_SyncCockpitCameraGunShake(Word self, Word a1) { callVia<u32>(k3_007C7800, game::exe::fn::weapons::BSP_Plane_SyncCockpitCameraGunShake, self, {a1}); }
}
}
