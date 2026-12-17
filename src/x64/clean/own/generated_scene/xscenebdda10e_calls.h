// xscenebdda10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebdda10e_types.h"

namespace game::xscenebdda10e {
constexpr u32 kText_FileBlock_s = game::exe::var::text::FileBlock_s_D68530;   // "+FileBlock %s"
constexpr u32 kText_cFileSystem_OpenFileOverlapped_entry = game::exe::var::text::cFileSystem_OpenFileOverlapped_entry;   // "cFileSystem::OpenFileOverlapped entry"
namespace exe {
inline s32 function_4254B0_2(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 VFS_AdvanceMountIterator(Word self) { return callVia<s32>(k3_00BD97E0, game::exe::fn::files::BSP_VFS_AdvanceMountIterator, self); }
inline Object_10* VFSFactoryNode_Allocate(Word a1, Word a2, Word a3) { return callVia<Object_10*>(k3_00BDAB20, game::exe::fn::files::BSP_VFSFactoryNode_Allocate, 0, {a1, a2, a3}); }
inline s32 VFS_OverlappedVisitor_Destroy(Word self) { return callVia<s32>(k3_00BDB740, game::exe::fn::files::BSP_VFS_OverlappedVisitor_Destroy, self); }
inline s32 NativeVfsStringPair_Destroy(Word self) { return callVia<s32>(k3_00BDB850, game::exe::fn::files::BSP_NativeVfsStringPair_Destroy, self); }
inline s32 VFS_OverlappedVisitor_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BDC100, game::exe::fn::files::BSP_VFS_OverlappedVisitor_Construct, self, {a1, a2, a3, a4}); }
inline s32 NativeVfsStringPair_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00BDCC60, game::exe::fn::files::BSP_NativeVfsStringPair_CopyConstruct, self, {a1}); }
inline s32 NativeVfsPairVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_00BDCD10, game::exe::fn::files::BSP_NativeVfsPairVector_Reserve, self, {a1}); }
inline s32 NativeVfsMountRecord_ConstructFromPayload(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BDCFC0, game::exe::fn::weapons::BSP_NativeVfsMountRecord_ConstructFromPayload, self, {a1, a2}); }
inline s32 VFS_VisitMatchingMounts(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BDD0A0, game::exe::fn::files::BSP_VFS_VisitMatchingMounts, self, {a1, a2}); }
inline s32 NativeVfsPairVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_00BDEC00, game::exe::fn::files::BSP_NativeVfsPairVector_PushBack, self, {a1}); }
inline s32 NativeVfsPairVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00BDEC70, game::exe::fn::nativeVfsPairVector::resize, self, {a1}); }
inline s32 function_BDECE0(Word self, Word a1) { return callVia<s32>(k3_00BDECE0, game::exe::fn::other::fn_BDECE0, self, {a1}); }
inline s32 VfsMountTree_EraseIterator(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BE0080, game::exe::fn::files::BSP_VfsMountTree_EraseIterator, self, {a1, a2, a3}); }
inline s32 VfsEnumerationResults_AppendUniqueName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE0FC0, game::exe::fn::files::BSP_VfsEnumerationResults_AppendUniqueName, self, {a1, a2}); }
inline s32 Path_CanonicalizeMountName(Word self, Word edx_) { return callRegistersVia<s32>(k3_00BEE390, game::exe::fn::scene::cleanPath, self, edx_); }
inline s32 Path_NormalizeResourceName(Word self, Word edi_) { return callWith<s32>(game::exe::fn::effects::normalizePath, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 function_4254B0(Word eax_, Word a1) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, game::exe::fn::stringArray::resize, self, {a1}); }
inline s32 PooledStringList_AllocateSentinel() { return callVia<s32>(k3_004C3020, game::exe::fn::other::BSP_PooledStringList_AllocateSentinel, 0); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, game::exe::fn::other::BSP_PooledStringList_ClearStorage, self); }
inline s32 NativeString_TrimRightSet(Word self, Word a1) { return callVia<s32>(k3_00584110, game::exe::fn::other::BSP_NativeString_TrimRightSet, self, {a1}); }
inline Object_19* AllocateNativeFileblockGateNode(Word a1, Word a2, Word a3) { return callVia<Object_19*>(k3_007F8390, game::exe::fn::other::BSP_AllocateNativeFileblockGateNode, 0, {a1, a2, a3}); }
inline s32 STL_list_GrowSizeChecked(Word self, Word a1) { return callVia<s32>(k3_007FA3A0, game::exe::fn::other::STL_list_GrowSizeChecked_007fa3a0, self, {a1}); }
}
}
