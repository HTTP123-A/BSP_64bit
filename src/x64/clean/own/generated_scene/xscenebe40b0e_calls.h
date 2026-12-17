// xscenebe40b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebe40b0e_types.h"

namespace game::xscenebe40b0e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_FileStoreFactory = game::exe::var::rdata::rdata_D688AC;   // table of functions
constexpr u32 kTable_FileStoreFactory_ = game::exe::var::rdata::rdata_D688B4;   // table of functions
constexpr u32 kTable_FileStoreFactory__ = game::exe::var::rdata::rdata_D688B0;   // table of functions
inline Ref<Object_18>& g_109CEEC = global<Ref<Object_18>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 FileStorePendingIterator_Advance(Word self) { return callVia<s32>(k3_00BE4E40, game::exe::fn::files::BSP_FileStorePendingIterator_Advance, self); }
inline Object_17* FileStore_FindNativeName(Word self, Word a1, Word a2) { return callVia<Object_17*>(k3_00BE5A50, game::exe::fn::files::BSP_FileStore_FindNativeName, self, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 NativeString_AppendByte(Word self, Word a1) { return callVia<s32>(k3_0054AA70, game::exe::fn::other::BSP_NativeString_AppendByte, self, {a1}); }
}
}
