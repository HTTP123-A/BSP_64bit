#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb529a0_types.h"

namespace game::hb529a0 {
inline Ref<Clock>& g_1090AB0 = global<Ref<Clock>>(0x1090AB0);
constexpr u32 kText_oldfilm_dust_mshd = 0xD620AC;   // "oldfilm_dust.mshd"
namespace exe {
inline Surface* FrameTargets_GetColorSurface(Word self, Word a1) { return call<Surface*>(0xB1F6D0, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline PostEffect* PostEffect24h_Construct(Word self, Word a1, Word a2, Word a3) { return call<PostEffect*>(0xB4E840, self, {a1, a2, a3}); }
inline u32 PostEffect_GetMaterial(Word self) { return call<u32>(0xB4CBF0, self); }
inline u32 PostEffect_GetCount(Word self) { return call<u32>(0xB4CC00, self); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline s32 TextureVector24_Reserve(Word self, Word a1) { return call<s32>(0xB51FC0, self, {a1}); }
inline s32 TextureVector12_Reserve(Word self, Word a1) { return call<s32>(0xB52040, self, {a1}); }
inline u32 RandomThreads_NextU32() { return callVia<u32>(k3_00BD2FC0, 0xBD2FC0, 0); }
inline float Random_UniformFloatRange(float low, float high) { return callFloat(0xBD2F10, 0, {low, high}); }
inline s32 PostEffectGeometry_PopulateCurrentStream(Word self, Word a1) { return call<s32>(0xB4D4C0, self, {a1}); }
inline s32 PostEffect_SetFrameTarget(Word self, Word a1) { return call<s32>(0xB4E3D0, self, {a1}); }
inline s32 PostEffect_SubmitCurrentEntry(Word self) { return callVia<s32>(k3_00B4DEF0, 0xB4DEF0, self); }
}
}
