#pragma once
#include "hb9ae00_types.h"

namespace game::hb9ae00 {

namespace exe {
inline Matrix* Matrix_Multiply4x4(Word self, Word result, Word other) { return call<Matrix*>(0x413920, self, {result, other}); }
inline Vec3* Vector3f_TransformAffinePoint(Word self, Word result, Word matrix) { return call<Vec3*>(0x4142E0, self, {result, matrix}); }
inline Vec4* Vector4f_Transform(Word self, Word result, Word matrix) { return call<Vec4*>(0xB62D10, self, {result, matrix}); }
inline Matrix* Matrix4f_InvertGeneral(Word result, Word matrix) { return callRegisters<Matrix*>(0xB632D0, result, matrix); }
inline Matrix* Matrix_InvertOrthogonalScaledAffine(Word result, Word matrix) { return callRegisters<Matrix*>(0xB63B30, result, matrix); }
inline Matrix* Matrix_BuildLookAt(Word result, Word place, Word aim, float upX, float upY, float upZ) { return callRegisters<Matrix*>(0xB63F10, result, place, {aim, upX, upY, upZ}); }
inline Matrix* Matrix_BuildPerspective(Word result, float fieldOfView, float aspect, float nearPlane, float farPlane) { return call<Matrix*>(0xB642F0, result, {fieldOfView, aspect, nearPlane, farPlane}); }
inline void Transform_RefreshWorldMatrix(Word self) { call(0xB6DB70, self); }
inline void Camera_SetFieldOfView(Word self, float angle) { call(0xB6FBB0, self, {angle}); }
inline Vec3* Plane_IntersectSegment(Word self, Word result, Word from, Word to) { return call<Vec3*>(0xB999F0, self, {result, from, to}); }
inline bool Plane_IntersectSegmentCrossingHeight(Word self, Word from, Word to, Word result) { return call<bool>(0xB9A8A0, self, {from, to, result}); }
}  // namespace exe
}  // namespace game::hb9ae00
