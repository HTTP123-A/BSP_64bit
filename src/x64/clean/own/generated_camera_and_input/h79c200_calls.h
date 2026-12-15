#pragma once
#include "h79c200_types.h"

namespace game::h79c200 {
inline float& g_F889B4 = global<float>(0xF889B4);
inline Ref<InputActions>& g_inputActions = global<Ref<InputActions>>(0xE188A8);
namespace exe {
inline void Camera_SetFieldOfView(Word self, float a1) { call(0xB6FBB0, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline void Vector3f_AddTo(Word self, Word a1, Word a2) { call(0x4142A0, self, {a1, a2}); }
inline Vec3* Vector3f_TransformAffinePointViaScratch(Word self, Word edx_, Word a1) { return callRegisters<Vec3*>(0x414D10, self, edx_, {a1}); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415510, self, edx_); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415550, self, edx_); }
inline Vec3* Vector3f_SubtractTo(Word self, Word result, Word other) { return call<Vec3*>(0x427C90, self, {result, other}); }
inline Vec3* Vector3f_DivideScalarTo(Word self, Word result, float divisor) { return call<Vec3*>(0x42AE20, self, {result, divisor}); }
inline Matrix* Matrix_SetRotationXNegated(Word self, float angle) { return call<Matrix*>(0x42B450, self, {angle}); }
inline Matrix* Matrix_SetRotationYNegated(Word self, float angle) { return call<Matrix*>(0x42B490, self, {angle}); }
inline void Matrix_Assign(Word self, Word a1) { call(0x42B680, self, {a1}); }
inline Matrix* EntityPose_GetWorldMatrix(Word self) { return call<Matrix*>(0x42D7E0, self); }
inline void SceneNode_InvalidateSubtreePose(Word self) { call(0x42ED50, self); }
inline void CameraMover_ApplyShakeAndPublishPose(Word self, float a1) { call(0x4329D0, self, {a1}); }
inline InputManager* InputManager_GetSingleton() { return call<InputManager*>(0x4BEC00, 0); }
inline bool InputAction_WasPressedThisFrame(Word actions, Word action) { return call<bool>(0x4C43C0, actions, {action}); }
inline void MovCam_WrapAndClampAngles(Word self) { call(0x7904D0, self); }
inline void MovCam_KeepAboveGround(Word self) { call(0x790540, self); }
inline void CameraPosition_AimAtPoint(Word self, float a1, float a2, float a3) { call(0x794070, self, {a1, a2, a3}); }
inline void MovCam_FollowTarget(Word self, float a1) { call(0x795180, self, {a1}); }
inline void CameraPosition_UpdatePath(Word self) { call(0x7972F0, self); }
inline void MovCam_ApplyPositionAndAngles(Word self) { call(0x799750, self); }
inline void CameraPath_SampleWorld(Word self, float a1, Word a2, Word a3, Word a4) { call(0x7B04C0, self, {a1, a2, a3, a4}); }
}
}
