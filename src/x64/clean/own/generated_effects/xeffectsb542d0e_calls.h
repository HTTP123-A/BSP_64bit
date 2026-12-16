// xeffectsb542d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsb542d0e_types.h"

namespace game::xeffectsb542d0e {
constexpr u32 kText_blendparticles_mshd = 0xD5E41C;   // "blendparticles.mshd"
constexpr u32 kText_cSampleOffsets = 0xD5E40C;   // "cSampleOffsets"
namespace exe {
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline s32 Material_RegisterFloat4ArrayParameter(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xB18AC0, self, {a1, a2, a3}); }
inline s32 RenderTextureSurfaceOwner_GetPrimarySurface(Word self) { return call<s32>(0xB4CB20, self); }
inline s32 PostEffect_SetColor0Surface(Word self, Word a1) { return call<s32>(0xB4CB70, self, {a1}); }
inline Material* RenderChild_GetMaterial14(Word self) { return call<Material*>(0xB4CBA0, self); }
inline RenderTextureSurfaceOwner* RenderTextureSurfaceOwner_Construct_D61EB8(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<RenderTextureSurfaceOwner*>(0xB4E020, self, {a1, a2, a3, a4, a5, a6}); }
inline RenderChild* PostEffect20h_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<RenderChild*>(k3_00B4E470, 0xB4E470, self, {a1, a2, a3}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
}
}
