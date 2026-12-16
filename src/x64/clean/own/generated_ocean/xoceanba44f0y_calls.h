// xoceanba44f0y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xoceanba44f0y_types.h"

namespace game::xoceanba44f0y {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kText_WaterParticle_mshd = 0xD63C1C;   // "WaterParticle.mshd"
constexpr u32 kText_WaterParticle_mvfm = 0xD63BCC;   // "WaterParticle.mvfm"
constexpr u32 kText_WaterParticles = 0xD63BBC;   // "WaterParticles"
constexpr u32 kText_cColor = 0xD63BE0;   // "cColor"
constexpr u32 kText_cMyTime = 0xD63BE8;   // "cMyTime"
constexpr u32 kText_cTex1 = 0xD63BF8;   // "cTex1"
constexpr u32 kText_cTex2 = 0xD63BF0;   // "cTex2"
constexpr u32 kText_cVolumeCorner = 0xD63C00;   // "cVolumeCorner"
constexpr u32 kText_cVolumeSize = 0xD63C10;   // "cVolumeSize"
constexpr u32 kText_projocean_mvfm = 0xD5EDD0;   // "projocean.mvfm"
inline s32& g_0 = global<s32>(0x0);
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline u32& g_E13A88 = global<u32>(0xE13A88);
inline u32* const table_E13A8C = &global<u32>(0xE13A8C);
inline u8& g_E1444C = global<u8>(0xE1444C);
inline u8& g_E1444D = global<u8>(0xE1444D);
inline Ref<Object_28>& g_F8D394 = global<Ref<Object_28>>(0xF8D394);
namespace exe {
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline s32 Material_SetParameterOwner(Word self, Word a1, Word a2) { return call<s32>(0xB18A40, self, {a1, a2}); }
inline s32 Material_RegisterFloat4Parameter(Word self, Word a1, Word a2) { return call<s32>(0xB18AA0, self, {a1, a2}); }
inline s32 Material_RegisterFloat4ArrayParameter(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xB18AC0, self, {a1, a2, a3}); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(0xB6D890, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline MeshObject* MeshObject_AllocationContextEntry() { return call<MeshObject*>(0xB73B60, 0); }
inline s32 Geometry_SetIndexStream(Word self, Word a1) { return call<s32>(0xB73B70, self, {a1}); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return call<s32>(0xB73BB0, self, {a1, a2}); }
inline s32 MeshObject_ClearDrawSectionOwners(Word self) { return call<s32>(0xB73C10, self); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return call<s32>(0xB73C60, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return call<Geometry*>(0xB73D70, self); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return call<MeshObject*>(0xB74640, self, {a1}); }
inline GeneratedModel* NativeModelPool_AllocateCanonicalSlot() { return call<GeneratedModel*>(0xB74EB0, 0); }
inline Node* GeneratedModel_Construct(Word self, Word a1) { return call<Node*>(0xB75030, self, {a1}); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB75170, self, {a1, a2, a3, a4}); }
inline DrawSection* DrawSection_Construct(Word self) { return call<DrawSection*>(0xB857F0, self); }
inline s32 DrawSection_AppendVertexStream(Word self, Word a1) { return call<s32>(0xB85B80, self, {a1}); }
inline DrawSection* DrawSectionPool_AllocateStaticSlot() { return call<DrawSection*>(0xB85EE0, 0); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return call<s32>(0xB864C0, self, {a1}); }
inline s32 DrawSection_SetVertexLayout(Word self, Word a1) { return call<s32>(0xB86650, self, {a1}); }
inline Object_6* OceanHeightGenerator_GetCurrentStream(Word self) { return callVia<Object_6*>(k3_00BA7080, 0xBA7080, self); }
inline s32 RandomState_Refill(Word self) { return call<s32>(0xBF0D20, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline DrawSection* DrawSection_Create() { return call<DrawSection*>(0x533FA0, 0); }
inline Material* Material_CreateForEffectName(Word self) { return call<Material*>(0x535320, self); }
}
}
