#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "haae770_types.h"

namespace game::haae770 {
constexpr u32 kText_SimpleColor_mvfm = 0xCF0078;   // "SimpleColor.mvfm"
constexpr u32 kText_guidefault_mshd = 0xD5C25C;   // "guidefault.mshd"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_17>& g_F8AEFC = global<Ref<Object_17>>(0xF8AEFC);
inline Ref<Object_18>& g_F8D394 = global<Ref<Object_18>>(0xF8D394);
namespace exe {
inline s32 GuiWidget_DeactivateAndRefreshBounds(Word self) { return call<s32>(0xAA7170, self); }
inline s32 GuiMovie_SetSource(Word self, Word a1, Word a2) { return call<s32>(0xAAE320, self, {a1, a2}); }
inline MeshObject* MeshObject_AllocationContextEntry() { return call<MeshObject*>(0xB73B60, 0); }
inline s32 Geometry_SetIndexStream(Word self, Word a1) { return call<s32>(0xB73B70, self, {a1}); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return call<s32>(0xB73BB0, self, {a1, a2}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return call<s32>(0xB73C60, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return call<Geometry*>(0xB73D70, self); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB75170, self, {a1, a2, a3, a4}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return call<s32>(0xB864C0, self, {a1}); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return call<s32>(0xB865A0, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline DrawSection* DrawSection_Create() { return call<DrawSection*>(0x533FA0, 0); }
inline Object_12* Material_CreateForEffectName(Word self) { return call<Object_12*>(0x535320, self); }
}
}
