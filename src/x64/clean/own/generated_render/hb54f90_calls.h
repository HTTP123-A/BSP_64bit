#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb54f90_types.h"

namespace game::hb54f90 {
constexpr u32 kText_bloom_mshd = game::exe::var::text::bloom_mshd;   // "bloom.mshd"
constexpr u32 kText_blur5x5_mshd = game::exe::var::text::blur5x5_mshd;   // "blur5x5.mshd"
constexpr u32 kText_cSampleOffsets = game::exe::var::text::cSampleOffsets;   // "cSampleOffsets"
constexpr u32 kText_cSampleWeights = game::exe::var::text::cSampleWeights;   // "cSampleWeights"
constexpr u32 kText_cTextureOffset = game::exe::var::text::cTextureOffset;   // "cTextureOffset"
namespace exe {
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B189F0, game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline s32 Material_RegisterFloat4ArrayParameter(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B18AC0, game::exe::fn::render::floats4, self, {a1, a2, a3}); }
inline Object_6* ShadowTextureHolder_GetTexture(Word self) { return callVia<Object_6*>(k3_00B4CB10, game::exe::fn::render::BSP_ShadowTextureHolder_GetTexture, self); }
inline Material* RenderChild_GetMaterial14(Word self) { return callVia<Material*>(k3_00B4CBA0, game::exe::fn::render::BSP_RenderChild_GetMaterial14, self); }
inline ShadowTextureHolder* RenderTextureSurfaceOwner_Construct_D61EB8(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<ShadowTextureHolder*>(k3_00B4E020, game::exe::fn::render::BSP_RenderTextureSurfaceOwner_Construct_D61EB8, self, {a1, a2, a3, a4, a5, a6}); }
inline RenderChild* PostEffect20h_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<RenderChild*>(k3_00B4E470, game::exe::fn::other::BSP_PostEffect20h_Construct, self, {a1, a2, a3}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
}
}
