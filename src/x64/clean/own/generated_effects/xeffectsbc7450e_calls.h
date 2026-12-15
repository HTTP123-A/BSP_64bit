// xeffectsbc7450e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xeffectsbc7450e_types.h"

namespace game::xeffectsbc7450e {
constexpr u32 kTable_GeneratedModel = 0xD649E8;   // table of functions
constexpr u32 kTable_LightningModel = 0xD64958;   // table of functions
constexpr u32 kText_cloudplane = 0xD64A44;   // "cloudplane"
constexpr u32 kText_lightning_mshd = 0xD649CC;   // "lightning.mshd"
constexpr u32 kText_lightning_mvfm = 0xD5EAC4;   // "lightning.mvfm"
constexpr u32 kText_thunder_mshd = 0xD649BC;   // "thunder.mshd"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<TextureAtlas>& g_F8C26C = global<Ref<TextureAtlas>>(0xF8C26C);
inline Ref<Object_24>& g_F8D394 = global<Ref<Object_24>>(0xF8D394);
namespace exe {
inline s32 TextureAtlas_FindItem(Word self, Word a1) { return call<s32>(0xAEFB20, self, {a1}); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline s32 Node_SetParent(Word self, Word a1) { return call<s32>(0xB6E680, self, {a1}); }
inline s32 NativeParticleGeometry_SetBounds(Word self, Word a1) { return call<s32>(0xB72650, self, {a1}); }
inline MeshObject* MeshObject_AllocationContextEntry() { return call<MeshObject*>(0xB73B60, 0); }
inline s32 Geometry_SetIndexStream(Word self, Word a1) { return call<s32>(0xB73B70, self, {a1}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return call<s32>(0xB73C60, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return call<Geometry*>(0xB73D70, self); }
inline s32 GeneratedModel_SetLocalBounds(Word self, Word a1) { return call<s32>(0xB74390, self, {a1}); }
inline s32 GeneratedModel_Construct(Word self, Word a1) { return call<s32>(0xB75030, self, {a1}); }
inline s32 Model_Destroy(Word self) { return call<s32>(0xB750C0, self); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB75170, self, {a1, a2, a3, a4}); }
inline DrawSection* DrawSection_Construct(Word self) { return call<DrawSection*>(0xB857F0, self); }
inline s32 DrawSection_AppendVertexStream(Word self, Word a1) { return call<s32>(0xB85B80, self, {a1}); }
inline DrawSection* DrawSectionPool_AllocateStaticSlot() { return call<DrawSection*>(0xB85EE0, 0); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return call<s32>(0xB864C0, self, {a1}); }
inline s32 DrawSection_SetVertexLayout(Word self, Word a1) { return call<s32>(0xB86650, self, {a1}); }
inline s32 LightningModelPool_Allocate(Word self) { return call<s32>(0xBC7310, self); }
inline s32 LightningModel_ConstructBase(Word self) { return call<s32>(0xBC93E0, self); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline Material* Material_CreateForEffectName(Word self) { return call<Material*>(0x535320, self); }
}
}
