#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb4f1c0_types.h"

namespace game::hb4f1c0 {
inline Ref<Object_19>& g_F8D394 = global<Ref<Object_19>>(0xF8D394);
inline Ref<FrameObjects>& g_frameObjects = global<Ref<FrameObjects>>(0x108FE88);
namespace exe {
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline s32 FrameTargets_SetColorSurface(Word self, Word a1, Word a2) { return call<s32>(0xB1FAB0, self, {a1, a2}); }
inline Object_3* ShadowTextureHolder_GetTexture(Word self) { return call<Object_3*>(0xB4CB10, self); }
inline s32 RenderTextureSurfaceOwner_GetPrimarySurface(Word self) { return call<s32>(0xB4CB20, self); }
inline s32 PostEffect_SetColor0Surface(Word self, Word a1) { return call<s32>(0xB4CB70, self, {a1}); }
inline Material* RenderChild_GetMaterial14(Word self) { return call<Material*>(0xB4CBA0, self); }
inline Camera* function_B4CBB0(Word self) { return call<Camera*>(0xB4CBB0, self); }
inline s32 PostEffect_SampleOffsetsGaussBlur5x5(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xB4D980, 0, {a1, a2, a3, a4, a5}); }
inline s32 PostEffect_DrawFullscreenPrimitive(Word self, Word a1) { return call<s32>(0xB4DCC0, self, {a1}); }
inline s32 DistortionOwner_ReleaseObjects(Word self) { return call<s32>(0xB4F030, self); }
inline s32 RenderEntry_Initialize(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return call<s32>(0xB51A20, self, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline s32 Camera_SetClearFlags(Word self, Word a1) { return callVia<s32>(k3_00B6FE10, 0xB6FE10, self, {a1}); }
inline s32 Camera_ExecuteFrameCommand(Word self) { return call<s32>(0xB71360, self); }
inline Object_8* MeshObject_GetElement(Word self, Word a1) { return call<Object_8*>(0xB732C0, self, {a1}); }
inline s32 GeneratedModel_GetCurrentType() { return call<s32>(0xB74310, 0); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return call<MeshObject*>(0xB74640, self, {a1}); }
}
}
