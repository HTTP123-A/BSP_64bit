// xscenebe5cf0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebe5cf0e_types.h"

namespace game::xscenebe5cf0e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kImport_InterlockedIncrement = 0xCE221C;   // import
constexpr u32 kText_WARNING_cFileStore_AddFile_File_s_added = 0xD689A8;   // "WARNING: cFileStore::AddFile: File %s added twice to cFileStore"
constexpr u32 kText_WARNING_cFileStore_ClearStore_remove_fil = 0xD68950;   // "WARNING: cFileStore::ClearStore: remove file %s with refcount %d! Possible error!"
constexpr u32 kText_WARNING_cFileStore_RemoveFile_remove_fil = 0xD688E8;   // "WARNING: cFileStore::RemoveFile: remove file %s not in store!"
constexpr u32 kText_cFileStore_RemoveFile_s_removed = 0xD68928;   // "cFileStore::RemoveFile: %s removed!"
namespace exe {
inline s32 function_4254B0_3(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 FileStoreResidentIterator_Advance(Word self) { return call<s32>(0xBE4C30, self); }
inline s32 DestroyNativeFileStoreResidentPair(Word self) { return callVia<s32>(k3_00BE5CF0, 0xBE5CF0, self); }
inline s32 FileStorePayload_Destroy(Word self) { return callVia<s32>(k3_00BE5D70, 0xBE5D70, self); }
inline Object_14* FileStore_FindNativeOpenName(Word self, Word a1, Word a2) { return call<Object_14*>(0xBE5E90, self, {a1, a2}); }
inline s32 FindNativeFileStorePendingName(Word self, Word a1, Word a2) { return call<s32>(0xBE5F00, self, {a1, a2}); }
inline BSP* ConstructNativeFileStoreResidentPair(Word self, Word a1, Word a2) { return callVia<BSP*>(k3_00BE6090, 0xBE6090, self, {a1, a2}); }
inline CopyNativeFileStoreResidentPair_2* CopyNativeFileStoreResidentPair(Word self, Word a1) { return callVia<CopyNativeFileStoreResidentPair_2*>(k3_00BE6250, 0xBE6250, self, {a1}); }
inline s32 ConstructNativeFileStorePendingNode(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBE63E0, self, {a1, a2, a3, a4, a5}); }
inline s32 FileStoreResidentTree_EraseSubtree(Word self, Word a1) { return callVia<s32>(k3_00BE6720, 0xBE6720, self, {a1}); }
inline s32 FileStoreResidentTree_EraseIterator(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBE6760, self, {a1, a2, a3}); }
inline s32 FileStorePendingTree_EraseIterator(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBE6A20, self, {a1, a2, a3}); }
inline s32 InsertNativeFileStoreResidentPair(Word self, Word a1, Word a2) { return call<s32>(0xBE7340, self, {a1, a2}); }
inline s32 FileStore_AddFile(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE7760, 0xBE7760, self, {a1, a2}); }
inline s32 NativeResourcePath_CopyConstructNormalized(Word self, Word edx_) { return callRegistersVia<s32>(k3_00BEE780, 0xBEE780, self, edx_); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return call<s32>(0xBF9440, 0, {a1, a2}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 NativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_004CDC20, 0x4CDC20, self, {a1}); }
}
}
