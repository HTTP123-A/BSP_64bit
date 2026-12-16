// xrenderb0f1c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb0f1c0e_types.h"

namespace game::xrenderb0f1c0e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_SceneRenderer = 0xD5E13C;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_66>& g_F8D394 = global<Ref<Object_66>>(0xF8D394);
inline s32& g_F8D444 = global<s32>(0xF8D444);
inline Ref<Object_67>& g_1090AB0 = global<Ref<Object_67>>(0x1090AB0);
namespace exe {
inline RenderBatchPreparationJob* RenderBatchPreparationJob_ScalarDeletingDestructor(Word self, Word a1) { return callVia<RenderBatchPreparationJob*>(k3_00B0F210, 0xB0F210, self, {a1}); }
inline s32 RenderResources_ReleaseMembers(Word self) { return callVia<s32>(k3_00B0F6E0, 0xB0F6E0, self); }
inline RendererRecord* RendererRecord_Assign(Word self, Word a1) { return callVia<RendererRecord*>(k3_00B13180, 0xB13180, self, {a1}); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline Camera* RenderCommand_GetCamera(Word self) { return call<Camera*>(0xB1BF40, self); }
inline s32 RenderCommandQueue_SetLastCommandMetadata(Word self, Word a1) { return callVia<s32>(k3_00B1CB50, 0xB1CB50, self, {a1}); }
inline s32 RenderCommandQueue_ExecuteAndPopLast(Word self) { return call<s32>(0xB1E6D0, self); }
inline s32 ShadowQueue_AppendCommand(Word self, Word a1, Word a2) { return call<s32>(0xB1EB80, self, {a1, a2}); }
inline s32 RenderCommand_Construct(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xB1F170, self, {a1, a2, a3}); }
inline s32 RenderCommandQueue_SubmitDrawable(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB1F5E0, self, {a1, a2, a3, a4}); }
inline s32 FrameTargets_SetDepthSurface(Word self, Word a1) { return callVia<s32>(k3_00B1FB00, 0xB1FB00, self, {a1}); }
inline Material* RenderChild_GetMaterial14(Word self) { return call<Material*>(0xB4CBA0, self); }
inline s32 RenderServiceTextureHelper_ReleaseAuxiliaries(Word self) { return callVia<s32>(k3_00B52270, 0xB52270, self); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 Camera_SetClearFlags(Word self, Word a1) { return callVia<s32>(k3_00B6FE10, 0xB6FE10, self, {a1}); }
inline s32 Camera_SetExtraClipPlane(Word self, Word a1) { return call<s32>(0xB70410, self, {a1}); }
inline s32 Camera_ClearExtraClipPlane(Word self) { return call<s32>(0xB70470, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline float Vector3f_Length(Word self) { return callFloat(0x419440, self); }
inline ShadowQueue* RenderCommandQueue_GetSingleton(Word self) { return call<ShadowQueue*>(0x4C11F0, self); }
}
}
