#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb9ae00_types.h"

namespace game::hb9ae00 {

namespace exe {
inline Matrix* Matrix_Multiply4x4(Word self, Word result, Word other) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {result, other}); }
inline Vec3* Vector3f_TransformAffinePoint(Word self, Word result, Word matrix) { return callVia<Vec3*>(k3_004142E0, game::exe::fn::ship::showImpact, self, {result, matrix}); }
inline Vec4* Vector4f_Transform(Word self, Word result, Word matrix) { return callVia<Vec4*>(k3_00B62D10, game::exe::fn::other::BSP_Vector4f_Transform, self, {result, matrix}); }
inline Matrix* Matrix4f_InvertGeneral(Word result, Word matrix) { return callRegistersVia<Matrix*>(k3_00B632D0, game::exe::fn::cameraInput::inverse, result, matrix); }
inline Matrix* Matrix_InvertOrthogonalScaledAffine(Word result, Word matrix) { return callRegistersVia<Matrix*>(k3_00B63B30, game::exe::fn::cameraInput::inverseOfPose, result, matrix); }
inline Matrix* Matrix_BuildLookAt(Word result, Word place, Word aim, float upX, float upY, float upZ) { return callRegistersVia<Matrix*>(k3_00B63F10, game::exe::fn::cameraInput::lookAt, result, place, {aim, upX, upY, upZ}); }
inline Matrix* Matrix_BuildPerspective(Word result, float fieldOfView, float aspect, float nearPlane, float farPlane) { return callVia<Matrix*>(k3_00B642F0, game::exe::fn::cameraInput::perspective, result, {fieldOfView, aspect, nearPlane, farPlane}); }
inline void Transform_RefreshWorldMatrix(Word self) { callVia<u32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline void Camera_SetFieldOfView(Word self, float angle) { callVia<u32>(k3_00B6FBB0, game::exe::fn::camera::setValue1C4, self, {angle}); }
inline Vec3* Plane_IntersectSegment(Word self, Word result, Word from, Word to) { return callVia<Vec3*>(k3_00B999F0, game::exe::fn::planes::BSP_Plane_IntersectSegment, self, {result, from, to}); }
inline bool Plane_IntersectSegmentCrossingHeight(Word self, Word from, Word to, Word result) { return callVia<bool>(k3_00B9A8A0, game::exe::fn::planes::BSP_Plane_IntersectSegmentCrossingHeight, self, {from, to, result}); }
}  // namespace exe
}  // namespace game::hb9ae00
