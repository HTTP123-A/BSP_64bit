// xscenebe40b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebe40b0e_types.h"

namespace game::xscenebe40b0e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_FileStoreFactory = 0xD688AC;   // table of functions
constexpr u32 kTable_FileStoreFactory_ = 0xD688B4;   // table of functions
constexpr u32 kTable_FileStoreFactory__ = 0xD688B0;   // table of functions
inline Ref<Object_18>& g_109CEEC = global<Ref<Object_18>>(0x109CEEC);
namespace exe {
inline s32 FileStorePendingIterator_Advance(Word self) { return call<s32>(0xBE4E40, self); }
inline Object_17* FileStore_FindNativeName(Word self, Word a1, Word a2) { return call<Object_17*>(0xBE5A50, self, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 NativeString_AppendByte(Word self, Word a1) { return callVia<s32>(k3_0054AA70, 0x54AA70, self, {a1}); }
}
}
