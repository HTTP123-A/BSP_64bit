// xscenead5730e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenead5730e_types.h"

namespace game::xscenead5730e {
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline u8& g_F8C20C = global<u8>(0xF8C20C);
namespace exe {
inline s32 PointerArray_SetCapacity(Word self, Word a1) { return call<s32>(0xAD62A0, self, {a1}); }
inline s32 FoliageTypeRecord_Destroy(Word self) { return call<s32>(0xAD77E0, self); }
inline s32 STL_TreeGroupVector_InsertAt(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xAD8A90, self, {a1, a2, a3, a4}); }
inline s32 TerrainRenderObject_SetFlag40(Word self, Word a1) { return callVia<s32>(k3_00AE0710, 0xAE0710, self, {a1}); }
inline s32 TerrainRenderObject_SetFlag38(Word self, Word a1) { return callVia<s32>(k3_00AE2C80, 0xAE2C80, self, {a1}); }
inline TreeGroupInstance* TreeGroupInstance_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<TreeGroupInstance*>(k3_00AE5070, 0xAE5070, self, {a1, a2, a3, a4}); }
inline Object_8* TreeGroupType_Construct(Word self, Word a1) { return call<Object_8*>(0xAE5160, self, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
}
}
