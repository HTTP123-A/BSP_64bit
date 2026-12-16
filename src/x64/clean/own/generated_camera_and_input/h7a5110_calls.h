#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7a5110_types.h"

namespace game::h7a5110 {

inline float& g_F889B4 = global<float>(0xF889B4);
inline Ref<Game>& g_game = global<Ref<Game>>(0xE188A8);
inline Ref<GameLibrary>& g_library = global<Ref<GameLibrary>>(0xE198C4);

namespace exe {
inline void Matrix_Copy4x4X87(Word self, Word other) { call(0x4134F0, self, {other}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word result, Word other) { return call<Matrix*>(0x413920, self, {result, other}); }
inline Vec3* Vector3f_AddTo(Word self, Word result, Word other) { return callVia<Vec3*>(k3_004142A0, 0x4142A0, self, {result, other}); }
inline Vec3* Vector3f_ScaleTo(Word self, Word result, float factor) { return callVia<Vec3*>(k3_00414260, 0x414260, self, {result, factor}); }
inline void EntityPose_RefreshWorld(Word self) { call(0x414DB0, self); }
inline Angles* AnglesVector_At(Word self, Word index) { return callVia<Angles*>(k3_00418170, 0x418170, self, {index}); }
inline Vec3* Vector3f_Normalize(Word result, Word vector) { return callRegisters<Vec3*>(0x419510, result, vector); }
inline void NativeString_CopyConstruct(Word self, Word other) { callVia<u32>(k3_00426060, 0x426060, self, {other}); }
inline Vec3* EntityPose_GetWorldPositionRefreshed(Word self) { return call<Vec3*>(0x427EB0, self); }
inline Vec3* Vector3f_DivideScalarTo(Word self, Word result, float divisor) { return callVia<Vec3*>(k3_0042AE20, 0x42AE20, self, {result, divisor}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline Matrix* Matrix_SetRotationXNegated(Word self, float angle) { return callVia<Matrix*>(k3_0042B450, 0x42B450, self, {angle}); }
inline Matrix* Matrix_SetRotationYNegated(Word self, float angle) { return callVia<Matrix*>(k3_0042B490, 0x42B490, self, {angle}); }
inline Matrix* EntityPose_GetWorldMatrix(Word self) { return call<Matrix*>(0x42D7E0, self); }
inline void WeatherConfig_ApplyCameraShake(Word self, Word camera) { callVia<u32>(k3_00445790, 0x445790, self, {camera}); }
inline Matrix* Transform_InitTranslation(Word result, Word place) { return callRegisters<Matrix*>(0x47E540, result, place); }
inline void MovCam_ShowModeText(Word self, Word length, Word characters) { call(0x5CC5E0, self, {length, characters}); }
inline VehicleCamera* VehicleCameraArray_At(Word self, Word index) { return call<VehicleCamera*>(0x5CD820, self, {index}); }
inline void CallbackOwner_Destroy(Word self) { call(0x695870, self); }
inline void CameraRef_Assign(Word self, Word other) { callVia<u32>(k3_00790320, 0x790320, self, {other}); }
inline void MovCam_WrapAndClampAngles(Word self) { callVia<u32>(k3_007904D0, 0x7904D0, self); }
inline CameraRef* CameraRef_ConstructPoint(Word self, Word entity, Word point) { return callVia<CameraRef*>(k3_00793920, 0x793920, self, {entity, point}); }
inline Vec3* CameraRef_Resolve(Word self, Word result, Word a2) { return call<Vec3*>(0x793AC0, self, {result, a2}); }
inline void MovCam_ResetMotion(Word self) { call(0x794000, self); }
inline void CameraPosition_AimAtPoint(Word self, float x, float y, float z) { callVia<u32>(k3_00794070, 0x794070, self, {x, y, z}); }
inline void CameraPosition_AimAtTargetOffset(Word self, Word target, float lead) { callVia<u32>(k3_00794130, 0x794130, self, {target, lead}); }
inline void MovCam_SeedFromMover(Word self) { callVia<u32>(k3_00794360, 0x794360, self); }
inline void CameraPosition_UpdatePath(Word self) { call(0x7972F0, self); }
inline void MovCam_ApplyPositionAndAngles(Word self) { callVia<u32>(k3_00799750, 0x799750, self); }
inline s32* CameraIndexMap_At(Word self, Word entity) { return callVia<s32*>(k3_007A0AC0, 0x7A0AC0, self, {entity}); }
inline void* CameraAnglesMap_At(Word self, Word entity) { return call<void*>(0x7A4E10, self, {entity}); }
inline void MovCam_SeedAnglesFromVehicleCamera(Word self, Word entity) { call(0x7A4EF0, self, {entity}); }
inline void CameraPath_SampleWorld(Word self, float place, Word position, Word direction, Word a4) { call(0x7B04C0, self, {place, position, direction, a4}); }
inline void Transform_RefreshWorldMatrix(Word self) { call(0xB6DB70, self); }
inline void Camera_SetFieldOfView(Word self, float angle) { call(0xB6FBB0, self, {angle}); }
inline void Camera_SetNearPlane(Word self, float distance) { call(0xB6FBF0, self, {distance}); }
}  // namespace exe
}  // namespace game::h7a5110
