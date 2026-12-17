// xrenderb52400e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb52400e_types.h"

namespace game::xrenderb52400e {
constexpr u32 kTable_BloomOwner = game::exe::var::rdata::rdata_D62150;   // table of functions
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_RenderServiceTextureHelper = game::exe::var::rdata::rdata_D62074;   // table of functions
constexpr u32 kTable_ShaderSampler = game::exe::var::rdata::rdata_D621F4;   // table of functions
constexpr u32 kText_brightpassfilter_mshd = game::exe::var::text::brightpassfilter_mshd;   // "brightpassfilter.mshd"
constexpr u32 kText_cBrightPassOffset = game::exe::var::text::cBrightPassOffset;   // "cBrightPassOffset"
constexpr u32 kText_cBrightPassTreshold = game::exe::var::text::cBrightPassTreshold;   // "cBrightPassTreshold"
constexpr u32 kText_cInvTextureSize = game::exe::var::text::cInvTextureSize;   // "cInvTextureSize"
constexpr u32 kText_cMaxLuminance = game::exe::var::text::cMaxLuminance;   // "cMaxLuminance"
constexpr u32 kText_cMiddleGray = game::exe::var::text::cMiddleGray;   // "cMiddleGray"
constexpr u32 kText_cMinLuminance = game::exe::var::text::cMinLuminance;   // "cMinLuminance"
constexpr u32 kText_cSampleOffsets = game::exe::var::text::cSampleOffsets;   // "cSampleOffsets"
constexpr u32 kText_csikok_tga = game::exe::var::text::csikok_tga;   // "csikok.tga"
constexpr u32 kText_downscale2x2_mshd = game::exe::var::text::downscale2x2_mshd;   // "downscale2x2.mshd"
constexpr u32 kText_downscale4x4_mshd = game::exe::var::text::downscale4x4_mshd;   // "downscale4x4.mshd"
constexpr u32 kText_downscale_depth_mshd = game::exe::var::text::downscale_depth_mshd;   // "downscale_depth.mshd"
constexpr u32 kText_kosz_01_tga = game::exe::var::text::kosz_01_tga;   // "kosz_01.tga"
constexpr u32 kText_splotch_tga = game::exe::var::text::splotch_tga;   // "splotch.tga"
constexpr u32 kText_szor_01_tga = game::exe::var::text::szor_01_tga;   // "szor_01.tga"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_30>& g_F8D394 = global<Ref<Object_30>>(game::exe::var::mission::renderer);
inline Ref<Object_18>& g_109CF04 = global<Ref<Object_18>>(game::exe::var::application);
namespace exe {
inline s32 RenderEffectBase_Destroy_D5E140(Word self) { return callVia<s32>(k3_00B0F5E0, game::exe::fn::render::BSP_RenderEffectBase_Destroy_D5E140, self); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B189F0, game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline s32 Material_RegisterFloat4ArrayParameter(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B18AC0, game::exe::fn::render::floats4, self, {a1, a2, a3}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18B20, game::exe::fn::effects::numberOfMaterial, self, {a1, a2}); }
inline s32 RenderBatchPool_GetSingleton(Word self) { return callVia<s32>(k3_00B1E870, game::exe::fn::render::BSP_RenderBatchPool_GetSingleton, self); }
inline s32 ShaderStatePairs_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B40CF0, game::exe::fn::render::BSP_ShaderStatePairs_Reserve, self, {a1}); }
inline Object_15* ShadowTextureHolder_GetTexture(Word self) { return callVia<Object_15*>(k3_00B4CB10, game::exe::fn::render::BSP_ShadowTextureHolder_GetTexture, self); }
inline s32 RenderTextureSurfaceOwner_GetPrimarySurface(Word self) { return callVia<s32>(k3_00B4CB20, game::exe::fn::render::BSP_RenderTextureSurfaceOwner_GetPrimarySurface, self); }
inline s32 PostEffect_SetColor0Surface(Word self, Word a1) { return callVia<s32>(k3_00B4CB70, game::exe::fn::render::BSP_PostEffect_SetColor0Surface, self, {a1}); }
inline Material* RenderChild_GetMaterial14(Word self) { return callVia<Material*>(k3_00B4CBA0, game::exe::fn::render::BSP_RenderChild_GetMaterial14, self); }
inline s32 Downscale2x2_WriteSampleOffsets(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B4CD30, game::exe::fn::other::BSP_Downscale2x2_WriteSampleOffsets, 0, {a1, a2, a3}); }
inline s32 PostEffect_SampleOffsetsBloom15(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00B4D500, game::exe::fn::other::BSP_PostEffect_SampleOffsetsBloom15, 0, {a1, a2, a3, a4, a5, a6}); }
inline s32 PostEffect_SampleOffsetsGaussBlur5x5(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00B4D980, game::exe::fn::other::BSP_PostEffect_SampleOffsetsGaussBlur5x5, 0, {a1, a2, a3, a4, a5}); }
inline s32 PostEffect_DrawFullscreenPrimitive(Word self, Word a1) { return callVia<s32>(k3_00B4DCC0, game::exe::fn::postEffect::drawFullscreenPrimitive, self, {a1}); }
inline RenderTextureSurfaceOwner* RenderTextureSurfaceOwner_Construct_D61EB8(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<RenderTextureSurfaceOwner*>(k3_00B4E020, game::exe::fn::render::BSP_RenderTextureSurfaceOwner_Construct_D61EB8, self, {a1, a2, a3, a4, a5, a6}); }
inline RenderChild* PostEffect20h_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<RenderChild*>(k3_00B4E470, game::exe::fn::other::BSP_PostEffect20h_Construct, self, {a1, a2, a3}); }
inline s32 TextureVector24_Resize(Word self, Word a1) { return callVia<s32>(k3_00B52170, game::exe::fn::render::BSP_TextureVector24_Resize, self, {a1}); }
inline s32 TextureVector12_Resize(Word self, Word a1) { return callVia<s32>(k3_00B521E0, game::exe::fn::render::BSP_TextureVector12_Resize, self, {a1}); }
inline s32 RenderServiceTextureHelper_ReleaseAuxiliaries(Word self) { return callVia<s32>(k3_00B52270, game::exe::fn::render::BSP_RenderServiceTextureHelper_ReleaseAuxiliarie, self); }
inline s32 RenderBatchPool_AppendDeadSlot(Word self, Word a1) { return callVia<s32>(k3_00B555E0, game::exe::fn::render::BSP_RenderBatchPool_AppendDeadSlot, self, {a1}); }
inline s32 ShaderStateList_DestroyAndReturn(Word self) { return callVia<s32>(k3_00B56DE0, game::exe::fn::render::BSP_ShaderStateList_DestroyAndReturn, self); }
inline s32 ShaderStateListPool_ReturnGlobalSlot(Word self) { return callVia<s32>(k3_00B623C0, game::exe::fn::render::BSP_ShaderStateListPool_ReturnGlobalSlot, self); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
}
}
