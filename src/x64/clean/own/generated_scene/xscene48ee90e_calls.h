// xscene48ee90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene48ee90e_types.h"

namespace game::xscene48ee90e {
constexpr u32 kTable_ListNode = 0xCE6600;   // table of functions
constexpr u32 kTable_SoldierType = 0xCE66DC;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 function_47EC60(Word self) { return call<s32>(0x47EC60, self); }
inline Object_22* STL_TrafficGroupList_AllocateSentinel() { return call<Object_22*>(0x485270, 0); }
inline Object_23* function_485880(Word a1, Word a2, Word a3) { return call<Object_23*>(0x485880, 0, {a1, a2, a3}); }
inline s32 PodPointerArray_Resize(Word self, Word a1) { return call<s32>(0x485990, self, {a1}); }
inline s32 TrafficStringPair_Destroy(Word self) { return call<s32>(0x489D50, self); }
inline s32 STL_inst(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x48E400, self, {a1, a2, a3, a4, a5}); }
inline bool ScenePropertyBag_Contains(Word self, Word ebx_, Word a1) { return callWith<bool>(0x48E9F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 STL_Tree_ConstructNode(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x48F390, self, {a1, a2, a3, a4, a5}); }
inline s32 function_48FD20(Word self, Word a1) { return call<s32>(0x48FD20, self, {a1}); }
inline s32 function_491100() { return callVia<s32>(k3_00491100, 0x491100, 0); }
inline s32 STL_Vector_InsertN_Pod18(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x4932E0, self, {a1, a2, a3, a4}); }
inline s32 function_494770(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10) { return callVia<s32>(k3_00494770, 0x494770, 0, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10}); }
inline s32 function_494EF0(Word self, Word a1) { return callVia<s32>(k3_00494EF0, 0x494EF0, self, {a1}); }
inline Object_6* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_6*>(k3_008F2260, 0x8F2260, self, {a1}); }
}
}
