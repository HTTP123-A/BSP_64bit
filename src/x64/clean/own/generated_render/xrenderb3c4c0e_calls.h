// xrenderb3c4c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb3c4c0e_types.h"

namespace game::xrenderb3c4c0e {
constexpr u32 kTable_CockpitHelper = game::exe::var::rdata::rdata_D61854;   // table of functions
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_RenderSingleton0108FED8 = game::exe::var::rdata::rdata_D61844;   // table of functions
constexpr u32 kText_CockpitCamera = game::exe::var::text::CockpitCamera;   // "CockpitCamera"
inline Ref<Object_12>& g_F8BBF0 = global<Ref<Object_12>>(game::exe::var::data::waterRenderer);
namespace exe {
inline s32 DirectionalShadowOwner_RenderSingleView(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A8E180, game::exe::fn::render::BSP_DirectionalShadowOwner_RenderSingleView, self, {a1, a2, a3, a4}); }
inline s32 RenderCommandQueue_ExecuteAndPopLast(Word self) { return callVia<s32>(k3_00B1E6D0, game::exe::fn::render::BSP_RenderCommandQueue_ExecuteAndPopLast, self); }
inline s32 RenderCommandQueue_SubmitDrawable(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00B1F5E0, game::exe::fn::render::BSP_RenderCommandQueue_SubmitDrawable, self, {a1, a2, a3, a4}); }
inline s32 Viewport_GetSize(Word self) { return callVia<s32>(k3_00B1F740, game::exe::fn::render::BSP_Viewport_GetSize, self); }
inline Object_9* Viewport_Construct(Word self) { return callVia<Object_9*>(k3_00B1F850, game::exe::fn::render::startViewport, self); }
inline s32 Viewport_SetDimensions(Word self, Word a1) { return callVia<s32>(k3_00B1F940, game::exe::fn::render::viewportSize, self, {a1}); }
inline s32 TextureSurfaceCache_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B3D9B0, game::exe::fn::render::BSP_TextureSurfaceCache_Reserve, self, {a1}); }
inline s32 SingletonLifetimeClient_Construct(Word self) { return callVia<s32>(k3_00B61C70, game::exe::fn::app::BSP_SingletonLifetimeClient_Construct_00b61c70, self); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 Camera_SetFieldOfView(Word self, Word a1) { return callVia<s32>(k3_00B6FBB0, game::exe::fn::camera::setValue1C4, self, {a1}); }
inline s32 Camera_SetAspectRatio(Word self, Word a1) { return callVia<s32>(k3_00B6FBD0, game::exe::fn::camera::BSP_Camera_SetAspectRatio, self, {a1}); }
inline s32 Camera_SetNearPlane(Word self, Word a1) { return callVia<s32>(k3_00B6FBF0, game::exe::fn::camera::setValue1D4, self, {a1}); }
inline s32 Camera_SetFarPlane(Word self, Word a1) { return callVia<s32>(k3_00B6FC10, game::exe::fn::planes::BSP_Camera_SetFarPlane, self, {a1}); }
inline s32 Camera_GetViewMatrix(Word self) { return callVia<s32>(k3_00B6FCB0, game::exe::fn::cameraInput::viewOfCamera, self); }
inline Viewport* Camera_GetViewport(Word self) { return callVia<Viewport*>(k3_00B6FDE0, game::exe::fn::render::viewport, self); }
inline s32 Camera_SetRenderModeAndMask(Word self, Word a1) { return callVia<s32>(k3_00B6FDF0, game::exe::fn::render::BSP_Camera_SetRenderModeAndMask, self, {a1}); }
inline s32 Camera_SetClearFlags(Word self, Word a1) { return callVia<s32>(k3_00B6FE10, game::exe::fn::render::clearFlags, self, {a1}); }
inline s32 Camera_SetClearDepth(Word self, Word a1) { return callVia<s32>(k3_00B6FE20, game::exe::fn::camera::BSP_Camera_SetClearDepth, self, {a1}); }
inline s32 Camera_SetViewMatrix(Word self, Word a1) { return callVia<s32>(k3_00B71490, game::exe::fn::render::setView, self, {a1}); }
inline Camera* CameraPool_AllocateStaticRawSlot() { return callVia<Camera*>(k3_00B71930, game::exe::fn::render::takeCamera, 0); }
inline s32 Camera_SetSystemFogOwner(Word self, Word a1) { return callVia<s32>(k3_00B71940, game::exe::fn::render::BSP_Camera_SetSystemFogOwner, self, {a1}); }
inline s32 Camera_SetViewport(Word self, Word a1) { return callVia<s32>(k3_00B71990, game::exe::fn::render::setViewport, self, {a1}); }
inline Camera* Camera_Construct(Word self, Word a1) { return callVia<Camera*>(k3_00B71A80, game::exe::fn::render::startCamera, self, {a1}); }
inline Object_11* Scene_GetLightingOwner(Word self) { return callVia<Object_11*>(k3_00B72110, game::exe::fn::render::BSP_Scene_GetLightingOwner, self); }
inline DirectionalShadowOwner* Light_GetShadowMapOwner(Word self) { return callVia<DirectionalShadowOwner*>(k3_00B7AAB0, game::exe::fn::render::BSP_Light_GetShadowMapOwner, self); }
inline Object_24* operator_new(Word a1) { return call<Object_24*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 function_C2DFD4(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return call<s32>(game::exe::fn::other::fn_C2DFD4, 0, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline RenderCommandQueue* RenderCommandQueue_GetSingleton(Word self) { return callVia<RenderCommandQueue*>(k3_004C11F0, game::exe::fn::render::commandQueue, self); }
}
}
