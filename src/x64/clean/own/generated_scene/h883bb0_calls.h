#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h883bb0_types.h"

namespace game::h883bb0 {
constexpr u32 kText_FilePath = 0xD0E6D4;   // "FilePath"
constexpr u32 kText_ModelPath = 0xD0E6C8;   // "ModelPath"
constexpr u32 kText_Pos = 0xCF168C;   // "Pos"
constexpr u32 kText_ShallowWater = 0xD0E6B8;   // "ShallowWater"
constexpr u32 kText_Size = 0xCFF278;   // "Size"
constexpr u32 kText_Texture = 0xCE5FEC;   // "Texture"
constexpr u32 kText_mmod = 0xD0E67C;   // ".mmod"
constexpr u32 kText_models_terrain = 0xD0E66C;   // "models/terrain/"
inline Ref<Object_8>& g_E188A8 = global<Ref<Object_8>>(0xE188A8);
inline Ref<DecalList>& g_E1AEA0 = global<Ref<DecalList>>(0xE1AEA0);
namespace exe {
inline void SpatialNode_SetLocalBounds(Word self, Word a1, Word a2) { callVia<u32>(k3_0098A920, 0x98A920, self, {a1, a2}); }
inline void SpatialIndex_AttachNode(Word self, Word a1, Word a2, Word a3, Word a4) { callVia<u32>(k3_0098BA10, 0x98BA10, self, {a1, a2, a3, a4}); }
inline void memmove(Word a1, Word a2, Word a3) { call(0xBF87E0, 0, {a1, a2, a3}); }
inline void Matrix_Copy4x4X87(Word self, Word a1) { call(0x4134F0, self, {a1}); }
inline void EntityPose_RefreshWorld(Word self) { call(0x414DB0, self); }
inline void NativeString_Resize(Word self, Word a1, Word a2) { call<u32>(0x41DD40, self, {a1, a2}); }
inline void NativeString_AssignCString(Word self, Word a1) { callVia<u32>(k3_0041E350, 0x41E350, self, {a1}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline void NativeString_AssignHeader(Word self, Word a1) { callVia<u32>(k3_00425F40, 0x425F40, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline SpatialIndex* SpatialIndex_GetSingleton() { return call<SpatialIndex*>(0x42E630, 0); }
inline SceneProperty* ScenePropertyBag_FindByCString_A(Word self, Word a1) { return callVia<SceneProperty*>(k3_004772C0, 0x4772C0, self, {a1}); }
inline SceneProperty* ScenePropertyBag_FindByCString_B(Word self, Word a1) { return callVia<SceneProperty*>(k3_004773A0, 0x4773A0, self, {a1}); }
inline s32 DecalList_RegisterOwner(Word self) { return call<s32>(0x740FE0, self); }
inline void Landscape_ResetTerrainState(Word self) { call(0x881A70, self); }
inline void Landscape_LoadTerrain(Word self, Word a1) { call(0x882AC0, self, {a1}); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, 0x8F0DF0, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline void MissionEntity_CreateLuaSelfTable(Word self) { call(0x928A00, self); }
}
}
