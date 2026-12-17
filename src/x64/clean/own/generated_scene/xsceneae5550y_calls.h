// xsceneae5550y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneae5550y_types.h"

namespace game::xsceneae5550y {
inline Ref<s32>& g_F8D394 = global<Ref<s32>>(game::exe::var::mission::renderer);
namespace exe {
inline FoliageQuadNode* FoliageQuadNode_Read(Word self, Word a1, Word a2) { return callVia<FoliageQuadNode*>(k3_00AE5550, game::exe::fn::ocean::BSP_FoliageQuadNode_Read, self, {a1, a2}); }
inline s32 ParticleManagerPointers_Resize(Word self, Word a1) { return callVia<s32>(k3_00AF0900, game::exe::fn::effects::BSP_ParticleManagerPointers_Resize, self, {a1}); }
inline s32 GraphicsSingleton_00f8c278_Get(Word self) { return callVia<s32>(k3_00AF0990, game::exe::fn::app::BSP_GraphicsSingleton_00f8c278_Get, self); }
inline bool NativeParticleModel_UpdateVisibility(Word self, Word a1) { return callVia<bool>(k3_00AF6360, game::exe::fn::models::BSP_NativeParticleModel_UpdateVisibility, self, {a1}); }
inline s32 NativeParticleModel_BuildFrameGeometry(Word self, Word a1) { return callVia<s32>(k3_00AF63A0, game::exe::fn::models::BSP_NativeParticleModel_BuildFrameGeometry, self, {a1}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 Camera_GetViewMatrix(Word self) { return callVia<s32>(k3_00B6FCB0, game::exe::fn::cameraInput::viewOfCamera, self); }
inline s32 Camera_GetViewProjectionMatrix(Word self) { return callVia<s32>(k3_00B70490, game::exe::fn::planes::viewOfCamera, self); }
inline s32 NativeCamera_ClassifySphere(Word self, Word a1) { return callVia<s32>(k3_00B71530, game::exe::fn::effects::isInView, self, {a1}); }
inline Object_12* MeshObject_GetElement(Word self, Word a1) { return callVia<Object_12*>(k3_00B732C0, game::exe::fn::effects::part, self, {a1}); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<MeshObject*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
inline Object_14* FrameJobPool_GetSingleton(Word self) { return callVia<Object_14*>(k3_004C1130, game::exe::fn::app::BSP_FrameJobPool_GetSingleton, self); }
inline Object_10* DebugRenderFlags_GetSingleton(Word self) { return callVia<Object_10*>(k3_0051F520, game::exe::fn::hotScene::makeDebugOptions, self); }
}
}
