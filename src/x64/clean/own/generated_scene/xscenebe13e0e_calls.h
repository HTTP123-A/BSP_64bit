// xscenebe13e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebe13e0e_types.h"

namespace game::xscenebe13e0e {
constexpr u32 kTable_VFS = 0xD685B4;   // table of functions
constexpr u32 kText_A_NAGYBETU_C = 0xD68454;   // "A\\\NAGYBETU/\C"
constexpr u32 kText_a_b = 0xD68464;   // "/a\b/"
constexpr u32 kText_a_b_a_d_y_dy_x_c_d = 0xD68414;   // "/a/b/a../d..y/dy.x\../..//.\/c/d"
constexpr u32 kText_a_b_c_d = 0xD68444;   // "a/b/././c/./d"
constexpr u32 kText_a_b_c_d_ = 0xD68438;   // "a/b/../c/d"
constexpr u32 kText_a_b_c_d__ = 0xD68400;   // "../../a/b/c/../d/./"
constexpr u32 kText_cFileSystem_Mount_deviceid_d_filearchive = 0xD68568;   // "cFileSystem::Mount(deviceid %d) filearchive=%08x sys_path=%s vir_path=%s"
inline Ref<Object_18>& g_109CEEC = global<Ref<Object_18>>(0x109CEEC);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 VfsManagerBase_ConstructAndPublish(Word self) { return call<s32>(0xBDA6F0, self); }
inline s32 RawListHead_Allocate0C() { return call<s32>(0xBDA960, 0); }
inline Object_23* RawListHead_Allocate28() { return call<Object_23*>(0xBDA980, 0); }
inline Object_10* RawTreeNode_Allocate20() { return call<Object_10*>(0xBDABA0, 0); }
inline Object_29* RawTreeNode_Allocate24() { return call<Object_29*>(0xBDABF0, 0); }
inline RenderAliasList* VfsSearchGroup_SelectValueList(Word a1, Word a2) { return callVia<RenderAliasList*>(k3_00BDB2E0, 0xBDB2E0, 0, {a1, a2}); }
inline s32 VfsExtensionPrefixPair_Destroy(Word self) { return call<s32>(0xBDB7C0, self); }
inline s32 Path_CanonicalizeAndDiscard(Word ebx_, Word a1) { return callWith<s32>(0xBDB970, {{&Cpu::ebx, ebx_}}, {a1}); }
inline String* VFS_FindSearchGroup(Word self, Word a1, Word a2) { return callVia<String*>(k3_00BDC230, 0xBDC230, self, {a1, a2}); }
inline Object_11* VFS_FindExtensionPrefixPair(Word self, Word a1, Word a2, Word a3) { return callVia<Object_11*>(k3_00BDC3F0, 0xBDC3F0, self, {a1, a2, a3}); }
inline String* VfsExtensionPrefixPair_Construct(Word self, Word a1, Word a2) { return callVia<String*>(k3_00BDCBB0, 0xBDCBB0, self, {a1, a2}); }
inline s32 NativeVfsMountRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00BDCE40, 0xBDCE40, self, {a1}); }
inline s32 VfsExtensionPrefixPair_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00BDCEA0, 0xBDCEA0, self, {a1}); }
inline s32 function_BDED80(Word self, Word a1) { return call<s32>(0xBDED80, self, {a1}); }
inline s32 NativeVfsPriorityRecord_ConstructConsumePayload(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00BDEEC0, 0xBDEEC0, self, edx_, {a1, a2, a3, a4}); }
inline s32 VfsExtensionPrefixTree_InsertEqual(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE0B90, 0xBE0B90, self, {a1, a2}); }
inline s32 VfsSearchGroupPayload_Construct(Word self, Word a1) { return callVia<s32>(k3_00BE10A0, 0xBE10A0, self, {a1}); }
inline s32 VFSRequestPayload_DestroyStorage(Word self) { return callVia<s32>(k3_00BE1220, 0xBE1220, self); }
inline s32 VFS_InsertMountDescendingPriority(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE1330, 0xBE1330, self, {a1, a2}); }
inline s32 VFS_RegisterPrioritizedMount(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BE1740, 0xBE1740, self, {a1, a2, a3, a4}); }
inline s32 VFSRequestList_ClearStorage(Word self) { return callVia<s32>(k3_00BE19E0, 0xBE19E0, self); }
inline Object_24* VfsSearchGroupList_BuyNode(Word a1, Word a2, Word a3) { return call<Object_24*>(0xBE1A20, 0, {a1, a2, a3}); }
inline Object_22* VfsSearchGroupList_EraseNode(Word self, Word a1, Word a2, Word a3) { return callVia<Object_22*>(k3_00BE1AC0, 0xBE1AC0, self, {a1, a2, a3}); }
inline s32 VFS_RegisterSearchGroupValue(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BE2310, 0xBE2310, self, {a1, a2, a3}); }
inline s32 Path_CanonicalizeMountName(Word self, Word edx_) { return callRegistersVia<s32>(k3_00BEE390, 0xBEE390, self, edx_); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline String* NativeString_Resize(Word self, Word a1, Word a2) { return call<String*>(0x41DD40, self, {a1, a2}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2, a3, a4, a5}); }
inline s32 TrafficStringPair_Destroy(Word self) { return call<s32>(0x489D50, self); }
inline String* String_LowercaseAscii(Word self, Word eax_) { return callWith<String*>(0x4BCC00, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_30* RawTreeNode_Allocate18() { return call<Object_30*>(0x4C26B0, 0); }
inline Object_31* NativeRenderResourceAliasNode_AllocateCopy(Word a1, Word a2, Word a3) { return call<Object_31*>(0x4CE6F0, 0, {a1, a2, a3}); }
inline s32 NativeAliasList_GrowCount(Word self, Word a1) { return call<s32>(0x4CE780, self, {a1}); }
inline s32 RenderAliasList_EraseNode(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004D0990, 0x4D0990, self, {a1, a2, a3}); }
inline s32 PooledStringList_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004D48A0, 0x4D48A0, self, {a1}); }
inline s32 NativeString_AppendByte(Word self, Word a1) { return callVia<s32>(k3_0054AA70, 0x54AA70, self, {a1}); }
inline s32 NativeString_TrimRightSet(Word self, Word a1) { return callVia<s32>(k3_00584110, 0x584110, self, {a1}); }
inline s32 RawListHead_Allocate0C_7F82F0() { return call<s32>(0x7F82F0, 0); }
}
}
