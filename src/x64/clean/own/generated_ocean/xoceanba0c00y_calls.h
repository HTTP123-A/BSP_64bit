// xoceanba0c00y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xoceanba0c00y_types.h"

namespace game::xoceanba0c00y {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kText_UnderwaterBeam = 0xD63B98;   // "UnderwaterBeam"
constexpr u32 kText_beam_mshd = 0xD63BA8;   // "beam.mshd"
constexpr u32 kText_beam_mvfm = 0xD5EC40;   // "beam.mvfm"
constexpr u32 kText_oceanwavedamp = 0xD0E65C;   // "oceanwavedamp"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_43>& g_F8D394 = global<Ref<Object_43>>(0xF8D394);
namespace exe {
inline String* Effect_GetName(Word self) { return callVia<String*>(k3_00B172D0, 0xB172D0, self); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(0xB6D890, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 Node_SetParent(Word self, Word a1) { return call<s32>(0xB6E680, self, {a1}); }
inline u32 MeshObject_GetCount58(Word self) { return call<u32>(0xB72B40, self); }
inline Object_11* MeshObject_GetElement(Word self, Word a1) { return call<Object_11*>(0xB732C0, self, {a1}); }
inline MeshObject* MeshObject_AllocationContextEntry() { return call<MeshObject*>(0xB73B60, 0); }
inline s32 Geometry_SetIndexStream(Word self, Word a1) { return call<s32>(0xB73B70, self, {a1}); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return call<s32>(0xB73BB0, self, {a1, a2}); }
inline s32 MeshObject_ClearDrawSectionOwners(Word self) { return call<s32>(0xB73C10, self); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return call<s32>(0xB73C60, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return call<Geometry*>(0xB73D70, self); }
inline s32 GeneratedModel_GetCurrentType() { return call<s32>(0xB74310, 0); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return call<MeshObject*>(0xB74640, self, {a1}); }
inline u32 GeneratedModel_HasGeometry(Word self) { return call<u32>(0xB74650, self); }
inline GeneratedModel* NativeModelPool_AllocateCanonicalSlot() { return call<GeneratedModel*>(0xB74EB0, 0); }
inline Node* GeneratedModel_Construct(Word self, Word a1) { return call<Node*>(0xB75030, self, {a1}); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB75170, self, {a1, a2, a3, a4}); }
inline s32 DrawSection_AppendVertexStream(Word self, Word a1) { return call<s32>(0xB85B80, self, {a1}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return call<s32>(0xB864C0, self, {a1}); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return call<s32>(0xB865A0, self, {a1}); }
inline s32 DrawSection_SetVertexLayout(Word self, Word a1) { return call<s32>(0xB86650, self, {a1}); }
inline s32 OceanPairVector_Reserve(Word self, Word a1) { return call<s32>(0xB9D240, self, {a1}); }
inline bool OceanCoverageRegion_ReadMaskTexture(Word a1, Word a2) { return call<bool>(0xB9E170, 0, {a1, a2}); }
inline s32 OceanByteVector_Assign(Word self, Word ebx_, Word a1) { return callWith<s32>(0xB9E5D0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 OceanCoverageRegionVector_Reserve(Word self, Word a1) { return call<s32>(0xB9EDA0, self, {a1}); }
inline s32 OceanWaveField_AddCoverageRegion(Word self, Word a1, Word a2) { return call<s32>(0xBA0C00, self, {a1, a2}); }
inline s32 TaggedLeaf_ReadDword0008(Word self) { return call<s32>(0xBA7170, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_14* operator_new(Word a1) { return call<Object_14*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return call<s32>(0xBF9440, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
inline s32 LogicalVertexStream_ReadPosition(Word self, Word a1, Word a2) { return call<s32>(0x4768D0, self, {a1, a2}); }
inline s32 NativeString_ReverseFindAnyByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BCB80, 0x4BCB80, self, {a1, a2}); }
inline DrawSection* DrawSection_Create() { return call<DrawSection*>(0x533FA0, 0); }
inline Material* Material_CreateForEffectName(Word self) { return call<Material*>(0x535320, self); }
inline s32 NativeDwordVector_Reserve(Word self, Word a1) { return call<s32>(0x73EAC0, self, {a1}); }
}
}
