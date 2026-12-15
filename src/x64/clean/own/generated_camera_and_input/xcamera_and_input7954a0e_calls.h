// xcamera_and_input7954a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xcamera_and_input7954a0e_types.h"

namespace game::xcamera_and_input7954a0e {
constexpr u32 kTable_MovCam = 0xD04B3C;   // table of functions
constexpr u32 kTable_MovCam_ = 0xD04B34;   // table of functions
constexpr u32 kTable_MovCam__ = 0xD04B1C;   // table of functions
inline Ref<Object_26>& g_E188A8 = global<Ref<Object_26>>(0xE188A8);
inline float& g_F8758C = global<float>(0xF8758C);
inline float& g_F87590 = global<float>(0xF87590);
inline float& g_F87594 = global<float>(0xF87594);
namespace exe {
inline Matrix* Matrix_BuildRotationX(Word self, Word edx_) { return callRegisters<Matrix*>(0xB64640, self, edx_); }
inline Matrix* Matrix_BuildRotationY(Word self, Word edx_) { return callRegisters<Matrix*>(0xB646E0, self, edx_); }
inline ShipCaptainCamera* operator_new(Word a1) { return call<ShipCaptainCamera*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloat(0x414C60, self); }
inline s32 Vector3f_TransformAffinePointCopy(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x414CD0, self, edx_, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return call<s32>(0x41E350, self, {a1}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return call<s32>(0x426060, self, {a1}); }
inline s32 CameraMover_DestructBase(Word self, Word ebx_) { return callWith<s32>(0x42A830, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 CameraMover_SetCameraNode(Word self, Word a1) { return call<s32>(0x42A920, self, {a1}); }
inline s32 PlaneChaseCamera_SetTarget(Word self, Word a1) { return call<s32>(0x42AAF0, self, {a1}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline s32 AirfieldCamera_Setup(Word self, Word a1) { return call<s32>(0x42CB30, self, {a1}); }
inline Matrix* EntityPose_GetWorldMatrix(Word self) { return call<Matrix*>(0x42D7E0, self); }
inline s32 PlaneCockpitCamera_SetPlane(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x42E030, self, {a1, a2, a3}); }
inline s32 ShipyardCamera_Setup(Word self, Word a1) { return call<s32>(0x42EB20, self, {a1}); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return call<s32>(0x42ED50, self); }
inline s32 SubmarineCamera_Setup(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x42F6C0, self, {a1, a2, a3}); }
inline s32 CameraMover_SetTargetAndMode(Word self, Word a1, Word a2) { return call<s32>(0x432E60, self, {a1, a2}); }
inline AirfieldCamera* Memory_AllocZeroed(Word self) { return call<AirfieldCamera*>(0x470B80, self); }
inline CameraMover* AirfieldCamera_Construct(Word self) { return call<CameraMover*>(0x5176F0, self); }
inline s32 MovCam_SetAngularSpeedLimit(Word self, Word a1) { return call<s32>(0x5CBA20, self, {a1}); }
inline CameraMover* PlaneChaseCamera_Construct(Word self) { return call<CameraMover*>(0x605130, self); }
inline CameraMover* PlaneCockpitCamera_Construct(Word self) { return call<CameraMover*>(0x6065D0, self); }
inline CameraMover* ShipCaptainCamera_Construct(Word self) { return call<CameraMover*>(0x64B650, self); }
inline CameraMover* SubmarineCamera_Construct(Word self) { return call<CameraMover*>(0x650830, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline bool Observer_IsPairRegistered(Word self, Word edx_) { return callRegisters<bool>(0x694AF0, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 LuaVariantVector_Resize(Word self, Word a1) { return call<s32>(0x6B88E0, self, {a1}); }
inline s32 Matrix_GetAngleVector(Word self, Word edx_) { return callRegisters<s32>(0x6E47A0, self, edx_); }
inline s32 LuaArgsHolder_Destroy(Word self) { return call<s32>(0x733D50, self); }
inline CameraMover* ShipyardCamera_Construct(Word self) { return call<CameraMover*>(0x78E830, self); }
inline Vec3* CameraRef_Resolve(Word self, Word a1, Word a2) { return call<Vec3*>(0x793AC0, self, {a1, a2}); }
inline s32 CameraPosition_AimAtPoint(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x794070, self, {a1, a2, a3}); }
inline s32 CameraPosition_AimAtTargetOffset(Word self, Word a1, Word a2) { return call<s32>(0x794130, self, {a1, a2}); }
inline s32 CameraPosition_AimDeltaToTarget(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x794910, self, {a1, a2, a3}); }
inline s32 MovCam_SetLookTarget(Word self, Word a1, Word a2) { return call<s32>(0x797070, self, {a1, a2}); }
inline s32 MovCam_ClearPathRecords(Word self) { return call<s32>(0x79C830, self); }
inline s32 GameCameraModifier_EnsureCamera(Word self) { return call<s32>(0x79CBD0, self); }
inline s32 PathPoints_SetPointLocal(Word self, Word a1, Word a2) { return call<s32>(0x7AD180, self, {a1, a2}); }
inline s32 CameraPath_DeriveKnots(Word self) { return call<s32>(0x7AF150, self); }
inline s32 CameraPath_SampleWorld(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x7B04C0, self, {a1, a2, a3, a4}); }
inline float function_7B05E0(Word self, Word a1) { return callFloat(0x7B05E0, self, {a1}); }
inline s32 function_7B0610(Word self, Word a1) { return call<s32>(0x7B0610, self, {a1}); }
inline s32 Matrix_OrthonormalizeFromRowYThenZ(Word self) { return call<s32>(0x85DAD0, self); }
inline s32 MissionLuaHost_CallNamedThreadSafe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x887E50, self, {a1, a2, a3, a4, a5}); }
}
}
