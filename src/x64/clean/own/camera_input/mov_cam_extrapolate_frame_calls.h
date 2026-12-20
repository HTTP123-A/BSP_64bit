#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "mov_cam_extrapolate_frame_types.h"

namespace game::camera_input_mov_cam_extrapolate_frame {
inline float& g_F889B4 = global<float>(game::exe::var::settings::debugCameraValue);
inline Ref<InputActions>& g_inputActions = owners::game<Ref<InputActions>>();
namespace exe {
inline void Camera_SetFieldOfView(Word self, float a1) { callVia<u32>(k3_00B6FBB0, game::exe::fn::camera::setValue1C4, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline void Vector3f_AddTo(Word self, Word a1, Word a2) { callVia<u32>(k3_004142A0, game::exe::fn::other::BSP_Vector3f_AddTo, self, {a1, a2}); }
inline Vec3* Vector3f_TransformAffinePointViaScratch(Word self, Word edx_, Word a1) { return callRegistersVia<Vec3*>(k3_00414D10, game::exe::fn::other::BSP_Vector3f_TransformAffinePointViaScratch, self, edx_, {a1}); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415510, game::exe::fn::other::BSP_Math_MinFloatByRef, self, edx_); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415550, game::exe::fn::other::BSP_Math_MaxFloatByRef, self, edx_); }
inline Vec3* Vector3f_SubtractTo(Word self, Word result, Word other) { return callVia<Vec3*>(k3_00427C90, game::exe::fn::other::BSP_Vector3f_SubtractTo, self, {result, other}); }
inline Vec3* Vector3f_DivideScalarTo(Word self, Word result, float divisor) { return callVia<Vec3*>(k3_0042AE20, game::exe::fn::other::BSP_Vector3f_DivideScalarTo, self, {result, divisor}); }
inline Matrix* Matrix_SetRotationXNegated(Word self, float angle) { return callVia<Matrix*>(k3_0042B450, game::exe::fn::other::BSP_Matrix_SetRotationXNegated, self, {angle}); }
inline Matrix* Matrix_SetRotationYNegated(Word self, float angle) { return callVia<Matrix*>(k3_0042B490, game::exe::fn::other::BSP_Matrix_SetRotationYNegated, self, {angle}); }
inline void Matrix_Assign(Word self, Word a1) { callVia<u32>(k3_0042B680, game::exe::fn::other::BSP_Matrix_Assign_0042B680, self, {a1}); }
inline Matrix* EntityPose_GetWorldMatrix(Word self) { return callVia<Matrix*>(k3_0042D7E0, game::exe::fn::other::BSP_EntityPose_GetWorldMatrix, self); }
inline void SceneNode_InvalidateSubtreePose(Word self) { callVia<u32>(k3_0042ED50, game::exe::fn::entity::forgetWorld, self); }
inline void CameraMover_ApplyShakeAndPublishPose(Word self, float a1) { callVia<u32>(k3_004329D0, game::exe::fn::camera::BSP_CameraMover_ApplyShakeAndPublishPose, self, {a1}); }
inline InputManager* InputManager_GetSingleton() { return callVia<InputManager*>(k3_004BEC00, game::exe::fn::input::get, 0); }
inline bool InputAction_WasPressedThisFrame(Word actions, Word action) { return callVia<bool>(k3_004C43C0, game::exe::fn::input::actionPressed, actions, {action}); }
inline void MovCam_WrapAndClampAngles(Word self) { callVia<u32>(k3_007904D0, game::exe::fn::other::BSP_MovCam_WrapAndClampAngles, self); }
inline void MovCam_KeepAboveGround(Word self) { callVia<u32>(k3_00790540, game::exe::fn::other::BSP_MovCam_KeepAboveGround, self); }
inline void CameraPosition_AimAtPoint(Word self, float a1, float a2, float a3) { callVia<u32>(k3_00794070, game::exe::fn::camera::BSP_CameraPosition_AimAtPoint, self, {a1, a2, a3}); }
inline void MovCam_FollowTarget(Word self, float a1) { callVia<u32>(k3_00795180, game::exe::fn::ai::BSP_MovCam_FollowTarget, self, {a1}); }
inline void CameraPosition_UpdatePath(Word self) { callVia<u32>(k3_007972F0, game::exe::fn::camera::BSP_CameraPosition_UpdatePath, self); }
inline void MovCam_ApplyPositionAndAngles(Word self) { callVia<u32>(k3_00799750, game::exe::fn::other::BSP_MovCam_ApplyPositionAndAngles, self); }
inline void CameraPath_SampleWorld(Word self, float a1, Word a2, Word a3, Word a4) { callVia<u32>(k3_007B04C0, game::exe::fn::camera::BSP_CameraPath_SampleWorld_007b04c0, self, {a1, a2, a3, a4}); }
}
}
