// xscenebe13e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebe13e0e_types.h"

namespace game::xscenebe13e0e {
constexpr u32 kTable_VFS = game::exe::var::rdata::rdata_D685B4;   // table of functions
constexpr u32 kText_A_NAGYBETU_C = game::exe::var::text::A_NAGYBETU_C;   // "A\\\NAGYBETU/\C"
constexpr u32 kText_a_b = game::exe::var::text::a_b;   // "/a\b/"
constexpr u32 kText_a_b_a_d_y_dy_x_c_d = game::exe::var::text::a_b_a_d_y_dy_x_c_d;   // "/a/b/a../d..y/dy.x\../..//.\/c/d"
constexpr u32 kText_a_b_c_d = game::exe::var::text::a_b_c_d;   // "a/b/././c/./d"
constexpr u32 kText_a_b_c_d_ = game::exe::var::text::a_b_c_d_D68438;   // "a/b/../c/d"
constexpr u32 kText_a_b_c_d__ = game::exe::var::text::a_b_c_d_D68400;   // "../../a/b/c/../d/./"
constexpr u32 kText_cFileSystem_Mount_deviceid_d_filearchive = game::exe::var::text::cFileSystem_Mount_deviceid_d_filearchive;   // "cFileSystem::Mount(deviceid %d) filearchive=%08x sys_path=%s vir_path=%s"
inline Ref<Object_18>& g_109CEEC = global<Ref<Object_18>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 VfsManagerBase_ConstructAndPublish(Word self) { return callVia<s32>(k3_00BDA6F0, game::exe::fn::files::BSP_VfsManagerBase_ConstructAndPublish, self); }
inline s32 RawListHead_Allocate0C() { return callVia<s32>(k3_00BDA960, game::exe::fn::other::BSP_RawListHead_Allocate0C_00bda960, 0); }
inline Object_23* RawListHead_Allocate28() { return callVia<Object_23*>(k3_00BDA980, game::exe::fn::other::BSP_RawListHead_Allocate28_00bda980, 0); }
inline Object_10* RawTreeNode_Allocate20() { return callVia<Object_10*>(k3_00BDABA0, game::exe::fn::other::BSP_RawTreeNode_Allocate20_00bdaba0, 0); }
inline Object_29* RawTreeNode_Allocate24() { return callVia<Object_29*>(k3_00BDABF0, game::exe::fn::other::BSP_RawTreeNode_Allocate24_00bdabf0, 0); }
inline RenderAliasList* VfsSearchGroup_SelectValueList(Word a1, Word a2) { return callVia<RenderAliasList*>(k3_00BDB2E0, game::exe::fn::files::BSP_VfsSearchGroup_SelectValueList, 0, {a1, a2}); }
inline s32 VfsExtensionPrefixPair_Destroy(Word self) { return callVia<s32>(k3_00BDB7C0, game::exe::fn::files::BSP_VfsExtensionPrefixPair_Destroy, self); }
inline s32 Path_CanonicalizeAndDiscard(Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::other::BSP_Path_CanonicalizeAndDiscard, {{&Cpu::ebx, ebx_}}, {a1}); }
inline String* VFS_FindSearchGroup(Word self, Word a1, Word a2) { return callVia<String*>(k3_00BDC230, game::exe::fn::files::BSP_VFS_FindSearchGroup, self, {a1, a2}); }
inline Object_11* VFS_FindExtensionPrefixPair(Word self, Word a1, Word a2, Word a3) { return callVia<Object_11*>(k3_00BDC3F0, game::exe::fn::files::BSP_VFS_FindExtensionPrefixPair, self, {a1, a2, a3}); }
inline String* VfsExtensionPrefixPair_Construct(Word self, Word a1, Word a2) { return callVia<String*>(k3_00BDCBB0, game::exe::fn::files::BSP_VfsExtensionPrefixPair_Construct, self, {a1, a2}); }
inline s32 NativeVfsMountRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00BDCE40, game::exe::fn::files::BSP_NativeVfsMountRecord_CopyConstruct, self, {a1}); }
inline s32 VfsExtensionPrefixPair_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00BDCEA0, game::exe::fn::files::BSP_VfsExtensionPrefixPair_CopyConstruct, self, {a1}); }
inline s32 function_BDED80(Word self, Word a1) { return callVia<s32>(k3_00BDED80, game::exe::fn::other::fn_BDED80, self, {a1}); }
inline s32 NativeVfsPriorityRecord_ConstructConsumePayload(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00BDEEC0, game::exe::fn::weapons::BSP_NativeVfsPriorityRecord_ConstructConsumePayl, self, edx_, {a1, a2, a3, a4}); }
inline s32 VfsExtensionPrefixTree_InsertEqual(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE0B90, game::exe::fn::files::BSP_VfsExtensionPrefixTree_InsertEqual, self, {a1, a2}); }
inline s32 VfsSearchGroupPayload_Construct(Word self, Word a1) { return callVia<s32>(k3_00BE10A0, game::exe::fn::weapons::BSP_VfsSearchGroupPayload_Construct, self, {a1}); }
inline s32 VFSRequestPayload_DestroyStorage(Word self) { return callVia<s32>(k3_00BE1220, game::exe::fn::weapons::BSP_VFSRequestPayload_DestroyStorage, self); }
inline s32 VFS_InsertMountDescendingPriority(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE1330, game::exe::fn::files::BSP_VFS_InsertMountDescendingPriority, self, {a1, a2}); }
inline s32 VFS_RegisterPrioritizedMount(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BE1740, game::exe::fn::files::BSP_VFS_RegisterPrioritizedMount, self, {a1, a2, a3, a4}); }
inline s32 VFSRequestList_ClearStorage(Word self) { return callVia<s32>(k3_00BE19E0, game::exe::fn::files::BSP_VFSRequestList_ClearStorage, self); }
inline Object_24* VfsSearchGroupList_BuyNode(Word a1, Word a2, Word a3) { return callVia<Object_24*>(k3_00BE1A20, game::exe::fn::files::BSP_VfsSearchGroupList_BuyNode, 0, {a1, a2, a3}); }
inline Object_22* VfsSearchGroupList_EraseNode(Word self, Word a1, Word a2, Word a3) { return callVia<Object_22*>(k3_00BE1AC0, game::exe::fn::files::BSP_VfsSearchGroupList_EraseNode, self, {a1, a2, a3}); }
inline s32 VFS_RegisterSearchGroupValue(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BE2310, game::exe::fn::files::BSP_VFS_RegisterSearchGroupValue, self, {a1, a2, a3}); }
inline s32 Path_CanonicalizeMountName(Word self, Word edx_) { return callRegistersVia<s32>(k3_00BEE390, game::exe::fn::scene::cleanPath, self, edx_); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline String* NativeString_Resize(Word self, Word a1, Word a2) { return callVia<String*>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3, a4, a5}); }
inline s32 TrafficStringPair_Destroy(Word self) { return callVia<s32>(k3_00489D50, game::exe::fn::other::BSP_TrafficStringPair_Destroy, self); }
inline String* String_LowercaseAscii(Word self, Word eax_) { return callWith<String*>(game::exe::fn::other::BSP_String_LowercaseAscii, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_30* RawTreeNode_Allocate18() { return callVia<Object_30*>(k3_004C26B0, game::exe::fn::other::BSP_RawTreeNode_Allocate18_004c26b0, 0); }
inline Object_31* NativeRenderResourceAliasNode_AllocateCopy(Word a1, Word a2, Word a3) { return callVia<Object_31*>(k3_004CE6F0, game::exe::fn::render::BSP_NativeRenderResourceAliasNode_AllocateCopy, 0, {a1, a2, a3}); }
inline s32 NativeAliasList_GrowCount(Word self, Word a1) { return callVia<s32>(k3_004CE780, game::exe::fn::other::BSP_NativeAliasList_GrowCount, self, {a1}); }
inline s32 RenderAliasList_EraseNode(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004D0990, game::exe::fn::render::BSP_RenderAliasList_EraseNode, self, {a1, a2, a3}); }
inline s32 PooledStringList_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004D48A0, game::exe::fn::other::BSP_PooledStringList_CopyConstruct, self, {a1}); }
inline s32 NativeString_AppendByte(Word self, Word a1) { return callVia<s32>(k3_0054AA70, game::exe::fn::other::BSP_NativeString_AppendByte, self, {a1}); }
inline s32 NativeString_TrimRightSet(Word self, Word a1) { return callVia<s32>(k3_00584110, game::exe::fn::other::BSP_NativeString_TrimRightSet, self, {a1}); }
inline s32 RawListHead_Allocate0C_7F82F0() { return callVia<s32>(k3_007F82F0, game::exe::fn::other::BSP_RawListHead_Allocate0C_007f82f0, 0); }
}
}
