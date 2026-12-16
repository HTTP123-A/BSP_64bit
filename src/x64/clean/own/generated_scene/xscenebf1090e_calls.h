// xscenebf1090e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebf1090e_types.h"

namespace game::xscenebf1090e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_PhysicalStream = 0xD5C104;   // table of functions
constexpr u32 kTable_Substream = 0xD68DB0;   // table of functions
namespace exe {
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 PhysicalDirectory_LowerBoundIndexedName(Word self, Word a1) { return call<s32>(0xBDA260, self, {a1}); }
inline s32 ErrorContextMap_EraseSubtree(Word self, Word a1) { return callVia<s32>(k3_00BF2980, 0xBF2980, self, {a1}); }
inline Object_12* PhysicalProviderBlock_InitializeMetadata(Word self, Word a1) { return call<Object_12*>(0xBF2D50, self, {a1}); }
inline Ref<Object_13>* operator_new(Word a1) { return call<Ref<Object_13>*>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, 0x427110, self, {a1}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, 0x443D00, 0, {a1, a2}); }
}
}
