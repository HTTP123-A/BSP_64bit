// xsharedb8e560e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedb8e560e_types.h"

namespace game::xsharedb8e560e {
constexpr u32 kTable_MpkgProvider = game::exe::var::rdata::rdata_D64390;   // table of functions
constexpr u32 kTable_PakArchiveRegistryReferenceBase = game::exe::var::rdata::rdata_D64178;   // table of functions
constexpr u32 kTable_ProceduralFactory = game::exe::var::rdata::rdata_D64468;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_mpkg = game::exe::var::text::mpkg;   // ".mpkg"
inline s32& g_10902E4 = global<s32>(game::exe::var::data::data_10902E4);
inline s32& g_10902F0 = global<s32>(game::exe::var::data::data_10902F0);
inline s32& g_1090438 = global<s32>(game::exe::var::data::data_1090438);
inline s32& g_1090490 = global<s32>(game::exe::var::deleteSingleton::at4);
inline s32& g_10904E0 = global<s32>(game::exe::var::data::data_10904E0);
namespace exe {
inline s32 FileProviderBase_Destroy(Word self) { return callVia<s32>(k3_00BB5380, game::exe::fn::other::BSP_FileProviderBase_Destroy, self); }
inline s32 FileProviderBase_Construct(Word self, Word a1) { return callVia<s32>(k3_00BB5590, game::exe::fn::other::BSP_FileProviderBase_Construct, self, {a1}); }
inline MpkgArchive* MPKG_OpenDecodedArchive(Word self, Word a1) { return callVia<MpkgArchive*>(k3_00BB9920, game::exe::fn::files::BSP_MPKG_OpenDecodedArchive, self, {a1}); }
inline s32 MpkgArchive_Destroy(Word self) { return callVia<s32>(k3_00BB9C10, game::exe::fn::files::BSP_MpkgArchive_Destroy, self); }
inline MpkgProvider* MpkgProvider_Construct(Word self, Word a1) { return callVia<MpkgProvider*>(k3_00BB9CB0, game::exe::fn::other::BSP_MpkgProvider_Construct, self, {a1}); }
inline s32 MsarProvider_OpenEntryByIndex(Word self, Word a1) { return callVia<s32>(k3_00BBA500, game::exe::fn::other::BSP_MsarProvider_OpenEntryByIndex, self, {a1}); }
inline s32 MSARFile_FindFileIndex(Word self, Word a1) { return callVia<s32>(k3_00BBA650, game::exe::fn::files::BSP_MSARFile_FindFileIndex, self, {a1}); }
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, game::exe::fn::effects::newLock, 0); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
}
}
