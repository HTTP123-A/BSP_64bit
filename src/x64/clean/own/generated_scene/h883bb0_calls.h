#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h883bb0_types.h"

namespace game::h883bb0 {
constexpr u32 kText_FilePath = game::exe::var::text::FilePath;   // "FilePath"
constexpr u32 kText_ModelPath = game::exe::var::text::ModelPath;   // "ModelPath"
constexpr u32 kText_Pos = game::exe::var::text::Pos;   // "Pos"
constexpr u32 kText_ShallowWater = game::exe::var::text::ShallowWater;   // "ShallowWater"
constexpr u32 kText_Size = game::exe::var::text::Size;   // "Size"
constexpr u32 kText_Texture = game::exe::var::text::Texture;   // "Texture"
constexpr u32 kText_mmod = game::exe::var::text::mmod;   // ".mmod"
constexpr u32 kText_models_terrain = game::exe::var::text::models_terrain;   // "models/terrain/"
inline Ref<Object_8>& g_E188A8 = global<Ref<Object_8>>(game::exe::var::theGame);
inline Ref<DecalList>& g_E1AEA0 = global<Ref<DecalList>>(game::exe::var::ship::initModel);
namespace exe {
inline void SpatialNode_SetLocalBounds(Word self, Word a1, Word a2) { callVia<u32>(k3_0098A920, game::exe::fn::physics::setLocalBox, self, {a1, a2}); }
inline void SpatialIndex_AttachNode(Word self, Word a1, Word a2, Word a3, Word a4) { callVia<u32>(k3_0098BA10, game::exe::fn::physics::putInTree, self, {a1, a2, a3, a4}); }
inline void memmove(Word a1, Word a2, Word a3) { callVia<u32>(k3_00BF87E0, game::exe::fn::other::memmove, 0, {a1, a2, a3}); }
inline void Matrix_Copy4x4X87(Word self, Word a1) { callVia<u32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline void EntityPose_RefreshWorld(Word self) { callVia<u32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline void NativeString_Resize(Word self, Word a1, Word a2) { callVia<u32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline void NativeString_AssignCString(Word self, Word a1) { callVia<u32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline void NativeString_AssignHeader(Word self, Word a1) { callVia<u32>(k3_00425F40, game::exe::fn::other::BSP_NativeString_AssignHeader, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline SpatialIndex* SpatialIndex_GetSingleton() { return callVia<SpatialIndex*>(k3_0042E630, game::exe::fn::hit::space, 0); }
inline SceneProperty* ScenePropertyBag_FindByCString_A(Word self, Word a1) { return callVia<SceneProperty*>(k3_004772C0, game::exe::fn::other::BSP_ScenePropertyBag_FindByCString_A, self, {a1}); }
inline SceneProperty* ScenePropertyBag_FindByCString_B(Word self, Word a1) { return callVia<SceneProperty*>(k3_004773A0, game::exe::fn::other::BSP_ScenePropertyBag_FindByCString_B, self, {a1}); }
inline s32 DecalList_RegisterOwner(Word self) { return callVia<s32>(k3_00740FE0, game::exe::fn::decalList::registerOwner, self); }
inline void Landscape_ResetTerrainState(Word self) { callVia<u32>(k3_00881A70, game::exe::fn::ocean::BSP_Landscape_ResetTerrainState, self); }
inline void Landscape_LoadTerrain(Word self, Word a1) { callVia<u32>(k3_00882AC0, game::exe::fn::ocean::BSP_Landscape_LoadTerrain, self, {a1}); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, game::exe::fn::sceneProperty::getStringValue, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline void MissionEntity_CreateLuaSelfTable(Word self) { callVia<u32>(k3_00928A00, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable, self); }
}
}
