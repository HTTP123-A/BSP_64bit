// xrenderb3c4c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb3c4c0e_types.h"

namespace game::xrenderb3c4c0e {
constexpr u32 kTable_CockpitHelper = 0xD61854;   // table of functions
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_RenderSingleton0108FED8 = 0xD61844;   // table of functions
constexpr u32 kText_CockpitCamera = 0xD6185C;   // "CockpitCamera"
inline Ref<Object_12>& g_F8BBF0 = global<Ref<Object_12>>(0xF8BBF0);
namespace exe {
inline s32 DirectionalShadowOwner_RenderSingleView(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A8E180, 0xA8E180, self, {a1, a2, a3, a4}); }
inline s32 RenderCommandQueue_ExecuteAndPopLast(Word self) { return call<s32>(0xB1E6D0, self); }
inline s32 RenderCommandQueue_SubmitDrawable(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB1F5E0, self, {a1, a2, a3, a4}); }
inline s32 Viewport_GetSize(Word self) { return call<s32>(0xB1F740, self); }
inline Object_9* Viewport_Construct(Word self) { return callVia<Object_9*>(k3_00B1F850, 0xB1F850, self); }
inline s32 Viewport_SetDimensions(Word self, Word a1) { return callVia<s32>(k3_00B1F940, 0xB1F940, self, {a1}); }
inline s32 TextureSurfaceCache_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B3D9B0, 0xB3D9B0, self, {a1}); }
inline s32 SingletonLifetimeClient_Construct(Word self) { return callVia<s32>(k3_00B61C70, 0xB61C70, self); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 Camera_SetFieldOfView(Word self, Word a1) { return call<s32>(0xB6FBB0, self, {a1}); }
inline s32 Camera_SetAspectRatio(Word self, Word a1) { return callVia<s32>(k3_00B6FBD0, 0xB6FBD0, self, {a1}); }
inline s32 Camera_SetNearPlane(Word self, Word a1) { return call<s32>(0xB6FBF0, self, {a1}); }
inline s32 Camera_SetFarPlane(Word self, Word a1) { return call<s32>(0xB6FC10, self, {a1}); }
inline s32 Camera_GetViewMatrix(Word self) { return call<s32>(0xB6FCB0, self); }
inline Viewport* Camera_GetViewport(Word self) { return call<Viewport*>(0xB6FDE0, self); }
inline s32 Camera_SetRenderModeAndMask(Word self, Word a1) { return call<s32>(0xB6FDF0, self, {a1}); }
inline s32 Camera_SetClearFlags(Word self, Word a1) { return callVia<s32>(k3_00B6FE10, 0xB6FE10, self, {a1}); }
inline s32 Camera_SetClearDepth(Word self, Word a1) { return callVia<s32>(k3_00B6FE20, 0xB6FE20, self, {a1}); }
inline s32 Camera_SetViewMatrix(Word self, Word a1) { return call<s32>(0xB71490, self, {a1}); }
inline Camera* CameraPool_AllocateStaticRawSlot() { return call<Camera*>(0xB71930, 0); }
inline s32 Camera_SetSystemFogOwner(Word self, Word a1) { return call<s32>(0xB71940, self, {a1}); }
inline s32 Camera_SetViewport(Word self, Word a1) { return call<s32>(0xB71990, self, {a1}); }
inline Camera* Camera_Construct(Word self, Word a1) { return call<Camera*>(0xB71A80, self, {a1}); }
inline Object_11* Scene_GetLightingOwner(Word self) { return call<Object_11*>(0xB72110, self); }
inline DirectionalShadowOwner* Light_GetShadowMapOwner(Word self) { return call<DirectionalShadowOwner*>(0xB7AAB0, self); }
inline Object_24* operator_new(Word a1) { return call<Object_24*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 function_C2DFD4(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return call<s32>(0xC2DFD4, 0, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline RenderCommandQueue* RenderCommandQueue_GetSingleton(Word self) { return call<RenderCommandQueue*>(0x4C11F0, self); }
}
}
