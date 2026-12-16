// xsceneae5550y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneae5550y_types.h"

namespace game::xsceneae5550y {
inline Ref<s32>& g_F8D394 = global<Ref<s32>>(0xF8D394);
namespace exe {
inline FoliageQuadNode* FoliageQuadNode_Read(Word self, Word a1, Word a2) { return call<FoliageQuadNode*>(0xAE5550, self, {a1, a2}); }
inline s32 ParticleManagerPointers_Resize(Word self, Word a1) { return call<s32>(0xAF0900, self, {a1}); }
inline s32 GraphicsSingleton_00f8c278_Get(Word self) { return call<s32>(0xAF0990, self); }
inline bool NativeParticleModel_UpdateVisibility(Word self, Word a1) { return call<bool>(0xAF6360, self, {a1}); }
inline s32 NativeParticleModel_BuildFrameGeometry(Word self, Word a1) { return call<s32>(0xAF63A0, self, {a1}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 Camera_GetViewMatrix(Word self) { return call<s32>(0xB6FCB0, self); }
inline s32 Camera_GetViewProjectionMatrix(Word self) { return callVia<s32>(k3_00B70490, 0xB70490, self); }
inline s32 NativeCamera_ClassifySphere(Word self, Word a1) { return call<s32>(0xB71530, self, {a1}); }
inline Object_12* MeshObject_GetElement(Word self, Word a1) { return call<Object_12*>(0xB732C0, self, {a1}); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return call<MeshObject*>(0xB74640, self, {a1}); }
inline Object_14* FrameJobPool_GetSingleton(Word self) { return call<Object_14*>(0x4C1130, self); }
inline Object_10* DebugRenderFlags_GetSingleton(Word self) { return call<Object_10*>(0x51F520, self); }
}
}
