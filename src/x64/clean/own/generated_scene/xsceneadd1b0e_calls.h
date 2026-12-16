// xsceneadd1b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneadd1b0e_types.h"

namespace game::xsceneadd1b0e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_BushGroupModel = 0xD5D4A0;   // table of functions
constexpr u32 kTable_TerrainHeightField = 0xD5D350;   // table of functions
constexpr u32 kTable_TerrainRenderBlock = 0xD5D418;   // table of functions
constexpr u32 kText_F32 = 0xD5D49C;   // "F32"
constexpr u32 kText_NODE = 0xD5D3B8;   // "NODE"
constexpr u32 kText_Skip_chunk_s = 0xD5D3A8;   // "Skip chunk %s"
constexpr u32 kText_TRNV2 = 0xD5D3C0;   // "TRNV2"
constexpr u32 kText_Terrain_Visibility_Group = 0xCF00D8;   // "Terrain Visibility Group"
constexpr u32 kText_U16 = 0xD5D6A8;   // "U16"
constexpr u32 kText_U16_ = 0xD5D498;   // "U16"
constexpr u32 kText_U8 = 0xD5D494;   // "U8"
constexpr u32 kText_dummy = 0xD5D3FC;   // "dummy"
constexpr u32 kText_heightmap_tdt = 0xD0E6A8;   // "_heightmap.tdt"
constexpr u32 kText_terrain = 0xD0E69C;   // "terrain/"
constexpr u32 kText_white_tga = 0xCE77A4;   // "white.tga"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_40>& g_F8C218 = global<Ref<Object_40>>(0xF8C218);
inline Ref<Object_41>& g_F8D394 = global<Ref<Object_41>>(0xF8D394);
inline Ref<Object_42>& g_109CEEC = global<Ref<Object_42>>(0x109CEEC);
namespace exe {
inline bool Node_AccumulateModelBox(Word self, Word a1, Word a2) { return callVia<bool>(k3_00ADA420, 0xADA420, self, {a1, a2}); }
inline s32 function_ADA490(Word self) { return call<s32>(0xADA490, self); }
inline Object_33* Aabb_BoundingSphere(Word self, Word edx_) { return callRegistersVia<Object_33*>(k3_00ADA600, 0xADA600, self, edx_); }
inline s32 TerrainGrid_Resize(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xADADC0, self, {a1, a2, a3}); }
inline s32 TMPL_PointerArray_Resize(Word self, Word a1) { return call<s32>(0xADBE60, self, {a1}); }
inline s32 TerrainLandscape_ReleaseTiles(Word self) { return call<s32>(0xADBF80, self); }
inline bool TerrainHeightField_LoadTdt(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<bool>(0xADDA60, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 TerrainHeightField_LoadForModel(Word self, Word ebx_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(0xADE500, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3, a4}); }
inline s32 TerrainTile_CreateFloatBlock(Word self, Word a1) { return call<s32>(0xADF960, self, {a1}); }
inline s32 TerrainTile_ReadU16Block(Word self, Word a1) { return callVia<s32>(k3_00ADFD70, 0xADFD70, self, {a1}); }
inline s32 TerrainTile_ReadChunks(Word self, Word a1) { return call<s32>(0xADFEB0, self, {a1}); }
inline s32 BushGroupModelPool_Free(Word self, Word a1) { return call<s32>(0xAE13D0, self, {a1}); }
inline s32 TerrainWeakLink_Construct(Word self, Word a1) { return callVia<s32>(k3_00AE9870, 0xAE9870, self, {a1}); }
inline s32 TerrainWeakLink_Destruct(Word self) { return callVia<s32>(k3_00AE9930, 0xAE9930, self); }
inline s32 TerrainQuadtree_BuildRoot(Word self) { return call<s32>(0xAEA820, self); }
inline s32 TerrainQuadtree_Construct(Word self) { return call<s32>(0xAEA8C0, self); }
inline s32 TerrainQuadtree_Destroy(Word self) { return call<s32>(0xAEA8E0, self); }
inline s32 TerrainQuadtree_SetBounds(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xAEA900, self, {a1, a2, a3, a4}); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(0xB6D890, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 Node_UnlinkAndRelease(Word self) { return call<s32>(0xB6DFA0, self); }
inline s32 Node_SetParent(Word self, Word a1) { return call<s32>(0xB6E680, self, {a1}); }
inline Node* NativeNode_AllocateRawSlot() { return call<Node*>(0xB6ED70, 0); }
inline Transform* Node_Construct(Word self, Word a1) { return call<Transform*>(0xB6F5A0, self, {a1}); }
inline s32 GeneratedModel_SetLocalBounds(Word self, Word a1) { return call<s32>(0xB74390, self, {a1}); }
inline s32 Model_Destroy(Word self) { return call<s32>(0xB750C0, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 StructuredNode_ReadDwordSlot38(Word self) { return call<s32>(0xBE99F0, self); }
inline s32 StructuredNode_SkipAndDetach(Word self) { return callVia<s32>(k3_00BE9C40, 0xBE9C40, self); }
inline s32 StructuredNodeHandle_Release(Word self) { return call<s32>(0xBE9ED0, self); }
inline s32 StructuredReader_Destroy(Word self) { return call<s32>(0xBE9F10, self); }
inline s32 StructuredReader_Construct(Word self) { return callVia<s32>(k3_00BEA150, 0xBEA150, self); }
inline s32 StructuredNode_CreateChild(Word self, Word a1) { return call<s32>(0xBEA680, self, {a1}); }
inline s32 StructuredReader_CreateRoot(Word self, Word a1) { return callVia<s32>(k3_00BEA700, 0xBEA700, self, {a1}); }
inline Object_13* Stream_ConvertToMemory(Word self) { return callVia<Object_13*>(k3_00BEF750, 0xBEF750, self); }
inline s32 StreamWriter_WriteDwordAndDebit(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BF0340, 0xBF0340, self, {a1, a2}); }
inline s32 StreamWriter_WriteFloatAndDebit(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BF0360, 0xBF0360, self, {a1, a2}); }
inline s32 StreamWriter_WriteBytesAndDebit(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BF03B0, 0xBF03B0, self, {a1, a2, a3}); }
inline s32 StreamReader_AssignStream(Word self, Word a1) { return callVia<s32>(k3_00BF0430, 0xBF0430, self, {a1}); }
inline s32 StreamWriter_EndChunk(Word self, Word a1) { return callVia<s32>(k3_00BF0780, 0xBF0780, self, {a1}); }
inline s32 StreamWriter_BeginChunk(Word self, Word a1) { return callVia<s32>(k3_00BF08A0, 0xBF08A0, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(0x43C130, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline bool StructuredNode_HasRemaining(Word self) { return call<bool>(0x715BF0, self); }
}
}
