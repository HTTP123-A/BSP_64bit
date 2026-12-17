#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7a5110_types.h"

namespace game::h7a5110 {

inline float& g_F889B4 = global<float>(game::exe::var::settings::debugCameraValue);
inline Ref<Game>& g_game = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<GameLibrary>& g_library = global<Ref<GameLibrary>>(game::exe::var::view);

namespace exe {
inline void Matrix_Copy4x4X87(Word self, Word other) { callVia<u32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {other}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word result, Word other) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {result, other}); }
inline Vec3* Vector3f_AddTo(Word self, Word result, Word other) { return callVia<Vec3*>(k3_004142A0, game::exe::fn::other::BSP_Vector3f_AddTo, self, {result, other}); }
inline Vec3* Vector3f_ScaleTo(Word self, Word result, float factor) { return callVia<Vec3*>(k3_00414260, game::exe::fn::other::BSP_Vector3f_ScaleTo, self, {result, factor}); }
inline void EntityPose_RefreshWorld(Word self) { callVia<u32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline Angles* AnglesVector_At(Word self, Word index) { return callVia<Angles*>(k3_00418170, game::exe::fn::camera_and_input::fn_418170, self, {index}); }
inline Vec3* Vector3f_Normalize(Word result, Word vector) { return callRegistersVia<Vec3*>(k3_00419510, game::exe::fn::other::BSP_Vector3f_Normalize, result, vector); }
inline void NativeString_CopyConstruct(Word self, Word other) { callVia<u32>(k3_00426060, game::exe::fn::other::BSP_NativeString_CopyConstruct, self, {other}); }
inline Vec3* EntityPose_GetWorldPositionRefreshed(Word self) { return callVia<Vec3*>(k3_00427EB0, game::exe::fn::entity::worldPosition, self); }
inline Vec3* Vector3f_DivideScalarTo(Word self, Word result, float divisor) { return callVia<Vec3*>(k3_0042AE20, game::exe::fn::other::BSP_Vector3f_DivideScalarTo, self, {result, divisor}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline Matrix* Matrix_SetRotationXNegated(Word self, float angle) { return callVia<Matrix*>(k3_0042B450, game::exe::fn::other::BSP_Matrix_SetRotationXNegated, self, {angle}); }
inline Matrix* Matrix_SetRotationYNegated(Word self, float angle) { return callVia<Matrix*>(k3_0042B490, game::exe::fn::other::BSP_Matrix_SetRotationYNegated, self, {angle}); }
inline Matrix* EntityPose_GetWorldMatrix(Word self) { return callVia<Matrix*>(k3_0042D7E0, game::exe::fn::other::BSP_EntityPose_GetWorldMatrix, self); }
inline void WeatherConfig_ApplyCameraShake(Word self, Word camera) { callVia<u32>(k3_00445790, game::exe::fn::camera::BSP_WeatherConfig_ApplyCameraShake, self, {camera}); }
inline Matrix* Transform_InitTranslation(Word result, Word place) { return callRegistersVia<Matrix*>(k3_0047E540, game::exe::fn::app::BSP_Transform_InitTranslation_0047e540, result, place); }
inline void MovCam_ShowModeText(Word self, Word length, Word characters) { callVia<u32>(k3_005CC5E0, game::exe::fn::hud::BSP_MovCam_ShowModeText, self, {length, characters}); }
inline VehicleCamera* VehicleCameraArray_At(Word self, Word index) { return callVia<VehicleCamera*>(k3_005CD820, game::exe::fn::camera::BSP_VehicleCameraArray_At, self, {index}); }
inline void CallbackOwner_Destroy(Word self) { callVia<u32>(k3_00695870, game::exe::fn::observer::end, self); }
inline void CameraRef_Assign(Word self, Word other) { callVia<u32>(k3_00790320, game::exe::fn::camera::BSP_CameraRef_Assign, self, {other}); }
inline void MovCam_WrapAndClampAngles(Word self) { callVia<u32>(k3_007904D0, game::exe::fn::other::BSP_MovCam_WrapAndClampAngles, self); }
inline CameraRef* CameraRef_ConstructPoint(Word self, Word entity, Word point) { return callVia<CameraRef*>(k3_00793920, game::exe::fn::camera::BSP_CameraRef_ConstructPoint, self, {entity, point}); }
inline Vec3* CameraRef_Resolve(Word self, Word result, Word a2) { return callVia<Vec3*>(k3_00793AC0, game::exe::fn::camera::BSP_CameraRef_Resolve, self, {result, a2}); }
inline void MovCam_ResetMotion(Word self) { callVia<u32>(k3_00794000, game::exe::fn::other::BSP_MovCam_ResetMotion, self); }
inline void CameraPosition_AimAtPoint(Word self, float x, float y, float z) { callVia<u32>(k3_00794070, game::exe::fn::camera::BSP_CameraPosition_AimAtPoint, self, {x, y, z}); }
inline void CameraPosition_AimAtTargetOffset(Word self, Word target, float lead) { callVia<u32>(k3_00794130, game::exe::fn::ai::BSP_CameraPosition_AimAtTargetOffset, self, {target, lead}); }
inline void MovCam_SeedFromMover(Word self) { callVia<u32>(k3_00794360, game::exe::fn::other::BSP_MovCam_SeedFromMover, self); }
inline void CameraPosition_UpdatePath(Word self) { callVia<u32>(k3_007972F0, game::exe::fn::camera::BSP_CameraPosition_UpdatePath, self); }
inline void MovCam_ApplyPositionAndAngles(Word self) { callVia<u32>(k3_00799750, game::exe::fn::other::BSP_MovCam_ApplyPositionAndAngles, self); }
inline s32* CameraIndexMap_At(Word self, Word entity) { return callVia<s32*>(k3_007A0AC0, game::exe::fn::camera_and_input::fn_7A0AC0, self, {entity}); }
inline void* CameraAnglesMap_At(Word self, Word entity) { return callVia<void*>(k3_007A4E10, game::exe::fn::camera_and_input::fn_7A4E10, self, {entity}); }
inline void MovCam_SeedAnglesFromVehicleCamera(Word self, Word entity) { callVia<u32>(k3_007A4EF0, game::exe::fn::camera::BSP_MovCam_SeedAnglesFromVehicleCamera, self, {entity}); }
inline void CameraPath_SampleWorld(Word self, float place, Word position, Word direction, Word a4) { callVia<u32>(k3_007B04C0, game::exe::fn::camera::BSP_CameraPath_SampleWorld_007b04c0, self, {place, position, direction, a4}); }
inline void Transform_RefreshWorldMatrix(Word self) { callVia<u32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline void Camera_SetFieldOfView(Word self, float angle) { callVia<u32>(k3_00B6FBB0, game::exe::fn::camera::setValue1C4, self, {angle}); }
inline void Camera_SetNearPlane(Word self, float distance) { callVia<u32>(k3_00B6FBF0, game::exe::fn::camera::setValue1D4, self, {distance}); }
}  // namespace exe
}  // namespace game::h7a5110
