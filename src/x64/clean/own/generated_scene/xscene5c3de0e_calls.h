// xscene5c3de0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene5c3de0e_types.h"

namespace game::xscene5c3de0e {
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_USN = 0xCF1468;   // "USN"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<Object_3>& g_E188A8 = global<Ref<Object_3>>(0xE188A8);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 function_441F30(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x441F30, self, {a1, a2, a3, a4}); }
inline s32 STL_CheckedDwordVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4685A0, self, {a1, a2, a3, a4, a5}); }
inline Object_10* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<Object_10*>(0x469840, self, {a1, a2, a3}); }
inline s32 function_5C2DB0(Word self) { return callVia<s32>(k3_005C2DB0, 0x5C2DB0, self); }
inline Object_2* MissionTreeScreen_FindMissionByName(Word self, Word a1, Word a2) { return callVia<Object_2*>(k3_005C3470, 0x5C3470, self, {a1, a2}); }
inline s32 function_5C4390() { return callVia<s32>(k3_005C4390, 0x5C4390, 0); }
inline s32 MissionRecord_Assign_Provisional(Word self, Word a1) { return call<s32>(0x5C7B80, self, {a1}); }
inline s32 function_5C8880(Word a1, Word a2, Word a3) { return callVia<s32>(k3_005C8880, 0x5C8880, 0, {a1, a2, a3}); }
inline s32 MissionRecord_Destroy_Provisional(Word self) { return call<s32>(0x5C8AE0, self); }
inline s32 function_5C9030(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x5C9030, self, edx_, {a1, a2, a3, a4}); }
inline bool MissionProgress_IsCompleted(Word self, Word a1) { return callVia<bool>(k3_0090C560, 0x90C560, self, {a1}); }
}
}
