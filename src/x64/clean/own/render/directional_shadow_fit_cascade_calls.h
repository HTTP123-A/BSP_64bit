#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "directional_shadow_fit_cascade_types.h"

namespace game::render_directional_shadow_fit_cascade {

namespace exe {
inline float Math_TangentX87Float(float angle) { return callFloatVia(k3_00412E20, game::exe::fn::other::BSP_Math_TangentX87Float, 0, {angle}); }
inline const Matrix* Matrix_Multiply4x4(Word self, Word result, Word other) { return callVia<const Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {result, other}); }
inline const Vec3* Vector3f_TransformAffinePoint(Word self, Word result, Word matrix) { return callVia<const Vec3*>(k3_004142E0, game::exe::fn::ship::showImpact, self, {result, matrix}); }
inline const Matrix* Matrix_OrthoOffCenterLH(Word result, float left, float right, float bottom, float top, float nearPlane, float farPlane) {
    return callVia<const Matrix*>(k3_00B62A10, game::exe::fn::matrix::orthoOffCenterLH, result, {left, right, bottom, top, nearPlane, farPlane});
}
inline const Vec4* Vector4f_Transform(Word self, Word result, Word matrix) { return callVia<const Vec4*>(k3_00B62D10, game::exe::fn::other::BSP_Vector4f_Transform, self, {result, matrix}); }
inline const Matrix* Matrix_BuildLookAt(Word result, Word place, Word aim, float upX, float upY, float upZ) {
    return callRegistersVia<const Matrix*>(k3_00B63F10, game::exe::fn::cameraInput::lookAt, result, place, {aim, upX, upY, upZ});
}
inline void Transform_RefreshWorldMatrix(Word self) { callVia<u32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline float Camera_GetFovAspectProduct(Word self) { return callFloatVia(k3_00B6FC30, game::exe::fn::scene::cameraAngle, self); }
inline const Matrix* Camera_GetViewMatrix(Word self) { return callVia<const Matrix*>(k3_00B6FCB0, game::exe::fn::cameraInput::viewOfCamera, self); }
inline void Camera_SetProjectionMatrix(Word self, Word matrix) { callVia<u32>(k3_00B6FD60, game::exe::fn::render::setProjection, self, {matrix}); }
inline void Camera_SetContextDepthScalePointer(Word self, Word scale) { callVia<u32>(k3_00B6FEC0, game::exe::fn::camera::BSP_Camera_SetContextDepthScalePointer, self, {scale}); }
inline void Camera_SetViewMatrix(Word self, Word matrix) { callVia<u32>(k3_00B71490, game::exe::fn::render::setView, self, {matrix}); }
}  // namespace exe
}  // namespace game::render_directional_shadow_fit_cascade
