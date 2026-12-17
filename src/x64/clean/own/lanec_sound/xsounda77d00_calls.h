// xsounda77d00_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda77d00_types.h"

namespace game::xsounda77d00 {
constexpr u32 kText_SHBU = game::exe::var::text::SHBU;   // "SHBU"
namespace exe {
inline s32 ShadowMath_ProjectPoint(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A8AC90, game::exe::fn::render::BSP_ShadowMath_ProjectPoint, self, edx_); }
inline s32 NativeInputModifierVector_Assign(Word self, Word a1) { return callVia<s32>(k3_00A92EE0, game::exe::fn::camera::BSP_NativeInputModifierVector_Assign, self, {a1}); }
inline s32 RenderCommandQueue_SetLastCommandMetadata(Word self, Word a1) { return callVia<s32>(k3_00B1CB50, game::exe::fn::render::BSP_RenderCommandQueue_SetLastCommandMetadata, self, {a1}); }
inline s32 RenderCommandQueue_SubmitScene(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00B1F4D0, game::exe::fn::render::submitScene, self, {a1, a2, a3, a4, a5}); }
inline s32 Matrix_OrthoOffCenterLH(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00B62A10, game::exe::fn::matrix::orthoOffCenterLH, self, {a1, a2, a3, a4, a5, a6}); }
inline Object_9* Vector4f_Transform(Word self, Word a1, Word a2) { return callVia<Object_9*>(k3_00B62D10, game::exe::fn::other::BSP_Vector4f_Transform, self, {a1, a2}); }
inline s32 Matrix_BuildLookAt(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00B63F10, game::exe::fn::cameraInput::lookAt, self, edx_, {a1, a2, a3, a4}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline float Camera_GetFovAspectProduct(Word self) { return callFloatVia(k3_00B6FC30, game::exe::fn::scene::cameraAngle, self); }
inline Matrix* Camera_GetViewMatrix(Word self) { return callVia<Matrix*>(k3_00B6FCB0, game::exe::fn::cameraInput::viewOfCamera, self); }
inline s32 Camera_SetProjectionMatrix(Word self, Word a1) { return callVia<s32>(k3_00B6FD60, game::exe::fn::render::setProjection, self, {a1}); }
inline s32 Camera_SetViewMatrix(Word self, Word a1) { return callVia<s32>(k3_00B71490, game::exe::fn::render::setView, self, {a1}); }
inline float Math_TangentX87Float(Word a1) { return callFloatVia(k3_00412E20, game::exe::fn::other::BSP_Math_TangentX87Float, 0, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline float Vector3f_Length(Word self) { return callFloatVia(k3_00419440, game::exe::fn::other::BSP_Vector3f_Length, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline RenderCommandQueue* RenderCommandQueue_GetSingleton(Word self) { return callVia<RenderCommandQueue*>(k3_004C11F0, game::exe::fn::render::commandQueue, self); }
}
}
