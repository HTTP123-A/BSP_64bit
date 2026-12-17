#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb529a0_types.h"

namespace game::hb529a0 {
inline Ref<Clock>& g_1090AB0 = global<Ref<Clock>>(game::exe::var::timer);
constexpr u32 kText_oldfilm_dust_mshd = game::exe::var::text::oldfilm_dust_mshd;   // "oldfilm_dust.mshd"
namespace exe {
inline Surface* FrameTargets_GetColorSurface(Word self, Word a1) { return callVia<Surface*>(k3_00B1F6D0, game::exe::fn::render::colourOf, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline PostEffect* PostEffect24h_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<PostEffect*>(k3_00B4E840, game::exe::fn::other::BSP_PostEffect24h_Construct, self, {a1, a2, a3}); }
inline u32 PostEffect_GetMaterial(Word self) { return callVia<u32>(k3_00B4CBF0, game::exe::fn::render::BSP_PostEffect_GetMaterial, self); }
inline u32 PostEffect_GetCount(Word self) { return callVia<u32>(k3_00B4CC00, game::exe::fn::other::BSP_PostEffect_GetCount, self); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B189F0, game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline s32 TextureVector24_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B51FC0, game::exe::fn::render::BSP_TextureVector24_Reserve, self, {a1}); }
inline s32 TextureVector12_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B52040, game::exe::fn::render::BSP_TextureVector12_Reserve, self, {a1}); }
inline u32 RandomThreads_NextU32() { return callVia<u32>(k3_00BD2FC0, game::exe::fn::random::bits, 0); }
inline float Random_UniformFloatRange(float low, float high) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, 0, {low, high}); }
inline s32 PostEffectGeometry_PopulateCurrentStream(Word self, Word a1) { return callVia<s32>(k3_00B4D4C0, game::exe::fn::files::BSP_PostEffectGeometry_PopulateCurrentStream, self, {a1}); }
inline s32 PostEffect_SetFrameTarget(Word self, Word a1) { return callVia<s32>(k3_00B4E3D0, game::exe::fn::ai::BSP_PostEffect_SetFrameTarget, self, {a1}); }
inline s32 PostEffect_SubmitCurrentEntry(Word self) { return callVia<s32>(k3_00B4DEF0, game::exe::fn::other::BSP_PostEffect_SubmitCurrentEntry, self); }
}
}
