#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb54f90_types.h"

namespace game::hb54f90 {
constexpr u32 kText_bloom_mshd = 0xD62164;   // "bloom.mshd"
constexpr u32 kText_blur5x5_mshd = 0xD62180;   // "blur5x5.mshd"
constexpr u32 kText_cSampleOffsets = 0xD5E40C;   // "cSampleOffsets"
constexpr u32 kText_cSampleWeights = 0xD61FAC;   // "cSampleWeights"
constexpr u32 kText_cTextureOffset = 0xD62170;   // "cTextureOffset"
namespace exe {
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline s32 Material_RegisterFloat4ArrayParameter(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xB18AC0, self, {a1, a2, a3}); }
inline Object_6* ShadowTextureHolder_GetTexture(Word self) { return call<Object_6*>(0xB4CB10, self); }
inline Material* RenderChild_GetMaterial14(Word self) { return call<Material*>(0xB4CBA0, self); }
inline ShadowTextureHolder* RenderTextureSurfaceOwner_Construct_D61EB8(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<ShadowTextureHolder*>(0xB4E020, self, {a1, a2, a3, a4, a5, a6}); }
inline RenderChild* PostEffect20h_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<RenderChild*>(k3_00B4E470, 0xB4E470, self, {a1, a2, a3}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
}
}
