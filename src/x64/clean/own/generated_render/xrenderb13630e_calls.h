// xrenderb13630e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb13630e_types.h"

namespace game::xrenderb13630e {
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_MaterialPassRoot = 0xD5E508;   // table of functions
constexpr u32 kTable_RenderResources = 0xD5E480;   // table of functions
constexpr u32 kText_XXXX = 0xD5E460;   // "XXXX"
constexpr u32 kText_black_tga = 0xD5E474;   // "black.tga"
constexpr u32 kText_noise_dds = 0xD5E468;   // "noise.dds"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<D3D9Renderer>& g_F8D394 = global<Ref<D3D9Renderer>>(0xF8D394);
inline Ref<SceneRenderer>& g_F8D39C = global<Ref<SceneRenderer>>(0xF8D39C);
namespace exe {
inline s32 RenderService_InitializeParameters(Word self) { return callVia<s32>(k3_00B0CD80, 0xB0CD80, self); }
inline s32 RenderService_PublishBase(Word self) { return call<s32>(0xB0F020, self); }
inline s32 RenderService_DestroyBase(Word self) { return call<s32>(0xB0F0C0, self); }
inline s32 RenderResources_ReleaseMembers(Word self) { return callVia<s32>(k3_00B0F6E0, 0xB0F6E0, self); }
inline s32 RendererRecord_Destroy(Word self) { return call<s32>(0xB10740, self); }
inline s32 RendererRecords_CopyForward(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B13280, 0xB13280, 0, {a1, a2, a3}); }
inline RendererRecord* RendererRecords_CopyTail(Word a1, Word a2, Word a3) { return call<RendererRecord*>(0xB13630, 0, {a1, a2, a3}); }
inline Object_3* RendererRecords_Erase(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<Object_3*>(0xB14480, self, {a1, a2, a3, a4, a5}); }
inline s32 RendererRecordVector_DestroyStorage(Word self) { return callVia<s32>(k3_00B14500, 0xB14500, self); }
inline s32 SceneRenderer_RenderScene(Word self, Word a1) { return call<s32>(0xB156C0, self, {a1}); }
inline s32 RenderCommand_GetCamera(Word self) { return call<s32>(0xB1BF40, self); }
inline s32 FrameTargets_SetColorSurface(Word self, Word a1, Word a2) { return call<s32>(0xB1FAB0, self, {a1, a2}); }
inline s32 FrameTargets_SetDepthSurface(Word self, Word a1) { return callVia<s32>(k3_00B1FB00, 0xB1FB00, self, {a1}); }
inline FrameTargets* FrameTargets_Construct(Word self) { return callVia<FrameTargets*>(k3_00B1FBB0, 0xB1FBB0, self); }
inline bool D3D9Renderer_CanExecuteCommand(Word self) { return call<bool>(0xB20240, self); }
inline Object_12* CockpitHelper_Construct(Word self) { return callVia<Object_12*>(k3_00B3C800, 0xB3C800, self); }
inline s32 ShaderConstants_GatherAndUploadSystemPrefix(Word self, Word edx_) { return callRegisters<s32>(0xB46A70, self, edx_); }
inline Object_11* RenderServiceTextureHelper_Construct(Word self) { return callVia<Object_11*>(k3_00B52550, 0xB52550, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x432050, self, edx_, {a1, a2}); }
}
}
