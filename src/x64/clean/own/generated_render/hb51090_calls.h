#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb51090_types.h"

namespace game::hb51090 {
constexpr u32 kText_CalculateAdaptedLum_mshd = 0xD62008;   // "CalculateAdaptedLum.mshd"
constexpr u32 kText_ResampleAvgLumExp_mshd = 0xD62024;   // "ResampleAvgLumExp.mshd"
constexpr u32 kText_ResampleAvgLum_mshd = 0xD6203C;   // "ResampleAvgLum.mshd"
constexpr u32 kText_SampleAvgLum_mshd = 0xD62050;   // "SampleAvgLum.mshd"
constexpr u32 kText_cAdaptationPercent = 0xD61FF4;   // "cAdaptationPercent"
constexpr u32 kText_cSampleOffsets = 0xD5E40C;   // "cSampleOffsets"
constexpr u32 kText_cleartargets_mshd = 0xD5E1D0;   // "cleartargets.mshd"
inline Ref<Object_11>& g_F8D394 = global<Ref<Object_11>>(0xF8D394);
namespace exe {
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline s32 Material_RegisterFloat4ArrayParameter(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xB18AC0, self, {a1, a2, a3}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return call<s32>(0xB18B20, self, {a1, a2}); }
inline s32 ShadowTextureHolder_GetTexture(Word self) { return call<s32>(0xB4CB10, self); }
inline s32 RenderTextureSurfaceOwner_GetPrimarySurface(Word self) { return call<s32>(0xB4CB20, self); }
inline s32 PostEffect_SetColor0Surface(Word self, Word a1) { return call<s32>(0xB4CB70, self, {a1}); }
inline Material* RenderChild_GetMaterial14(Word self) { return call<Material*>(0xB4CBA0, self); }
inline RenderTextureSurfaceOwner* RenderTextureSurfaceOwner_Construct_D61EB8(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<RenderTextureSurfaceOwner*>(0xB4E020, self, {a1, a2, a3, a4, a5, a6}); }
inline RenderChild* PostEffect20h_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<RenderChild*>(k3_00B4E470, 0xB4E470, self, {a1, a2, a3}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
}
}
