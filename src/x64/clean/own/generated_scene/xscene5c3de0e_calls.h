// xscene5c3de0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene5c3de0e_types.h"

namespace game::xscene5c3de0e {
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_USN = game::exe::var::text::USN;   // "USN"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<Object_3>& g_E188A8 = global<Ref<Object_3>>(game::exe::var::theGame);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 function_441F30(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00441F30, game::exe::fn::other::fn_441F30, self, {a1, a2, a3, a4}); }
inline s32 STL_CheckedDwordVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004685A0, game::exe::fn::other::STL_CheckedDwordVector_EraseRange_004685A0, self, {a1, a2, a3, a4, a5}); }
inline Object_10* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<Object_10*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline s32 function_5C2DB0(Word self) { return callVia<s32>(k3_005C2DB0, game::exe::fn::scene::fn_5C2DB0, self); }
inline Object_2* MissionTreeScreen_FindMissionByName(Word self, Word a1, Word a2) { return callVia<Object_2*>(k3_005C3470, game::exe::fn::missionTreeScreen::findMissionByName, self, {a1, a2}); }
inline s32 function_5C4390() { return callVia<s32>(k3_005C4390, game::exe::fn::scene::fn_5C4390, 0); }
inline s32 MissionRecord_Assign_Provisional(Word self, Word a1) { return callVia<s32>(k3_005C7B80, game::exe::fn::script::BSP_MissionRecord_Assign_Provisional, self, {a1}); }
inline s32 function_5C8880(Word a1, Word a2, Word a3) { return callVia<s32>(k3_005C8880, game::exe::fn::script::fn_5C8880, 0, {a1, a2, a3}); }
inline s32 MissionRecord_Destroy_Provisional(Word self) { return callVia<s32>(k3_005C8AE0, game::exe::fn::script::BSP_MissionRecord_Destroy_Provisional, self); }
inline s32 function_5C9030(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_005C9030, game::exe::fn::other::fn_5C9030, self, edx_, {a1, a2, a3, a4}); }
inline bool MissionProgress_IsCompleted(Word self, Word a1) { return callVia<bool>(k3_0090C560, game::exe::fn::script::BSP_MissionProgress_IsCompleted, self, {a1}); }
}
}
