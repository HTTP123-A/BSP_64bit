// xrenderb0f1c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb0f1c0e_types.h"

namespace game::xrenderb0f1c0e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_SceneRenderer = game::exe::var::rdata::rdata_D5E13C;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_66>& g_F8D394 = global<Ref<Object_66>>(game::exe::var::mission::renderer);
inline s32& g_F8D444 = global<s32>(game::exe::var::data::data_F8D444);
inline Ref<Object_67>& g_1090AB0 = global<Ref<Object_67>>(game::exe::var::timer);
namespace exe {
inline RenderBatchPreparationJob* RenderBatchPreparationJob_ScalarDeletingDestructor(Word self, Word a1) { return callVia<RenderBatchPreparationJob*>(k3_00B0F210, game::exe::fn::render::BSP_RenderBatchPreparationJob_ScalarDeletingDest, self, {a1}); }
inline s32 RenderResources_ReleaseMembers(Word self) { return callVia<s32>(k3_00B0F6E0, game::exe::fn::render::BSP_RenderResources_ReleaseMembers, self); }
inline RendererRecord* RendererRecord_Assign(Word self, Word a1) { return callVia<RendererRecord*>(k3_00B13180, game::exe::fn::render::BSP_RendererRecord_Assign, self, {a1}); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B189F0, game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline Camera* RenderCommand_GetCamera(Word self) { return callVia<Camera*>(k3_00B1BF40, game::exe::fn::render::BSP_RenderCommand_GetCamera, self); }
inline s32 RenderCommandQueue_SetLastCommandMetadata(Word self, Word a1) { return callVia<s32>(k3_00B1CB50, game::exe::fn::render::BSP_RenderCommandQueue_SetLastCommandMetadata, self, {a1}); }
inline s32 RenderCommandQueue_ExecuteAndPopLast(Word self) { return callVia<s32>(k3_00B1E6D0, game::exe::fn::render::BSP_RenderCommandQueue_ExecuteAndPopLast, self); }
inline s32 ShadowQueue_AppendCommand(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B1EB80, game::exe::fn::render::BSP_ShadowQueue_AppendCommand, self, {a1, a2}); }
inline s32 RenderCommand_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B1F170, game::exe::fn::render::BSP_RenderCommand_Construct, self, {a1, a2, a3}); }
inline s32 RenderCommandQueue_SubmitDrawable(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00B1F5E0, game::exe::fn::render::BSP_RenderCommandQueue_SubmitDrawable, self, {a1, a2, a3, a4}); }
inline s32 FrameTargets_SetDepthSurface(Word self, Word a1) { return callVia<s32>(k3_00B1FB00, game::exe::fn::render::depthTarget, self, {a1}); }
inline Material* RenderChild_GetMaterial14(Word self) { return callVia<Material*>(k3_00B4CBA0, game::exe::fn::render::BSP_RenderChild_GetMaterial14, self); }
inline s32 RenderServiceTextureHelper_ReleaseAuxiliaries(Word self) { return callVia<s32>(k3_00B52270, game::exe::fn::render::BSP_RenderServiceTextureHelper_ReleaseAuxiliarie, self); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 Camera_SetClearFlags(Word self, Word a1) { return callVia<s32>(k3_00B6FE10, game::exe::fn::render::clearFlags, self, {a1}); }
inline s32 Camera_SetExtraClipPlane(Word self, Word a1) { return callVia<s32>(k3_00B70410, game::exe::fn::planes::BSP_Camera_SetExtraClipPlane, self, {a1}); }
inline s32 Camera_ClearExtraClipPlane(Word self) { return callVia<s32>(k3_00B70470, game::exe::fn::planes::BSP_Camera_ClearExtraClipPlane, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline float Vector3f_Length(Word self) { return callFloatVia(k3_00419440, game::exe::fn::other::BSP_Vector3f_Length, self); }
inline ShadowQueue* RenderCommandQueue_GetSingleton(Word self) { return callVia<ShadowQueue*>(k3_004C11F0, game::exe::fn::render::commandQueue, self); }
}
}
