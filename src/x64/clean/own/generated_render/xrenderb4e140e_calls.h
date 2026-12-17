// xrenderb4e140e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb4e140e_types.h"

namespace game::xrenderb4e140e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_DistortionOwner = game::exe::var::rdata::rdata_D61F1C;   // table of functions
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_LuminanceOwner = game::exe::var::rdata::rdata_D61FE0;   // table of functions
constexpr u32 kTable_RenderTextureSurfaceOwner = game::exe::var::rdata::rdata_D61EB8;   // table of functions
constexpr u32 kText_DistortCamera = game::exe::var::text::DistortCamera;   // "DistortCamera"
constexpr u32 kText_DistortScene = game::exe::var::text::DistortScene;   // "DistortScene"
constexpr u32 kText_cBumpFadeFactor = game::exe::var::text::cBumpFadeFactor;   // "cBumpFadeFactor"
constexpr u32 kText_cBumpHeight = game::exe::var::text::cBumpHeight;   // "cBumpHeight"
constexpr u32 kText_cRefractionIndex = game::exe::var::text::cRefractionIndex;   // "cRefractionIndex"
constexpr u32 kText_cSampleOffset = game::exe::var::text::cSampleOffset;   // "cSampleOffset"
constexpr u32 kText_cSampleOffsets = game::exe::var::text::cSampleOffsets;   // "cSampleOffsets"
constexpr u32 kText_cSampleWeights = game::exe::var::text::cSampleWeights;   // "cSampleWeights"
constexpr u32 kText_cSceneColorSampleOffset = game::exe::var::text::cSceneColorSampleOffset;   // "cSceneColorSampleOffset"
constexpr u32 kText_cTexelOffset = game::exe::var::text::cTexelOffset;   // "cTexelOffset"
constexpr u32 kText_displace_bump_to_disp_mshd = game::exe::var::text::displace_bump_to_disp_mshd;   // "displace_bump_to_disp.mshd"
constexpr u32 kText_displace_damp_mshd = game::exe::var::text::displace_damp_mshd;   // "displace_damp.mshd"
constexpr u32 kText_dummy_passtrough_mshd = game::exe::var::text::dummy_passtrough_mshd;   // "dummy_passtrough.mshd"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Renderer>& g_F8D394 = global<Ref<Renderer>>(game::exe::var::mission::renderer);
namespace exe {
inline s32 RenderEffectBase_Destroy_D5E140(Word self) { return callVia<s32>(k3_00B0F5E0, game::exe::fn::render::BSP_RenderEffectBase_Destroy_D5E140, self); }
inline s32 Material_RegisterFloat4ArrayParameter(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B18AC0, game::exe::fn::render::floats4, self, {a1, a2, a3}); }
inline s32 Material_RegisterFloat2Parameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18B00, game::exe::fn::material::registerFloat2Parameter, self, {a1, a2}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18B20, game::exe::fn::effects::numberOfMaterial, self, {a1, a2}); }
inline Viewport* Viewport_Construct(Word self) { return callVia<Viewport*>(k3_00B1F850, game::exe::fn::render::startViewport, self); }
inline s32 Viewport_SetDimensions(Word self, Word a1) { return callVia<s32>(k3_00B1F940, game::exe::fn::render::viewportSize, self, {a1}); }
inline s32 FrameTargets_Construct(Word self) { return callVia<s32>(k3_00B1FBB0, game::exe::fn::render::startTargets, self); }
inline bool Renderer_CheckPostBlendRenderTarget(Word self, Word a1) { return callVia<bool>(k3_00B20160, game::exe::fn::render::BSP_Renderer_CheckPostBlendRenderTarget, self, {a1}); }
inline Object_12* ShadowTextureHolder_GetTexture(Word self) { return callVia<Object_12*>(k3_00B4CB10, game::exe::fn::render::BSP_ShadowTextureHolder_GetTexture, self); }
inline s32 RenderTextureSurfaceOwner_GetPrimarySurface(Word self) { return callVia<s32>(k3_00B4CB20, game::exe::fn::render::BSP_RenderTextureSurfaceOwner_GetPrimarySurface, self); }
inline s32 PostEffect_SetColor0Surface(Word self, Word a1) { return callVia<s32>(k3_00B4CB70, game::exe::fn::render::BSP_PostEffect_SetColor0Surface, self, {a1}); }
inline Material* RenderChild_GetMaterial14(Word self) { return callVia<Material*>(k3_00B4CBA0, game::exe::fn::render::BSP_RenderChild_GetMaterial14, self); }
inline ShadowTextureHolder* RenderTextureSurfaceOwner_Construct_D61EB8(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<ShadowTextureHolder*>(k3_00B4E020, game::exe::fn::render::BSP_RenderTextureSurfaceOwner_Construct_D61EB8, self, {a1, a2, a3, a4, a5, a6}); }
inline RenderChild* PostEffect20h_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<RenderChild*>(k3_00B4E470, game::exe::fn::other::BSP_PostEffect20h_Construct, self, {a1, a2, a3}); }
inline s32 DistortionRecords_Resize8(Word self, Word a1) { return callVia<s32>(k3_00B4EE20, game::exe::fn::other::BSP_DistortionRecords_Resize8, self, {a1}); }
inline s32 DistortionOwner_ClearResources_D61F1C(Word self) { return callVia<s32>(k3_00B4EE70, game::exe::fn::files::BSP_DistortionOwner_ClearResources_D61F1C, self); }
inline s32 TextureVector24_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B51FC0, game::exe::fn::render::BSP_TextureVector24_Reserve, self, {a1}); }
inline s32 TextureVector12_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B52040, game::exe::fn::render::BSP_TextureVector12_Reserve, self, {a1}); }
inline Object_5* Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<Object_5*>(game::exe::fn::ship::initModel, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 CameraPool_AllocateStaticRawSlot() { return callVia<s32>(k3_00B71930, game::exe::fn::render::takeCamera, 0); }
inline s32 Camera_SetViewport(Word self, Word a1) { return callVia<s32>(k3_00B71990, game::exe::fn::render::setViewport, self, {a1}); }
inline Camera* Camera_Construct(Word self, Word a1) { return callVia<Camera*>(k3_00B71A80, game::exe::fn::render::startCamera, self, {a1}); }
inline s32 NativeScene_Construct(Word self, Word a1) { return callVia<s32>(k3_00B724E0, game::exe::fn::other::BSP_NativeScene_Construct, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
}
}
