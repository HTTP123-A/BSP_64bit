// xsharedb8e560e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedb8e560e_types.h"

namespace game::xsharedb8e560e {
constexpr u32 kTable_MpkgProvider = 0xD64390;   // table of functions
constexpr u32 kTable_PakArchiveRegistryReferenceBase = 0xD64178;   // table of functions
constexpr u32 kTable_ProceduralFactory = 0xD64468;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_mpkg = 0xD1D818;   // ".mpkg"
inline s32& g_10902E4 = global<s32>(0x10902E4);
inline s32& g_10902F0 = global<s32>(0x10902F0);
inline s32& g_1090438 = global<s32>(0x1090438);
inline s32& g_1090490 = global<s32>(0x1090490);
inline s32& g_10904E0 = global<s32>(0x10904E0);
namespace exe {
inline s32 FileProviderBase_Destroy(Word self) { return callVia<s32>(k3_00BB5380, 0xBB5380, self); }
inline s32 FileProviderBase_Construct(Word self, Word a1) { return callVia<s32>(k3_00BB5590, 0xBB5590, self, {a1}); }
inline MpkgArchive* MPKG_OpenDecodedArchive(Word self, Word a1) { return callVia<MpkgArchive*>(k3_00BB9920, 0xBB9920, self, {a1}); }
inline s32 MpkgArchive_Destroy(Word self) { return call<s32>(0xBB9C10, self); }
inline MpkgProvider* MpkgProvider_Construct(Word self, Word a1) { return callVia<MpkgProvider*>(k3_00BB9CB0, 0xBB9CB0, self, {a1}); }
inline s32 MsarProvider_OpenEntryByIndex(Word self, Word a1) { return callVia<s32>(k3_00BBA500, 0xBBA500, self, {a1}); }
inline s32 MSARFile_FindFileIndex(Word self, Word a1) { return callVia<s32>(k3_00BBA650, 0xBBA650, self, {a1}); }
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, 0xBD1860, 0); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
}
}
