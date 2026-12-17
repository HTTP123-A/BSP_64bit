// xrender990e90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrender990e90e_types.h"

namespace game::xrender990e90e {
constexpr u32 kTable_ShadowTargetExtents = game::exe::var::rdata::rdata_D5B558;   // table of functions
constexpr u32 kTable_StdCtypeChar = game::exe::var::rdata::rdata_D1D48C;   // table of functions
constexpr u32 kTable_facet_locale_std = game::exe::var::rdata::rdata_D692B8;   // table of functions
namespace exe {
inline s32 function_98DAF0(Word self) { return callVia<s32>(k3_0098DAF0, game::exe::fn::render::fn_98DAF0, self); }
inline s32 function_98DD80(Word self, Word a1) { return callVia<s32>(k3_0098DD80, game::exe::fn::render::fn_98DD80, self, {a1}); }
inline s32 function_98F3B0(Word self) { return callVia<s32>(k3_0098F3B0, game::exe::fn::render::fn_98F3B0, self); }
inline s32 std_ctype_char_ctor(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00990C90, game::exe::fn::other::std_ctype_char_ctor_00990c90, self, {a1, a2, a3}); }
inline s32 std_ios_base_clear(Word self, Word a1, Word a2) { return callVia<s32>(k3_00991000, game::exe::fn::other::std_ios_base_clear_00991000, self, {a1, a2}); }
inline Object_4* std_use_facet(Word a1) { return callVia<Object_4*>(k3_009911F0, game::exe::fn::other::std_use_facet_009911f0, 0, {a1}); }
inline s32 std_basic_ostream_flush(Word self) { return callVia<s32>(k3_00991A40, game::exe::fn::files::std_basic_ostream_flush_00991a40, self); }
inline s32 ShadowTargetSingleton_Construct(Word self) { return callVia<s32>(k3_00A8A820, game::exe::fn::render::BSP_ShadowTargetSingleton_Construct, self); }
inline s32 ShadowTargetSingleton_Destroy(Word self) { return callVia<s32>(k3_00A8A8C0, game::exe::fn::render::BSP_ShadowTargetSingleton_Destroy, self); }
inline s32 ShadowJob_DeletingDestructor(Word self, Word a1) { return callVia<s32>(k3_00A8DDE0, game::exe::fn::render::BSP_ShadowJob_DeletingDestructor, self, {a1}); }
inline Scene* ShadowCommand_GetScene(Word self) { return callVia<Scene*>(k3_00B1BF20, game::exe::fn::render::BSP_ShadowCommand_GetScene, self); }
inline s32 ShadowCommand_GetContext(Word self) { return callVia<s32>(k3_00B1BF30, game::exe::fn::render::BSP_ShadowCommand_GetContext, self); }
inline s32 InstanceGroups_UploadAndQueue(Word self) { return callVia<s32>(k3_00B1E990, game::exe::fn::other::BSP_InstanceGroups_UploadAndQueue, self); }
inline Object_12* Viewport_GetOrigin(Word self) { return callVia<Object_12*>(k3_00B1F730, game::exe::fn::render::BSP_Viewport_GetOrigin, self); }
inline Object_11* Viewport_GetSize(Word self) { return callVia<Object_11*>(k3_00B1F740, game::exe::fn::render::BSP_Viewport_GetSize, self); }
inline s32 Matrix_OrthoOffCenterLH(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00B62A10, game::exe::fn::matrix::orthoOffCenterLH, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 Matrix_BuildLookAt(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00B63F10, game::exe::fn::cameraInput::lookAt, self, edx_, {a1, a2, a3, a4}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 Camera_SetProjectionMatrix(Word self, Word a1) { return callVia<s32>(k3_00B6FD60, game::exe::fn::render::setProjection, self, {a1}); }
inline s32 Camera_SetContextDepthScalePointer(Word self, Word a1) { return callVia<s32>(k3_00B6FEC0, game::exe::fn::camera::BSP_Camera_SetContextDepthScalePointer, self, {a1}); }
inline Object_22* Camera_GetViewProjectionMatrix(Word self) { return callVia<Object_22*>(k3_00B70490, game::exe::fn::planes::viewOfCamera, self); }
inline s32 Camera_SetViewMatrix(Word self, Word a1) { return callVia<s32>(k3_00B71490, game::exe::fn::render::setView, self, {a1}); }
inline s32 Scene_TraverseVisibleNodes(Word self, Word a1) { return callVia<s32>(k3_00B72190, game::exe::fn::other::BSP_Scene_TraverseVisibleNodes, self, {a1}); }
inline s32 Render_GetOverrideContextWord() { return callVia<s32>(k3_00B7AAE0, game::exe::fn::render::BSP_Render_GetOverrideContextWord, 0); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_BF672C(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF672C, game::exe::fn::other::fn_BF672C, 0, {a1, a2, a3, a4}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline float Math_TangentX87Float(Word a1) { return callFloatVia(k3_00412E20, game::exe::fn::other::BSP_Math_TangentX87Float, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline Object_21* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Object_21*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline Vec3* Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<Vec3*>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline Vec3* Vector3f_Normalize(Word self, Word edx_) { return callRegistersVia<Vec3*>(k3_00419510, game::exe::fn::other::BSP_Vector3f_Normalize, self, edx_); }
}
}
