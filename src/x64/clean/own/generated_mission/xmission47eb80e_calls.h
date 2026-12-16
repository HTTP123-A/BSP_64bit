// xmission47eb80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission47eb80e_types.h"

namespace game::xmission47eb80e {
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
namespace exe {
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 Record4C_Copy(Word self, Word a1) { return callVia<s32>(k3_0047D2E0, 0x47D2E0, self, {a1}); }
inline s32 Record4C_CopyAssign(Word self, Word a1) { return call<s32>(0x47F9C0, self, {a1}); }
inline s32 STL_Record4CRange_Copy(Word a1, Word a2, Word a3) { return call<s32>(0x4839B0, 0, {a1, a2, a3}); }
inline s32 function_486C60(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00486C60, 0x486C60, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_BitIterator_Advance(Word self, Word a1) { return call<s32>(0x48D3B0, self, {a1}); }
inline Object_5* function_48E190(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_5*>(k3_0048E190, 0x48E190, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_CheckedDwordVector_Resize(Word self, Word a1, Word a2) { return call<s32>(0x492210, self, {a1, a2}); }
inline s32 STL_Vector_InsertN_Record4C(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x493A00, self, {a1, a2, a3, a4}); }
inline s32 function_49E150(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0049E150, 0x49E150, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_ClassKeyTree_IncrementIterator(Word self) { return call<s32>(0x4A73A0, self); }
inline s32 STL_ClassKeyTree_DestroySubtree(Word self, Word a1) { return call<s32>(0x4A8AC0, self, {a1}); }
inline s32 STL_CheckedFloatVector_Resize(Word self, Word a1, Word a2) { return call<s32>(0x4A8F10, self, {a1, a2}); }
inline s32 STL_CheckedClassWordVector_Resize(Word self, Word a1, Word a2) { return call<s32>(0x4A8FD0, self, {a1, a2}); }
inline Object_12* GameClassRegistry_GetSingleton(Word self) { return call<Object_12*>(0x4A9890, self); }
}
}
