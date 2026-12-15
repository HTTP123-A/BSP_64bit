#pragma once
#include "hac2430_types.h"

namespace game::hac2430 {
constexpr u32 kText_SimpleColor_mvfm = 0xCF0078;   // "SimpleColor.mvfm"
constexpr u32 kText_guidefault_mshd = 0xD5C25C;   // "guidefault.mshd"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_12>& g_F8D394 = global<Ref<Object_12>>(0xF8D394);
namespace exe {
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline MeshObject* MeshObject_AllocationContextEntry() { return call<MeshObject*>(0xB73B60, 0); }
inline s32 Geometry_SetIndexStream(Word self, Word a1) { return call<s32>(0xB73B70, self, {a1}); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return call<s32>(0xB73BB0, self, {a1, a2}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return call<s32>(0xB73C60, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return call<Geometry*>(0xB73D70, self); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB75170, self, {a1, a2, a3, a4}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return call<s32>(0xB864C0, self, {a1}); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return call<s32>(0xB865A0, self, {a1}); }
inline Object_11* GuiManager_GetOrCreate(Word self) { return call<Object_11*>(0x4C12B0, self); }
inline DrawSection* DrawSection_Create() { return call<DrawSection*>(0x533FA0, 0); }
inline Material* Material_CreateForEffectName(Word self) { return call<Material*>(0x535320, self); }
}
}
