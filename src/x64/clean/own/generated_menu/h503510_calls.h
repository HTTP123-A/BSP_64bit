#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h503510_types.h"

namespace game::h503510 {
constexpr u32 kText_ColourRemap_tga = 0xCEB588;   // "ColourRemap.tga"
constexpr u32 kText_Rotor_d_0x_x = 0xCEB598;   // "Rotor %d=0x%x"
inline float& g_E084F8 = global<float>(0xE084F8);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<SceneRenderer>& g_F8D39C = global<Ref<SceneRenderer>>(0xF8D39C);
inline Ref<Screen>& g_109CF04 = global<Ref<Screen>>(0x109CF04);
namespace exe {
inline s32 ShadowMap_UpdateViewFromCamera(Word self, Word a1) { return call<s32>(0xA8F3B0, self, {a1}); }
inline s32 SceneRenderer_SetHdrParams(Word self, Word a1) { return callVia<s32>(k3_00B0E9B0, 0xB0E9B0, self, {a1}); }
inline s32 RenderResources_SetRemapTexture0(Word self, Word a1) { return call<s32>(0xB0FD70, self, {a1}); }
inline s32 RenderResources_SetRemapTexture1(Word self, Word a1) { return call<s32>(0xB0FDC0, self, {a1}); }
inline s32 RenderResources_SetRemapTexture2(Word self, Word a1) { return call<s32>(0xB0FE10, self, {a1}); }
inline s32 RenderResources_SetRemapTexture3(Word self, Word a1) { return call<s32>(0xB0FE60, self, {a1}); }
inline s32 SceneRenderer_SubmitSceneRender(Word self, Word a1, Word a2) { return call<s32>(0xB101C0, self, {a1, a2}); }
inline ScreenSize* Viewport_GetSize(Word self) { return call<ScreenSize*>(0xB1F740, self); }
inline s32 Viewport_SetDimensions(Word self, Word a1) { return callVia<s32>(k3_00B1F940, 0xB1F940, self, {a1}); }
inline Point4* Vector4f_Transform(Word self, Word a1, Word a2) { return call<Point4*>(0xB62D10, self, {a1, a2}); }
inline Matrix* Matrix4f_InvertGeneral(Word self, Word edx_) { return callRegisters<Matrix*>(0xB632D0, self, edx_); }
inline Matrix* Matrix_BuildLookAt(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<Matrix*>(0xB63F10, self, edx_, {a1, a2, a3, a4}); }
inline Matrix* Matrix_BuildRotationY(Word self, Word edx_) { return callRegisters<Matrix*>(0xB646E0, self, edx_); }
inline Matrix* Matrix_BuildRotationZ(Word self, Word edx_) { return callRegisters<Matrix*>(0xB64780, self, edx_); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 Node_CopyLocalPosition(Word self, Word a1) { return call<s32>(0xB6E0A0, self, {a1}); }
inline s32 Camera_SetFieldOfView(Word self, Word a1) { return call<s32>(0xB6FBB0, self, {a1}); }
inline s32 Camera_SetAspectRatio(Word self, Word a1) { return callVia<s32>(k3_00B6FBD0, 0xB6FBD0, self, {a1}); }
inline s32 Camera_SetNearPlane(Word self, Word a1) { return call<s32>(0xB6FBF0, self, {a1}); }
inline s32 Camera_SetFarPlane(Word self, Word a1) { return call<s32>(0xB6FC10, self, {a1}); }
inline s32 Camera_GetProjectionMatrix(Word self) { return callVia<s32>(k3_00B6FCF0, 0xB6FCF0, self); }
inline Viewport* Camera_GetViewport(Word self) { return call<Viewport*>(0xB6FDE0, self); }
inline Matrix* Camera_GetViewProjectionMatrix(Word self) { return callVia<Matrix*>(k3_00B70490, 0xB70490, self); }
inline s32 Camera_SetViewMatrix(Word self, Word a1) { return call<s32>(0xB71490, self, {a1}); }
inline Object_20* Scene_GetLightingOwner(Word self) { return call<Object_20*>(0xB72110, self); }
inline ShadowMap* Light_GetShadowMapOwner(Word self) { return call<ShadowMap*>(0xB7AAB0, self); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline s32 function_4254B0(Word a1, Word a2, Word a3) { return call<s32>(0x4254B0, 0, {a1, a2, a3}); }
inline s32 TacticalLibraryPreview_SetupEnvironment(Word self) { return call<s32>(0x502480, self); }
inline s32 Environment_ApplyToCamera(Word self, Word a1, Word a2) { return call<s32>(0x78CFF0, self, {a1, a2}); }
}
}
