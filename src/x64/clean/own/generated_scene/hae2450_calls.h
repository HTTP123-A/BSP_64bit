#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hae2450_types.h"

namespace game::hae2450 {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_BushGroupModel = game::exe::var::rdata::rdata_D5D4A0;   // table of functions
constexpr u32 kText_BushGroup = game::exe::var::text::BushGroup;   // "BushGroup"
constexpr u32 kText_bush_lores_mshd = game::exe::var::text::bush_lores_mshd;   // "bush_lores.mshd"
constexpr u32 kText_bush_mshd = game::exe::var::text::bush_mshd;   // "bush.mshd"
constexpr u32 kText_normal_tga = game::exe::var::text::normal_tga;   // "_normal.tga"
constexpr u32 kText_pf44nss2uf42uf44cc_mvfm = game::exe::var::text::pf44nss2uf42uf44cc_mvfm;   // "pf44nss2uf42uf44cc.mvfm"
inline Ref<FoliageSystem>& g_F8C210 = global<Ref<FoliageSystem>>(game::exe::var::hotScene::detailOptions);
inline Ref<TextureAtlas>& g_F8C26C = global<Ref<TextureAtlas>>(game::exe::var::effects::atlas);
inline Ref<Object_14>& g_F8D394 = global<Ref<Object_14>>(game::exe::var::mission::renderer);
inline s32& g_F8D39C = global<s32>(game::exe::var::ship::updateSubmarine);
namespace exe {
inline s32 FoliageSystem_GetBushTexture(Word self) { return callVia<s32>(k3_00AD57D0, game::exe::fn::render::BSP_FoliageSystem_GetBushTexture, self); }
inline s32 FoliageSystem_GetBushNormalTexture(Word self) { return callVia<s32>(k3_00AD57E0, game::exe::fn::render::BSP_FoliageSystem_GetBushNormalTexture, self); }
inline s32 BushQuadNode_Read(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00AE0F10, game::exe::fn::other::BSP_BushQuadNode_Read, self, {a1, a2, a3, a4}); }
inline GeneratedModel* BushGroupModelPool_Allocate(Word self) { return callVia<GeneratedModel*>(k3_00AE1870, game::exe::fn::models::BSP_BushGroupModelPool_Allocate, self); }
inline s32 TextureAtlas_FindItem(Word self, Word a1) { return callVia<s32>(k3_00AEFB20, game::exe::fn::effects::findPicture, self, {a1}); }
inline s32 NativeShadowTextureOwner_GetMapTexture(Word self) { return callVia<s32>(k3_00B0D140, game::exe::fn::effects::mapShadow, self); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B189F0, game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline s32 Node_PropagateRootRegistration(Word self, Word a1) { return callVia<s32>(k3_00B6D890, game::exe::fn::ship::initModel, self, {a1}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 Node_SetParent(Word self, Word a1) { return callVia<s32>(k3_00B6E680, game::exe::fn::node::putBelow, self, {a1}); }
inline s32 GeneratedModel_Construct(Word self, Word a1) { return callVia<s32>(k3_00B75030, game::exe::fn::effects::generatedModel, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline Material* Material_CreateForEffectName(Word self) { return callVia<Material*>(k3_00535320, game::exe::fn::menu::createMaterial, self); }
}
}
