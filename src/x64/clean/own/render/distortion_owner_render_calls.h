#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "distortion_owner_render_types.h"

namespace game::render_distortion_owner_render {
inline Ref<Object_19>& g_F8D394 = global<Ref<Object_19>>(game::exe::var::mission::renderer);
inline Ref<FrameObjects>& g_frameObjects = global<Ref<FrameObjects>>(game::exe::var::render::entries);
namespace exe {
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B189F0, game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline s32 FrameTargets_SetColorSurface(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B1FAB0, game::exe::fn::render::colourTarget, self, {a1, a2}); }
inline Object_3* ShadowTextureHolder_GetTexture(Word self) { return callVia<Object_3*>(k3_00B4CB10, game::exe::fn::render::BSP_ShadowTextureHolder_GetTexture, self); }
inline s32 RenderTextureSurfaceOwner_GetPrimarySurface(Word self) { return callVia<s32>(k3_00B4CB20, game::exe::fn::render::BSP_RenderTextureSurfaceOwner_GetPrimarySurface, self); }
inline s32 PostEffect_SetColor0Surface(Word self, Word a1) { return callVia<s32>(k3_00B4CB70, game::exe::fn::render::BSP_PostEffect_SetColor0Surface, self, {a1}); }
inline Material* RenderChild_GetMaterial14(Word self) { return callVia<Material*>(k3_00B4CBA0, game::exe::fn::render::BSP_RenderChild_GetMaterial14, self); }
inline Camera* function_B4CBB0(Word self) { return callVia<Camera*>(k3_00B4CBB0, game::exe::fn::render::fn_B4CBB0, self); }
inline s32 PostEffect_SampleOffsetsGaussBlur5x5(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00B4D980, game::exe::fn::other::BSP_PostEffect_SampleOffsetsGaussBlur5x5, 0, {a1, a2, a3, a4, a5}); }
inline s32 PostEffect_DrawFullscreenPrimitive(Word self, Word a1) { return callVia<s32>(k3_00B4DCC0, game::exe::fn::postEffect::drawFullscreenPrimitive, self, {a1}); }
inline s32 DistortionOwner_ReleaseObjects(Word self) { return callVia<s32>(k3_00B4F030, game::exe::fn::render::release, self); }
inline s32 RenderEntry_Initialize(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callVia<s32>(k3_00B51A20, game::exe::fn::render::BSP_RenderEntry_Initialize, self, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline s32 Camera_SetClearFlags(Word self, Word a1) { return callVia<s32>(k3_00B6FE10, game::exe::fn::render::clearFlags, self, {a1}); }
inline s32 Camera_ExecuteFrameCommand(Word self) { return callVia<s32>(k3_00B71360, game::exe::fn::camera::executeFrameCommand, self); }
inline Object_8* MeshObject_GetElement(Word self, Word a1) { return callVia<Object_8*>(k3_00B732C0, game::exe::fn::effects::part, self, {a1}); }
inline s32 GeneratedModel_GetCurrentType() { return callVia<s32>(k3_00B74310, game::exe::fn::render::modelType, 0); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<MeshObject*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
}
}
