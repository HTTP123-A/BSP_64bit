// xscenebe79c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebe79c0e_types.h"

namespace game::xscenebe79c0e {
constexpr u32 kTable_FileStore = game::exe::var::rdata::rdata_D689E8;   // table of functions
constexpr u32 kText_filestore = game::exe::var::text::filestore;   // "filestore"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_16>& g_109CEEC = global<Ref<Object_16>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 FileProviderBase_Destroy(Word self) { return callVia<s32>(k3_00BB5380, game::exe::fn::other::BSP_FileProviderBase_Destroy, self); }
inline s32 LowerBoundNativeFileStorePendingName(Word self, Word a1) { return callVia<s32>(k3_00BE5530, game::exe::fn::files::BSP_LowerBoundNativeFileStorePendingName, self, {a1}); }
inline s32* UpperBoundNativeFileStorePendingName(Word self, Word a1) { return callVia<s32*>(k3_00BE5630, game::exe::fn::files::BSP_UpperBoundNativeFileStorePendingName, self, {a1}); }
inline s32 DistanceNativeFileStorePendingIterators(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00BE5750, game::exe::fn::files::BSP_DistanceNativeFileStorePendingIterators, 0, {a1, a2, a3, a4, a5}); }
inline s32 FileStore_ClearStore(Word self) { return callVia<s32>(k3_00BE72C0, game::exe::fn::files::BSP_FileStore_ClearStore, self); }
inline s32 FileStorePendingTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00BE7580, game::exe::fn::fileStorePendingTree::eraseRange, self, {a1, a2, a3, a4, a5}); }
inline s32 FileStoreResidentTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00BE7690, game::exe::fn::fileStoreResidentTree::eraseRange, self, {a1, a2, a3, a4, a5}); }
inline s32 FileStore_AddFile(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE7760, game::exe::fn::files::BSP_FileStore_AddFile, self, {a1, a2}); }
inline s32 FileStore_CompletePendingRequest(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BE78B0, game::exe::fn::files::BSP_FileStore_CompletePendingRequest, self, {a1, a2, a3}); }
inline s32 FileStore_Construct(Word self) { return callVia<s32>(k3_00BE7FA0, game::exe::fn::files::BSP_FileStore_Construct, self); }
inline s32 FileStoreFactory_GetOrCreate(Word self) { return callVia<s32>(k3_00BE80B0, game::exe::fn::menu::fileStore, self); }
inline Object_6* Stream_ConvertToMemory(Word self) { return callVia<Object_6*>(k3_00BEF750, game::exe::fn::scene::toMemory, self); }
inline s32 StreamReader_ReadDwordAndDebit(Word self, Word a1) { return callVia<s32>(k3_00BF02A0, game::exe::fn::files::BSP_StreamReader_ReadDwordAndDebit, self, {a1}); }
inline float StreamWrapper_ReadFloatAndAccount(Word self, Word a1) { return callFloatVia(k3_00BF02C0, game::exe::fn::files::BSP_StreamWrapper_ReadFloatAndAccount, self, {a1}); }
inline s32 StructuredReader_ReadRawBytesDebitActual(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BF02F0, game::exe::fn::render::BSP_StructuredReader_ReadRawBytesDebitActual, self, {a1, a2, a3}); }
inline s32 StreamReader_SkipRelative(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BF03E0, game::exe::fn::files::BSP_StreamReader_SkipRelative, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline Object_7* FileStoreFactory_GetSingleton(Word self) { return callVia<Object_7*>(k3_004FC150, game::exe::fn::menu::files, self); }
}
}
