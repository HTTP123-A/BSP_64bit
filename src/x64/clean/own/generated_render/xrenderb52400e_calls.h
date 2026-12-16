// xrenderb52400e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb52400e_types.h"

namespace game::xrenderb52400e {
constexpr u32 kTable_BloomOwner = 0xD62150;   // table of functions
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_RenderServiceTextureHelper = 0xD62074;   // table of functions
constexpr u32 kTable_ShaderSampler = 0xD621F4;   // table of functions
constexpr u32 kText_brightpassfilter_mshd = 0xD62138;   // "brightpassfilter.mshd"
constexpr u32 kText_cBrightPassOffset = 0xD62110;   // "cBrightPassOffset"
constexpr u32 kText_cBrightPassTreshold = 0xD62124;   // "cBrightPassTreshold"
constexpr u32 kText_cInvTextureSize = 0xD620D8;   // "cInvTextureSize"
constexpr u32 kText_cMaxLuminance = 0xD5E3B0;   // "cMaxLuminance"
constexpr u32 kText_cMiddleGray = 0xD5E3F0;   // "cMiddleGray"
constexpr u32 kText_cMinLuminance = 0xD5E3C0;   // "cMinLuminance"
constexpr u32 kText_cSampleOffsets = 0xD5E40C;   // "cSampleOffsets"
constexpr u32 kText_csikok_tga = 0xD62088;   // "csikok.tga"
constexpr u32 kText_downscale2x2_mshd = 0xD620FC;   // "downscale2x2.mshd"
constexpr u32 kText_downscale4x4_mshd = 0xD620E8;   // "downscale4x4.mshd"
constexpr u32 kText_downscale_depth_mshd = 0xD620C0;   // "downscale_depth.mshd"
constexpr u32 kText_kosz_01_tga = 0xD620A0;   // "kosz_01.tga"
constexpr u32 kText_splotch_tga = 0xD6207C;   // "splotch.tga"
constexpr u32 kText_szor_01_tga = 0xD62094;   // "szor_01.tga"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_30>& g_F8D394 = global<Ref<Object_30>>(0xF8D394);
inline Ref<Object_18>& g_109CF04 = global<Ref<Object_18>>(0x109CF04);
namespace exe {
inline s32 RenderEffectBase_Destroy_D5E140(Word self) { return callVia<s32>(k3_00B0F5E0, 0xB0F5E0, self); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline s32 Material_RegisterFloat4ArrayParameter(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xB18AC0, self, {a1, a2, a3}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return call<s32>(0xB18B20, self, {a1, a2}); }
inline s32 RenderBatchPool_GetSingleton(Word self) { return call<s32>(0xB1E870, self); }
inline s32 ShaderStatePairs_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B40CF0, 0xB40CF0, self, {a1}); }
inline Object_15* ShadowTextureHolder_GetTexture(Word self) { return call<Object_15*>(0xB4CB10, self); }
inline s32 RenderTextureSurfaceOwner_GetPrimarySurface(Word self) { return call<s32>(0xB4CB20, self); }
inline s32 PostEffect_SetColor0Surface(Word self, Word a1) { return call<s32>(0xB4CB70, self, {a1}); }
inline Material* RenderChild_GetMaterial14(Word self) { return call<Material*>(0xB4CBA0, self); }
inline s32 Downscale2x2_WriteSampleOffsets(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B4CD30, 0xB4CD30, 0, {a1, a2, a3}); }
inline s32 PostEffect_SampleOffsetsBloom15(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0xB4D500, 0, {a1, a2, a3, a4, a5, a6}); }
inline s32 PostEffect_SampleOffsetsGaussBlur5x5(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xB4D980, 0, {a1, a2, a3, a4, a5}); }
inline s32 PostEffect_DrawFullscreenPrimitive(Word self, Word a1) { return call<s32>(0xB4DCC0, self, {a1}); }
inline RenderTextureSurfaceOwner* RenderTextureSurfaceOwner_Construct_D61EB8(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<RenderTextureSurfaceOwner*>(0xB4E020, self, {a1, a2, a3, a4, a5, a6}); }
inline RenderChild* PostEffect20h_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<RenderChild*>(k3_00B4E470, 0xB4E470, self, {a1, a2, a3}); }
inline s32 TextureVector24_Resize(Word self, Word a1) { return callVia<s32>(k3_00B52170, 0xB52170, self, {a1}); }
inline s32 TextureVector12_Resize(Word self, Word a1) { return callVia<s32>(k3_00B521E0, 0xB521E0, self, {a1}); }
inline s32 RenderServiceTextureHelper_ReleaseAuxiliaries(Word self) { return callVia<s32>(k3_00B52270, 0xB52270, self); }
inline s32 RenderBatchPool_AppendDeadSlot(Word self, Word a1) { return call<s32>(0xB555E0, self, {a1}); }
inline s32 ShaderStateList_DestroyAndReturn(Word self) { return callVia<s32>(k3_00B56DE0, 0xB56DE0, self); }
inline s32 ShaderStateListPool_ReturnGlobalSlot(Word self) { return call<s32>(0xB623C0, self); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
}
}
