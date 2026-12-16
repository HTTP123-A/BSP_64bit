#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ha8bd20_types.h"

namespace game::ha8bd20 {

namespace exe {
inline float Math_TangentX87Float(float angle) { return callFloat(0x412E20, 0, {angle}); }
inline const Matrix* Matrix_Multiply4x4(Word self, Word result, Word other) { return call<const Matrix*>(0x413920, self, {result, other}); }
inline const Vec3* Vector3f_TransformAffinePoint(Word self, Word result, Word matrix) { return call<const Vec3*>(0x4142E0, self, {result, matrix}); }
inline const Matrix* Matrix_OrthoOffCenterLH(Word result, float left, float right, float bottom, float top, float nearPlane, float farPlane) {
    return call<const Matrix*>(0xB62A10, result, {left, right, bottom, top, nearPlane, farPlane});
}
inline const Vec4* Vector4f_Transform(Word self, Word result, Word matrix) { return call<const Vec4*>(0xB62D10, self, {result, matrix}); }
inline const Matrix* Matrix_BuildLookAt(Word result, Word place, Word aim, float upX, float upY, float upZ) {
    return callRegisters<const Matrix*>(0xB63F10, result, place, {aim, upX, upY, upZ});
}
inline void Transform_RefreshWorldMatrix(Word self) { call(0xB6DB70, self); }
inline float Camera_GetFovAspectProduct(Word self) { return callFloat(0xB6FC30, self); }
inline const Matrix* Camera_GetViewMatrix(Word self) { return call<const Matrix*>(0xB6FCB0, self); }
inline void Camera_SetProjectionMatrix(Word self, Word matrix) { call(0xB6FD60, self, {matrix}); }
inline void Camera_SetContextDepthScalePointer(Word self, Word scale) { callVia<u32>(k3_00B6FEC0, 0xB6FEC0, self, {scale}); }
inline void Camera_SetViewMatrix(Word self, Word matrix) { call(0xB71490, self, {matrix}); }
}  // namespace exe
}  // namespace game::ha8bd20
