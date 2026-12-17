// xcamera_and_input7a4590e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input7a4590e_types.h"

namespace game::xcamera_and_input7a4590e {
constexpr u32 kTable_CameraRef = game::exe::var::rdata::movCamVtable;   // table of functions
constexpr u32 kTable_MovCam = game::exe::var::rdata::movCamReceivePathPointsVtable;   // table of functions
constexpr u32 kText_moveSpeed = game::exe::var::text::moveSpeed;   // "moveSpeed"
inline float& g_F8758C = global<float>(game::exe::var::data::data_F8758C);
inline float& g_F87590 = global<float>(game::exe::var::data::data_F87590);
inline float& g_F87594 = global<float>(game::exe::var::data::data_F87594);
namespace exe {
inline u32 operator_new(Word a1) { return call<u32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline Vec3* Vector3f_TransformAffinePointViaScratch(Word self, Word edx_, Word a1) { return callRegistersVia<Vec3*>(k3_00414D10, game::exe::fn::other::BSP_Vector3f_TransformAffinePointViaScratch, self, edx_, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 Entity_InheritRaceAndActivate(Word self) { return callVia<s32>(k3_0042A910, game::exe::fn::other::BSP_Entity_InheritRaceAndActivate, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline s32 EntityPose_GetWorldMatrix(Word self) { return callVia<s32>(k3_0042D7E0, game::exe::fn::other::BSP_EntityPose_GetWorldMatrix, self); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline s32 PodPointerArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00468050, game::exe::fn::other::BSP_PodPointerArray_Resize, self, {a1}); }
inline s32 Path_Construct(Word self, Word a1) { return callVia<s32>(k3_0047B660, game::exe::fn::other::BSP_Path_Construct, self, {a1}); }
inline s32 MovCam_SetLinearSpeedLimit(Word self, Word a1) { return callVia<s32>(k3_005CB9F0, game::exe::fn::other::BSP_MovCam_SetLinearSpeedLimit, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline bool Observer_IsPairRegistered(Word self, Word edx_) { return callRegistersVia<bool>(k3_00694AF0, game::exe::fn::entity::isWatching, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 LuaVariantVector_Resize(Word self, Word a1) { return callVia<s32>(k3_006B88E0, game::exe::fn::script::BSP_LuaVariantVector_Resize, self, {a1}); }
inline s32 MovCamInterpolator_Init(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_007900B0, game::exe::fn::app::BSP_MovCamInterpolator_Init_007900b0, self, {a1, a2, a3, a4, a5}); }
inline Vec3* Vector3f_ScaleToLength(Word self, Word edx_, Word a1) { return callRegistersVia<Vec3*>(k3_00793730, game::exe::fn::other::BSP_Vector3f_ScaleToLength, self, edx_, {a1}); }
inline Vec3* CameraRef_TransformToWorld(Word self, Word a1, Word a2) { return callVia<Vec3*>(k3_00793F10, game::exe::fn::camera::BSP_CameraRef_TransformToWorld, self, {a1, a2}); }
inline s32 MovCam_SeedFromMover(Word self) { return callVia<s32>(k3_00794360, game::exe::fn::other::BSP_MovCam_SeedFromMover, self); }
inline s32 function_7968C0(Word self, Word a1) { return callVia<s32>(k3_007968C0, game::exe::fn::other::fn_7968C0, self, {a1}); }
inline Object_26* function_796930(Word a1, Word a2, Word a3) { return callVia<Object_26*>(k3_00796930, game::exe::fn::camera_and_input::fn_796930, 0, {a1, a2, a3}); }
inline s32 MovCam_SetLookTarget(Word self, Word a1, Word a2) { return callVia<s32>(k3_00797070, game::exe::fn::ai::BSP_MovCam_SetLookTarget, self, {a1, a2}); }
inline s32 STL_StringArrayPair_Destruct(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::STL_StringArrayPair_Destruct_0079d220, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 STL_StringArrayPair_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_0079DD50, game::exe::fn::other::STL_StringArrayPair_Construct_0079dd50, self, {a1, a2}); }
inline s32 function_79DE40(Word self, Word a1) { return callVia<s32>(k3_0079DE40, game::exe::fn::other::fn_79DE40, self, {a1}); }
inline s32 function_79EE20(Word self, Word a1) { return callVia<s32>(k3_0079EE20, game::exe::fn::menu::copyLineCall, self, {a1}); }
inline s32* function_7A0AC0(Word self, Word a1) { return callVia<s32*>(k3_007A0AC0, game::exe::fn::camera_and_input::fn_7A0AC0, self, {a1}); }
inline Object_3* function_7A2E60(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_3*>(k3_007A2E60, game::exe::fn::other::fn_7A2E60, self, {a1, a2, a3, a4}); }
inline Object_8* function_7A4C50(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_8*>(k3_007A4C50, game::exe::fn::other::fn_7A4C50, self, {a1, a2, a3, a4}); }
inline s32 MovCam_EnterMode(Word self, Word a1) { return callVia<s32>(k3_007A5110, game::exe::fn::other::BSP_MovCam_EnterMode, self, {a1}); }
inline s32 MovCam_SetTarget(Word self, Word a1) { return callVia<s32>(k3_007A6910, game::exe::fn::ai::BSP_MovCam_SetTarget, self, {a1}); }
inline Object_22* PathObject_GetEntity(Word self) { return callVia<Object_22*>(k3_007ACA30, game::exe::fn::other::BSP_PathObject_GetEntity, self); }
inline s32 PathPoints_AddPointLocal(Word self, Word a1) { return callVia<s32>(k3_007AD330, game::exe::fn::other::BSP_PathPoints_AddPointLocal, self, {a1}); }
inline s32 CameraPath_DeriveKnots(Word self) { return callVia<s32>(k3_007AF150, game::exe::fn::camera::BSP_CameraPath_DeriveKnots, self); }
inline float function_7B05E0(Word self, Word a1) { return callFloatVia(k3_007B05E0, game::exe::fn::shared::fn_7B05E0, self, {a1}); }
inline s32 Matrix_OrthonormalizeFromRowYThenZ(Word self) { return callVia<s32>(k3_0085DAD0, game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowYThenZ, self); }
}
}
