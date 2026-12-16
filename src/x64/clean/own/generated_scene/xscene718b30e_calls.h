// xscene718b30e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene718b30e_types.h"

namespace game::xscene718b30e {
constexpr u32 kTable_GameResourceInstance = 0xCFD8E0;   // table of functions
constexpr u32 kTable_ResourceItemZoneDesc = 0xCFD888;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline s32& g_E188DC = global<s32>(0xE188DC);
namespace exe {
inline s32 ResourceItem_ConstructReferenceBase(Word self) { return call<s32>(0xB868B0, self); }
inline s32 ResourceInstance_Destroy(Word self) { return call<s32>(0xB89DB0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 ControlledListener_Publish(Word self) { return callVia<s32>(k3_004BCA80, 0x4BCA80, self); }
inline s32 STL_LegacySboString_CompareSubstring(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x4BEB60, self, {a1, a2, a3, a4}); }
inline Object_6* PartNamedRecord_CopyLegacyName(Word self, Word a1) { return callVia<Object_6*>(k3_00711C30, 0x711C30, self, {a1}); }
inline s32 ZoneDescResourceParser_ReadItem(Word self, Word a1) { return call<s32>(0x719080, self, {a1}); }
}
}
