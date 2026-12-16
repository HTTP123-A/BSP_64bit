// xrenderb72a70y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb72a70y_types.h"

namespace game::xrenderb72a70y {
constexpr u32 kText_BoundingSphere = 0xD630F0;   // "BoundingSphere"
constexpr u32 kText_LightingSettings = 0xD6382C;   // "LightingSettings"
constexpr u32 kText_Texture = 0xCE5FEC;   // "Texture"
constexpr u32 kText_VertexStreamIndex = 0xD63818;   // "VertexStreamIndex"
constexpr u32 kText_soldier_mshd = 0xD63840;   // "soldier.mshd"
constexpr u32 kText_soldiers_mshd = 0xD63850;   // "soldiers.mshd"
inline Ref<Object_2>& g_F8D394 = global<Ref<Object_2>>(0xF8D394);
namespace exe {
inline s32 Geometry_GetVertexStream(Word self, Word a1) { return call<s32>(0xB73260, self, {a1}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return call<s32>(0xB73C60, self, {a1}); }
inline s32 FinalizeNativeMeshSectionGenerator(Word self, Word a1) { return call<s32>(0xB85610, self, {a1}); }
inline s32 DrawSection_AppendVertexStream(Word self, Word a1) { return call<s32>(0xB85B80, self, {a1}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return call<s32>(0xB864C0, self, {a1}); }
inline s32 DrawSection_ClearVertexStreams(Word self) { return call<s32>(0xB86550, self); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return call<s32>(0xB865A0, self, {a1}); }
inline s32 Material_ReadLightingSettingsField(Word a1, Word a2) { return callVia<s32>(k3_00B937A0, 0xB937A0, 0, {a1, a2}); }
inline s32 Material_ReadTextureField(Word a1, Word a2) { return call<s32>(0xB93D30, 0, {a1, a2}); }
inline float StructuredNode_ReadFloat(Word self) { return callFloatVia(k3_00BE99D0, 0xBE99D0, self); }
inline s32 StructuredNode_ReadDwordSlot38(Word self) { return call<s32>(0xBE99F0, self); }
inline s32 StructuredNode_SkipAndDetach(Word self) { return callVia<s32>(k3_00BE9C40, 0xBE9C40, self); }
inline s32 StructuredNodeHandle_Release(Word self) { return call<s32>(0xBE9ED0, self); }
inline s32 StructuredNodeHandle_ReadString(Word self, Word a1) { return callVia<s32>(k3_00BEA010, 0xBEA010, self, {a1}); }
inline s32 StructuredNode_CreateChild(Word self, Word a1) { return call<s32>(0xBEA680, self, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline DrawSection* DrawSection_Create() { return call<DrawSection*>(0x533FA0, 0); }
inline Object_9* Material_CreateForEffectName(Word self) { return call<Object_9*>(0x535320, self); }
inline bool StructuredNode_HasRemaining(Word self) { return call<bool>(0x715BF0, self); }
}
}
