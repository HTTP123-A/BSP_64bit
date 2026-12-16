// xeffectsbc7450e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xeffectsbc7450e_types.h"

namespace game::xeffectsbc7450e {
constexpr u32 kTable_GeneratedModel = game::exe::var::rdata::rdata_D649E8;   // table of functions
constexpr u32 kTable_LightningModel = game::exe::var::rdata::rdata_D64958;   // table of functions
constexpr u32 kText_cloudplane = game::exe::var::text::cloudplane;   // "cloudplane"
constexpr u32 kText_lightning_mshd = game::exe::var::text::lightning_mshd;   // "lightning.mshd"
constexpr u32 kText_lightning_mvfm = game::exe::var::text::lightning_mvfm;   // "lightning.mvfm"
constexpr u32 kText_thunder_mshd = game::exe::var::text::thunder_mshd;   // "thunder.mshd"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<TextureAtlas>& g_F8C26C = global<Ref<TextureAtlas>>(game::exe::var::effects::atlas);
inline Ref<Object_24>& g_F8D394 = global<Ref<Object_24>>(game::exe::var::mission::renderer);
namespace exe {
inline s32 TextureAtlas_FindItem(Word self, Word a1) { return call<s32>(game::exe::fn::effects::findPicture, self, {a1}); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline s32 Node_SetParent(Word self, Word a1) { return call<s32>(game::exe::fn::node::putBelow, self, {a1}); }
inline s32 NativeParticleGeometry_SetBounds(Word self, Word a1) { return call<s32>(game::exe::fn::effects::BSP_NativeParticleGeometry_SetBounds, self, {a1}); }
inline MeshObject* MeshObject_AllocationContextEntry() { return call<MeshObject*>(game::exe::fn::menu::allocateMesh, 0); }
inline s32 Geometry_SetIndexStream(Word self, Word a1) { return call<s32>(game::exe::fn::menu::setNumbers, self, {a1}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return call<s32>(game::exe::fn::menu::appendSection, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return call<Geometry*>(game::exe::fn::menu::constructMesh, self); }
inline s32 GeneratedModel_SetLocalBounds(Word self, Word a1) { return call<s32>(game::exe::fn::render::modelBounds, self, {a1}); }
inline s32 GeneratedModel_Construct(Word self, Word a1) { return call<s32>(game::exe::fn::effects::generatedModel, self, {a1}); }
inline s32 Model_Destroy(Word self) { return call<s32>(game::exe::fn::effects::endModel, self); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::menu::setMesh, self, {a1, a2, a3, a4}); }
inline DrawSection* DrawSection_Construct(Word self) { return call<DrawSection*>(game::exe::fn::render::startSection, self); }
inline s32 DrawSection_AppendVertexStream(Word self, Word a1) { return call<s32>(game::exe::fn::render::addStream, self, {a1}); }
inline DrawSection* DrawSectionPool_AllocateStaticSlot() { return call<DrawSection*>(game::exe::fn::section::take, 0); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return call<s32>(game::exe::fn::section::setMaterial, self, {a1}); }
inline s32 DrawSection_SetVertexLayout(Word self, Word a1) { return call<s32>(game::exe::fn::render::setLayout, self, {a1}); }
inline s32 LightningModelPool_Allocate(Word self) { return call<s32>(game::exe::fn::render::BSP_LightningModelPool_Allocate, self); }
inline s32 LightningModel_ConstructBase(Word self) { return call<s32>(game::exe::fn::render::BSP_LightningModel_ConstructBase, self); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline Material* Material_CreateForEffectName(Word self) { return call<Material*>(game::exe::fn::menu::createMaterial, self); }
}
}
