// xcamera_and_input97a790e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input97a790e_types.h"

namespace game::xcamera_and_input97a790e {
constexpr u32 kFunction_NativeInputBackendClass_Construct = game::exe::fn::camera::BSP_NativeInputBackendClass_Construct;
constexpr u32 kFunction_NativeInputBackendClass_Destroy = game::exe::fn::camera::BSP_NativeInputBackendClass_Destroy;
constexpr u32 kTable_InputBackend = game::exe::var::rdata::rdata_D5B5F8;   // table of functions
constexpr u32 kTable_InputSubscription = game::exe::var::rdata::rdata_D1B6AC;   // table of functions
constexpr u32 kTable_KillSubscription = game::exe::var::rdata::rdata_D1B674;   // table of functions
constexpr u32 kTable_KillSubscription_ = game::exe::var::rdata::subscriptionVtable;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_10>& g_F8BBF0 = global<Ref<Object_10>>(game::exe::var::data::waterRenderer);
inline Ref<FoliageSystem>& g_F8C210 = global<Ref<FoliageSystem>>(game::exe::var::hotScene::detailOptions);
namespace exe {
inline s32 DirectionalShadowOwner_SubmitCascades(Word self) { return call<s32>(game::exe::fn::render::BSP_DirectionalShadowOwner_SubmitCascades, self); }
inline s32 NativeInputBackendBase_Construct(Word self) { return callVia<s32>(k3_00A908A0, game::exe::fn::camera::BSP_NativeInputBackendBase_Construct, self); }
inline s32 NativeInputBackendBase_Destroy(Word self) { return callVia<s32>(k3_00A90940, game::exe::fn::camera::BSP_NativeInputBackendBase_Destroy, self); }
inline s32 function_A91430(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A91430, game::exe::fn::other::fn_A91430, self, {a1, a2, a3, a4}); }
inline s32 FoliageSystem_RenderForCamera_Provisional(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::render::BSP_FoliageSystem_RenderForCamera_Provisional, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 Matrix_InvertOrthogonalScaledAffine(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B63B30, game::exe::fn::cameraInput::inverseOfPose, self, edx_); }
inline s32 Matrix_BuildLookAt(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00B63F10, game::exe::fn::cameraInput::lookAt, self, edx_, {a1, a2, a3, a4}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 Camera_SetViewport(Word self, Word a1) { return callVia<s32>(k3_00B71990, game::exe::fn::render::setViewport, self, {a1}); }
inline s32 Render_GetOverrideContextWord() { return callVia<s32>(k3_00B7AAE0, game::exe::fn::render::BSP_Render_GetOverrideContextWord, 0); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline float Math_TangentX87Float(Word a1) { return callFloatVia(k3_00412E20, game::exe::fn::other::BSP_Math_TangentX87Float, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415510, game::exe::fn::other::BSP_Math_MinFloatByRef, self, edx_); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415550, game::exe::fn::other::BSP_Math_MaxFloatByRef, self, edx_); }
inline Vec3* Vector3f_Normalize(Word self, Word edx_) { return callRegistersVia<Vec3*>(k3_00419510, game::exe::fn::other::BSP_Vector3f_Normalize, self, edx_); }
inline float Math_AbsFloatByRef_Provisional(Word self) { return callFloatVia(k3_0042BE90, game::exe::fn::other::BSP_Math_AbsFloatByRef_Provisional, self); }
inline Object_4* function_96BA50() { return callVia<Object_4*>(k3_0096BA50, game::exe::fn::other::fn_96BA50, 0); }
inline s32 function_971910(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00971910, game::exe::fn::other::fn_971910, self, {a1, a2, a3, a4, a5}); }
}
}
