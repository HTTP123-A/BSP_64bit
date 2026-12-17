// xscenebe5cf0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebe5cf0e_types.h"

namespace game::xscenebe5cf0e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kImport_InterlockedIncrement = game::exe::var::imports::interlockedIncrement;   // import
constexpr u32 kText_WARNING_cFileStore_AddFile_File_s_added = game::exe::var::text::WARNING_cFileStore_AddFile_File_s_added;   // "WARNING: cFileStore::AddFile: File %s added twice to cFileStore"
constexpr u32 kText_WARNING_cFileStore_ClearStore_remove_fil = game::exe::var::text::WARNING_cFileStore_ClearStore_remove_fil;   // "WARNING: cFileStore::ClearStore: remove file %s with refcount %d! Possible error!"
constexpr u32 kText_WARNING_cFileStore_RemoveFile_remove_fil = game::exe::var::text::WARNING_cFileStore_RemoveFile_remove_fil;   // "WARNING: cFileStore::RemoveFile: remove file %s not in store!"
constexpr u32 kText_cFileStore_RemoveFile_s_removed = game::exe::var::text::cFileStore_RemoveFile_s_removed;   // "cFileStore::RemoveFile: %s removed!"
namespace exe {
inline s32 function_4254B0_3(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 FileStoreResidentIterator_Advance(Word self) { return callVia<s32>(k3_00BE4C30, game::exe::fn::files::BSP_FileStoreResidentIterator_Advance, self); }
inline s32 DestroyNativeFileStoreResidentPair(Word self) { return callVia<s32>(k3_00BE5CF0, game::exe::fn::files::BSP_DestroyNativeFileStoreResidentPair, self); }
inline s32 FileStorePayload_Destroy(Word self) { return callVia<s32>(k3_00BE5D70, game::exe::fn::weapons::BSP_FileStorePayload_Destroy, self); }
inline Object_14* FileStore_FindNativeOpenName(Word self, Word a1, Word a2) { return callVia<Object_14*>(k3_00BE5E90, game::exe::fn::files::BSP_FileStore_FindNativeOpenName, self, {a1, a2}); }
inline s32 FindNativeFileStorePendingName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE5F00, game::exe::fn::files::BSP_FindNativeFileStorePendingName, self, {a1, a2}); }
inline BSP* ConstructNativeFileStoreResidentPair(Word self, Word a1, Word a2) { return callVia<BSP*>(k3_00BE6090, game::exe::fn::files::BSP_ConstructNativeFileStoreResidentPair, self, {a1, a2}); }
inline CopyNativeFileStoreResidentPair_2* CopyNativeFileStoreResidentPair(Word self, Word a1) { return callVia<CopyNativeFileStoreResidentPair_2*>(k3_00BE6250, game::exe::fn::files::BSP_CopyNativeFileStoreResidentPair_00be6250, self, {a1}); }
inline s32 ConstructNativeFileStorePendingNode(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00BE63E0, game::exe::fn::files::BSP_ConstructNativeFileStorePendingNode, self, {a1, a2, a3, a4, a5}); }
inline s32 FileStoreResidentTree_EraseSubtree(Word self, Word a1) { return callVia<s32>(k3_00BE6720, game::exe::fn::files::BSP_FileStoreResidentTree_EraseSubtree, self, {a1}); }
inline s32 FileStoreResidentTree_EraseIterator(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BE6760, game::exe::fn::files::BSP_FileStoreResidentTree_EraseIterator, self, {a1, a2, a3}); }
inline s32 FileStorePendingTree_EraseIterator(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BE6A20, game::exe::fn::files::BSP_FileStorePendingTree_EraseIterator, self, {a1, a2, a3}); }
inline s32 InsertNativeFileStoreResidentPair(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE7340, game::exe::fn::files::BSP_InsertNativeFileStoreResidentPair, self, {a1, a2}); }
inline s32 FileStore_AddFile(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE7760, game::exe::fn::files::BSP_FileStore_AddFile, self, {a1, a2}); }
inline s32 NativeResourcePath_CopyConstructNormalized(Word self, Word edx_) { return callRegistersVia<s32>(k3_00BEE780, game::exe::fn::files::BSP_NativeResourcePath_CopyConstructNormalized, self, edx_); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return callVia<s32>(k3_00BF9440, game::exe::fn::other::strstr, 0, {a1, a2}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 NativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_004CDC20, game::exe::fn::stringArray::append, self, {a1}); }
}
}
