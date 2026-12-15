#pragma once
#include "hb4c8d0_types.h"

namespace game::hb4c8d0 {
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_8>& g_F8D394 = global<Ref<Object_8>>(0xF8D394);
namespace exe {
inline Material* Material_AllocateRawSlot() { return call<Material*>(0xB18780, 0); }
inline Object_11* Material_CloneConstruct(Word self, Word a1) { return call<Object_11*>(0xB18B60, self, {a1}); }
inline s32 InstanceGenerator_GetInstanceDeclaration(Word self) { return call<s32>(0xB556B0, self); }
inline s32 InstanceGenerator_GetCombinedLayout(Word self) { return call<s32>(0xB556C0, self); }
inline s32 Geometry_GetVertexStream(Word self, Word a1) { return call<s32>(0xB73260, self, {a1}); }
inline MeshObject* MeshObject_AllocationContextEntry() { return call<MeshObject*>(0xB73B60, 0); }
inline s32 Geometry_SetIndexStream(Word self, Word a1) { return call<s32>(0xB73B70, self, {a1}); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return call<s32>(0xB73BB0, self, {a1, a2}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return call<s32>(0xB73C60, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return call<Geometry*>(0xB73D70, self); }
inline GeneratedModel* NativeModelPool_AllocateCanonicalSlot() { return call<GeneratedModel*>(0xB74EB0, 0); }
inline GeneratedModel* GeneratedModel_Construct(Word self, Word a1) { return call<GeneratedModel*>(0xB75030, self, {a1}); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB75170, self, {a1, a2, a3, a4}); }
inline s32 DrawSection_AppendVertexStream(Word self, Word a1) { return call<s32>(0xB85B80, self, {a1}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return call<s32>(0xB864C0, self, {a1}); }
inline s32 DrawSection_SetVertexLayout(Word self, Word a1) { return call<s32>(0xB86650, self, {a1}); }
inline DrawSection* DrawSection_Create() { return call<DrawSection*>(0x533FA0, 0); }
}
}
