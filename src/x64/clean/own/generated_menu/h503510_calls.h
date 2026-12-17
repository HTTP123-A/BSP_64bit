#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h503510_types.h"

namespace game::h503510 {
constexpr u32 kText_ColourRemap_tga = game::exe::var::text::ColourRemap_tga;   // "ColourRemap.tga"
constexpr u32 kText_Rotor_d_0x_x = game::exe::var::text::Rotor_d_0x_x;   // "Rotor %d=0x%x"
inline float& g_E084F8 = global<float>(game::exe::var::data::data_E084F8);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<SceneRenderer>& g_F8D39C = global<Ref<SceneRenderer>>(game::exe::var::ship::updateSubmarine);
inline Ref<Screen>& g_109CF04 = global<Ref<Screen>>(game::exe::var::application);
namespace exe {
inline s32 ShadowMap_UpdateViewFromCamera(Word self, Word a1) { return callVia<s32>(k3_00A8F3B0, game::exe::fn::render::BSP_ShadowMap_UpdateViewFromCamera, self, {a1}); }
inline s32 SceneRenderer_SetHdrParams(Word self, Word a1) { return callVia<s32>(k3_00B0E9B0, game::exe::fn::render::BSP_SceneRenderer_SetHdrParams, self, {a1}); }
inline s32 RenderResources_SetRemapTexture0(Word self, Word a1) { return callVia<s32>(k3_00B0FD70, game::exe::fn::render::BSP_RenderResources_SetRemapTexture0, self, {a1}); }
inline s32 RenderResources_SetRemapTexture1(Word self, Word a1) { return callVia<s32>(k3_00B0FDC0, game::exe::fn::render::BSP_RenderResources_SetRemapTexture1, self, {a1}); }
inline s32 RenderResources_SetRemapTexture2(Word self, Word a1) { return callVia<s32>(k3_00B0FE10, game::exe::fn::render::BSP_RenderResources_SetRemapTexture2, self, {a1}); }
inline s32 RenderResources_SetRemapTexture3(Word self, Word a1) { return callVia<s32>(k3_00B0FE60, game::exe::fn::render::BSP_RenderResources_SetRemapTexture3, self, {a1}); }
inline s32 SceneRenderer_SubmitSceneRender(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B101C0, game::exe::fn::render::BSP_SceneRenderer_SubmitSceneRender, self, {a1, a2}); }
inline ScreenSize* Viewport_GetSize(Word self) { return callVia<ScreenSize*>(k3_00B1F740, game::exe::fn::render::BSP_Viewport_GetSize, self); }
inline s32 Viewport_SetDimensions(Word self, Word a1) { return callVia<s32>(k3_00B1F940, game::exe::fn::render::viewportSize, self, {a1}); }
inline Point4* Vector4f_Transform(Word self, Word a1, Word a2) { return callVia<Point4*>(k3_00B62D10, game::exe::fn::other::BSP_Vector4f_Transform, self, {a1, a2}); }
inline Matrix* Matrix4f_InvertGeneral(Word self, Word edx_) { return callRegistersVia<Matrix*>(k3_00B632D0, game::exe::fn::cameraInput::inverse, self, edx_); }
inline Matrix* Matrix_BuildLookAt(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Matrix*>(k3_00B63F10, game::exe::fn::cameraInput::lookAt, self, edx_, {a1, a2, a3, a4}); }
inline Matrix* Matrix_BuildRotationY(Word self, Word edx_) { return callRegistersVia<Matrix*>(k3_00B646E0, game::exe::fn::matrix::buildRotationY, self, edx_); }
inline Matrix* Matrix_BuildRotationZ(Word self, Word edx_) { return callRegistersVia<Matrix*>(k3_00B64780, game::exe::fn::matrix::buildRotationZ, self, edx_); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 Node_CopyLocalPosition(Word self, Word a1) { return callVia<s32>(k3_00B6E0A0, game::exe::fn::planes::placeOfPart, self, {a1}); }
inline s32 Camera_SetFieldOfView(Word self, Word a1) { return callVia<s32>(k3_00B6FBB0, game::exe::fn::camera::setValue1C4, self, {a1}); }
inline s32 Camera_SetAspectRatio(Word self, Word a1) { return callVia<s32>(k3_00B6FBD0, game::exe::fn::camera::BSP_Camera_SetAspectRatio, self, {a1}); }
inline s32 Camera_SetNearPlane(Word self, Word a1) { return callVia<s32>(k3_00B6FBF0, game::exe::fn::camera::setValue1D4, self, {a1}); }
inline s32 Camera_SetFarPlane(Word self, Word a1) { return callVia<s32>(k3_00B6FC10, game::exe::fn::planes::BSP_Camera_SetFarPlane, self, {a1}); }
inline s32 Camera_GetProjectionMatrix(Word self) { return callVia<s32>(k3_00B6FCF0, game::exe::fn::render::projection, self); }
inline Viewport* Camera_GetViewport(Word self) { return callVia<Viewport*>(k3_00B6FDE0, game::exe::fn::render::viewport, self); }
inline Matrix* Camera_GetViewProjectionMatrix(Word self) { return callVia<Matrix*>(k3_00B70490, game::exe::fn::planes::viewOfCamera, self); }
inline s32 Camera_SetViewMatrix(Word self, Word a1) { return callVia<s32>(k3_00B71490, game::exe::fn::render::setView, self, {a1}); }
inline Object_20* Scene_GetLightingOwner(Word self) { return callVia<Object_20*>(k3_00B72110, game::exe::fn::render::BSP_Scene_GetLightingOwner, self); }
inline ShadowMap* Light_GetShadowMapOwner(Word self) { return callVia<ShadowMap*>(k3_00B7AAB0, game::exe::fn::render::BSP_Light_GetShadowMapOwner, self); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 function_4254B0(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::planes::complain, 0, {a1, a2, a3}); }
inline s32 TacticalLibraryPreview_SetupEnvironment(Word self) { return callVia<s32>(k3_00502480, game::exe::fn::other::BSP_TacticalLibraryPreview_SetupEnvironment, self); }
inline s32 Environment_ApplyToCamera(Word self, Word a1, Word a2) { return callVia<s32>(k3_0078CFF0, game::exe::fn::camera::BSP_Environment_ApplyToCamera, self, {a1, a2}); }
}
}
