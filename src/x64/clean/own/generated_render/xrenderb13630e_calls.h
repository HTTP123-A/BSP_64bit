// xrenderb13630e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb13630e_types.h"

namespace game::xrenderb13630e {
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_MaterialPassRoot = game::exe::var::rdata::rdata_D5E508;   // table of functions
constexpr u32 kTable_RenderResources = game::exe::var::rdata::rdata_D5E480;   // table of functions
constexpr u32 kText_XXXX = game::exe::var::text::XXXX;   // "XXXX"
constexpr u32 kText_black_tga = game::exe::var::text::black_tga;   // "black.tga"
constexpr u32 kText_noise_dds = game::exe::var::text::noise_dds;   // "noise.dds"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<D3D9Renderer>& g_F8D394 = global<Ref<D3D9Renderer>>(game::exe::var::mission::renderer);
inline Ref<SceneRenderer>& g_F8D39C = global<Ref<SceneRenderer>>(game::exe::var::ship::updateSubmarine);
namespace exe {
inline s32 RenderService_InitializeParameters(Word self) { return callVia<s32>(k3_00B0CD80, game::exe::fn::render::BSP_RenderService_InitializeParameters, self); }
inline s32 RenderService_PublishBase(Word self) { return callVia<s32>(k3_00B0F020, game::exe::fn::render::BSP_RenderService_PublishBase, self); }
inline s32 RenderService_DestroyBase(Word self) { return callVia<s32>(k3_00B0F0C0, game::exe::fn::render::BSP_RenderService_DestroyBase, self); }
inline s32 RenderResources_ReleaseMembers(Word self) { return callVia<s32>(k3_00B0F6E0, game::exe::fn::render::BSP_RenderResources_ReleaseMembers, self); }
inline s32 RendererRecord_Destroy(Word self) { return callVia<s32>(k3_00B10740, game::exe::fn::render::BSP_RendererRecord_Destroy, self); }
inline s32 RendererRecords_CopyForward(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B13280, game::exe::fn::render::BSP_RendererRecords_CopyForward, 0, {a1, a2, a3}); }
inline RendererRecord* RendererRecords_CopyTail(Word a1, Word a2, Word a3) { return callVia<RendererRecord*>(k3_00B13630, game::exe::fn::render::BSP_RendererRecords_CopyTail, 0, {a1, a2, a3}); }
inline Object_3* RendererRecords_Erase(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_3*>(k3_00B14480, game::exe::fn::render::BSP_RendererRecords_Erase, self, {a1, a2, a3, a4, a5}); }
inline s32 RendererRecordVector_DestroyStorage(Word self) { return callVia<s32>(k3_00B14500, game::exe::fn::render::BSP_RendererRecordVector_DestroyStorage, self); }
inline s32 SceneRenderer_RenderScene(Word self, Word a1) { return callVia<s32>(k3_00B156C0, game::exe::fn::render::BSP_SceneRenderer_RenderScene, self, {a1}); }
inline s32 RenderCommand_GetCamera(Word self) { return callVia<s32>(k3_00B1BF40, game::exe::fn::render::BSP_RenderCommand_GetCamera, self); }
inline s32 FrameTargets_SetColorSurface(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B1FAB0, game::exe::fn::render::colourTarget, self, {a1, a2}); }
inline s32 FrameTargets_SetDepthSurface(Word self, Word a1) { return callVia<s32>(k3_00B1FB00, game::exe::fn::render::depthTarget, self, {a1}); }
inline FrameTargets* FrameTargets_Construct(Word self) { return callVia<FrameTargets*>(k3_00B1FBB0, game::exe::fn::render::startTargets, self); }
inline bool D3D9Renderer_CanExecuteCommand(Word self) { return callVia<bool>(k3_00B20240, game::exe::fn::render::BSP_D3D9Renderer_CanExecuteCommand, self); }
inline Object_12* CockpitHelper_Construct(Word self) { return callVia<Object_12*>(k3_00B3C800, game::exe::fn::other::BSP_CockpitHelper_Construct, self); }
inline s32 ShaderConstants_GatherAndUploadSystemPrefix(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B46A70, game::exe::fn::shaderConstants::gatherAndUploadSystemPrefix, self, edx_); }
inline Object_11* RenderServiceTextureHelper_Construct(Word self) { return callVia<Object_11*>(k3_00B52550, game::exe::fn::render::BSP_RenderServiceTextureHelper_Construct, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00432050, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, self, edx_, {a1, a2}); }
}
}
