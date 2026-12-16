// xrenderb72a70y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb72a70y_types.h"

namespace game::xrenderb72a70y {
constexpr u32 kText_BoundingSphere = game::exe::var::text::BoundingSphere;   // "BoundingSphere"
constexpr u32 kText_LightingSettings = game::exe::var::text::LightingSettings;   // "LightingSettings"
constexpr u32 kText_Texture = game::exe::var::text::Texture;   // "Texture"
constexpr u32 kText_VertexStreamIndex = game::exe::var::text::VertexStreamIndex;   // "VertexStreamIndex"
constexpr u32 kText_soldier_mshd = game::exe::var::text::soldier_mshd;   // "soldier.mshd"
constexpr u32 kText_soldiers_mshd = game::exe::var::text::soldiers_mshd;   // "soldiers.mshd"
inline Ref<Object_2>& g_F8D394 = global<Ref<Object_2>>(game::exe::var::mission::renderer);
namespace exe {
inline s32 Geometry_GetVertexStream(Word self, Word a1) { return call<s32>(game::exe::fn::effects::vertexStream, self, {a1}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return call<s32>(game::exe::fn::menu::appendSection, self, {a1}); }
inline s32 FinalizeNativeMeshSectionGenerator(Word self, Word a1) { return call<s32>(game::exe::fn::models::BSP_FinalizeNativeMeshSectionGenerator_00b85610, self, {a1}); }
inline s32 DrawSection_AppendVertexStream(Word self, Word a1) { return call<s32>(game::exe::fn::render::addStream, self, {a1}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return call<s32>(game::exe::fn::section::setMaterial, self, {a1}); }
inline s32 DrawSection_ClearVertexStreams(Word self) { return call<s32>(game::exe::fn::render::clearStreams, self); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return call<s32>(game::exe::fn::menu::rebuildLayout, self, {a1}); }
inline s32 Material_ReadLightingSettingsField(Word a1, Word a2) { return callVia<s32>(k3_00B937A0, game::exe::fn::render::BSP_Material_ReadLightingSettingsField, 0, {a1, a2}); }
inline s32 Material_ReadTextureField(Word a1, Word a2) { return call<s32>(game::exe::fn::render::BSP_Material_ReadTextureField, 0, {a1, a2}); }
inline float StructuredNode_ReadFloat(Word self) { return callFloatVia(k3_00BE99D0, game::exe::fn::scene::fileReadFloat, self); }
inline s32 StructuredNode_ReadDwordSlot38(Word self) { return call<s32>(game::exe::fn::scene::fileReadCount, self); }
inline s32 StructuredNode_SkipAndDetach(Word self) { return callVia<s32>(k3_00BE9C40, game::exe::fn::scene::fileSkip, self); }
inline s32 StructuredNodeHandle_Release(Word self) { return call<s32>(game::exe::fn::scene::fileClosePart, self); }
inline s32 StructuredNodeHandle_ReadString(Word self, Word a1) { return callVia<s32>(k3_00BEA010, game::exe::fn::scene::fileReadText, self, {a1}); }
inline s32 StructuredNode_CreateChild(Word self, Word a1) { return call<s32>(game::exe::fn::scene::fileOpenPart, self, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline DrawSection* DrawSection_Create() { return call<DrawSection*>(game::exe::fn::menu::createSection, 0); }
inline Object_9* Material_CreateForEffectName(Word self) { return call<Object_9*>(game::exe::fn::menu::createMaterial, self); }
inline bool StructuredNode_HasRemaining(Word self) { return call<bool>(game::exe::fn::scene::fileHasMore, self); }
}
}
