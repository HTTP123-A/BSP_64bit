#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ha8e860_types.h"

namespace game::ha8e860 {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kText_SHBU = game::exe::var::text::SHBU;   // "SHBU"
inline Ref<Object_6>& g_F8BBF0 = global<Ref<Object_6>>(game::exe::var::data::waterRenderer);
inline Ref<FoliageSystem>& g_F8C210 = global<Ref<FoliageSystem>>(game::exe::var::hotScene::detailOptions);
namespace exe {
inline s32 ShadowOwner_BuildViewportMatrix(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A8AAA0, game::exe::fn::render::BSP_ShadowOwner_BuildViewportMatrix, self, {a1, a2}); }
inline void DirectionalShadow_FitSingleView_Provisional(Word self, Word a1, Word a2, Word a3) { callVia<u32>(k3_00A8AEB0, game::exe::fn::render::BSP_DirectionalShadow_FitSingleView_Provisional, self, {a1, a2, a3}); }
inline void FoliageSystem_RenderForCamera_Provisional(Word self, Word scene, float a2) { callVia<u32>(k3_00AD7A30, game::exe::fn::render::BSP_FoliageSystem_RenderForCamera_Provisional, self, {scene, a2}); }
inline void RenderCommandQueue_SetLastCommandMetadata(Word self, Word a1) { callVia<u32>(k3_00B1CB50, game::exe::fn::render::BSP_RenderCommandQueue_SetLastCommandMetadata, self, {a1}); }
inline void RenderCommandQueue_SubmitScene(Word self, Word a1, Word camera, Word a3, const String& tag) { callVia<u32>(k3_00B1F4D0, game::exe::fn::render::submitScene, self, {a1, camera, a3, tag.length, tag.characters}); }
inline void Camera_SetViewport(Word self, Word a1) { callVia<u32>(k3_00B71990, game::exe::fn::render::setViewport, self, {a1}); }
inline void Matrix_Copy4x4X87(Word self, Word a1) { callVia<u32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<s32>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline void NativeString_Assign(Word self, Word a1) { callVia<u32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline RenderCommandQueue* RenderCommandQueue_GetSingleton() { return callVia<RenderCommandQueue*>(k3_004C11F0, game::exe::fn::render::commandQueue, 0); }
}
}
