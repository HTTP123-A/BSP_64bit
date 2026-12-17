#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb51090_types.h"

namespace game::hb51090 {
constexpr u32 kText_CalculateAdaptedLum_mshd = game::exe::var::text::CalculateAdaptedLum_mshd;   // "CalculateAdaptedLum.mshd"
constexpr u32 kText_ResampleAvgLumExp_mshd = game::exe::var::text::ResampleAvgLumExp_mshd;   // "ResampleAvgLumExp.mshd"
constexpr u32 kText_ResampleAvgLum_mshd = game::exe::var::text::ResampleAvgLum_mshd;   // "ResampleAvgLum.mshd"
constexpr u32 kText_SampleAvgLum_mshd = game::exe::var::text::SampleAvgLum_mshd;   // "SampleAvgLum.mshd"
constexpr u32 kText_cAdaptationPercent = game::exe::var::text::cAdaptationPercent;   // "cAdaptationPercent"
constexpr u32 kText_cSampleOffsets = game::exe::var::text::cSampleOffsets;   // "cSampleOffsets"
constexpr u32 kText_cleartargets_mshd = game::exe::var::text::cleartargets_mshd;   // "cleartargets.mshd"
inline Ref<Object_11>& g_F8D394 = global<Ref<Object_11>>(game::exe::var::mission::renderer);
namespace exe {
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B189F0, game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline s32 Material_RegisterFloat4ArrayParameter(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B18AC0, game::exe::fn::render::floats4, self, {a1, a2, a3}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18B20, game::exe::fn::effects::numberOfMaterial, self, {a1, a2}); }
inline s32 ShadowTextureHolder_GetTexture(Word self) { return callVia<s32>(k3_00B4CB10, game::exe::fn::render::BSP_ShadowTextureHolder_GetTexture, self); }
inline s32 RenderTextureSurfaceOwner_GetPrimarySurface(Word self) { return callVia<s32>(k3_00B4CB20, game::exe::fn::render::BSP_RenderTextureSurfaceOwner_GetPrimarySurface, self); }
inline s32 PostEffect_SetColor0Surface(Word self, Word a1) { return callVia<s32>(k3_00B4CB70, game::exe::fn::render::BSP_PostEffect_SetColor0Surface, self, {a1}); }
inline Material* RenderChild_GetMaterial14(Word self) { return callVia<Material*>(k3_00B4CBA0, game::exe::fn::render::BSP_RenderChild_GetMaterial14, self); }
inline RenderTextureSurfaceOwner* RenderTextureSurfaceOwner_Construct_D61EB8(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<RenderTextureSurfaceOwner*>(k3_00B4E020, game::exe::fn::render::BSP_RenderTextureSurfaceOwner_Construct_D61EB8, self, {a1, a2, a3, a4, a5, a6}); }
inline RenderChild* PostEffect20h_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<RenderChild*>(k3_00B4E470, game::exe::fn::other::BSP_PostEffect20h_Construct, self, {a1, a2, a3}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
}
}
