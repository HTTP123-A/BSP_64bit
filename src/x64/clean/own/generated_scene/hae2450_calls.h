#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hae2450_types.h"

namespace game::hae2450 {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_BushGroupModel = 0xD5D4A0;   // table of functions
constexpr u32 kText_BushGroup = 0xCF00CC;   // "BushGroup"
constexpr u32 kText_bush_lores_mshd = 0xD5D51C;   // "bush_lores.mshd"
constexpr u32 kText_bush_mshd = 0xD5D224;   // "bush.mshd"
constexpr u32 kText_normal_tga = 0xD5D544;   // "_normal.tga"
constexpr u32 kText_pf44nss2uf42uf44cc_mvfm = 0xD5D52C;   // "pf44nss2uf42uf44cc.mvfm"
inline Ref<FoliageSystem>& g_F8C210 = global<Ref<FoliageSystem>>(0xF8C210);
inline Ref<TextureAtlas>& g_F8C26C = global<Ref<TextureAtlas>>(0xF8C26C);
inline Ref<Object_14>& g_F8D394 = global<Ref<Object_14>>(0xF8D394);
inline s32& g_F8D39C = global<s32>(0xF8D39C);
namespace exe {
inline s32 FoliageSystem_GetBushTexture(Word self) { return call<s32>(0xAD57D0, self); }
inline s32 FoliageSystem_GetBushNormalTexture(Word self) { return callVia<s32>(k3_00AD57E0, 0xAD57E0, self); }
inline s32 BushQuadNode_Read(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xAE0F10, self, {a1, a2, a3, a4}); }
inline GeneratedModel* BushGroupModelPool_Allocate(Word self) { return call<GeneratedModel*>(0xAE1870, self); }
inline s32 TextureAtlas_FindItem(Word self, Word a1) { return call<s32>(0xAEFB20, self, {a1}); }
inline s32 NativeShadowTextureOwner_GetMapTexture(Word self) { return callVia<s32>(k3_00B0D140, 0xB0D140, self); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline s32 Node_PropagateRootRegistration(Word self, Word a1) { return call<s32>(0xB6D890, self, {a1}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 Node_SetParent(Word self, Word a1) { return call<s32>(0xB6E680, self, {a1}); }
inline s32 GeneratedModel_Construct(Word self, Word a1) { return call<s32>(0xB75030, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
inline Material* Material_CreateForEffectName(Word self) { return call<Material*>(0x535320, self); }
}
}
