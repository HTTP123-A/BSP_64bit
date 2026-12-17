// xcamera_and_input7954a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input7954a0e_types.h"

namespace game::xcamera_and_input7954a0e {
constexpr u32 kTable_MovCam = game::exe::var::rdata::movCamVtableD04B3C;   // table of functions
constexpr u32 kTable_MovCam_ = game::exe::var::rdata::movCamVtableD04B34;   // table of functions
constexpr u32 kTable_MovCam__ = game::exe::var::rdata::movCamVtableD04B1C;   // table of functions
inline Ref<Object_26>& g_E188A8 = global<Ref<Object_26>>(game::exe::var::theGame);
inline float& g_F8758C = global<float>(game::exe::var::data::data_F8758C);
inline float& g_F87590 = global<float>(game::exe::var::data::data_F87590);
inline float& g_F87594 = global<float>(game::exe::var::data::data_F87594);
namespace exe {
inline Matrix* Matrix_BuildRotationX(Word self, Word edx_) { return callRegistersVia<Matrix*>(k3_00B64640, game::exe::fn::ship::moveRamps, self, edx_); }
inline Matrix* Matrix_BuildRotationY(Word self, Word edx_) { return callRegistersVia<Matrix*>(k3_00B646E0, game::exe::fn::matrix::buildRotationY, self, edx_); }
inline ShipCaptainCamera* operator_new(Word a1) { return call<ShipCaptainCamera*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, self); }
inline s32 Vector3f_TransformAffinePointCopy(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00414CD0, game::exe::fn::other::BSP_Vector3f_TransformAffinePointCopy, self, edx_, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, game::exe::fn::other::BSP_NativeString_CopyConstruct, self, {a1}); }
inline s32 CameraMover_DestructBase(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::camera::BSP_CameraMover_DestructBase, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 CameraMover_SetCameraNode(Word self, Word a1) { return callVia<s32>(k3_0042A920, game::exe::fn::camera::BSP_CameraMover_SetCameraNode, self, {a1}); }
inline s32 PlaneChaseCamera_SetTarget(Word self, Word a1) { return callVia<s32>(k3_0042AAF0, game::exe::fn::planes::BSP_PlaneChaseCamera_SetTarget, self, {a1}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline s32 AirfieldCamera_Setup(Word self, Word a1) { return callVia<s32>(k3_0042CB30, game::exe::fn::planes::BSP_AirfieldCamera_Setup, self, {a1}); }
inline Matrix* EntityPose_GetWorldMatrix(Word self) { return callVia<Matrix*>(k3_0042D7E0, game::exe::fn::other::BSP_EntityPose_GetWorldMatrix, self); }
inline s32 PlaneCockpitCamera_SetPlane(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0042E030, game::exe::fn::planes::BSP_PlaneCockpitCamera_SetPlane, self, {a1, a2, a3}); }
inline s32 ShipyardCamera_Setup(Word self, Word a1) { return callVia<s32>(k3_0042EB20, game::exe::fn::ships::BSP_ShipyardCamera_Setup, self, {a1}); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return callVia<s32>(k3_0042ED50, game::exe::fn::entity::forgetWorld, self); }
inline s32 SubmarineCamera_Setup(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0042F6C0, game::exe::fn::ships::BSP_SubmarineCamera_Setup, self, {a1, a2, a3}); }
inline s32 CameraMover_SetTargetAndMode(Word self, Word a1, Word a2) { return callVia<s32>(k3_00432E60, game::exe::fn::ai::BSP_CameraMover_SetTargetAndMode, self, {a1, a2}); }
inline AirfieldCamera* Memory_AllocZeroed(Word self) { return callVia<AirfieldCamera*>(k3_00470B80, game::exe::fn::other::BSP_Memory_AllocZeroed, self); }
inline CameraMover* AirfieldCamera_Construct(Word self) { return callVia<CameraMover*>(k3_005176F0, game::exe::fn::planes::BSP_AirfieldCamera_Construct, self); }
inline s32 MovCam_SetAngularSpeedLimit(Word self, Word a1) { return callVia<s32>(k3_005CBA20, game::exe::fn::other::BSP_MovCam_SetAngularSpeedLimit, self, {a1}); }
inline CameraMover* PlaneChaseCamera_Construct(Word self) { return callVia<CameraMover*>(k3_00605130, game::exe::fn::planes::BSP_PlaneChaseCamera_Construct, self); }
inline CameraMover* PlaneCockpitCamera_Construct(Word self) { return callVia<CameraMover*>(k3_006065D0, game::exe::fn::planes::BSP_PlaneCockpitCamera_Construct, self); }
inline CameraMover* ShipCaptainCamera_Construct(Word self) { return callVia<CameraMover*>(k3_0064B650, game::exe::fn::ships::BSP_ShipCaptainCamera_Construct, self); }
inline CameraMover* SubmarineCamera_Construct(Word self) { return callVia<CameraMover*>(k3_00650830, game::exe::fn::ships::BSP_SubmarineCamera_Construct, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline bool Observer_IsPairRegistered(Word self, Word edx_) { return callRegistersVia<bool>(k3_00694AF0, game::exe::fn::entity::isWatching, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 LuaVariantVector_Resize(Word self, Word a1) { return callVia<s32>(k3_006B88E0, game::exe::fn::script::BSP_LuaVariantVector_Resize, self, {a1}); }
inline s32 Matrix_GetAngleVector(Word self, Word edx_) { return callRegistersVia<s32>(k3_006E47A0, game::exe::fn::other::BSP_Matrix_GetAngleVector, self, edx_); }
inline s32 LuaArgsHolder_Destroy(Word self) { return callVia<s32>(k3_00733D50, game::exe::fn::menu::endArguments, self); }
inline CameraMover* ShipyardCamera_Construct(Word self) { return callVia<CameraMover*>(k3_0078E830, game::exe::fn::ships::BSP_ShipyardCamera_Construct, self); }
inline Vec3* CameraRef_Resolve(Word self, Word a1, Word a2) { return callVia<Vec3*>(k3_00793AC0, game::exe::fn::camera::BSP_CameraRef_Resolve, self, {a1, a2}); }
inline s32 CameraPosition_AimAtPoint(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00794070, game::exe::fn::camera::BSP_CameraPosition_AimAtPoint, self, {a1, a2, a3}); }
inline s32 CameraPosition_AimAtTargetOffset(Word self, Word a1, Word a2) { return callVia<s32>(k3_00794130, game::exe::fn::ai::BSP_CameraPosition_AimAtTargetOffset, self, {a1, a2}); }
inline s32 CameraPosition_AimDeltaToTarget(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00794910, game::exe::fn::ai::BSP_CameraPosition_AimDeltaToTarget, self, {a1, a2, a3}); }
inline s32 MovCam_SetLookTarget(Word self, Word a1, Word a2) { return callVia<s32>(k3_00797070, game::exe::fn::ai::BSP_MovCam_SetLookTarget, self, {a1, a2}); }
inline s32 MovCam_ClearPathRecords(Word self) { return callVia<s32>(k3_0079C830, game::exe::fn::other::BSP_MovCam_ClearPathRecords, self); }
inline s32 GameCameraModifier_EnsureCamera(Word self) { return callVia<s32>(k3_0079CBD0, game::exe::fn::camera::BSP_GameCameraModifier_EnsureCamera, self); }
inline s32 PathPoints_SetPointLocal(Word self, Word a1, Word a2) { return callVia<s32>(k3_007AD180, game::exe::fn::other::BSP_PathPoints_SetPointLocal, self, {a1, a2}); }
inline s32 CameraPath_DeriveKnots(Word self) { return callVia<s32>(k3_007AF150, game::exe::fn::camera::BSP_CameraPath_DeriveKnots, self); }
inline s32 CameraPath_SampleWorld(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007B04C0, game::exe::fn::camera::BSP_CameraPath_SampleWorld_007b04c0, self, {a1, a2, a3, a4}); }
inline float function_7B05E0(Word self, Word a1) { return callFloatVia(k3_007B05E0, game::exe::fn::shared::fn_7B05E0, self, {a1}); }
inline s32 function_7B0610(Word self, Word a1) { return callVia<s32>(k3_007B0610, game::exe::fn::camera_and_input::fn_7B0610, self, {a1}); }
inline s32 Matrix_OrthonormalizeFromRowYThenZ(Word self) { return callVia<s32>(k3_0085DAD0, game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowYThenZ, self); }
inline s32 MissionLuaHost_CallNamedThreadSafe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00887E50, game::exe::fn::menu::callLua, self, {a1, a2, a3, a4, a5}); }
}
}
