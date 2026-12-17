// xsceneadd1b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneadd1b0e_types.h"

namespace game::xsceneadd1b0e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_BushGroupModel = game::exe::var::rdata::rdata_D5D4A0;   // table of functions
constexpr u32 kTable_TerrainHeightField = game::exe::var::rdata::rdata_D5D350;   // table of functions
constexpr u32 kTable_TerrainRenderBlock = game::exe::var::rdata::rdata_D5D418;   // table of functions
constexpr u32 kText_F32 = game::exe::var::rdata::rdata_D5D49C;   // "F32"
constexpr u32 kText_NODE = game::exe::var::text::NODE;   // "NODE"
constexpr u32 kText_Skip_chunk_s = game::exe::var::text::Skip_chunk_s;   // "Skip chunk %s"
constexpr u32 kText_TRNV2 = game::exe::var::text::TRNV2;   // "TRNV2"
constexpr u32 kText_Terrain_Visibility_Group = game::exe::var::text::Terrain_Visibility_Group;   // "Terrain Visibility Group"
constexpr u32 kText_U16 = game::exe::var::rdata::rdata_D5D6A8;   // "U16"
constexpr u32 kText_U16_ = game::exe::var::rdata::rdata_D5D498;   // "U16"
constexpr u32 kText_U8 = game::exe::var::rdata::rdata_D5D494;   // "U8"
constexpr u32 kText_dummy = game::exe::var::text::dummy;   // "dummy"
constexpr u32 kText_heightmap_tdt = game::exe::var::text::heightmap_tdt;   // "_heightmap.tdt"
constexpr u32 kText_terrain = game::exe::var::text::terrain;   // "terrain/"
constexpr u32 kText_white_tga = game::exe::var::text::white_tga;   // "white.tga"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_40>& g_F8C218 = global<Ref<Object_40>>(game::exe::var::data::data_F8C218);
inline Ref<Object_41>& g_F8D394 = global<Ref<Object_41>>(game::exe::var::mission::renderer);
inline Ref<Object_42>& g_109CEEC = global<Ref<Object_42>>(game::exe::var::mission::fileSystem);
namespace exe {
inline bool Node_AccumulateModelBox(Word self, Word a1, Word a2) { return callVia<bool>(k3_00ADA420, game::exe::fn::models::BSP_Node_AccumulateModelBox, self, {a1, a2}); }
inline s32 function_ADA490(Word self) { return callVia<s32>(k3_00ADA490, game::exe::fn::scene::fn_ADA490, self); }
inline Object_33* Aabb_BoundingSphere(Word self, Word edx_) { return callRegistersVia<Object_33*>(k3_00ADA600, game::exe::fn::other::BSP_Aabb_BoundingSphere, self, edx_); }
inline s32 TerrainGrid_Resize(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00ADADC0, game::exe::fn::ocean::BSP_TerrainGrid_Resize, self, {a1, a2, a3}); }
inline s32 TMPL_PointerArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00ADBE60, game::exe::fn::other::TMPL_PointerArray_Resize_00adbe60, self, {a1}); }
inline s32 TerrainLandscape_ReleaseTiles(Word self) { return callVia<s32>(k3_00ADBF80, game::exe::fn::ocean::BSP_TerrainLandscape_ReleaseTiles, self); }
inline bool TerrainHeightField_LoadTdt(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<bool>(k3_00ADDA60, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 TerrainHeightField_LoadForModel(Word self, Word ebx_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(game::exe::fn::models::BSP_TerrainHeightField_LoadForModel, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3, a4}); }
inline s32 TerrainTile_CreateFloatBlock(Word self, Word a1) { return callVia<s32>(k3_00ADF960, game::exe::fn::ocean::BSP_TerrainTile_CreateFloatBlock, self, {a1}); }
inline s32 TerrainTile_ReadU16Block(Word self, Word a1) { return callVia<s32>(k3_00ADFD70, game::exe::fn::ocean::BSP_TerrainTile_ReadU16Block, self, {a1}); }
inline s32 TerrainTile_ReadChunks(Word self, Word a1) { return callVia<s32>(k3_00ADFEB0, game::exe::fn::models::BSP_TerrainTile_ReadChunks, self, {a1}); }
inline s32 BushGroupModelPool_Free(Word self, Word a1) { return callVia<s32>(k3_00AE13D0, game::exe::fn::bushGroupModelPool::free, self, {a1}); }
inline s32 TerrainWeakLink_Construct(Word self, Word a1) { return callVia<s32>(k3_00AE9870, game::exe::fn::ocean::BSP_TerrainWeakLink_Construct, self, {a1}); }
inline s32 TerrainWeakLink_Destruct(Word self) { return callVia<s32>(k3_00AE9930, game::exe::fn::ocean::BSP_TerrainWeakLink_Destruct, self); }
inline s32 TerrainQuadtree_BuildRoot(Word self) { return callVia<s32>(k3_00AEA820, game::exe::fn::ocean::BSP_TerrainQuadtree_BuildRoot, self); }
inline s32 TerrainQuadtree_Construct(Word self) { return callVia<s32>(k3_00AEA8C0, game::exe::fn::ocean::BSP_TerrainQuadtree_Construct, self); }
inline s32 TerrainQuadtree_Destroy(Word self) { return callVia<s32>(k3_00AEA8E0, game::exe::fn::ocean::BSP_TerrainQuadtree_Destroy, self); }
inline s32 TerrainQuadtree_SetBounds(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00AEA900, game::exe::fn::ocean::BSP_TerrainQuadtree_SetBounds, self, {a1, a2, a3, a4}); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::ship::initModel, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 Node_UnlinkAndRelease(Word self) { return callVia<s32>(k3_00B6DFA0, game::exe::fn::effects::endNode, self); }
inline s32 Node_SetParent(Word self, Word a1) { return callVia<s32>(k3_00B6E680, game::exe::fn::node::putBelow, self, {a1}); }
inline Node* NativeNode_AllocateRawSlot() { return callVia<Node*>(k3_00B6ED70, game::exe::fn::node::memory, 0); }
inline Transform* Node_Construct(Word self, Word a1) { return callVia<Transform*>(k3_00B6F5A0, game::exe::fn::node::construct, self, {a1}); }
inline s32 GeneratedModel_SetLocalBounds(Word self, Word a1) { return callVia<s32>(k3_00B74390, game::exe::fn::render::modelBounds, self, {a1}); }
inline s32 Model_Destroy(Word self) { return callVia<s32>(k3_00B750C0, game::exe::fn::effects::endModel, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 StructuredNode_ReadDwordSlot38(Word self) { return callVia<s32>(k3_00BE99F0, game::exe::fn::scene::fileReadCount, self); }
inline s32 StructuredNode_SkipAndDetach(Word self) { return callVia<s32>(k3_00BE9C40, game::exe::fn::scene::fileSkip, self); }
inline s32 StructuredNodeHandle_Release(Word self) { return callVia<s32>(k3_00BE9ED0, game::exe::fn::scene::fileClosePart, self); }
inline s32 StructuredReader_Destroy(Word self) { return callVia<s32>(k3_00BE9F10, game::exe::fn::other::BSP_StructuredReader_Destroy, self); }
inline s32 StructuredReader_Construct(Word self) { return callVia<s32>(k3_00BEA150, game::exe::fn::other::BSP_StructuredReader_Construct, self); }
inline s32 StructuredNode_CreateChild(Word self, Word a1) { return callVia<s32>(k3_00BEA680, game::exe::fn::scene::fileOpenPart, self, {a1}); }
inline s32 StructuredReader_CreateRoot(Word self, Word a1) { return callVia<s32>(k3_00BEA700, game::exe::fn::other::BSP_StructuredReader_CreateRoot, self, {a1}); }
inline Object_13* Stream_ConvertToMemory(Word self) { return callVia<Object_13*>(k3_00BEF750, game::exe::fn::scene::toMemory, self); }
inline s32 StreamWriter_WriteDwordAndDebit(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BF0340, game::exe::fn::files::BSP_StreamWriter_WriteDwordAndDebit, self, {a1, a2}); }
inline s32 StreamWriter_WriteFloatAndDebit(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BF0360, game::exe::fn::files::BSP_StreamWriter_WriteFloatAndDebit, self, {a1, a2}); }
inline s32 StreamWriter_WriteBytesAndDebit(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BF03B0, game::exe::fn::files::BSP_StreamWriter_WriteBytesAndDebit, self, {a1, a2, a3}); }
inline s32 StreamReader_AssignStream(Word self, Word a1) { return callVia<s32>(k3_00BF0430, game::exe::fn::files::BSP_StreamReader_AssignStream, self, {a1}); }
inline s32 StreamWriter_EndChunk(Word self, Word a1) { return callVia<s32>(k3_00BF0780, game::exe::fn::models::BSP_StreamWriter_EndChunk, self, {a1}); }
inline s32 StreamWriter_BeginChunk(Word self, Word a1) { return callVia<s32>(k3_00BF08A0, game::exe::fn::models::BSP_StreamWriter_BeginChunk, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline bool StructuredNode_HasRemaining(Word self) { return callVia<bool>(k3_00715BF0, game::exe::fn::scene::fileHasMore, self); }
}
}
